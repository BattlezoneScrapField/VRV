#include "SplashScreen.h"
#include "VrvLog.h"
#include <ScriptUtils.h>
#include "ProfilePath.h"
#include <Windows.h>
#include <wincodec.h>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <string.h>
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "windowscodecs.lib")

namespace {
const int kMAX_SPLASH = 999;
const size_t kMAX_SPLASH_BYTES = 16 * 1024 * 1024;
const unsigned kMAX_SIDE = 4096;

// The item carries each splash screen as a JPEG (half a megabyte, where the
// game's own BC7 is 2 MB: 155 of them fit the item); the one picked for the
// next start is made the DDS the game shows: BC7 sRGB, one mip level, as
// texconv makes it (tools/New-SplashScreens.ps1 makes intro.dds of the very
// first start that way).

// Decodes a JPEG (or another image WIC reads) into RGBA rows. False for a
// damaged file or a size that is not whole 4x4 blocks.
bool DecodeImage(const std::string &Bytes, std::vector<unsigned char> &Rgba, unsigned &Width, unsigned &Height)
{
	const HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED); // RPC_E_CHANGED_MODE: COM is there already
	bool ok = false;
	IWICImagingFactory *factory = NULL;
	IWICStream *stream = NULL;
	IWICBitmapDecoder *decoder = NULL;
	IWICBitmapFrameDecode *frame = NULL;
	IWICBitmapSource *rgba = NULL;
	if(SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
		SUCCEEDED(factory->CreateStream(&stream)) &&
		SUCCEEDED(stream->InitializeFromMemory((BYTE *)Bytes.data(), (DWORD)Bytes.size())) &&
		SUCCEEDED(factory->CreateDecoderFromStream(stream, NULL, WICDecodeMetadataCacheOnDemand, &decoder)) &&
		SUCCEEDED(decoder->GetFrame(0, &frame)) &&
		SUCCEEDED(WICConvertBitmapSource(GUID_WICPixelFormat32bppRGBA, frame, &rgba)) &&
		SUCCEEDED(rgba->GetSize(&Width, &Height)) &&
		(Width > 0) && (Height > 0) && (Width <= kMAX_SIDE) && (Height <= kMAX_SIDE) && !(Width % 4) && !(Height % 4))
	{
		Rgba.resize((size_t)Width * Height * 4);
		ok = SUCCEEDED(rgba->CopyPixels(NULL, Width * 4, (UINT)Rgba.size(), &Rgba[0]));
	}
	if(rgba) rgba->Release();
	if(frame) frame->Release();
	if(decoder) decoder->Release();
	if(stream) stream->Release();
	if(factory) factory->Release();
	if(SUCCEEDED(com)) CoUninitialize();
	return ok;
}

// BC7 mode 6: one pair of RGBA endpoints (7 bits and a shared low bit each)
// and 16 steps between them, a 4-bit index for each pixel. The splash
// screens are opaque: the low bit is 1, so alpha is 255.
const int kWEIGHTS[16] = { 0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64 };

struct Bits
{
	unsigned char *out;
	int at;
	void Put(unsigned Value, int Count)
	{
		for(int i = 0; i < Count; ++i, ++at)
			if((Value >> i) & 1)
				out[at >> 3] |= (unsigned char)(1 << (at & 7));
	}
};

int Quantize(float Value)
{
	const int q = (int)floorf((Value - 1.0f) / 2.0f + 0.5f);
	return (q < 0) ? 0 : (q > 127) ? 127 : q;
}

// Indices for the endpoints Q0, Q1 (7 bits); returns the squared error.
long Fit(const unsigned char Pixels[16][4], const int Q0[3], const int Q1[3], int Index[16])
{
	int palette[16][3];
	for(int s = 0; s < 16; ++s)
		for(int c = 0; c < 3; ++c)
			palette[s][c] = ((64 - kWEIGHTS[s]) * (Q0[c] * 2 + 1) + kWEIGHTS[s] * (Q1[c] * 2 + 1) + 32) >> 6;
	long total = 0;
	for(int i = 0; i < 16; ++i)
	{
		long best = 0x7fffffff;
		for(int s = 0; s < 16; ++s)
		{
			long error = 0;
			for(int c = 0; c < 3; ++c)
			{
				const long d = (long)Pixels[i][c] - palette[s][c];
				error += d * d;
			}
			if(error < best)
			{
				best = error;
				Index[i] = s;
			}
		}
		total += best;
	}
	return total;
}

// One 4x4 block (row by row) as 16 bytes of BC7.
void EncodeBlock(const unsigned char Pixels[16][4], unsigned char Out[16])
{
	// The colours' main direction (power iteration on the covariance).
	float mean[3] = {};
	for(int i = 0; i < 16; ++i)
		for(int c = 0; c < 3; ++c)
			mean[c] += Pixels[i][c] / 16.0f;
	float cov[3][3] = {};
	for(int i = 0; i < 16; ++i)
		for(int a = 0; a < 3; ++a)
			for(int b = 0; b < 3; ++b)
				cov[a][b] += (Pixels[i][a] - mean[a]) * (Pixels[i][b] - mean[b]);
	float axis[3] = { 0.577f, 0.577f, 0.577f };
	for(int step = 0; step < 8; ++step)
	{
		float next[3] = {};
		for(int a = 0; a < 3; ++a)
			for(int b = 0; b < 3; ++b)
				next[a] += cov[a][b] * axis[b];
		const float length = sqrtf(next[0] * next[0] + next[1] * next[1] + next[2] * next[2]);
		if(length < 1e-6f)
			break;
		for(int a = 0; a < 3; ++a)
			axis[a] = next[a] / length;
	}
	float low = 0.0f, high = 0.0f;
	for(int i = 0; i < 16; ++i)
	{
		const float t = (Pixels[i][0] - mean[0]) * axis[0] + (Pixels[i][1] - mean[1]) * axis[1] + (Pixels[i][2] - mean[2]) * axis[2];
		low = (t < low) ? t : low;
		high = (t > high) ? t : high;
	}
	int q0[3], q1[3], index[16];
	for(int c = 0; c < 3; ++c)
	{
		q0[c] = Quantize(mean[c] + low * axis[c]);
		q1[c] = Quantize(mean[c] + high * axis[c]);
	}
	long error = Fit(Pixels, q0, q1, index);
	// Again, with the endpoints that best fit these steps (least squares),
	// while that helps.
	for(int round = 0; (round < 4) && (error > 0); ++round)
	{
		float aa = 0.0f, ab = 0.0f, bb = 0.0f, ax[3] = {}, bx[3] = {};
		for(int i = 0; i < 16; ++i)
		{
			const float w = kWEIGHTS[index[i]] / 64.0f, v = 1.0f - w;
			aa += v * v; ab += v * w; bb += w * w;
			for(int c = 0; c < 3; ++c)
			{
				ax[c] += v * Pixels[i][c];
				bx[c] += w * Pixels[i][c];
			}
		}
		const float det = aa * bb - ab * ab;
		if(fabsf(det) <= 1e-6f)
			break;
		int r0[3], r1[3], refit[16];
		for(int c = 0; c < 3; ++c)
		{
			r0[c] = Quantize((ax[c] * bb - bx[c] * ab) / det);
			r1[c] = Quantize((bx[c] * aa - ax[c] * ab) / det);
		}
		const long better = Fit(Pixels, r0, r1, refit);
		if(better >= error)
			break;
		error = better;
		memcpy(q0, r0, sizeof(q0));
		memcpy(q1, r1, sizeof(q1));
		memcpy(index, refit, sizeof(index));
	}
	// The first pixel's index has no top bit: swap the ends when it would.
	if(index[0] >= 8)
	{
		for(int c = 0; c < 3; ++c)
		{
			const int keep = q0[c];
			q0[c] = q1[c];
			q1[c] = keep;
		}
		for(int i = 0; i < 16; ++i)
			index[i] = 15 - index[i];
	}
	memset(Out, 0, 16);
	Bits bits = { Out, 0 };
	bits.Put(1 << 6, 7); // mode 6
	for(int c = 0; c < 3; ++c)
	{
		bits.Put(q0[c], 7);
		bits.Put(q1[c], 7);
	}
	bits.Put(127, 7); // alpha
	bits.Put(127, 7);
	bits.Put(1, 1); // the low bits
	bits.Put(1, 1);
	bits.Put(index[0], 3);
	for(int i = 1; i < 16; ++i)
		bits.Put(index[i], 4);
}

// A whole DDS: BC7_UNORM_SRGB with a DX10 header, one mip level.
std::string EncodeDds(const std::vector<unsigned char> &Rgba, unsigned Width, unsigned Height)
{
	const size_t data = (size_t)(Width / 4) * (Height / 4) * 16;
	std::string bytes(148 + data, '\0');
	auto put = [&](size_t At, unsigned Value) { memcpy(&bytes[At], &Value, 4); };
	memcpy(&bytes[0], "DDS ", 4);
	put(4, 124);
	put(8, 0x000A1007); // caps, height, width, pixel format, mip count, linear size
	put(12, Height);
	put(16, Width);
	put(20, (unsigned)data);
	put(28, 1);
	put(76, 32);
	put(80, 4); // FourCC
	memcpy(&bytes[84], "DX10", 4);
	put(108, 0x1000); // texture
	put(128, 99); // DXGI_FORMAT_BC7_UNORM_SRGB
	put(132, 3); // 2D
	put(140, 1); // one image
	unsigned char block[16][4];
	size_t at = 148;
	for(unsigned by = 0; by < Height; by += 4)
		for(unsigned bx = 0; bx < Width; bx += 4, at += 16)
		{
			for(int y = 0; y < 4; ++y)
				memcpy(block[y * 4], &Rgba[((size_t)(by + y) * Width + bx) * 4], 16);
			EncodeBlock(block, (unsigned char *)&bytes[at]);
		}
	return bytes;
}

std::filesystem::path ProfileFolder(void)
{
	return std::filesystem::path(vrv::profile::Folder());
}

// Makes one of the game's vrv_splashNN.jpg Folder\intro.dds, chosen by
// Random among all but the one put there last (Folder\intro.txt). Returns
// the number put there, 0 for none.
// The same picture also goes to Mirror, the path the engine actually read
// first: the profile addon is searched recursively and a plain Splash\
// folder comes before VRV Splash, which hid every rotation in play (T-377).
int PlaceSplashScreen(const std::filesystem::path &Folder, const std::filesystem::path &Mirror, unsigned Random)
{
	std::vector<std::string> names;
	for(int n = 1; n <= kMAX_SPLASH; ++n)
	{
		char name[32];
		sprintf_s(name, "vrv_splash%02d.jpg", n);
		if(!DoesFileExist(name))
			break;
		names.push_back(name);
	}
	if(names.empty())
		return 0;
	std::error_code error;
	std::filesystem::create_directories(Folder, error);
	// The one shown last, to pick another.
	int last = 0;
	{
		std::ifstream file(Folder / L"intro.txt");
		file >> last;
	}
	const int count = static_cast<int>(names.size());
	int pick = static_cast<int>(Random % static_cast<unsigned>(count)) + 1;
	if((count > 1) && (last >= 1) && (last <= count) && (pick == last))
		pick = (pick % count) + 1;
	const std::string &name = names[pick - 1];
	size_t length = 0;
	LoadFile(name.c_str(), NULL, length);
	if((length == 0) || (length > kMAX_SPLASH_BYTES))
	{
		VrvLog("Splash: %s cannot be read", name.c_str());
		return 0;
	}
	std::string bytes(length, '\0');
	if(!LoadFile(name.c_str(), &bytes[0], length))
	{
		VrvLog("Splash: %s cannot be read", name.c_str());
		return 0;
	}
	bytes.resize(length);
	std::vector<unsigned char> rgba;
	unsigned width = 0, height = 0;
	if(!DecodeImage(bytes, rgba, width, height))
	{
		VrvLog("Splash: %s is no picture of whole 4x4 blocks", name.c_str());
		return 0;
	}
	const std::string dds = EncodeDds(rgba, width, height);
	const std::filesystem::path folders[] = { Folder, Mirror };
	for(const std::filesystem::path &folder : folders)
	{
		if(folder.empty())
			continue;
		std::filesystem::create_directories(folder, error);
		// A whole new file, then swapped in: the game never finds half of one.
		const std::filesystem::path target = folder / L"intro.dds", temporary = folder / L"intro.dds.tmp";
		{
			std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
			file.write(dds.data(), static_cast<std::streamsize>(dds.size()));
			if(!file)
			{
				file.close();
				std::filesystem::remove(temporary, error);
				VrvLog("Splash: cannot write %s", temporary.string().c_str());
				return 0;
			}
		}
		if(!MoveFileExW(temporary.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
		{
			const DWORD code = GetLastError();
			std::filesystem::remove(temporary, error);
			VrvLog("Splash: cannot replace %s (error %lu)", target.string().c_str(), code);
			return 0;
		}
		std::ofstream(folder / L"intro.txt", std::ios::trunc) << pick << "\n";
	}
	VrvLog("Splash: the next game start shows %s (%d of %d)", name.c_str(), pick, count);
	return pick;
}
}

void RotateSplashScreen(void)
{
	// Once for each time the game loads this DLL, i.e. each mission start.
	static bool s_Done = false;
	if(s_Done)
		return;
	if(!DoesFileExist("vrv_splash01.jpg"))
		return;
	const std::filesystem::path profile = ProfileFolder();
	if(profile.empty())
	{
		VrvLog("Splash: no profile folder, the splash screen stays as it is");
		return;
	}
	// Mission DLLs are separate modules. One process-lifetime marker prevents
	// startup preparation and subsequent missions from choosing twice. Windows
	// releases this deliberately retained handle when the game process exits.
	const std::wstring marker=L"Local\\VRV.SplashRotation."+std::to_wstring(GetCurrentProcessId());
	HANDLE lease=CreateMutexW(nullptr,FALSE,marker.c_str());
	const bool already=lease && GetLastError()==ERROR_ALREADY_EXISTS;
	s_Done=true;
	if(already) {CloseHandle(lease);return;}
	// Not the game's random numbers: those belong to the lockstep simulation.
	std::random_device device;
	PlaceSplashScreen(profile / L"addon" / L"Splash", profile / L"addon" / L"VRV Splash", device());
}
