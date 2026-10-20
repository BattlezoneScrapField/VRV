// Read the actual WorldRules save block with the production serialization code.
#include <vector>
#include <fstream>
#include <iterator>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define private public
#include "WorldRules.h"
#undef private

static std::vector<unsigned char> data;
static size_t cursor, first, failedAt;
static int checks;
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s (offset %zu)\n", What, failedAt); exit(1); }
}
static bool ReadBlock(void *Out, int Size, int Type)
{
	failedAt = cursor;
	if(Size < 0 || cursor + 3 > data.size()) return false;
	const int storedSize = data[cursor + 1] | (data[cursor + 2] << 8);
	if(data[cursor] != Type || storedSize != Size || cursor + 3 + Size > data.size())
	{
		fprintf(stderr, "record at %zu: requested type %d bytes %d; stored type %d bytes %d\n",
			cursor, Type, Size, data[cursor], storedSize);
		return false;
	}
	if(Size) memcpy(Out, &data[cursor + 3], Size);
	cursor += 3 + Size;
	return true;
}
static bool WriteBlock(void *In, int Size, int Type)
{
	if(Size < 0 || Size > 65535) return false;
	data.push_back((unsigned char)Type);
	data.push_back((unsigned char)(Size & 255));
	data.push_back((unsigned char)(Size >> 8));
	const unsigned char *begin = (const unsigned char *)In;
	data.insert(data.end(), begin, begin + Size);
	return true;
}
bool Read(bool *Out, int Count) { return ReadBlock(Out, Count, 1); }
bool Read(float *Out, int Count) { return ReadBlock(Out, Count * 4, 5); }
bool Read(int *Out, int Count) { return ReadBlock(Out, Count * 4, 4); }
bool Write(bool *In, int Count) { return WriteBlock(In, Count, 1); }
bool Write(float *In, int Count) { return WriteBlock(In, Count * 4, 5); }
bool Write(int *In, int Count) { return WriteBlock(In, Count * 4, 4); }
void ConvertHandles(Handle *, int) {}
WorldRules::WorldRules() { memset(this, 0, sizeof(*this)); }
#include "world_save_impl.inc"

int main(int argc, char **argv)
{
	if(argc == 3)
	{
		std::ifstream stream(argv[1], std::ios::binary);
		Check((bool)stream, "open copied original save");
		data.assign(std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>());
		const size_t handleRecord = (size_t)strtoul(argv[2], NULL, 10);
		Check(handleRecord >= 535, "real-save offset is valid");
		first = handleRecord - 535; // bool(145)+3, float(384)+3
		cursor = first;
	}
	else
	{
		// Frozen legacy block dimensions, independent of the current header.
		std::vector<unsigned char> zeros(1608, 0);
		WriteBlock(&zeros[0], 145, 1);
		WriteBlock(&zeros[0], 384, 5);
		WriteBlock(&zeros[0], 896, 4);
		WriteBlock(&zeros[0], 1608, 4);
		first = cursor = 0;
	}
	const std::vector<unsigned char> original = data;
	WorldRules loaded;
	Check(loaded.Load(false), "production loader accepts the unchanged legacy save block");
	const size_t end = cursor;
	Check(end - first == 3045, "loader consumes exactly the four legacy records");
	const std::vector<unsigned char> expected(original.begin() + first, original.begin() + end);
	data.clear();
	Check(loaded.Save(false), "loaded state saves");
	Check(data == expected, "world save block round trip is byte-identical, including reserved fields");
	cursor = 0;
	data.pop_back();
	Check(!loaded.Load(false), "truncated legacy record is rejected");
	const size_t unchanged = cursor;
	Check(loaded.Load(true) && cursor == unchanged, "mission initialization reads no save bytes");
	printf("PASS: %d executed legacy WorldRules save checks.\n", checks);
}
