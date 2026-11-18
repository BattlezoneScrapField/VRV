// SoundPoints.h without the game (T-838): the label carries a point's settings
// and reads back the same, bad labels are refused, the volume falls to nothing
// at the range, the pan follows the camera's side, the rate follows the file's
// own sample rate, the pauses keep to the interval and its random part, and the
// Sounds list filters and pages.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "SoundPoints.h"

using namespace vrv::soundpoints;

static int checks = 0;
static void Check(bool ok, const char *what)
{
	if(!ok)
	{
		std::printf("FAIL: %s\n", what);
		std::exit(1);
	}
	++checks;
}
static bool Near(float a, float b, float e = 0.001f) { return std::fabs(a - b) <= e; }

static std::string Le32(unsigned v)
{
	std::string s(4, '\0');
	for(int i = 0; i < 4; ++i) s[i] = static_cast<char>((v >> (8 * i)) & 0xff);
	return s;
}

int main()
{
	// Names: the file only, lower case, .wav when none; what the label may carry.
	{
		Check(NormalName("  C:\\Sounds\\Wind_01.WAV ") == "wind_01.wav", "a path and spaces are dropped, the name is lower case");
		Check(NormalName("Rain") == "rain.wav", "a name without an extension plays its .wav (or .ogg twin)");
		Check(NormalName("music/track.ogg") == "track.ogg", "an .ogg name stays .ogg");
		Check(NormalName("   ").empty(), "nothing typed is nothing");
		Check(SafeName("wind_01.wav") && SafeName("amb-2.ogg"), "letters, digits, _ - . with .wav or .ogg are safe");
		Check(!SafeName("my wind.wav") && !SafeName("a:b.wav") && !SafeName("wind.mp3") && !SafeName(".wav"), "a space, a colon, another extension or no stem are refused");
		Check(!SafeName(std::string(45, 'a') + ".wav"), "more than 48 characters is refused");
		Check(OggTwin("wind.wav") == "wind.ogg" && OggTwin("wind.ogg").empty(), "a .wav name's .ogg twin");
	}

	// The label: written and read back the same.
	{
		Settings s;
		s.sound = "wind_01.wav"; s.volume = 55; s.range = 400; s.interval = 12; s.jitter = 30; s.pitch = 80; s.nearPart = 10;
		const std::string label = Label(s);
		Check(label == "vrvsnd:wind_01.wav:55:400:12:30:80:10", "the label carries the sound and six numbers");
		Check(label.size() < 256, "the label fits the engine's 256-character name");
		Settings r;
		Check(Parse(label.c_str(), r), "the label reads back");
		Check(r.sound == s.sound && r.volume == 55 && r.range == 400 && r.interval == 12 && r.jitter == 30 && r.pitch == 80 && r.nearPart == 10, "every number comes back");
		Settings big;
		big.sound = std::string(44, 'w') + ".wav"; big.volume = 100; big.range = 2000; big.interval = 600; big.jitter = 100; big.pitch = 200; big.nearPart = 90;
		Check(Label(big).size() < 80, "the longest label is short");
	}
	// Out of range numbers are clamped, missing ones keep the defaults.
	{
		Settings r;
		Check(Parse("vrvsnd:rain.wav:999:1:-5:500:1:99", r), "a label with wild numbers reads");
		Check(r.volume == kVOLUME.high && r.range == kRANGE.low && r.interval == kINTERVAL.low && r.jitter == kJITTER.high && r.pitch == kPITCH.low && r.nearPart == kNEAR.high, "the numbers are clamped");
		Settings d;
		Check(Parse("vrvsnd:Rain", d) && d.sound == "rain.wav", "a label with the sound only reads");
		Check(d.volume == kVOLUME.initial && d.range == kRANGE.initial && d.interval == kINTERVAL.initial && d.pitch == kPITCH.initial, "the defaults fill in");
		Settings e;
		Check(Parse("VRVSND:rain.wav::300:x:", e) && e.range == 300 && e.volume == kVOLUME.initial && e.interval == kINTERVAL.initial, "empty and bad numbers keep their defaults");
	}
	// Labels that are not points.
	{
		Settings r;
		Check(!Parse(nullptr, r) && !Parse("", r) && !Parse("recycler", r) && !Parse("vrvsnd:", r) && !Parse("vrvsnd:bad name.wav", r), "other labels are not sound points");
	}

	// The defaults are inside their ranges.
	{
		const Range *all[] = { &kVOLUME, &kRANGE, &kINTERVAL, &kJITTER, &kPITCH, &kNEAR };
		for(const Range *r : all) Check(r->low <= r->initial && r->initial <= r->high, "a default is inside its range");
		Check(kINTERVAL.low == 0, "an interval of 0 is a seamless loop");
	}

	// The volume: full inside the near part, nothing at the range.
	{
		Settings s; s.sound = "a.wav"; s.volume = 50; s.range = 200; s.nearPart = 25;
		Check(Near(Falloff(0.0f, s), 1.0f) && Near(Falloff(50.0f, s), 1.0f), "full volume inside the near part");
		Check(Near(Falloff(200.0f, s), 0.0f) && Near(Falloff(500.0f, s), 0.0f), "nothing at and past the range");
		Check(Near(Falloff(125.0f, s), 0.25f), "half way out: a quarter");
		Check(Falloff(60.0f, s) > Falloff(100.0f, s) && Falloff(100.0f, s) > Falloff(180.0f, s), "the volume falls with distance");
		Check(Near(Volume(10.0f, s), 0.5f), "the point's volume scales it");
		s.range = 2000;
		Check(Volume(1500.0f, s) > 0.0f, "a range past the engine's 225 m of 3D hearing still sounds");
		s.nearPart = 90; s.range = 10;
		Check(Near(Falloff(9.5f, s), 0.25f), "a short range with a large near part still falls off");
	}

	// The pan: right of the camera is right, ahead is the middle, close eases in.
	{
		// Looking along +z the camera's right is +x: (Dz, -Dx) = (1, 0).
		Check(Near(Pan(0.0f, 1.0f, 50.0f, 0.0f), 0.75f), "a point to the right pans right");
		Check(Near(Pan(0.0f, 1.0f, -50.0f, 0.0f), -0.75f), "a point to the left pans left");
		Check(Near(Pan(0.0f, 1.0f, 0.0f, 50.0f), 0.0f), "a point ahead is in the middle");
		Check(Near(Pan(0.0f, 1.0f, 3.0f, 0.0f), 0.375f), "within 6 m it eases to the middle");
		Check(Near(Pan(0.0f, 1.0f, 0.0f, 0.0f), 0.0f) && Near(Pan(0.0f, 0.0f, 5.0f, 5.0f), 0.0f), "on the point or with no facing: the middle");
		Check(std::fabs(Pan(1.0f, 0.0f, 0.0f, -40.0f)) > 0.7f, "turning the camera moves the side");
	}

	// The rate: the file's own speed at 100 %, never past 44100.
	{
		Check(Near(Rate(22050, 100), 22050.0f) && Near(Rate(22050, 200), 44100.0f) && Near(Rate(22050, 50), 11025.0f), "the pitch scales the file's rate");
		Check(Near(Rate(44100, 150), 44100.0f), "a 44.1 kHz file cannot go higher");
		Check(Near(Rate(0, 100), 22050.0f), "an unknown rate is taken as 22050");
		Check(Rate(8000, 25) >= 1000.0f, "the rate keeps a floor");
	}

	// The file's sample rate from its header.
	{
		std::string wav = "RIFF" + Le32(100) + "WAVE" + "LIST" + Le32(3) + std::string("abc") + '\0' + "fmt " + Le32(16) + std::string(2, '\x01') + std::string(2, '\0') + Le32(11025) + Le32(22050) + std::string(4, '\0');
		Check(FileRate(wav) == 11025, "a WAV's fmt chunk, after an odd-sized chunk");
		std::string ogg = "OggS" + std::string(24, '\0') + "\x01vorbis" + Le32(0) + std::string(1, '\x01') + Le32(48000) + std::string(40, '\0');
		Check(FileRate(ogg) == 48000, "an Ogg Vorbis identification header");
		Check(FileRate("not a sound file at all") == 0 && FileRate(std::string()) == 0, "anything else is 0");
	}

	// The pauses: the interval, spread by the random part, never under 0.1 s.
	{
		Settings s; s.sound = "a.wav"; s.interval = 10; s.jitter = 50;
		std::uint32_t seed = 12345;
		float low = 1e9f, high = 0.0f;
		for(int i = 0; i < 2000; ++i) { const float p = NextPause(s, seed); if(p < low) low = p; if(p > high) high = p; }
		Check(low >= 5.0f - 0.001f && high <= 15.0f + 0.001f, "pauses stay within interval +- jitter");
		Check(low < 6.0f && high > 14.0f, "pauses spread across the random part");
		s.jitter = 0;
		Check(Near(NextPause(s, seed), 10.0f), "no random part: the interval");
		s.interval = 0;
		Check(Near(NextPause(s, seed), 0.1f), "never under a tenth of a second");
		std::uint32_t a = 7, b = 7;
		Check(NextRandom(a) == NextRandom(b), "the local generator repeats from a seed");
	}

	// The Sounds list.
	{
		const std::vector<std::string> names = { "ambient01.wav", "rain.ogg", "wind_01.wav", "wind_02.wav", "xwind.wav" };
		Check(Filter(names, "").size() == names.size(), "no filter lists every sound");
		Check(Filter(names, "WIND").size() == 3, "the filter ignores case");
		Check(Filter(names, "wind.wav").size() == 3, "a full name typed still lists its family");
		Check(Filter(names, "rain.ogg").size() == 1 && Filter(names, "zzz").empty(), "a filter finds or finds nothing");
		Check(Pages(0) == 1 && Pages(8) == 1 && Pages(9) == 2 && Pages(17) == 3, "8 rows a page");
		Check(ClampPage(-1, 20) == 0 && ClampPage(5, 20) == 2 && ClampPage(1, 0) == 0, "the page stays in the list");
	}

	std::printf("PASS: %d sound point checks\n", checks);
	return 0;
}
