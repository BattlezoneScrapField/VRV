// The engine's side of the menu keys (T-680). Each key press walks the live
// control tree, keeps what the mouse could reach there, and does what the mouse
// would: through the control's own HandleEvent. Nothing here depends on what a
// page is called or how its file is written, so a page nobody has seen yet works.
//
// Two calls in the exe are redirected: the event pump's pop (a key this layer
// used never reaches the game's binds) and the UI paint (the frame is drawn after
// the pages, under the tooltip and the cursor).
#include "MenuKeys.h"
#include "MenuKeysRules.h"
#include "MenuKeysSites.h"
#include "EngineMessages.h"
#include <share.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#pragma comment(lib, "user32.lib")

namespace vrv { namespace menukeys {

namespace {

struct Event
{
	unsigned short type, sub; // sub: below
	short code, wheel;        // wheel is the character of a character event
	unsigned flags;
	int x, y;
};
static_assert(sizeof(Event) == 0x14, "the engine's input event");

enum { kKEY_DOWN = 0, kKEY_UP = 1, kCHAR = 2, kMOUSE_DOWN = 3, kMOUSE_UP = 4, kMOUSE_DOUBLE_DOWN = 5,
       kMOUSE_DOUBLE_UP = 6, kMOUSE_MOVE = 7, kWHEEL = 8 };
enum { kDIK_ENTER = 0x1c, kDIK_NUM_ENTER = 0x9c, kDIK_HOME = 0xc7, kDIK_UP = 0xc8, kDIK_PRIOR = 0xc9,
       kDIK_LEFT = 0xcb, kDIK_RIGHT = 0xcd, kDIK_END = 0xcf, kDIK_DOWN = 0xd0, kDIK_NEXT = 0xd1,
       kDIK_X = 0x2d };

const unsigned kGOLD = 0xffffc828; // the frame, 255 200 40
const int kWHEEL_NOTCH = 120;
const int kLOG_LINES = 400;        // a run says this much, then stays quiet
const unsigned kREPEAT_MS = 1500;  // a held key's repeats come closer than this

typedef bool (__fastcall *PopFn)(Event *);
typedef void *(__thiscall *HitFn)(void *, int, int, int);
typedef bool (__thiscall *HandleFn)(void *, Event *);
typedef void (__thiscall *DeactivateFn)(void *, int);
typedef int (__thiscall *VarReadFn)(void *);
typedef void (__thiscall *VarSetFn)(void *, int);
typedef void (__thiscall *SetValueFn)(void *, float);
typedef void (__cdecl *ClearFn)();

unsigned char *g_Image = nullptr;
PopFn g_Pop = nullptr;
void *g_Paint = nullptr; // called from PaintThunk
HitFn g_Hit = nullptr;
VarReadFn g_VarRead = nullptr;
VarSetFn g_VarSet = nullptr;
ClearFn g_ClearKeyFocus = nullptr;
wchar_t g_LogPath[1100] = {};
int g_LogLines = 0;

bool g_Off = false;   // a bad read: the keys are gone, the game goes on
bool g_Fault = false;
bool g_Shown = false; // the frame is up
DWORD g_LastKey = 0;
const void *g_Focus = nullptr; // compared with fresh nodes only, never read through
int g_Row = 0;                 // a check list's row
bool g_Held[256] = {};         // keys used here: their release is ours too
bool g_CameraHeld[256] = {};  // camera presses keep their release across view changes
bool g_NativeHeld[256] = {};  // a pre-camera press must still release native input
bool g_EnterChar = false;      // the character Enter makes after its press
int g_MouseX = -1, g_MouseY = -1;
const void *g_LoggedWindow = nullptr;

struct Remembered { const void *window, *control; };
Remembered g_Memory[32] = {};
int g_MemoryNext = 0;

Node g_Nodes[kMAX_NODES];
int g_Count = 0;
bool g_Skipped = false;
void (*g_PreviewPaint)() = nullptr;
unsigned g_RandomState = 0;
DWORD g_OverlapSince = 0;

void Log(const char *format, ...)
{
	if(!g_LogPath[0] || g_LogLines >= kLOG_LINES) return;
	++g_LogLines;
	FILE *file = _wfsopen(g_LogPath, L"a", _SH_DENYWR);
	if(!file) return;
	va_list args;
	va_start(args, format);
	vfprintf(file, format, args);
	va_end(args);
	fputc('\n', file);
	fclose(file);
}

template<typename T> T Field(const void *control, int offset)
{
	return *reinterpret_cast<const T *>(static_cast<const unsigned char *>(control) + offset);
}
unsigned char *Member(void *control, int offset) { return static_cast<unsigned char *>(control) + offset; }

void *Parent(const void *control) { return Field<void *>(control, kOFF_PARENT); }

const char *NameOf(const void *control)
{
	const char *text = static_cast<const char *>(control) + kOFF_NAME;
	return Field<int>(text, 0x14) >= 0x10 ? Field<const char *>(text, 0) : text;
}

// The engine's weak reference, as it checks it (0x16fb9).
void *ControlAt(Rva rva)
{
	const unsigned char *ref = g_Image + rva;
	const unsigned *generation = Field<const unsigned *>(ref, 4);
	if(!generation || *generation != Field<unsigned>(ref, 0)) return nullptr;
	return Field<void *>(ref, 8);
}

int KindOf(const void *control)
{
	const Rva vtable = Field<unsigned>(control, 0) - reinterpret_cast<unsigned>(g_Image);
	for(const ClassSite &site : kCLASSES) if(site.vtable == vtable) return site.kind;
	return -1;
}

struct ChildNode { void *control, *previous; ChildNode *next; };

ChildNode *FirstChild(void *control) { return Field<ChildNode *>(control, kOFF_CHILDREN + 4); }

bool On(const void *control) { return (Field<int>(control, kOFF_FLAGS) & kFLAG_ON) == kFLAG_ON; }

Box Absolute(const void *control, int rectOffset)
{
	Box box = Field<Box>(control, rectOffset);
	for(const void *up = control; up; up = Parent(up))
	{
		const int x = Field<int>(up, kOFF_X), y = Field<int>(up, kOFF_Y);
		box.l += x; box.r += x; box.t += y; box.b += y;
	}
	return box;
}

int ChildCount(const void *control)
{
	return Field<unsigned char>(control, kOFF_CHILDREN) ? Field<int>(control, kOFF_CHILDREN + 0xc) : 0;
}

int VarAt(void *control, int offset) { return g_VarRead(Member(control, offset)); }

// Is what the mouse hits there this control? A button's own children (its label)
// count, another button inside it does not; a list's and a slider's parts count.
bool Owns(const void *hit, const void *control, int kind)
{
	for(const void *up = hit; up; up = Parent(up))
	{
		if(up == control) return true;
		if(kind == kBUTTON && KindOf(up) == kBUTTON) return false;
	}
	return false;
}

bool Reachable(void *start, int startDepth, const void *control, int kind, const Box &box, int &x, int &y)
{
	const int w = box.r - box.l, h = box.b - box.t;
	const int points[5][2] = {
		{ box.l + w / 2, box.t + h / 2 }, { box.l + w / 4, box.t + h / 4 }, { box.r - w / 4, box.t + h / 4 },
		{ box.l + w / 4, box.b - h / 4 }, { box.r - w / 4, box.b - h / 4 }
	};
	for(const auto &point : points)
	{
		if(Owns(g_Hit(start, point[0], point[1], startDepth), control, kind))
		{
			x = point[0]; y = point[1];
			return true;
		}
	}
	return false;
}

// Anything to do on it, for its kind?
bool Useful(void *control, int kind)
{
	if(kind == kLIST)
	{
		const int count = ChildCount(control);
		if(count <= 0) return false;
		return !(Field<unsigned>(control, kLIST_STYLE) & kLIST_NO_SELECTION) || count > VarAt(control, kLIST_ROWS);
	}
	if(kind == kCHECKLIST) return ChildCount(control) > 0;
	if(kind == kSLIDER) return Field<float>(control, kSLIDER_RANGE) != 0.0f;
	return true;
}

// One control, and what is inside it. chain holds the windows above it.
void Visit(void *start, int startDepth, void *control, const void **chain, int depth)
{
	if(depth >= kMAX_CHAIN || !On(control)) return;
	const int kind = KindOf(control);
	if(kind >= 0)
	{
		const Box box = Absolute(control, kOFF_RECT);
		int x = 0, y = 0;
		if(!(Field<int>(control, kOFF_STYLE) & kSTYLE_INERT) && box.r > box.l && box.b > box.t && Useful(control, kind) &&
		   Reachable(start, startDepth, control, kind, box, x, y))
		{
			if(g_Count >= kMAX_NODES) { g_Skipped = true; return; }
			Node &node = g_Nodes[g_Count++];
			node.control = control;
			node.kind = static_cast<Kind>(kind);
			node.box = box;
			node.depth = depth;
			for(int i = 0; i < depth; ++i) node.chain[i] = chain[i];
			node.x = x; node.y = y;
			node.chosenName = FirstStopName(NameOf(control)) ? 1 : 0;
		}
		if(kind != kBUTTON) return; // a list's rows and a slider's parts are its own
	}
	chain[depth] = control;
	for(ChildNode *child = FirstChild(control); child && child->control; child = child->next)
		Visit(start, startDepth, child->control, chain, depth + 1);
}

// What the keys can reach now.
void Collect()
{
	g_Count = 0;
	g_Skipped = false;
	void *root = Field<void *>(g_Image, kRVA_ROOT);
	if(!root || Field<int>(g_Image, kRVA_CURSOR_COUNT) <= 0) return;
	const void *chain[kMAX_CHAIN] = {};
	void *modal = ControlAt(kRVA_MODAL);
	if(modal && On(modal))
	{
		// The mouse reaches nothing else; test from it, whatever lies above it.
		Visit(modal, 1, modal, chain, 0);
		return;
	}
	for(ChildNode *child = FirstChild(root); child && child->control; child = child->next)
		if(On(child->control) && OwnKeysWindow(NameOf(child->control))) return;
	for(ChildNode *child = FirstChild(root); child && child->control; child = child->next)
		if(!HudWindow(NameOf(child->control))) Visit(root, 0, child->control, chain, 0);
}

int Find(const void *control)
{
	if(!control) return -1;
	for(int i = 0; i < g_Count; ++i) if(g_Nodes[i].control == control) return i;
	return -1;
}

const void *TopWindow(const Node &node) { return node.depth > 0 ? node.chain[0] : node.control; }

void Remember(const Node &node)
{
	const void *window = TopWindow(node);
	for(Remembered &slot : g_Memory)
	{
		if(slot.window == window) { slot.control = node.control; return; }
	}
	g_Memory[g_MemoryNext].window = window;
	g_Memory[g_MemoryNext].control = node.control;
	g_MemoryNext = (g_MemoryNext + 1) % (int)(sizeof(g_Memory) / sizeof(g_Memory[0]));
}

// The stop the frame belongs on now: where it was, where it last was on this
// page, or the page's first.
int Settle()
{
	int at = Find(g_Focus);
	if(at >= 0) return at;
	g_Row = 0;
	for(int i = 0; i < g_Count && at < 0; ++i)
	{
		for(const Remembered &slot : g_Memory)
		{
			if(slot.window == TopWindow(g_Nodes[i]) && slot.control == g_Nodes[i].control) { at = i; break; }
		}
	}
	if(at < 0) at = FirstStop(g_Nodes, g_Count);
	if(at >= 0) g_Focus = g_Nodes[at].control;
	return at;
}

void Page(const Node &top)
{
	const void *window = TopWindow(top);
	if(window == g_LoggedWindow) return;
	g_LoggedWindow = window;
	int kinds[5] = {};
	for(int i = 0; i < g_Count; ++i) ++kinds[g_Nodes[i].kind];
	Log("Menu keys: page %s, %d stops: %d buttons, %d lists, %d sliders, %d text boxes, %d check lists%s", NameOf(window), g_Count,
		kinds[kBUTTON], kinds[kLIST], kinds[kSLIDER], kinds[kEDIT], kinds[kCHECKLIST], g_Skipped ? " (more than fit)" : "");
}

// --- doing what the mouse would, outside the fault guard: a fault in the
// game's own handler stays the game's -----------------------------------------

struct Action
{
	enum { kNONE, kCLICK, kKEY, kSCROLL, kSET_VALUE, kRANDOM_MAP } kind;
	void *control;
	int key, x, y;
	float value;
};
Action g_Action = {};

void Send(void *control, Event &event)
{
	reinterpret_cast<HandleFn>(Field<void **>(control, 0)[kVT_HANDLE_EVENT / 4])(control, &event);
}

Event Made(unsigned short sub, short code, int x, int y)
{
	Event event = {};
	event.type = Field<unsigned short>(g_Image, kRVA_INPUT_TYPE);
	event.sub = sub;
	event.code = code;
	event.x = x;
	event.y = y;
	return event;
}

unsigned NextRandom()
{
	if(!g_RandomState) g_RandomState = static_cast<unsigned>(GetTickCount()) ^ (static_cast<unsigned>(GetCurrentProcessId()) * 2654435761u) ^ 0x9e3779b9u;
	if(!g_RandomState) g_RandomState = 0x2468ace1u;
	unsigned x = g_RandomState;
	x ^= x << 13; x ^= x >> 17; x ^= x << 5;
	g_RandomState = x;
	return x;
}

bool IsRandomMapButton(const void *control)
{
	if(!control || _stricmp(NameOf(control), "RandomMap") != 0) return false;
	const void *parent = Parent(control);
	return parent && _stricmp(NameOf(parent), "Instant") == 0;
}

void *FindSiblingList(void *button)
{
	void *parent = Parent(button);
	if(!parent) return nullptr;
	for(ChildNode *child = FirstChild(parent); child && child->control; child = child->next)
		if(On(child->control) && KindOf(child->control) == kLIST && _stricmp(NameOf(child->control), "List") == 0)
			return child->control;
	return nullptr;
}

void PickRandomMap(void *list)
{
	if(!list) return;
	const int count = ChildCount(list);
	if(count <= 0) return;
	const int cur = VarAt(list, kLIST_SELECTED);
	int pick = static_cast<int>(NextRandom() % static_cast<unsigned>(count));
	if(count > 1 && pick == cur) pick = (pick + 1 + static_cast<int>(NextRandom() % static_cast<unsigned>(count - 1))) % count;
	const Box box = Absolute(list, kOFF_RECT);
	const int cx = (box.l + box.r) / 2, cy = (box.t + box.b) / 2;
	if(count == 1)
	{
		Event home = Made(kKEY_DOWN, kDIK_HOME, cx, cy);
		Send(list, home);
		return;
	}
	if(pick == 0)
	{
		g_VarSet(Member(list, kLIST_SELECTED), 1);
		Event up = Made(kKEY_DOWN, kDIK_UP, cx, cy);
		Send(list, up);
	}
	else
	{
		g_VarSet(Member(list, kLIST_SELECTED), pick - 1);
		Event down = Made(kKEY_DOWN, kDIK_DOWN, cx, cy);
		Send(list, down);
	}
	Log("Menu keys: random map selected index %d of %d", pick, count);
}

void Act()
{
	const Action action = g_Action;
	g_Action.kind = Action::kNONE;
	switch(action.kind)
	{
	case Action::kCLICK:
	{
		Event event = Made(kMOUSE_DOWN, (short)Field<int>(g_Image, kRVA_LEFT_BUTTON), action.x, action.y);
		Send(action.control, event);
		// A control gone from the press on takes no release.
		Collect();
		if(Find(action.control) >= 0)
		{
			event.sub = kMOUSE_UP;
			Send(action.control, event);
		}
		break;
	}
	case Action::kRANDOM_MAP:
		PickRandomMap(action.control);
		break;
	case Action::kKEY:
	{
		Event event = Made(kKEY_DOWN, (short)action.key, action.x, action.y);
		Send(action.control, event);
		break;
	}
	case Action::kSCROLL:
	{
		Event event = Made(kWHEEL, 0, action.x, action.y);
		event.wheel = (short)action.key;
		Send(action.control, event);
		break;
	}
	case Action::kSET_VALUE:
		reinterpret_cast<SetValueFn>(Field<void **>(action.control, 0)[kVT_SET_VALUE / 4])(action.control, action.value);
		break;
	default:
		break;
	}
}

void Plan(int kind, const Node &node, int key)
{
	g_Action.kind = static_cast<decltype(g_Action.kind)>(kind);
	g_Action.control = const_cast<void *>(node.control);
	g_Action.key = key;
	g_Action.x = node.x;
	g_Action.y = node.y;
}

// --- keys -------------------------------------------------------------------

void Move(int to)
{
	const Node &node = g_Nodes[to];
	g_Focus = node.control;
	g_Row = 0;
	Remember(node);
}

void Leave(int at, Dir d)
{
	const int to = Neighbour(g_Nodes, g_Count, at, d);
	if(to < 0) return;
	Move(to);
	// Coming up into a check list starts on its last row.
	if(g_Nodes[to].kind == kCHECKLIST && d == kUP) g_Row = ChildCount(g_Nodes[to].control) - 1;
}

Box CheckRowBox(void *control)
{
	const Box box = Absolute(control, kOFF_RECT), client = Absolute(control, kOFF_CLIENT);
	const int height = Field<int>(control, kCHECK_ROW_HEIGHT);
	const int top = client.t + (g_Row - VarAt(control, kCHECK_TOP)) * height;
	Box row = { box.l, top, box.r, top + height };
	return row;
}

void CheckScroll(void *control)
{
	const int top = VarAt(control, kCHECK_TOP);
	const int wanted = TopShowing(g_Row, top, VarAt(control, kCHECK_ROWS));
	if(wanted != top) g_VarSet(Member(control, kCHECK_TOP), wanted);
}

void Arrow(int at, Dir d)
{
	const Node &node = g_Nodes[at];
	void *control = const_cast<void *>(node.control);
	if(node.kind == kLIST)
	{
		const bool selects = !(Field<unsigned>(control, kLIST_STYLE) & kLIST_NO_SELECTION);
		switch(ListArrow(d, ChildCount(control), VarAt(control, kLIST_ROWS), VarAt(control, kLIST_SELECTED), VarAt(control, kLIST_TOP), selects))
		{
		case kROW_UP: Plan(Action::kKEY, node, kDIK_UP); return;
		case kROW_DOWN: Plan(Action::kKEY, node, kDIK_DOWN); return;
		case kSCROLL_UP: Plan(Action::kSCROLL, node, kWHEEL_NOTCH); return;
		case kSCROLL_DOWN: Plan(Action::kSCROLL, node, -kWHEEL_NOTCH); return;
		default: break;
		}
	}
	else if(node.kind == kCHECKLIST)
	{
		const int row = CheckRow(d, ChildCount(control), g_Row);
		if(row >= 0)
		{
			g_Row = row;
			CheckScroll(control);
			return;
		}
	}
	else if(node.kind == kSLIDER && SliderTakes(d, node.box.r - node.box.l, node.box.b - node.box.t))
	{
		const bool more = d == kDOWN || d == kRIGHT;
		if(Field<float>(control, kSLIDER_STEP) != 0.0f)
		{
			Plan(Action::kKEY, node, more ? kDIK_RIGHT : kDIK_LEFT);
			return;
		}
		Plan(Action::kSET_VALUE, node, 0);
		g_Action.value = SliderNext(Field<float>(control, kSLIDER_VALUE), Field<float>(control, kSLIDER_LOW), Field<float>(control, kSLIDER_RANGE), more);
		return;
	}
	Leave(at, d);
}

void Enter(int at)
{
	const Node &node = g_Nodes[at];
	void *control = const_cast<void *>(node.control);
	Log("Menu keys: Enter on %s", NameOf(control));
	switch(node.kind)
	{
	case kLIST:
	{
		const int count = ChildCount(control);
		if(Field<unsigned>(control, kLIST_STYLE) & kLIST_NO_SELECTION) return;
		if(count > VarAt(control, kLIST_ROWS)) { Plan(Action::kKEY, node, kDIK_ENTER); return; }
		Plan(Action::kKEY, node, EnterWraps(count, VarAt(control, kLIST_SELECTED)) ? kDIK_HOME : kDIK_DOWN);
		return;
	}
	case kCHECKLIST:
	{
		const Box row = CheckRowBox(control);
		Plan(Action::kCLICK, node, 0);
		g_Action.x = (row.l + row.r) / 2;
		g_Action.y = (row.t + row.b) / 2;
		return;
	}
	case kSLIDER:
		return;
	default:
		if(IsRandomMapButton(control))
		{
			if(void *list = FindSiblingList(control))
			{
				g_Action.kind = Action::kRANDOM_MAP;
				g_Action.control = list;
				return;
			}
		}
		Plan(Action::kCLICK, node, 0);
		return;
	}
}

void PageKey(int at, int key)
{
	const Node &node = g_Nodes[at];
	void *control = const_cast<void *>(node.control);
	if(node.kind == kLIST) { Plan(Action::kKEY, node, key); return; }
	const int count = ChildCount(control), rows = VarAt(control, kCHECK_ROWS);
	int row = g_Row;
	if(key == kDIK_HOME) row = 0;
	else if(key == kDIK_END) row = count - 1;
	else if(key == kDIK_PRIOR) row -= rows;
	else row += rows;
	g_Row = row < 0 ? 0 : (row > count - 1 ? count - 1 : row);
	CheckScroll(control);
}

bool Modifier() { return (GetAsyncKeyState(VK_CONTROL) & 0x8000) || (GetAsyncKeyState(VK_MENU) & 0x8000); }

bool FreeCameraKeys()
{
	const int world = Field<int>(g_Image, kRVA_CURRENT_WORLD);
	return world >= 0 && world < 3 && Field<int>(g_Image, kRVA_VIEW_MODES + world * 4) == 10 &&
		Field<int>(g_Image, kRVA_CURSOR_COUNT) <= 0 && !ControlAt(kRVA_MODAL) &&
		!ControlAt(kRVA_CAPTURE) && !ControlAt(kRVA_KEY_FOCUS);
}

bool CameraKeyDown(int key)
{
	if(!FreeCameraKeys()) { g_CameraHeld[key] = false; g_NativeHeld[key] = true; return false; }
	// Keep Escape, console, view selection, and the two explicit settings entrances.
	// Camera movement/director controls read physical keys, before native Bind().
	const bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
	const bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
	const bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
	if(key == 0x01 || key == 0x29 ||
		(shift && !ctrl && !alt && (key == 0x3b || key == 0x3c || key == 0x3d || key == 0x43 || key == 0x44 || key == 0x58)) ||
		(ctrl && !shift && !alt && (key == 0x34 || key == 0x35))) { g_NativeHeld[key] = true; return false; }
	if(!g_NativeHeld[key]) g_CameraHeld[key] = true;
	return true;
}

bool KeyDown(const Event &event)
{
	const int key = event.code & 0xff;
	const bool enter = key == kDIK_ENTER || key == kDIK_NUM_ENTER;
	const bool arrow = key == kDIK_UP || key == kDIK_DOWN || key == kDIK_LEFT || key == kDIK_RIGHT;
	const bool paging = key == kDIK_PRIOR || key == kDIK_NEXT || key == kDIK_HOME || key == kDIK_END;
	if(!enter && !arrow && !paging) return false;
	const DWORD now = GetTickCount();
	// The key repeating is one press. A release lost to a mission's load must
	// not eat the next press, so only a press soon after the last counts.
	if(enter && g_Held[key] && now - g_LastKey < kREPEAT_MS) { g_LastKey = now; g_EnterChar = true; return true; }
	g_EnterChar = false;
	if(Modifier() || ControlAt(kRVA_CAPTURE)) return false;
	if(g_Shown && now - g_LastKey >= kIDLE_MS) g_Shown = false;
	// A text box or the console has the keys, but Up and Down leave a text box:
	// it has no use for them, and a page can open with one already typing.
	void *typing = ControlAt(kRVA_KEY_FOCUS);
	if(typing && (KindOf(typing) != kEDIT || (key != kDIK_UP && key != kDIK_DOWN))) return false;
	Collect();
	if(g_Count <= 0) return false;
	if(typing && Find(typing) < 0) return false;
	if(paging && !g_Shown) return false;
	if(typing) g_Focus = typing;
	g_Held[key] = true;
	g_EnterChar = enter;
	g_LastKey = now;
	if(!g_Shown)
	{
		// The first key only shows where the keys are.
		g_Shown = true;
		const int at = Settle();
		if(at >= 0) { Remember(g_Nodes[at]); Page(g_Nodes[at]); }
		return true;
	}
	const int at = Settle();
	if(at < 0) return true;
	Page(g_Nodes[at]);
	if(enter) Enter(at);
	else if(paging)
	{
		if(g_Nodes[at].kind == kLIST || g_Nodes[at].kind == kCHECKLIST) PageKey(at, key);
		else { g_Held[key] = false; return false; }
	}
	else
	{
		if(typing) g_ClearKeyFocus();
		Arrow(at, key == kDIK_UP ? kUP : key == kDIK_DOWN ? kDOWN : key == kDIK_LEFT ? kLEFT : kRIGHT);
	}
	return true;
}

bool Swallow(const Event &event)
{
	if(event.type != Field<unsigned short>(g_Image, kRVA_INPUT_TYPE)) return false;
	switch(event.sub)
	{
	case kKEY_DOWN:
	{
		// T-758: the hardcoded Alt+X exit is removed (SRC-643); the game's own
		// mission.exit bind applies. No local quit shortcut remains.
		return CameraKeyDown(event.code & 0xff) || KeyDown(event);
	}
	case kKEY_UP:
	{
		const int key = event.code & 0xff;
		g_NativeHeld[key] = false;
		if(g_CameraHeld[key]) { g_CameraHeld[key] = false; return true; }
		if(!g_Held[key]) return false;
		g_Held[key] = false;
		return true;
	}
	case kCHAR:
		if(!g_EnterChar || event.wheel != '\r') return false;
		g_EnterChar = false;
		return true;
	case kMOUSE_MOVE:
		// Only a real move: the pointer where it was says nothing.
		if(event.x == g_MouseX && event.y == g_MouseY) return false;
		g_MouseX = event.x;
		g_MouseY = event.y;
		g_Shown = false;
		return false;
	case kMOUSE_DOWN:
		g_Shown = false;
		if(event.code == Field<int>(g_Image, kRVA_LEFT_BUTTON))
		{
			void *root = Field<void *>(g_Image, kRVA_ROOT);
			if(root && !ControlAt(kRVA_MODAL))
			{
				void *hit = g_Hit(root, event.x, event.y, 0);
				for(void *up = hit; up; up = Parent(up))
				{
					if(IsRandomMapButton(up))
					{
						if(void *list = FindSiblingList(up))
						{
							g_Action.kind = Action::kRANDOM_MAP;
							g_Action.control = list;
						}
						break;
					}
				}
			}
		}
		return false;
	case kMOUSE_UP: case kMOUSE_DOUBLE_DOWN: case kMOUSE_DOUBLE_UP: case kWHEEL:
		g_Shown = false;
		return false;
	default:
		return false;
	}
}

// --- the frame --------------------------------------------------------------

void Fill(int l, int t, int r, int b, unsigned colour=kGOLD)
{
	const int rect[4] = { l, t, r, b };
	const int *where = rect;
	void *draw = g_Image + kRVA_DRAW_RECT;
	__asm {
		push 0
		push 0
		push 0
		push colour
		push colour
		mov ecx, where
		xor edx, edx
		call draw
		add esp, 0x14
	}
}

void Draw()
{
	if(!g_Shown) return;
	if(GetTickCount() - g_LastKey >= kIDLE_MS) { g_Shown = false; return; }
	void *typing = ControlAt(kRVA_KEY_FOCUS);
	if(typing && KindOf(typing) != kEDIT) return;
	Collect();
	if(g_Count <= 0) return;
	const int at = Settle();
	if(at < 0) return;
	Page(g_Nodes[at]);
	const Node &node = g_Nodes[at];
	Box box = node.box;
	if(node.kind == kCHECKLIST) box = CheckRowBox(const_cast<void *>(node.control));
	const int margin = kFRAME_MARGIN;
	// Scaled, a UI unit is two pixels or more; otherwise it is one.
	const int width = (Field<unsigned>(g_Image, kRVA_UI_FLAGS) & 0x800) ? 1 : 2;
	const int l = box.l - margin, t = box.t - margin, r = box.r + margin, b = box.b + margin;
	Fill(l - width, t - width, r + width, t);
	Fill(l - width, b, r + width, b + width);
	Fill(l - width, t, l, b);
	Fill(r, t, r + width, b);
}

// --- the two redirected calls -----------------------------------------------

void NoteFault()
{
	if(g_Fault) { g_Fault = false; Log("Menu keys: off, a read went wrong"); }
}

bool GuardedSwallow(const Event *event)
{
	__try { return Swallow(*event); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_Off = g_Fault = true; g_Action.kind = Action::kNONE; return false; }
}

bool __fastcall Pump(Event *event)
{
	for(;;)
	{
		if(!g_Pop(event)) return false;
		if(g_Off) return true;
		const bool swallowed = GuardedSwallow(event);
		NoteFault();
		if(g_Action.kind != Action::kNONE) Act();
		if(!swallowed) return true;
	}
}

bool IsFullShellSibling(const char *name)
{
	if(!name || !*name) return false;
	static const char *const kSiblings[] = {
		"ShellInstant", "InstantDeBrief", "InstantDeBrief2", "SingleDeBrief", "SingleDeBrief2",
		"ShellMultiEnd", "ShellSingle", "ShellMulti", "ShellLoad", "OptionPanel", "ShellPreMods",
		"ShellVrvPlay", "ShellVrvMpi", "ShellVrvMaps"
	};
	for(const char *sibling : kSiblings)
		if(_stricmp(name, sibling) == 0) return true;
	return false;
}

// T-1020: prevent ShellMain from staying overlaid beneath/over a post-game
// debrief screen or full-screen shell page after a match ends.
void GuardShellOverlap()
{
	void *root = Field<void *>(g_Image, kRVA_ROOT);
	if(!root) { g_OverlapSince = 0; return; }
	void *shellMain = nullptr;
	const char *other = nullptr;
	for(ChildNode *child = FirstChild(root); child && child->control; child = child->next)
	{
		if(!On(child->control)) continue;
		const char *name = NameOf(child->control);
		if(_stricmp(name, "ShellMain") == 0) shellMain = child->control;
		else if(IsFullShellSibling(name)) other = name;
	}
	if(!shellMain || !other) { g_OverlapSince = 0; return; }
	const DWORD now = GetTickCount();
	if(!g_OverlapSince) { g_OverlapSince = now ? now : 1; return; }
	if(now - g_OverlapSince < 150) return;
	g_OverlapSince = 0;
	void **vtable = Field<void **>(shellMain, 0);
	if(vtable && vtable[kVT_DEACTIVATE / 4])
	{
		reinterpret_cast<DeactivateFn>(vtable[kVT_DEACTIVATE / 4])(shellMain, 1);
		Log("Menu keys: deactivated overlapping ShellMain while %s is active", other);
	}
}

void __cdecl GuardedDraw()
{
	if(g_Off) return;
	__try { GuardShellOverlap(); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_OverlapSince = 0; }
	__try { if(g_PreviewPaint) g_PreviewPaint(); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_PreviewPaint=nullptr; Log("Menu colour preview: disabled after invalid control read"); }
	__try { Draw(); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_Off = g_Fault = true; }
	NoteFault();
}

__declspec(naked) void PaintThunk()
{
	__asm {
		push dword ptr [esp + 4]
		call dword ptr [g_Paint] // its ret 4 takes the copy; ECX is as the caller set it
		call GuardedDraw
		ret 4
	}
}

bool Patch(unsigned char *call, const void *target)
{
	DWORD old = 0;
	if(!VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
	*reinterpret_cast<unsigned *>(call + 1) = reinterpret_cast<unsigned>(target) - reinterpret_cast<unsigned>(call + 5);
	const bool flushed = FlushInstructionCache(GetCurrentProcess(), call, 5) != FALSE;
	DWORD ignored = 0;
	return VirtualProtect(call, 5, old, &ignored) != FALSE && flushed;
}

Rva GuardedCheck(const unsigned char *image)
{
	__try { return CheckSites(image, reinterpret_cast<unsigned>(image)); }
	__except(EXCEPTION_EXECUTE_HANDLER) { return 1; }
}

} // namespace

namespace {
void* Named(void* node,const char* name,int depth,int& budget) {
    if(!node || depth>kMAX_CHAIN || --budget<0 || !On(node))return nullptr;
    if(!strcmp(NameOf(node),name))return node;
    for(ChildNode* child=FirstChild(node);child&&child->control;child=child->next) {
        if(budget<=0)return nullptr;
        if(void* found=Named(child->control,name,depth+1,budget))return found;
    }
    return nullptr;
}
void* PreviewRoot() {
    if(!g_Image || g_Off)return nullptr;
    void* root=Field<void*>(g_Image,kRVA_ROOT);if(!root)return nullptr;
    void* modal=ControlAt(kRVA_MODAL);if(modal&&On(modal))return nullptr;
    int budget=kMAX_NODES;
    for(ChildNode* child=FirstChild(root);child&&child->control;child=child->next)
        if(void* found=Named(child->control,"VrvShellPrefs1",0,budget))return found;
    return nullptr;
}
}
void SetPreviewPaint(void (*paint)()){g_PreviewPaint=paint;}
bool PreviewVisible(){return PreviewRoot()!=nullptr;}
void PaintPreview(int row,unsigned foreground,unsigned background) {
    if(row<0 || row>=5)return;
    void* root=PreviewRoot();if(!root)return;
    char name[32];sprintf_s(name,"VrvColourPreview%d",row);int budget=kMAX_NODES;
    void* control=Named(root,name,0,budget);if(!control)return;
    const Box box=Absolute(control,kOFF_RECT);
    if(box.r<=box.l || box.b<=box.t || box.r-box.l>4096 || box.b-box.t>4096)return;
    Fill(box.l,box.t,box.r,box.b,background);
    const int stripe=(box.b-box.t)/4;
    if(stripe>0)Fill(box.l,box.b-stripe,box.r,box.b,foreground);
}

bool Install(HMODULE exe, const wchar_t *logPath)
{
	if(g_Image) return true;
	if(logPath) wcsncpy_s(g_LogPath, logPath, _TRUNCATE);
	unsigned char *image = vrv::messages::VerifiedImage(exe);
	if(!image) { Log("Menu keys: unavailable, another build of the game"); return false; }
	const Rva wrong = GuardedCheck(image);
	if(wrong) { Log("Menu keys: unavailable, the game differs at %#lx", wrong); return false; }
	HMODULE owner = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
		reinterpret_cast<LPCWSTR>(&Pump), &owner)) { Log("Menu keys: unavailable, cannot stay loaded"); return false; }
	g_Pop = reinterpret_cast<PopFn>(image + kRVA_POP);
	g_Paint = image + kRVA_PAINT;
	g_Hit = reinterpret_cast<HitFn>(image + kRVA_HIT_TEST);
	g_VarRead = reinterpret_cast<VarReadFn>(image + kRVA_VAR_READ);
	g_VarSet = reinterpret_cast<VarSetFn>(image + kRVA_VAR_SET);
	g_ClearKeyFocus = reinterpret_cast<ClearFn>(image + kRVA_CLEAR_KEY_FOCUS);
	g_Image = image;
	if(!Patch(image + kRVA_PAINT_CALL, reinterpret_cast<const void *>(&PaintThunk)) ||
	   !Patch(image + kRVA_POP_CALL, reinterpret_cast<const void *>(&Pump)))
	{
		g_Off = true;
		Log("Menu keys: unavailable, the game's code cannot be changed");
		return false;
	}
	Log("Menu keys: active");
	return true;
}

} }
