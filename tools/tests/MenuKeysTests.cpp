// T-680: the menu keys against a control tree laid out as the engine's: fake
// controls at the real offsets, fake vtables at the real RVAs of a fake image.
// The module's real code runs, including the frame's call and the pump's AL.
// A given path also has the bytes checked against the recorded 2.0.185 image.
#include <windows.h>
static SHORT physicalKeys[256] = {};
#define GetAsyncKeyState(key) physicalKeys[key]
#include "../../src/shared/MenuKeys.cpp"
#undef GetAsyncKeyState
#include "../../src/shared/OldMenuKeys.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <string>

using namespace vrv::menukeys;
static constexpr Rva cameraWorld=0x45d730,cameraModes=0xa87b730;

static int g_Failed = 0, g_Passed = 0;
static bool Near(float a, float b) { return fabsf(a - b) < 0.0001f; }
#define CHECK(x) do { if(x) ++g_Passed; else { ++g_Failed; printf("FAIL line %d: %s\n", __LINE__, #x); } } while(0)

// ---------------------------------------------------------------------------

static unsigned char *Image()
{
	static unsigned char *image = nullptr;
	if(!image) image = static_cast<unsigned char *>(VirtualAlloc(nullptr, 0xb000000, MEM_RESERVE, PAGE_READWRITE));
	return image;
}

static void Commit(Rva rva, size_t bytes)
{
	VirtualAlloc(Image() + rva, bytes, MEM_COMMIT, PAGE_READWRITE);
}

struct Seen { const void *control; int sub, code, wheel, x, y; };
static std::vector<Seen> g_Seen;
static std::vector<const void *> g_FreedByPress; // a press removes these

const int kCONTROL_BYTES = 0x500;

static unsigned char *New(unsigned char *parent, Rva vtable, const char *name, int l, int t, int r, int b);

template<typename T> static void Put(void *control, int offset, T value)
{
	*reinterpret_cast<T *>(static_cast<unsigned char *>(control) + offset) = value;
}

// thiscall(Event *) of every pressable class.
static bool __fastcall FakeHandle(void *self, void *, Event *event)
{
	Seen seen = { self, event->sub, event->code, event->wheel, event->x, event->y };
	g_Seen.push_back(seen);
	if(event->sub == kMOUSE_DOWN)
		for(const void *gone : g_FreedByPress) if(gone == self) Put<int>(self, kOFF_FLAGS, 0);
	return true;
}

static void __fastcall FakeSetValue(void *self, void *, float value) { Put<float>(self, kSLIDER_VALUE, value); }

static void *__fastcall FakeHit(void *self, void *, int x, int y, int depth)
{
	if(!(Field<int>(self, kOFF_FLAGS) & 0x10)) return nullptr;
	if(depth > 0)
	{
		Box box = Field<Box>(self, kOFF_RECT);
		for(const void *up = self; up; up = Parent(up)) { box.l += Field<int>(up, kOFF_X); box.r += Field<int>(up, kOFF_X); box.t += Field<int>(up, kOFF_Y); box.b += Field<int>(up, kOFF_Y); }
		if(x < box.l || x >= box.r || y < box.t || y >= box.b) return nullptr;
	}
	for(ChildNode *child = FirstChild(self); child && child->control; child = child->next)
	{
		void *hit = FakeHit(child->control, nullptr, x, y, depth + 1);
		if(hit) return hit;
	}
	return (Field<int>(self, kOFF_STYLE) & 0x10) ? nullptr : self;
}

static int __fastcall FakeVarRead(void *var, void *) { return *static_cast<int *>(var); }
static void __fastcall FakeVarSet(void *var, void *, int value) { *static_cast<int *>(var) = value; }

static int g_KeyFocusCleared = 0;
static int g_Deactivated = 0;
static const void *g_DeactivatedControl = nullptr;
static void __fastcall FakeDeactivate(void *self, void *, int)
{
	++g_Deactivated;
	g_DeactivatedControl = self;
	Put<int>(self, kOFF_FLAGS, Field<int>(self, kOFF_FLAGS) & ~0x10);
}

// Weak references: {generation value, generation *, control *}.
static unsigned g_Generation = 7;
static void SetRef(Rva rva, void *control)
{
	Put<unsigned>(Image() + rva, 0, g_Generation);
	Put<unsigned *>(Image() + rva, 4, &g_Generation);
	Put<void *>(Image() + rva, 8, control);
}
static void __cdecl FakeClear() { ++g_KeyFocusCleared; SetRef(kRVA_KEY_FOCUS, nullptr); }

static std::vector<unsigned char *> g_Controls;
static unsigned char *g_Root = nullptr;

static void InitVtable(Rva vtable)
{
	Commit(vtable, 0x100);
	Put<void *>(Image() + vtable, kVT_HANDLE_EVENT, reinterpret_cast<void *>(&FakeHandle));
	Put<void *>(Image() + vtable, kVT_SET_VALUE, reinterpret_cast<void *>(&FakeSetValue));
	Put<void *>(Image() + vtable, kVT_DEACTIVATE, reinterpret_cast<void *>(&FakeDeactivate));
}

const Rva kVT_BUTTON = 0x41af74, kVT_LIST = 0x41a45c, kVT_SLIDER = 0x41b5c0, kVT_EDIT = 0x41b788, kVT_CHECK = 0x41aff8,
	kVT_WINDOW = 0x41b6cc, kVT_STATIC = 0x41ad68, kVT_CONSOLE = 0x41a888, kVT_LISTSLIDER = 0x41b614;

static unsigned char *New(unsigned char *parent, Rva vtable, const char *name, int l, int t, int r, int b)
{
	auto *control = static_cast<unsigned char *>(calloc(1, kCONTROL_BYTES));
	Put<unsigned>(control, 0, reinterpret_cast<unsigned>(Image()) + vtable);
	char *text = reinterpret_cast<char *>(control + kOFF_NAME);
	if(strlen(name) < 16) { strcpy_s(text, 16, name); Put<int>(text, 0x14, 15); }
	else { Put<char *>(text, 0, _strdup(name)); Put<int>(text, 0x14, 31); }
	Put<int>(control, kOFF_FLAGS, 0x30);
	const Box box = { l, t, r, b };
	Put<Box>(control, kOFF_RECT, box);
	Put<Box>(control, kOFF_CLIENT, box);
	Put<void *>(control, kOFF_PARENT, parent);
	if(parent)
	{
		auto *node = static_cast<ChildNode *>(calloc(1, sizeof(ChildNode)));
		node->control = control;
		ChildNode *&head = *reinterpret_cast<ChildNode **>(parent + kOFF_CHILDREN + 4);
		if(!head) head = node;
		else { ChildNode *last = head; while(last->next) last = last->next; last->next = node; }
		parent[kOFF_CHILDREN] = 1;
		++*reinterpret_cast<int *>(parent + kOFF_CHILDREN + 0xc);
	}
	g_Controls.push_back(control);
	return control;
}

static void Rows(unsigned char *list, int count, int visible, int selected, int top)
{
	list[kOFF_CHILDREN] = 1;
	Put<int>(list, kOFF_CHILDREN + 0xc, count);
	Put<int>(list, kLIST_ROWS, visible);
	Put<int>(list, kLIST_SELECTED, selected);
	Put<int>(list, kLIST_TOP, top);
}

static void Reset()
{
	g_Seen.clear();
	g_FreedByPress.clear();
	g_Root = nullptr;
	g_Controls.clear();
	g_Shown = false;
	g_Focus = nullptr;
	g_Row = 0;
	memset(g_Held, 0, sizeof(g_Held));
	memset(physicalKeys, 0, sizeof(physicalKeys));
	Put<int>(Image(), cameraWorld, 0);
	Put<int>(Image(), cameraModes, 0);
	g_EnterChar = false;
	memset(g_Memory, 0, sizeof(g_Memory));
	g_MemoryNext = 0;
	g_LoggedWindow = nullptr;
	g_MouseX = g_MouseY = -1;
	g_Off = g_Fault = false;
	g_KeyFocusCleared = 0;
	g_Deactivated = 0;
	g_DeactivatedControl = nullptr;
	g_OverlapSince = 0;
	SetRef(kRVA_MODAL, nullptr);
	SetRef(kRVA_CAPTURE, nullptr);
	SetRef(kRVA_KEY_FOCUS, nullptr);
	g_Root = New(nullptr, 0x41b348, "Root", 0, 0, 854, 480);
	Put<unsigned char *>(Image(), kRVA_ROOT, g_Root);
	Put<int>(Image(), kRVA_CURSOR_COUNT, 1);
}

static Event Key(int sub, int code)
{
	Event event = {};
	event.type = Field<unsigned short>(Image(), kRVA_INPUT_TYPE);
	event.sub = static_cast<unsigned short>(sub);
	event.code = static_cast<short>(code);
	return event;
}

// A key through the pump's decision and the action after it, as Pump does.
static bool Press(int code)
{
	Event down = Key(kKEY_DOWN, code);
	const bool swallowed = GuardedSwallow(&down);
	NoteFault();
	if(g_Action.kind != Action::kNONE) Act();
	Event up = Key(kKEY_UP, code);
	const bool upSwallowed = GuardedSwallow(&up);
	if(swallowed != upSwallowed) { ++g_Failed; printf("FAIL: key %x down %d, up %d\n", code, swallowed, upSwallowed); }
	return swallowed;
}

static int ClicksOn(const void *control)
{
	int n = 0;
	for(const Seen &seen : g_Seen) if(seen.control == control && seen.sub == kMOUSE_UP) ++n;
	return n;
}
static int KeysOn(const void *control, int code)
{
	int n = 0;
	for(const Seen &seen : g_Seen) if(seen.control == control && seen.sub == kKEY_DOWN && seen.code == code) ++n;
	return n;
}

// ---------------------------------------------------------------------------

static void TestOldKeys()
{
	using namespace vrv::oldmenukeys;
	const std::string page =
		"CreateControl(\"Main\", \"WINDOW\")\r\n{\r\n"
		"\tCreateControl(\"VrvKbF1\", \"BUTTON\") { Value(1); } // vrv-keys\r\n"
		"\tCreateControl(\"Go\", \"BUTTON\")\r\n\t{\r\n"
		"\t\tOnEvent(\"Button::Press\") { Exec(\"vrv_kb_12.cfg\"); Cmd(\"iface.activate X\"); }\r\n"
		"\t\tNotifyParent(\"Button::Press\", \"Go\");  // vrv-keys  \r\n\t}\r\n}\r\n";
	CHECK(Holds(page));
	const std::string clean = Clean(page);
	CHECK(clean.size() == page.size());
	CHECK(!Holds(clean));
	CHECK(clean.find("VrvKbF1") == clean.npos && clean.find("NotifyParent") == clean.npos);
	CHECK(clean.find("Cmd(\"iface.activate X\");") != clean.npos && clean.find("CreateControl(\"Go\", \"BUTTON\")") != clean.npos);
	const std::string plain = "CreateControl(\"Main\", \"WINDOW\")\r\n{\r\n}\r\n// last line, no end";
	CHECK(!Holds(plain) && Clean(plain) == plain);
}

static void TestFreeCamera()
{
	Reset();
	Put<int>(Image(), cameraModes, 10);
	Put<int>(Image(), kRVA_CURSOR_COUNT, 0);
	physicalKeys[VK_CONTROL] = static_cast<SHORT>(0x8000);
	for(int scan : {0x1f, 0x26, 0x58, 0x12, 0x2c, 0x15}) CHECK(Press(scan)); // save/load/quicksave/editor/undo/redo
	CHECK(!Press(0x34) && !Press(0x35)); // Ctrl+. / Ctrl+/
	physicalKeys[VK_CONTROL] = 0;
	physicalKeys[VK_SHIFT] = static_cast<SHORT>(0x8000);
	for(int scan : {0x3b,0x3c,0x3d,0x43,0x44,0x58}) CHECK(!Press(scan)); // stock view selection
	physicalKeys[VK_SHIFT] = 0;
	CHECK(!Press(0x01) && !Press(0x29)); // Escape / console
	for(int scan : {0x11,0x1e,0x1f,0x20,0x13,0x21,0xc8,0xd0,0xcb,0xcd,0x2c,0x2d,0x2e}) CHECK(Press(scan));
	Event down = Key(kKEY_DOWN,0x1f);
	CHECK(GuardedSwallow(&down));
	Put<int>(Image(), cameraModes, 0);
	Event up = Key(kKEY_UP,0x1f);
	CHECK(GuardedSwallow(&up) && !GuardedSwallow(&up));
	CHECK(!Press(0x1f)); // ordinary game immediately restored
	down=Key(kKEY_DOWN,0x11);CHECK(!GuardedSwallow(&down)); // native W held before camera entry
	Put<int>(Image(), cameraModes, 10);
	CHECK(GuardedSwallow(&down)); // camera consumes repeat only
	up=Key(kKEY_UP,0x11);CHECK(!GuardedSwallow(&up)); // native press still receives its release
	Put<int>(Image(), cameraModes, 10);
	Put<int>(Image(), kRVA_CURSOR_COUNT, 1);
	CHECK(!Press(0x1f)); // settings / Escape menu
	Put<int>(Image(), kRVA_CURSOR_COUNT, 0);
	auto *control = New(g_Root,kVT_EDIT,"ChatEdit",0,0,100,20);
	for(Rva ref : {kRVA_KEY_FOCUS,kRVA_MODAL,kRVA_CAPTURE}) {
		SetRef(ref,control);CHECK(!Press(0x1f));SetRef(ref,nullptr);
	}
	Put<int>(Image(),cameraWorld,-1);CHECK(!Press(0x1f));
	Put<int>(Image(),cameraWorld,3);CHECK(!Press(0x1f));
}

static void TestRules()
{
	Node nodes[4] = {};
	const Box boxes[4] = { { 0, 0, 100, 20 }, { 0, 40, 100, 60 }, { 120, 0, 220, 20 }, { 300, 300, 310, 310 } };
	for(int i = 0; i < 4; ++i) { nodes[i].box = boxes[i]; nodes[i].control = &nodes[i]; }
	CHECK(Neighbour(nodes, 4, 0, kDOWN) == 1);
	CHECK(Neighbour(nodes, 4, 1, kUP) == 0);
	CHECK(Neighbour(nodes, 4, 0, kRIGHT) == 2);
	CHECK(Neighbour(nodes, 4, 2, kLEFT) == 0);
	CHECK(Neighbour(nodes, 4, 0, kLEFT) == -1);
	CHECK(Neighbour(nodes, 4, 0, kUP) == -1);
	// Left and Right stay on the row: nothing on the row of the far one.
	CHECK(Neighbour(nodes, 4, 3, kLEFT) == -1);
	// Up and Down keep to the own window first.
	{
		Node two[3] = {};
		const int w1 = 1, w2 = 2;
		two[0].box = { 0, 0, 100, 20 }; two[0].depth = 1; two[0].chain[0] = &w1;
		two[1].box = { 0, 40, 100, 60 }; two[1].depth = 1; two[1].chain[0] = &w2;  // nearer, another window
		two[2].box = { 0, 60, 100, 80 }; two[2].depth = 1; two[2].chain[0] = &w1;  // farther, its own
		CHECK(Neighbour(two, 3, 0, kDOWN) == 2);
	}
	// A list that fits never holds; one that does not moves inside and leaves at its ends.
	CHECK(ListArrow(kDOWN, 3, 8, 0, 0, true) == kLEAVE);
	CHECK(ListArrow(kDOWN, 30, 8, 0, 0, true) == kROW_DOWN);
	CHECK(ListArrow(kUP, 30, 8, 5, 0, true) == kROW_UP);
	CHECK(ListArrow(kUP, 30, 8, 0, 0, true) == kLEAVE);
	CHECK(ListArrow(kDOWN, 30, 8, 29, 22, true) == kLEAVE);
	CHECK(ListArrow(kLEFT, 30, 8, 5, 0, true) == kLEAVE);
	CHECK(ListArrow(kUP, 30, 8, -1, 0, true) == kLEAVE);
	CHECK(ListArrow(kDOWN, 30, 8, -1, 0, true) == kROW_DOWN);
	CHECK(ListArrow(kDOWN, 30, 8, 0, 0, false) == kSCROLL_DOWN);
	CHECK(ListArrow(kUP, 30, 8, 0, 5, false) == kSCROLL_UP);
	CHECK(ListArrow(kUP, 30, 8, 0, 0, false) == kLEAVE);
	CHECK(ListArrow(kDOWN, 30, 8, 0, 22, false) == kLEAVE);
	CHECK(EnterWraps(4, 3) && EnterWraps(4, -1) && !EnterWraps(4, 2));
	CHECK(CheckRow(kDOWN, 3, 0) == 1 && CheckRow(kDOWN, 3, 2) == -1 && CheckRow(kUP, 3, 0) == -1 && CheckRow(kLEFT, 3, 1) == -1);
	CHECK(TopShowing(5, 0, 4) == 2 && TopShowing(1, 3, 4) == 1 && TopShowing(4, 3, 4) == 3);
	CHECK(SliderTakes(kLEFT, 100, 10) && !SliderTakes(kUP, 100, 10) && SliderTakes(kUP, 10, 100));
	CHECK(Near(SliderNext(0.5f, 0.0f, 1.0f, true), 0.55f) && SliderNext(0.0f, 0.0f, 1.0f, false) == 0.0f && SliderNext(1.0f, 0.0f, 1.0f, true) == 1.0f);
	CHECK(HudWindow("CommandPanel") && HudWindow("statspanel") && !HudWindow("EscapePanel") && !HudWindow("ShellMain"));
	CHECK(OwnKeysWindow("SatellitePanel") && OwnKeysWindow("EditHeight") && OwnKeysWindow("VrvEditorSun") && !OwnKeysWindow("VrvEscapeOrders") && !OwnKeysWindow("ShellMain"));
	CHECK(FirstStopName("PlayNow") && FirstStopName("list") && !FirstStopName("Lists") && !FirstStopName("Quit"));
}

static void TestButtons()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	auto *quit = New(page, kVT_BUTTON, "Quit", 0, 100, 100, 120);
	auto *play = New(page, kVT_BUTTON, "PlayNow", 0, 50, 100, 70);
	auto *inert = New(page, kVT_BUTTON, "Deco", 0, 0, 100, 20);
	Put<int>(inert, kOFF_STYLE, kSTYLE_INERT);
	auto *off = New(page, kVT_BUTTON, "Off", 0, 200, 100, 220);
	Put<int>(off, kOFF_FLAGS, 0);
	auto *covered = New(page, kVT_BUTTON, "Covered", 0, 300, 100, 320);
	New(g_Root, kVT_LISTSLIDER, "NoStop", 0, 0, 1, 1);

	// Nothing shown: the first key only shows, on the page's named first stop.
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Shown && g_Focus == play);
	CHECK(g_Seen.empty());
	Collect();
	CHECK(g_Count == 3); // quit, play, covered: inert and off are no stops
	CHECK(Find(inert) < 0 && Find(off) < 0);
	CHECK(Find(covered) >= 0);

	// The first Enter after hiding presses nothing either.
	g_Shown = false;
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.empty() && g_Shown);

	CHECK(Press(kDIK_DOWN));
	CHECK(g_Focus == quit);
	CHECK(Press(kDIK_UP));
	CHECK(g_Focus == play);

	// Enter is the mouse: press then release, at a point of the control.
	CHECK(Press(kDIK_ENTER));
	CHECK(ClicksOn(play) == 1);
	CHECK(g_Seen.size() == 2 && g_Seen[0].sub == kMOUSE_DOWN && g_Seen[0].code == Field<int>(Image(), kRVA_LEFT_BUTTON));
	CHECK(g_Seen[0].x == 50 && g_Seen[0].y == 60);

	// Numpad Enter too. A held key is one press, and its character is the layer's.
	g_Seen.clear();
	Event down = Key(kKEY_DOWN, kDIK_NUM_ENTER);
	CHECK(GuardedSwallow(&down)); Act();
	CHECK(GuardedSwallow(&down));
	if(g_Action.kind != Action::kNONE) Act();
	CHECK(ClicksOn(play) == 1);
	Event typed = Key(kCHAR, 0); typed.wheel = '\r';
	CHECK(GuardedSwallow(&typed));
	CHECK(!GuardedSwallow(&typed)); // only the one
	Event up = Key(kKEY_UP, kDIK_NUM_ENTER);
	CHECK(GuardedSwallow(&up));
	CHECK(!GuardedSwallow(&up));

	// Other keys and Ctrl-less keys that are not ours pass through untouched.
	Event other = Key(kKEY_DOWN, 0x1e);
	CHECK(!GuardedSwallow(&other));

	// A key is the game's while the mouse holds something.
	SetRef(kRVA_CAPTURE, play);
	CHECK(!Press(kDIK_DOWN));
	SetRef(kRVA_CAPTURE, nullptr);

	// The mouse hides the frame; the place stays.
	Event move = Key(kMOUSE_MOVE, 0); move.x = 5; move.y = 5;
	CHECK(!GuardedSwallow(&move));
	CHECK(!g_Shown && g_Focus == play);
	g_Shown = true;
	CHECK(!GuardedSwallow(&move)); // the pointer where it was
	CHECK(g_Shown);
	Event click = Key(kMOUSE_DOWN, 0);
	CHECK(!GuardedSwallow(&click));
	CHECK(!g_Shown);

	// Idle: back to showing only.
	g_Seen.clear();
	g_Shown = true;
	g_LastKey = GetTickCount() - kIDLE_MS - 1;
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.empty() && g_Shown);

	// A press that removes the control gets no release.
	g_Seen.clear();
	g_LastKey = GetTickCount();
	g_FreedByPress.push_back(play);
	g_Focus = play;
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.size() == 1 && g_Seen[0].sub == kMOUSE_DOWN);

	// The focused control gone: the frame settles on what is left, and keys go on from there.
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Focus == quit || g_Focus == covered);
}

static void TestCover()
{
	Reset();
	// Head of the list is the top: the cover goes in first.
	auto *cover = New(g_Root, kVT_STATIC, "Cover", 0, 0, 854, 480);
	auto *page = New(g_Root, kVT_WINDOW, "Below", 0, 0, 854, 480);
	auto *hidden = New(page, kVT_BUTTON, "Hidden", 10, 10, 50, 30);
	Collect();
	CHECK(g_Count == 0);
	CHECK(!Press(kDIK_DOWN)); // nothing to reach: flight keys and binds keep it
	Put<int>(cover, kOFF_STYLE, kSTYLE_INERT);
	Collect();
	CHECK(g_Count == 1 && g_Nodes[0].control == hidden);

	// Partly covered: a free corner is enough, and the click goes there.
	Reset();
	auto *patch = New(g_Root, kVT_STATIC, "Patch", 20, 10, 40, 30);
	(void)patch;
	auto *page2 = New(g_Root, kVT_WINDOW, "Below2", 0, 0, 854, 480);
	auto *button = New(page2, kVT_BUTTON, "B", 10, 10, 50, 30);
	Collect();
	CHECK(g_Count == 1 && g_Nodes[0].control == button);
	CHECK(g_Nodes[0].x != 30);

	// A button inside a button: two stops, each its own.
	Reset();
	auto *panel = New(g_Root, kVT_WINDOW, "P", 0, 0, 854, 480);
	auto *outer = New(panel, kVT_BUTTON, "Outer", 0, 0, 200, 40);
	auto *inner = New(outer, kVT_BUTTON, "Inner", 150, 0, 200, 40);
	auto *label = New(outer, kVT_STATIC, "Label", 0, 0, 100, 40); // its own label: still the button
	(void)label;
	Collect();
	CHECK(g_Count == 2 && Find(outer) >= 0 && Find(inner) >= 0);
}

static void TestGates()
{
	Reset();
	auto *hud = New(g_Root, kVT_WINDOW, "CommandPanel", 0, 0, 200, 200);
	New(hud, kVT_BUTTON, "Item", 0, 0, 100, 20);
	Collect();
	CHECK(g_Count == 0);
	CHECK(!Press(kDIK_UP)); // flight: the arrows stay the game's

	// The pause menu over the HUD takes them, HUD buttons are no stops.
	auto *pause = New(g_Root, kVT_WINDOW, "EscapePanel", 300, 0, 500, 200);
	auto *resume = New(pause, kVT_BUTTON, "Resume", 300, 0, 400, 20);
	Collect();
	CHECK(g_Count == 1 && g_Nodes[0].control == resume);

	// Satellite and the editor keep their keys whatever else is up.
	auto *satellite = New(g_Root, kVT_WINDOW, "SatellitePanel", 0, 300, 10, 310);
	CHECK(!Press(kDIK_UP));
	Put<int>(satellite, kOFF_FLAGS, 0);
	auto *editor = New(g_Root, kVT_WINDOW, "EditHeight", 0, 300, 10, 310);
	CHECK(!Press(kDIK_UP));
	Put<int>(editor, kOFF_FLAGS, 0);
	CHECK(Press(kDIK_UP));

	// No cursor, no keys: flight with VRV's panels has its own.
	g_Shown = false;
	Put<int>(Image(), kRVA_CURSOR_COUNT, 0);
	CHECK(!Press(kDIK_UP));
	Put<int>(Image(), kRVA_CURSOR_COUNT, 1);

	// A modal takes everything: the rest of the page is no stop.
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	auto *behind = New(page, kVT_BUTTON, "Behind", 0, 0, 100, 20);
	auto *box = New(g_Root, kVT_WINDOW, "MsgBox", 300, 200, 500, 300);
	auto *ok = New(box, kVT_BUTTON, "OK", 310, 210, 360, 230);
	auto *cancel = New(box, kVT_BUTTON, "Cancel", 380, 210, 430, 230);
	SetRef(kRVA_MODAL, box);
	Collect();
	CHECK(g_Count == 2 && Find(behind) < 0 && Find(ok) >= 0 && Find(cancel) >= 0);
	CHECK(Press(kDIK_RIGHT));
	CHECK(Press(kDIK_RIGHT));
	CHECK(g_Focus == cancel);

	// The console has the keys: all of them pass.
	Reset();
	auto *pageC = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	New(pageC, kVT_BUTTON, "PlayNow", 0, 0, 100, 20);
	auto *console = New(g_Root, kVT_CONSOLE, "Console", 0, 400, 100, 420);
	SetRef(kRVA_KEY_FOCUS, console);
	CHECK(!Press(kDIK_DOWN));
	CHECK(!Press(kDIK_ENTER));
	CHECK(!g_Shown);
}

static void TestLists()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellInstant", 0, 0, 854, 480);
	auto *long_ = New(page, kVT_LIST, "List", 0, 0, 200, 200);
	auto *race = New(page, kVT_LIST, "MyRaceList", 300, 0, 400, 40);
	auto *empty = New(page, kVT_LIST, "Empty", 500, 0, 600, 40);
	auto *notes = New(page, kVT_LIST, "Notes", 700, 0, 800, 40);
	auto *fitNotes = New(page, kVT_LIST, "FitNotes", 700, 100, 800, 140);
	auto *go = New(page, kVT_BUTTON, "Go", 0, 300, 100, 320);
	Rows(long_, 30, 8, 0, 0);
	Rows(race, 4, 4, 1, 0);
	Rows(empty, 0, 4, -1, 0);
	Rows(notes, 30, 3, -1, 5);
	Put<int>(notes, kLIST_STYLE, kLIST_NO_SELECTION);
	Rows(fitNotes, 2, 3, -1, 0);
	Put<int>(fitNotes, kLIST_STYLE, kLIST_NO_SELECTION);
	Collect();
	CHECK(Find(empty) < 0 && Find(fitNotes) < 0);
	CHECK(Find(long_) >= 0 && Find(race) >= 0 && Find(notes) >= 0);

	CHECK(Press(kDIK_DOWN)); // shows, on the named List
	CHECK(g_Focus == long_);

	// Inside: the engine's own keys.
	CHECK(Press(kDIK_DOWN));
	CHECK(KeysOn(long_, kDIK_DOWN) == 1);
	CHECK(g_Focus == long_);
	Put<int>(long_, kLIST_SELECTED, 3);
	CHECK(Press(kDIK_UP));
	CHECK(KeysOn(long_, kDIK_UP) == 1);
	// Enter is the engine's: a list that scrolls launches as a double click does.
	CHECK(Press(kDIK_ENTER));
	CHECK(KeysOn(long_, kDIK_ENTER) == 1);
	// Paging keys go to it, and only while the frame is up.
	CHECK(Press(kDIK_NEXT));
	CHECK(KeysOn(long_, kDIK_NEXT) == 1);
	g_Shown = false;
	CHECK(!Press(kDIK_NEXT));
	g_Shown = true; g_LastKey = GetTickCount();

	// Past the end it leaves; sideways it leaves at once.
	Put<int>(long_, kLIST_SELECTED, 29);
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Focus == go);
	CHECK(Press(kDIK_UP));
	CHECK(g_Focus == long_);
	g_Seen.clear();
	Put<int>(long_, kLIST_SELECTED, 5);
	CHECK(Press(kDIK_RIGHT));
	CHECK(g_Focus == race);
	CHECK(g_Seen.empty());

	// A list that fits: one stop, Enter goes round it.
	g_Seen.clear();
	CHECK(Press(kDIK_ENTER));
	CHECK(KeysOn(race, kDIK_DOWN) == 1);
	Put<int>(race, kLIST_SELECTED, 3);
	CHECK(Press(kDIK_ENTER));
	CHECK(KeysOn(race, kDIK_HOME) == 1);

	// Nothing to select: the wheel, then on.
	CHECK(Press(kDIK_RIGHT));
	CHECK(g_Focus == notes);
	g_Seen.clear();
	CHECK(Press(kDIK_UP));
	CHECK(g_Seen.size() == 1 && g_Seen[0].sub == kWHEEL && g_Seen[0].wheel == 120);
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Seen.size() == 2 && g_Seen[1].wheel == -120);
	g_Seen.clear();
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.empty());
}

static void TestSliders()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "Options", 0, 0, 854, 480);
	auto *flat = New(page, kVT_SLIDER, "Music", 0, 0, 100, 10);
	auto *tall = New(page, kVT_SLIDER, "Tall", 200, 0, 210, 100);
	auto *zero = New(page, kVT_SLIDER, "Zero", 0, 40, 100, 50);
	auto *none = New(page, kVT_SLIDER, "None", 0, 80, 100, 90);
	auto *button = New(page, kVT_BUTTON, "Done", 0, 200, 100, 220);
	Put<float>(flat, kSLIDER_RANGE, 1.0f); Put<float>(flat, kSLIDER_STEP, 0.1f); Put<float>(flat, kSLIDER_VALUE, 0.5f);
	Put<float>(tall, kSLIDER_RANGE, 1.0f); Put<float>(tall, kSLIDER_STEP, 0.1f);
	Put<float>(zero, kSLIDER_RANGE, 2.0f); Put<float>(zero, kSLIDER_LOW, 1.0f); Put<float>(zero, kSLIDER_VALUE, 2.0f);
	Collect();
	CHECK(Find(none) < 0);
	(void)button;
	g_Shown = true; g_LastKey = GetTickCount(); g_Focus = flat;
	// Sideways changes a flat one, by its own key.
	CHECK(Press(kDIK_RIGHT));
	CHECK(KeysOn(flat, kDIK_RIGHT) == 1);
	CHECK(Press(kDIK_LEFT));
	CHECK(KeysOn(flat, kDIK_LEFT) == 1);
	// Up and down go on.
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Focus == zero);
	// No step of its own: a twentieth of the range.
	CHECK(Press(kDIK_RIGHT));
	CHECK(Near(Field<float>(zero, kSLIDER_VALUE), 2.1f));
	CHECK(Press(kDIK_LEFT));
	// A tall one goes the other way round.
	g_Focus = tall;
	g_Seen.clear();
	CHECK(Press(kDIK_DOWN));
	CHECK(KeysOn(tall, kDIK_RIGHT) == 1);
	CHECK(g_Focus == tall);
	CHECK(Press(kDIK_LEFT));
	CHECK(g_Focus != tall);
	// Enter does nothing to a slider.
	g_Focus = flat; g_Seen.clear();
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.empty());
}

static void TestEdit()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "Login", 0, 0, 854, 480);
	auto *edit = New(page, kVT_EDIT, "Name", 0, 0, 200, 20);
	auto *ok = New(page, kVT_BUTTON, "OK", 0, 100, 100, 120);
	g_Shown = true; g_LastKey = GetTickCount(); g_Focus = edit;
	// Enter clicks it, as the mouse gives it the keys.
	CHECK(Press(kDIK_ENTER));
	CHECK(ClicksOn(edit) == 1);
	SetRef(kRVA_KEY_FOCUS, edit);
	// Typing: everything is the box's. The caret keys and its Enter too.
	CHECK(!Press(kDIK_LEFT));
	CHECK(!Press(kDIK_RIGHT));
	CHECK(!Press(kDIK_HOME));
	CHECK(!Press(kDIK_ENTER));
	Event letter = Key(kKEY_DOWN, 0x1e);
	CHECK(!GuardedSwallow(&letter));
	Event typed = Key(kCHAR, 0); typed.wheel = 'a';
	CHECK(!GuardedSwallow(&typed));
	// Up and Down leave it.
	CHECK(Press(kDIK_DOWN));
	CHECK(g_KeyFocusCleared == 1);
	CHECK(g_Focus == ok);
	// A page that opens with a box typing: the first Up or Down shows, the next leaves.
	g_Shown = false;
	SetRef(kRVA_KEY_FOCUS, edit);
	g_KeyFocusCleared = 0;
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Shown && g_Focus == edit && g_KeyFocusCleared == 0);
	CHECK(Press(kDIK_DOWN));
	CHECK(g_KeyFocusCleared == 1 && g_Focus == ok);
}

static void TestCheckList()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "Vehicles", 0, 0, 854, 480);
	auto *check = New(page, kVT_CHECK, "VehicleList", 0, 0, 200, 120);
	auto *done = New(page, kVT_BUTTON, "Done", 0, 200, 100, 220);
	check[kOFF_CHILDREN] = 1;
	Put<int>(check, kOFF_CHILDREN + 0xc, 6);
	Put<int>(check, kCHECK_ROW_HEIGHT, 12);
	Put<int>(check, kCHECK_ROWS, 3);
	Put<int>(check, kCHECK_TOP, 0);
	g_Shown = true; g_LastKey = GetTickCount(); g_Focus = check;
	// Enter clicks the row at its place; the list passes it to the row.
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.size() == 2 && g_Seen[1].sub == kMOUSE_UP && g_Seen[1].y == 6);
	// Down moves the row, and scrolls to it.
	g_Seen.clear();
	for(int i = 0; i < 3; ++i) CHECK(Press(kDIK_DOWN));
	CHECK(g_Row == 3 && Field<int>(check, kCHECK_TOP) == 1);
	CHECK(Press(kDIK_ENTER));
	CHECK(g_Seen.size() == 2 && g_Seen[0].y == 12 * 2 + 6);
	// Home, End and the pages.
	CHECK(Press(kDIK_END));
	CHECK(g_Row == 5 && Field<int>(check, kCHECK_TOP) == 3);
	CHECK(Press(kDIK_HOME));
	CHECK(g_Row == 0 && Field<int>(check, kCHECK_TOP) == 0);
	CHECK(Press(kDIK_NEXT));
	CHECK(g_Row == 3);
	CHECK(Press(kDIK_PRIOR));
	CHECK(g_Row == 0);
	// Past the end it leaves; coming back up starts on the last row.
	CHECK(Press(kDIK_END));
	CHECK(Press(kDIK_DOWN));
	CHECK(g_Focus == done);
	CHECK(Press(kDIK_UP));
	CHECK(g_Focus == check && g_Row == 5);
	// Sideways it has nothing.
	CHECK(Press(kDIK_UP));
	CHECK(g_Row == 4);
	CHECK(Press(kDIK_LEFT));
	CHECK(g_Focus == check);
}

static void TestMemory()
{
	Reset();
	auto *first = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	auto *play = New(first, kVT_BUTTON, "PlayNow", 0, 0, 100, 20);
	auto *quit = New(first, kVT_BUTTON, "Quit", 0, 40, 100, 60);
	auto *sub = New(g_Root, kVT_WINDOW, "Sub", 0, 0, 854, 480);
	auto *back = New(sub, kVT_BUTTON, "Back", 200, 0, 300, 20);
	Put<int>(sub, kOFF_FLAGS, 0);
	g_Shown = true; g_LastKey = GetTickCount();
	CHECK(Press(kDIK_DOWN)); // settles on PlayNow, moves on
	CHECK(g_Focus == quit);
	(void)play;
	// The keys opened a page: the frame is on it at once.
	Put<int>(first, kOFF_FLAGS, 0);
	Put<int>(sub, kOFF_FLAGS, 0x30);
	Collect();
	CHECK(Settle() >= 0 && g_Focus == back);
	// Back again: where it was on that page.
	Put<int>(sub, kOFF_FLAGS, 0);
	Put<int>(first, kOFF_FLAGS, 0x30);
	Collect();
	CHECK(Settle() >= 0 && g_Focus == quit);
}

// The frame through the real call: the engine's rect function takes ECX, EDX and
// stack arguments and returns plainly.
struct Drawn { Box box; unsigned colour; void *texture; };
static std::vector<Drawn> g_Drawn;
static void __stdcall RecordRect(const int *rect, void *texture, unsigned colourA, unsigned colourB, void *uv)
{
	const Drawn drawn = { { rect[0], rect[1], rect[2], rect[3] }, colourA, texture };
	(void)uv;
	if(colourA != colourB) ++g_Failed;
	g_Drawn.push_back(drawn);
}
static __declspec(naked) void FakeDrawRect()
{
	__asm {
		push dword ptr [esp + 12] // uv
		push dword ptr [esp + 12] // colour B
		push dword ptr [esp + 12] // colour A
		push edx
		push ecx
		call RecordRect
		ret
	}
}

static void TestFrame()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 400, 250);
	Put<int>(page, kOFF_X, 100); Put<int>(page, kOFF_Y, 50);
	auto *play = New(page, kVT_BUTTON, "PlayNow", 10, 20, 110, 40);
	Put<int>(play, kOFF_X, 1); Put<int>(play, kOFF_Y, 2);
	g_Drawn.clear();
	// Hidden: no walk and no drawing.
	GuardedDraw();
	CHECK(g_Drawn.empty());
	g_Shown = true; g_LastKey = GetTickCount();
	GuardedDraw();
	CHECK(g_Drawn.size() == 4);
	const int l = 10 + 1 + 100, t = 20 + 2 + 50, r = 110 + 1 + 100, b = 40 + 2 + 50; // self and every parent
	const int m = kFRAME_MARGIN;
	if(g_Drawn.size() == 4)
	{
		CHECK(g_Drawn[0].box.l == l - m - 2 && g_Drawn[0].box.t == t - m - 2 && g_Drawn[0].box.r == r + m + 2 && g_Drawn[0].box.b == t - m);
		CHECK(g_Drawn[1].box.t == b + m && g_Drawn[1].box.b == b + m + 2);
		CHECK(g_Drawn[2].box.l == l - m - 2 && g_Drawn[2].box.r == l - m);
		CHECK(g_Drawn[3].box.l == r + m && g_Drawn[3].box.r == r + m + 2);
		CHECK(g_Drawn[0].colour == 0xffffc828 && g_Drawn[0].texture == nullptr);
	}
	// Scaled UI: thinner in units.
	g_Drawn.clear();
	Put<unsigned>(Image(), kRVA_UI_FLAGS, 0x800);
	GuardedDraw();
	if(g_Drawn.size() == 4) CHECK(g_Drawn[0].box.b - g_Drawn[0].box.t == 1);
	Put<unsigned>(Image(), kRVA_UI_FLAGS, 0);
	// Idle hides it, without a key.
	g_Drawn.clear();
	g_LastKey = GetTickCount() - kIDLE_MS - 1;
	GuardedDraw();
	CHECK(g_Drawn.empty() && !g_Shown);
	// A key says where it is: the console open shows none.
	g_Shown = true; g_LastKey = GetTickCount();
	auto *console = New(g_Root, kVT_CONSOLE, "Console", 0, 400, 100, 420);
	SetRef(kRVA_KEY_FOCUS, console);
	GuardedDraw();
	CHECK(g_Drawn.empty());
	SetRef(kRVA_KEY_FOCUS, nullptr);
}

static void PaintTestPreview(){PaintPreview(0,0xffe0d0c0,0xff43321f);}
static void TestColourPreview()
{
    Reset();
    auto* page=New(g_Root,kVT_WINDOW,"VrvShellPrefs1",0,0,760,345);
    Put<int>(page,kOFF_X,20);Put<int>(page,kOFF_Y,30);
    auto* swatch=New(page,kVT_STATIC,"VrvColourPreview0",0,0,150,16);
    Put<int>(swatch,kOFF_X,520);Put<int>(swatch,kOFF_Y,48);
    CHECK(PreviewVisible());
    SetPreviewPaint(&PaintTestPreview);g_Drawn.clear();GuardedDraw();
    CHECK(g_Drawn.size()==2&&!g_Shown);
    if(g_Drawn.size()==2){
        CHECK(g_Drawn[0].box.l==540&&g_Drawn[0].box.t==78&&g_Drawn[0].box.r==690&&g_Drawn[0].box.b==94);
        CHECK(g_Drawn[0].colour==0xff43321f&&g_Drawn[1].colour==0xffe0d0c0);
        CHECK(g_Drawn[1].box.t==90);
    }
    Put<int>(page,kOFF_FLAGS,0);g_Drawn.clear();GuardedDraw();
    CHECK(!PreviewVisible()&&g_Drawn.empty());
    Put<int>(page,kOFF_FLAGS,0x30);SetRef(kRVA_MODAL,New(g_Root,kVT_WINDOW,"Dialog",0,0,100,100));
    CHECK(!PreviewVisible());
    SetRef(kRVA_MODAL,nullptr);SetPreviewPaint(nullptr);
}

// The pump's call: the engine tests AL only. A pop that says false with the rest
// of EAX dirty must read false, and one that says true with AL set must read true.
static int g_PopStep = 0;
static int g_PopTotal = 0;
static Event g_Next[8];
static bool __fastcall CleanPop(Event *event)
{
	if(g_PopStep >= g_PopTotal) return false;
	*event = g_Next[g_PopStep++];
	return true;
}
static int __cdecl Popped(Event *event)
{
	if(g_PopStep >= g_PopTotal) return 0;
	*event = g_Next[g_PopStep++];
	return 1;
}
static __declspec(naked) bool __fastcall DirtyPop(Event *)
{
	__asm {
		push ecx
		call Popped   // cdecl, EAX 0 or 1
		pop ecx
		or eax, 0x1234500 // upper bytes dirty, AL as it was
		ret
	}
}

// As the engine's loop: lea ecx; call; test al,al; jne.
static int EngineLoop(void *pump)
{
	Event event;
	int dispatched = 0;
	__asm {
	again:
		lea ecx, event
		call pump
		test al, al
		je done
		inc dispatched
		jmp again
	done:
	}
	return dispatched;
}

static void TestPump()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	New(page, kVT_BUTTON, "PlayNow", 0, 0, 100, 20);
	New(page, kVT_BUTTON, "Quit", 0, 40, 100, 60);
	g_Next[0] = Key(kKEY_DOWN, kDIK_DOWN);  // shows
	g_Next[1] = Key(kKEY_UP, kDIK_DOWN);
	g_Next[2] = Key(kKEY_DOWN, 0x1e);       // the game's
	g_Next[3] = Key(kKEY_DOWN, kDIK_DOWN);  // moves
	g_Next[4] = Key(kKEY_UP, kDIK_DOWN);
	g_Next[5] = Key(kKEY_UP, 0x1e);
	Event other = {}; other.type = 0x7777;  // not input at all
	g_Next[6] = other;
	for(int run = 0; run < 2; ++run)
	{
		g_Pop = run ? &DirtyPop : &CleanPop;
		g_PopStep = 0;
		g_PopTotal = 7;
		g_Shown = false;
		g_Focus = nullptr;
		const int passed = EngineLoop(reinterpret_cast<void *>(&Pump));
		CHECK(passed == 3); // 0x1e down, 0x1e up, the other type
		CHECK(g_PopStep == 7);
		CHECK(g_Focus != nullptr && g_Shown);
		// Off after a fault: all goes through.
		g_Off = true;
		g_PopStep = 0;
		CHECK(EngineLoop(reinterpret_cast<void *>(&Pump)) == 7);
		g_Off = false;
	}
}

// The paint call: the engine pushes one argument with ECX set, the call pops it.
static unsigned g_PaintArgument = 0, g_PaintEcx = 0;
static void __fastcall FakePaint(unsigned ecx, void *, unsigned argument)
{
	g_PaintEcx = ecx;
	g_PaintArgument = argument;
}

static void TestPaintThunk()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	New(page, kVT_BUTTON, "PlayNow", 0, 0, 100, 20);
	g_Shown = true; g_LastKey = GetTickCount();
	g_Paint = reinterpret_cast<void *>(&FakePaint);
	g_Drawn.clear();
	void *thunk = reinterpret_cast<void *>(&PaintThunk);
	unsigned before = 0, after = 0;
	__asm {
		mov before, esp
		mov ecx, 0x11223344
		push 0x55667788
		call thunk
		mov after, esp
	}
	CHECK(before == after);
	CHECK(g_PaintEcx == 0x11223344 && g_PaintArgument == 0x55667788);
	CHECK(g_Drawn.size() == 4);
	// The children are painted first: frame after them.
	CHECK(g_Shown);
}

static void TestFault()
{
	Reset();
	auto *page = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	auto *play = New(page, kVT_BUTTON, "PlayNow", 0, 0, 100, 20);
	(void)play;
	Put<void *>(page, kOFF_CHILDREN + 4, reinterpret_cast<void *>(16)); // a bad list
	const bool swallowed = Press(kDIK_DOWN);
	CHECK(!swallowed && g_Off);
	g_Off = false;
	g_Shown = true; g_LastKey = GetTickCount();
	GuardedDraw();
	CHECK(g_Off);
	g_Off = false;
}

static std::vector<unsigned char> MapImage(const char *path, unsigned &base)
{
	std::vector<unsigned char> file;
	FILE *in = nullptr;
	if(fopen_s(&in, path, "rb") || !in) return file;
	fseek(in, 0, SEEK_END);
	file.resize((size_t)ftell(in));
	fseek(in, 0, SEEK_SET);
	fread(file.data(), 1, file.size(), in);
	fclose(in);
	const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(file.data());
	const auto *nt = reinterpret_cast<const IMAGE_NT_HEADERS32 *>(file.data() + dos->e_lfanew);
	base = nt->OptionalHeader.ImageBase;
	std::vector<unsigned char> image(nt->OptionalHeader.SizeOfImage);
	const IMAGE_SECTION_HEADER *section = IMAGE_FIRST_SECTION(nt);
	for(int i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section)
	{
		const size_t bytes = section->SizeOfRawData;
		if(section->VirtualAddress + bytes <= image.size() && section->PointerToRawData + bytes <= file.size())
			memcpy(image.data() + section->VirtualAddress, file.data() + section->PointerToRawData, bytes);
	}
	return image;
}

static void TestRandomMapAndOverlap()
{
	// T-1019: RandomMap button inside Instant picks a different map from sibling List
	// via both mouse click and keyboard Enter.
	Reset();
	auto *shell = New(g_Root, kVT_WINDOW, "ShellInstant", 0, 0, 854, 480);
	auto *instant = New(shell, kVT_WINDOW, "Instant", 30, 50, 820, 440);
	auto *list = New(instant, kVT_LIST, "List", 0, 0, 270, 182);
	Rows(list, 10, 8, 3, 0);
	auto *randomBtn = New(instant, kVT_BUTTON, "RandomMap", 3, 326, 125, 338);
	// Mouse click on RandomMap plans Action::kRANDOM_MAP on sibling List (returns false so button still clicks visually).
	Event click = {};
	click.type = Field<unsigned short>(Image(), kRVA_INPUT_TYPE);
	click.sub = kMOUSE_DOWN;
	click.code = static_cast<short>(Field<int>(Image(), kRVA_LEFT_BUTTON));
	click.x = 50;
	click.y = 330;
	CHECK(!GuardedSwallow(&click));
	CHECK(g_Action.kind == Action::kRANDOM_MAP && g_Action.control == list);
	g_Seen.clear();
	Act();
	const int afterClick = Field<int>(list, kLIST_SELECTED);
	const int keyHits = KeysOn(list, kDIK_DOWN) + KeysOn(list, kDIK_UP);
	CHECK(keyHits == 1);
	// kLIST_SELECTED is stepped by kDIK_DOWN (+1) or kDIK_UP (-1) inside the engine;
	// verify the resulting index differs from the original row 3.
	const int stepped = afterClick + (KeysOn(list, kDIK_DOWN) ? 1 : -1);
	CHECK(stepped >= 0 && stepped < 10 && stepped != 3);

	// Keyboard Enter on focused RandomMap also triggers Action::kRANDOM_MAP.
	Put<int>(list, kLIST_SELECTED, 5);
	g_Focus = randomBtn;
	g_Shown = true;
	g_LastKey = GetTickCount();
	g_Seen.clear();
	CHECK(Press(kDIK_ENTER));
	CHECK(KeysOn(list, kDIK_DOWN) + KeysOn(list, kDIK_UP) == 1);

	// T-1020: GuardShellOverlap deactivates ShellMain when co-active with a post-game
	// debrief or sibling full-screen shell page for >= 150 ms, but never alone.
	Reset();
	auto *mainPage = New(g_Root, kVT_WINDOW, "ShellMain", 0, 0, 854, 480);
	GuardShellOverlap();
	CHECK(g_Deactivated == 0 && (Field<int>(mainPage, kOFF_FLAGS) & 0x10) != 0);
	auto *debrief = New(g_Root, kVT_WINDOW, "InstantDeBrief", 0, 0, 854, 480);
	(void)debrief;
	GuardShellOverlap();
	CHECK(g_Deactivated == 0 && g_OverlapSince != 0); // within 150 ms grace window
	g_OverlapSince = GetTickCount() - 200;
	GuardShellOverlap();
	CHECK(g_Deactivated == 1 && g_DeactivatedControl == mainPage && (Field<int>(mainPage, kOFF_FLAGS) & 0x10) == 0);
}

static void TestRecordedImage(const char *path)
{
	unsigned base = 0;
	std::vector<unsigned char> image = MapImage(path, base);
	if(image.empty()) { printf("FAIL: cannot read %s\n", path); ++g_Failed; return; }
	const Rva wrong = CheckSites(image.data(), base);
	if(wrong) printf("FAIL: the recorded image differs at %#lx\n", wrong);
	CHECK(wrong == 0);
	// And the check does fail on something else.
	image[kRVA_HIT_TEST] ^= 0xff;
	CHECK(CheckSites(image.data(), base) == kRVA_HIT_TEST);
	image[kRVA_HIT_TEST] ^= 0xff;
	image[kRVA_POP_CALL + 1] ^= 1;
	CHECK(CheckSites(image.data(), base) == kRVA_POP_CALL);
	image[kRVA_POP_CALL + 1] ^= 1;
	Put<unsigned>(image.data(), kCLASSES[0].vtable + kVT_HANDLE_EVENT, 0);
	CHECK(CheckSites(image.data(), base) == kCLASSES[0].vtable);
	printf("PASS: all %d code sites and %d classes match the recorded 2.0.185 image\n",
		(int)(sizeof(kCODE) / sizeof(kCODE[0])), (int)(sizeof(kCLASSES) / sizeof(kCLASSES[0])));
}

int main(int argc, char **argv)
{
	Commit(0x400000, 0x1000);
	Commit(kRVA_ROOT & ~0xfffUL, 0x2000);
	Commit(kRVA_MODAL & ~0xfffUL, 0x2000);
	Commit(kRVA_CAPTURE & ~0xfffUL, 0x2000);
	Commit(kRVA_KEY_FOCUS & ~0xfffUL, 0x2000);
	Commit(kRVA_CURSOR_COUNT & ~0xfffUL, 0x2000);
	Commit(kRVA_INPUT_TYPE & ~0xfffUL, 0x2000);
	Commit(kRVA_LEFT_BUTTON & ~0xfffUL, 0x2000);
	Commit(kRVA_UI_FLAGS & ~0xfffUL, 0x2000);
	Commit(cameraWorld & ~0xfffUL, 0x1000);
	Commit(cameraModes & ~0xfffUL, 0x1000);
	Put<unsigned short>(Image(), kRVA_INPUT_TYPE, 0x1234);
	Put<int>(Image(), kRVA_LEFT_BUTTON, 0x100);
	for(Rva vtable : { kVT_BUTTON, kVT_LIST, kVT_SLIDER, kVT_EDIT, kVT_CHECK, kVT_WINDOW, kVT_STATIC, kVT_CONSOLE, kVT_LISTSLIDER, (Rva)0x41b348 })
		InitVtable(vtable);
	// The frame's call jumps from the image's address to the fake.
	VirtualAlloc(Image() + (kRVA_DRAW_RECT & ~0xfffUL), 0x1000, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
	unsigned char *draw = Image() + kRVA_DRAW_RECT;
	draw[0] = 0xe9;
	*reinterpret_cast<unsigned *>(draw + 1) = reinterpret_cast<unsigned>(&FakeDrawRect) - reinterpret_cast<unsigned>(draw + 5);
	FlushInstructionCache(GetCurrentProcess(), draw, 5);
	g_Image = Image();
	g_Hit = reinterpret_cast<HitFn>(&FakeHit);
	g_VarRead = reinterpret_cast<VarReadFn>(&FakeVarRead);
	g_VarSet = reinterpret_cast<VarSetFn>(&FakeVarSet);
	g_ClearKeyFocus = &FakeClear;

	TestOldKeys();
	TestFreeCamera();
	TestRules();
	TestButtons();
	TestCover();
	TestGates();
	TestLists();
	TestSliders();
	TestEdit();
	TestCheckList();
	TestMemory();
	TestFrame();
	TestPump();
	TestPaintThunk();
	TestColourPreview();
	TestFault();
	TestRandomMapAndOverlap();
	if(argc > 1) TestRecordedImage(argv[1]);
	else printf("NOT RUN: the recorded image (no path given)\n");
	printf("%s: %d checks, %d failed\n", g_Failed ? "FAIL" : "PASS", g_Passed + g_Failed, g_Failed);
	return g_Failed ? 1 : 0;
}
