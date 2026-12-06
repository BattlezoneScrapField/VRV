// T-663: BZ2 Effects (src/shared/Bz2Classic.h) without the engine: zlib
// streams of each block type (made by Python's zlib), a pak, TGA to DDS, and
// the projection of a game ODF onto BZ2's sections. Nothing of BZ2's: the
// ODF texts below are written for the test in BZ2's shape.
#include "Bz2Classic.h"
#include "Bz2ClassicSource.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace vrv::bz2classic;

static int checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) throw std::runtime_error(std::string("check ") + std::to_string(checks) + ": " + what);
}

// zlib.compress(b"BZ2 minigun: 0 127 255 255, 0 127 255 255.", 0 and 9).
static const unsigned char kSTORED[53] = {
	0x78, 0x01, 0x01, 0x2a, 0x00, 0xd5, 0xff, 0x42, 0x5a, 0x32, 0x20, 0x6d, 0x69, 0x6e, 0x69, 0x67, 0x75, 0x6e, 0x3a, 0x20, 0x30, 0x20, 0x31, 0x32,
	0x37, 0x20, 0x32, 0x35, 0x35, 0x20, 0x32, 0x35, 0x35, 0x2c, 0x20, 0x30, 0x20, 0x31, 0x32, 0x37, 0x20, 0x32, 0x35, 0x35, 0x20, 0x32, 0x35, 0x35,
	0x2e, 0xe6, 0x6f, 0x09, 0x7e
};
static const unsigned char kFIXED[35] = {
	0x78, 0xda, 0x73, 0x8a, 0x32, 0x52, 0xc8, 0xcd, 0xcc, 0xcb, 0x4c, 0x2f, 0xcd, 0xb3, 0x52, 0x30, 0x50, 0x30, 0x34, 0x32, 0x57, 0x30, 0x32, 0x35,
	0x05, 0x61, 0x1d, 0x54, 0xae, 0x1e, 0x00, 0xe6, 0x6f, 0x09, 0x7e
};
// zlib.compress(3000 bytes of the generator below, 9): a dynamic block.
static const unsigned char kDYNAMIC[1459] = {
	0x78, 0xda, 0x2d, 0x96, 0xcb, 0x91, 0x04, 0x21, 0x0c, 0x43, 0xef, 0x54, 0x91, 0x03, 0x21, 0x00, 0x17, 0xc7, 0xe3, 0x0f, 0xf9, 0xa7, 0x30, 0x4f,
	0xee, 0xd9, 0xda, 0xda, 0x99, 0xed, 0x06, 0x6c, 0xcb, 0x92, 0xcc, 0xca, 0x77, 0x7d, 0xd4, 0x89, 0xf0, 0x88, 0xf4, 0x15, 0x19, 0xbb, 0x6a, 0x6f,
	0xdf, 0x39, 0x23, 0x97, 0xbb, 0x87, 0xdf, 0x28, 0x7f, 0x31, 0xfc, 0x64, 0xbd, 0xd8, 0x7e, 0xcb, 0xb3, 0x7a, 0x79, 0x78, 0x8e, 0xe1, 0xc6, 0x92,
	0xc9, 0x42, 0xaf, 0xe2, 0xdb, 0xa9, 0xcb, 0xf3, 0xeb, 0xc9, 0x91, 0xdb, 0x52, 0xcf, 0x73, 0xf3, 0xe7, 0xa4, 0xbd, 0x19, 0x93, 0x15, 0x7a, 0x99,
	0xcf, 0x63, 0xb3, 0x6d, 0x2f, 0x3d, 0xf0, 0x9a, 0x8b, 0x95, 0xb1, 0x42, 0xe1, 0x78, 0x1b, 0x8a, 0x37, 0xa2, 0x8f, 0xf4, 0xc8, 0xf4, 0x91, 0xfe,
	0x7c, 0x78, 0xdc, 0x34, 0x2d, 0x8f, 0x58, 0x99, 0x67, 0xe8, 0x74, 0x1d, 0x30, 0x1e, 0x5f, 0x2c, 0x4e, 0x90, 0xca, 0x4c, 0xca, 0xc8, 0xa2, 0x90,
	0xc1, 0xba, 0x93, 0x71, 0xe3, 0xf2, 0x7a, 0xc4, 0xce, 0xd7, 0xc9, 0xb0, 0x7a, 0xa6, 0x3e, 0x9d, 0x0f, 0x12, 0x1a, 0xfa, 0x32, 0x38, 0xf7, 0x1d,
	0x80, 0x78, 0x7e, 0x67, 0x6d, 0x8a, 0xe2, 0x18, 0xf3, 0x2f, 0xb9, 0x7d, 0x59, 0xfe, 0xa5, 0xc6, 0x23, 0x4a, 0x98, 0x93, 0x48, 0x6e, 0x27, 0x8a,
	0x8f, 0xb7, 0x08, 0x4d, 0x51, 0x20, 0x98, 0xde, 0xf5, 0xb1, 0xea, 0x78, 0x5a, 0x76, 0x6d, 0xab, 0x73, 0x4c, 0x3f, 0x31, 0x5e, 0x0a, 0xcc, 0xf2,
	0xf3, 0x1a, 0x55, 0x37, 0x03, 0x36, 0xc0, 0xe4, 0xf0, 0xe1, 0xef, 0x5d, 0x92, 0x06, 0x83, 0x3a, 0x4a, 0xee, 0x25, 0xdb, 0x9f, 0x3d, 0xad, 0x23,
	0xbe, 0xaa, 0x26, 0xa0, 0xb0, 0x49, 0xa3, 0x1d, 0x44, 0x33, 0x1a, 0x90, 0x3b, 0x85, 0x6e, 0xfa, 0xde, 0x6b, 0xcd, 0x3f, 0xd2, 0xb5, 0x41, 0xe0,
	0x1c, 0x7a, 0x69, 0x44, 0x26, 0x3d, 0x36, 0xcd, 0x31, 0x83, 0xf2, 0x3c, 0x9f, 0x85, 0x0d, 0x65, 0x5a, 0x02, 0xb7, 0x7c, 0x86, 0xaa, 0x02, 0xd9,
	0xa3, 0xd4, 0x63, 0x1e, 0xe0, 0x88, 0x3a, 0xa7, 0x5b, 0x2e, 0xec, 0xd5, 0xed, 0x2c, 0x0e, 0xa4, 0xe1, 0x87, 0x30, 0x13, 0x70, 0xa9, 0xdc, 0xf7,
	0xda, 0x35, 0x15, 0x3b, 0xbd, 0x9b, 0xac, 0xc0, 0xaa, 0x8f, 0x3f, 0xd3, 0x1a, 0xd8, 0xfe, 0x21, 0x9c, 0xa9, 0x83, 0xea, 0x6f, 0x33, 0x45, 0x7f,
	0x86, 0x7a, 0xa4, 0xf8, 0xaf, 0x2b, 0xe2, 0x64, 0x95, 0x3e, 0x1a, 0x27, 0x2b, 0x8e, 0x80, 0x3a, 0x77, 0xc5, 0x79, 0xcf, 0x41, 0xf8, 0x09, 0xbd,
	0x09, 0x80, 0x4d, 0xc6, 0x70, 0xdb, 0xa2, 0xd0, 0xa5, 0x02, 0x4b, 0xb2, 0xb9, 0x7a, 0x3a, 0x54, 0x88, 0xf2, 0x2d, 0xa8, 0x59, 0xf1, 0xf8, 0xfe,
	0xc8, 0xc0, 0x00, 0x93, 0xa7, 0x00, 0x7f, 0x17, 0x71, 0xf9, 0x9c, 0xb0, 0xb3, 0xa0, 0x11, 0x35, 0xd9, 0xdd, 0xc0, 0x24, 0x8e, 0x53, 0xdf, 0x80,
	0x2a, 0xa2, 0x9d, 0x2d, 0xdf, 0xdd, 0x94, 0xa5, 0x6e, 0x8d, 0x6d, 0x64, 0x02, 0xcf, 0x56, 0x35, 0x73, 0x08, 0x60, 0x7b, 0x08, 0x18, 0xf6, 0xec,
	0x27, 0xc0, 0xcf, 0xb5, 0xda, 0x7a, 0x0f, 0xdf, 0x7c, 0x28, 0xca, 0x8e, 0x25, 0xb0, 0x16, 0x50, 0xda, 0x2d, 0x55, 0x6f, 0x44, 0x26, 0x93, 0xe5,
	0x75, 0x79, 0x4b, 0x3d, 0x44, 0x39, 0x24, 0x9c, 0xd4, 0xba, 0x11, 0x0d, 0x8f, 0x40, 0x7b, 0xed, 0x53, 0x12, 0x20, 0xd5, 0xfb, 0xb6, 0x21, 0xd6,
	0xd3, 0x67, 0xb5, 0x8a, 0x8c, 0x49, 0x38, 0xf5, 0x7a, 0x37, 0xc1, 0x80, 0x4f, 0x6d, 0x8c, 0xd5, 0x82, 0x2b, 0x1b, 0x20, 0x47, 0x86, 0xe7, 0x23,
	0xb8, 0x04, 0x30, 0xf4, 0x4a, 0x88, 0x80, 0xc2, 0xdc, 0xc6, 0xd6, 0x5d, 0x83, 0x3a, 0x8d, 0x73, 0x7c, 0x92, 0x6a, 0x53, 0x15, 0xc9, 0xbc, 0x21,
	0xa2, 0x4a, 0xa8, 0x44, 0x65, 0xef, 0x26, 0x49, 0x52, 0x15, 0xb3, 0x39, 0xce, 0x04, 0xb6, 0xcf, 0x57, 0x57, 0xfd, 0x24, 0x79, 0xe4, 0x04, 0x40,
	0x24, 0x84, 0x7a, 0x53, 0xb5, 0x2d, 0xaa, 0x52, 0x40, 0xb6, 0x4a, 0xd7, 0x92, 0x74, 0x70, 0xe2, 0x42, 0xa1, 0x47, 0x40, 0x6a, 0x03, 0x3d, 0x93,
	0x66, 0x5b, 0x74, 0x6a, 0x45, 0x7d, 0x69, 0xfa, 0x9c, 0x5e, 0xa3, 0xb1, 0xe2, 0xff, 0xb9, 0x0f, 0xe1, 0x08, 0xf9, 0xd2, 0xcc, 0x60, 0xd6, 0xac,
	0x4f, 0x74, 0x9c, 0xa9, 0x1e, 0x6e, 0x15, 0xd8, 0x70, 0x34, 0xfe, 0xa8, 0xa8, 0xc5, 0xa9, 0x57, 0x37, 0x9b, 0x55, 0x1c, 0x02, 0xb5, 0x45, 0xad,
	0x43, 0x63, 0x4d, 0x89, 0x8a, 0x3b, 0xa8, 0x03, 0x70, 0x40, 0x8b, 0xb5, 0x9c, 0x04, 0x39, 0xee, 0x27, 0xec, 0x25, 0xd5, 0xab, 0xea, 0x12, 0xee,
	0x63, 0x0b, 0x78, 0x84, 0xb8, 0x48, 0x4b, 0xb5, 0xc3, 0x08, 0x42, 0x60, 0x12, 0x44, 0x9e, 0xf9, 0xa1, 0x4b, 0x46, 0x1b, 0xb2, 0x9e, 0x8f, 0x61,
	0x02, 0xb9, 0x69, 0xb9, 0x38, 0xd1, 0xaf, 0xb5, 0xac, 0xa6, 0xfc, 0x0b, 0x7e, 0x9e, 0x36, 0xc8, 0xb6, 0x4a, 0x65, 0x41, 0x8d, 0x14, 0x00, 0xe1,
	0x5f, 0xad, 0xbd, 0x9e, 0x74, 0xd2, 0x6c, 0xa6, 0xf9, 0xa9, 0x3c, 0x25, 0x9e, 0x14, 0x12, 0x77, 0xb4, 0x01, 0x0a, 0x4b, 0x6f, 0x4f, 0x81, 0xac,
	0xf6, 0x1e, 0x24, 0x48, 0x0c, 0xf8, 0x22, 0x28, 0x11, 0xf8, 0xe4, 0xcd, 0xde, 0x4b, 0xf3, 0x40, 0x6f, 0x5c, 0x05, 0xf6, 0x46, 0xbc, 0x7f, 0xa8,
	0x16, 0x6c, 0x86, 0x7f, 0xe2, 0xb4, 0xd7, 0xe6, 0xd1, 0xc6, 0x22, 0x91, 0xb4, 0x33, 0x61, 0x44, 0x78, 0x63, 0x09, 0x10, 0x64, 0xc0, 0xb1, 0xaa,
	0xbf, 0x24, 0xd0, 0x6c, 0x57, 0xaa, 0x98, 0x74, 0x94, 0x56, 0xf8, 0x7d, 0xd9, 0x0e, 0x04, 0x96, 0xb6, 0xd3, 0xd0, 0xb7, 0x08, 0xdb, 0xd5, 0x40,
	0xf9, 0x06, 0xb3, 0x94, 0x21, 0xf8, 0x7f, 0x3c, 0x01, 0xb6, 0x82, 0x15, 0xb3, 0x2b, 0xe3, 0x17, 0x56, 0xeb, 0x48, 0x55, 0xb5, 0xda, 0x12, 0x5f,
	0x4c, 0x15, 0x2c, 0xec, 0x2e, 0x36, 0x05, 0x3b, 0x35, 0x4c, 0x44, 0x40, 0xf5, 0x31, 0xaa, 0x30, 0xaa, 0xee, 0x1d, 0x7e, 0x08, 0x5b, 0x69, 0xde,
	0x46, 0x3b, 0x68, 0x02, 0x0e, 0xd3, 0x2f, 0x4c, 0x6d, 0x95, 0xe8, 0x31, 0x43, 0xc2, 0xc4, 0x1d, 0xd6, 0x67, 0x3f, 0x34, 0x71, 0x88, 0xc3, 0x63,
	0xa5, 0x2c, 0x5a, 0xfa, 0xb9, 0xc1, 0x20, 0xc3, 0x87, 0x34, 0x53, 0x70, 0x14, 0x6a, 0xbf, 0x72, 0x02, 0x14, 0x25, 0x2d, 0xe0, 0x9b, 0xe2, 0xa9,
	0xb8, 0x74, 0x35, 0x6c, 0x60, 0xe0, 0xd0, 0x41, 0xa5, 0xa6, 0xad, 0xad, 0x8c, 0x45, 0xbc, 0xdb, 0x84, 0xd1, 0xc0, 0xb9, 0x83, 0x5e, 0x9b, 0x5a,
	0x41, 0x43, 0x34, 0x3c, 0xfd, 0x7e, 0x88, 0x63, 0x18, 0x16, 0xfe, 0x69, 0x72, 0x49, 0xd6, 0x94, 0xf2, 0xa6, 0x5e, 0x06, 0x33, 0xb1, 0x87, 0xab,
	0x84, 0x53, 0xa6, 0x8c, 0xed, 0x63, 0xee, 0xea, 0xf6, 0x4c, 0x8a, 0xef, 0x96, 0x4c, 0x0e, 0x80, 0x0d, 0x61, 0x30, 0x70, 0xe1, 0x67, 0x10, 0x14,
	0x64, 0xf6, 0x37, 0x7a, 0x70, 0x1e, 0x64, 0xc8, 0x9e, 0x1e, 0x70, 0xaa, 0xec, 0x2d, 0x01, 0x14, 0x3d, 0xd6, 0xee, 0xf8, 0xcf, 0xce, 0xc6, 0x74,
	0x61, 0x68, 0xa7, 0x8f, 0x88, 0xe6, 0x52, 0x4f, 0xdd, 0x2b, 0x0f, 0xd2, 0x5e, 0xbc, 0xf9, 0x13, 0xe2, 0x54, 0x92, 0x03, 0xb7, 0x92, 0xa9, 0x4f,
	0xb9, 0xfc, 0xc2, 0x84, 0xe3, 0x61, 0xa2, 0x2d, 0x91, 0x7a, 0x97, 0xa0, 0xbc, 0x7d, 0x6a, 0x95, 0x25, 0x41, 0x0e, 0x7e, 0x78, 0x3e, 0xa3, 0x11,
	0xaf, 0xe1, 0xcc, 0xa4, 0xf0, 0x18, 0xed, 0x20, 0x6c, 0x1a, 0x3d, 0xb0, 0x9b, 0x42, 0x6a, 0xab, 0xaf, 0x9e, 0x98, 0xbe, 0xe1, 0xeb, 0x95, 0xc9,
	0x5a, 0xa9, 0xf6, 0xd1, 0xa6, 0xd0, 0x2c, 0x7b, 0xba, 0x0c, 0x8c, 0x26, 0x94, 0xa8, 0xd4, 0xbc, 0xea, 0xa1, 0xd9, 0x77, 0x06, 0x39, 0xa0, 0x84,
	0x81, 0xe8, 0x50, 0x33, 0x9d, 0x6a, 0x35, 0xf5, 0x90, 0xd3, 0x10, 0xfa, 0x3c, 0xe5, 0xe8, 0xb4, 0xd9, 0xae, 0xc8, 0xcf, 0x6e, 0x9e, 0x53, 0xb8,
	0x26, 0x09, 0xff, 0x36, 0xc5, 0xfd, 0x88, 0x55, 0xaa, 0xba, 0x3e, 0xd5, 0xc1, 0x16, 0x0c, 0x95, 0x9e, 0xcf, 0x3f, 0xbc, 0x36, 0x19, 0x26, 0x98,
	0x16, 0x44, 0x7b, 0x4d, 0x75, 0x81, 0x4b, 0x6e, 0xf2, 0x91, 0xcb, 0x62, 0x2c, 0xe2, 0x9b, 0xee, 0x97, 0x66, 0xe6, 0x15, 0xb4, 0x5a, 0xcf, 0x0a,
	0xc8, 0x5d, 0xf9, 0x39, 0x2a, 0xf6, 0x41, 0x83, 0x0f, 0x31, 0x75, 0x91, 0x5a, 0xf2, 0x0d, 0xf2, 0x3d, 0x72, 0x6e, 0x65, 0xdc, 0x8d, 0xaf, 0x76,
	0xbf, 0xe2, 0x52, 0x82, 0x28, 0x65, 0x8c, 0xa9, 0x93, 0x4c, 0x4c, 0xce, 0xb6, 0x76, 0xa6, 0x93, 0x32, 0x3a, 0xa1, 0xeb, 0x44, 0x1b, 0xc9, 0x5b,
	0x28, 0x30, 0xb9, 0x94, 0x51, 0xa8, 0xa4, 0x04, 0x8b, 0x64, 0x66, 0x7d, 0x3f, 0xd2, 0x14, 0x9a, 0x2a, 0x6d, 0xf7, 0x44, 0x9f, 0x4b, 0x02, 0x56,
	0xa2, 0xe8, 0x64, 0xe9, 0x66, 0xa1, 0xc1, 0x30, 0xdf, 0x67, 0x5f, 0xca, 0x58, 0xa8, 0x14, 0xee, 0x41, 0xa5, 0x1d, 0xed, 0x11, 0xf7, 0xd0, 0x36,
	0xa9, 0x06, 0xb7, 0x1e, 0x7d, 0x5b, 0x7a, 0x43, 0x4c, 0x3c, 0x02, 0x01, 0xa5, 0xd2, 0x1a, 0xc9, 0x4b, 0x43, 0x69, 0xcb, 0x62, 0x6d, 0x56, 0x73,
	0x8b, 0x98, 0x5c, 0x16, 0x05, 0x25, 0x9e, 0xb4, 0x1b, 0x1d, 0x80, 0xb0, 0xf5, 0x39, 0x9b, 0x32, 0xd4, 0xd5, 0x69, 0xfa, 0x1e, 0xfe, 0x19, 0x91,
	0x44, 0x3e, 0x85, 0xfb, 0xd1, 0x55, 0x33, 0xd4, 0x4f, 0xf0, 0x23, 0xe7, 0x3a, 0x9a, 0xb2, 0x72, 0x89, 0x1c, 0x6d, 0xd2, 0xed, 0x09, 0xba, 0x5b,
	0x5e, 0xb9, 0x35, 0x17, 0x39, 0xdd, 0x16, 0xc8, 0x45, 0xc3, 0xf9, 0x31, 0x73, 0xb6, 0xb5, 0xc9, 0xb8, 0xe6, 0xbf, 0x58, 0x40, 0xa0, 0x6c, 0x18,
	0xfa, 0x6e, 0x95, 0x02, 0xea, 0x6c, 0xbd, 0xe2, 0xa4, 0xa7, 0x49, 0x20, 0xb2, 0xea, 0x22, 0x20, 0x0b, 0x12, 0xd4, 0x3d, 0x7d, 0x51, 0xf4, 0x3e,
	0x02, 0x40, 0xa2, 0xcf, 0xbf, 0x4e, 0x9e, 0x55, 0x1b, 0x85, 0xae, 0x0e, 0x4b, 0xa3, 0x57, 0x2a, 0x92, 0xd5, 0xf7, 0x75, 0x52, 0x23, 0x63, 0x4a,
	0x55, 0x3d, 0x53, 0x7a, 0x51, 0xe9, 0x21, 0x16, 0x35, 0x7a, 0x8e, 0xc8, 0xfe, 0xc4, 0x27, 0xdd, 0x03, 0xbe, 0x49, 0x2d, 0xc3, 0x40, 0x66, 0x5c,
	0x35, 0x8f, 0x6e, 0x9d, 0x43, 0xe9, 0x3d, 0x09, 0x05, 0xe5, 0x6b, 0x81, 0x0d, 0x63, 0x66, 0xea, 0x6a, 0x3d, 0x35, 0x2d, 0xe5, 0xe3, 0x04, 0xa4,
	0xde, 0xa1, 0xfb, 0x99, 0x18, 0xd6, 0xcd, 0xbb, 0xed, 0x36, 0xec, 0xd6, 0x2d, 0xf5, 0x07, 0x25, 0x23, 0xbb, 0x0e
};
static std::string Plain()
{
	static const char alphabet[] = "aaaaaaaabbbbcccdde \r\n0127";
	uint32_t x = 12345;
	std::string out;
	for(int i = 0; i < 3000; ++i)
	{
		x = (x * 1103515245u + 12345u) & 0x7fffffffu;
		out += alphabet[(x >> 16) % (sizeof(alphabet) - 1)];
	}
	return out;
}
template<size_t N> static std::string Bytes(const unsigned char (&data)[N]) { return std::string(reinterpret_cast<const char *>(data), N); }

static void Put32(std::string &out, uint32_t v) { for(int i = 0; i < 4; ++i) out += static_cast<char>((v >> (8 * i)) & 0xff); }
static uint32_t At32(const std::string &s, size_t at) { return U32(reinterpret_cast<const unsigned char *>(s.data()) + at); }

static const char *const kBZ2_MINIGUN =
	"[OrdnanceClass]\r\nclassLabel = \"bullet\"\r\nxplGround = \"xbulgnd\"\r\nxplVehicle = \"xbulcar\"\r\nrenderName = \"minigun_a.render\"\r\nshotSpeed = 300.0\r\n"
	"damageValue(N) = 15\r\n\r\n[Render]\r\nrenderBase = \"draw_trail\"\r\ntextureBlend = \"one one modulate\"\r\ntextureName = \"trail.tga\"\r\n"
	"startColor = \"0 127 255 255\"\r\nfinishColor = \"0 0 255 0\"\r\nstartRadius = 0.02\r\nfinishRadius = 0.05\r\nsegmentTime = 0.09\r\n";
static const char *const kGAME_MINIGUN =
	"[OrdnanceClass]\r\nclassLabel = \"bullet\"\r\nxplGround = \"xbulgnd\"\r\nxplVehicle = \"xbulcar\"\r\nrenderName = \"minigun_a.render\"\r\nshotSpeed = 333.0\r\n"
	"damageValue(N) = 99 // the game's\r\n\r\n[Render]\r\nrenderBase = \"draw_multi\"\r\nrenderCount = 2\r\nrenderName1 = \"minigun_a.BulletTrail\"\r\n"
	"renderName2 = \"minigun_a.SmokeyTrail\"\r\n\r\n[BulletTrail]\r\nrenderBase = \"draw_tracer\"\r\ntextureName = \"spark2.tga\"\r\n\r\n"
	"[SmokeyTrail]\r\nrenderBase = \"draw_trail\"\r\n";
static const char *const kBZ2_XBULCAR =
	"[ExplosionClass]\r\nclassLabel = \"explosion\"\r\nparticleTypes = 2\r\nparticleClass1 = \"xbulcar.core\"\r\nparticleClass2 = \"xbulgnd.light\"\r\n"
	"particleCount1 = 1\r\nparticleCount2 = 1\r\nparticleVeloc1 = \"0.0 0.0 0.0\"\r\nexplSound = \"bz2.wav\"\r\n\r\n"
	"[Core]\r\nsimulateBase = \"sim_null\"\r\nrenderBase = \"draw_twirl\"\r\ntextureName = \"bulhit.tga\"\r\nstartRadius = 0.05\r\n";
static const char *const kGAME_XBULCAR =
	"[ExplosionClass]\r\nclassLabel = \"explosion\"\r\nexplSound = \"wmgr1.wav\"\r\nparticleTypes = 3\r\nparticleClass1 = \"xbulgnd.ShardSprite\"\r\n"
	"particleCount1 = 1\r\nparticleInherit1 = \"1.0 1.0 1.0\"\r\nparticleclass3 = \"xbulcar.core\"\r\ndamageRadius = 0.0\r\n\r\n"
	"[Core]\r\nsimulateBase = \"sim_smoke\"\r\nrenderBase = \"draw_twirl\"\r\ntextureName = \"bulhit.tga\"\r\n";
static const char *const kBZ2_XBULGND =
	"[ExplosionClass]\r\nparticleTypes = 1\r\nparticleClass1 = \"xbulgnd.light\"\r\n\r\n[Light]\r\nsimulateBase = \"sim_null\"\r\nrenderBase = \"draw_light\"\r\n"
	"startRadius = 20.0\r\nflare = \"xbulgnd.flare\"\r\nrenderName = \"xbulgnd.flare\"\r\n\r\n[Flare]\r\nrenderBase = \"draw_sprite\"\r\ntextureName = \"flare.tga\"\r\n";

int main()
{
	try
	{
		// zlib: stored, fixed, dynamic; damaged streams refused.
		const std::string shortPlain = "BZ2 minigun: 0 127 255 255, 0 127 255 255.";
		std::string out;
		Check(Inflate(Bytes(kSTORED), shortPlain.size(), out) && out == shortPlain, "stored block");
		Check(Inflate(Bytes(kFIXED), shortPlain.size(), out) && out == shortPlain, "fixed block");
		Check(Inflate(Bytes(kDYNAMIC), 3000, out) && out == Plain(), "dynamic block");
		std::string damaged = Bytes(kDYNAMIC);
		damaged[damaged.size() - 1] ^= 1;
		Check(!Inflate(damaged, 3000, out), "a wrong checksum is refused");
		damaged = Bytes(kDYNAMIC);
		damaged[40] ^= 0x55;
		Check(!Inflate(damaged, 3000, out) || out != Plain(), "a damaged body is not taken for the plain text");
		Check(!Inflate(Bytes(kDYNAMIC).substr(0, 600), 3000, out), "a cut stream is refused");
		Check(!Inflate(Bytes(kDYNAMIC), 2999, out), "a size other than the stream's is refused");
		Check(!Inflate(std::string("\x78\xdb\x00\x00\x00\x00", 6), 1, out), "a bad zlib header is refused");

		// A pak: header, table, a stored and a packed file.
		std::string pak = "DOCP";
		Put32(pak, 2); Put32(pak, 1); Put32(pak, 0); Put32(pak, 2); Put32(pak, 0);
		const uint32_t first = static_cast<uint32_t>(pak.size());
		pak += shortPlain;
		const uint32_t second = static_cast<uint32_t>(pak.size());
		pak += Bytes(kDYNAMIC);
		const uint32_t table = static_cast<uint32_t>(pak.size());
		auto entry = [&pak](const std::string &name, uint32_t offset, uint32_t stored, uint32_t size) {
			Put32(pak, 0); pak += static_cast<char>(name.size()); pak += name; Put32(pak, offset); Put32(pak, stored); Put32(pak, size);
		};
		entry("Trail.TGA", first, static_cast<uint32_t>(shortPlain.size()), static_cast<uint32_t>(shortPlain.size()));
		entry("minigun_a.odf", second, static_cast<uint32_t>(sizeof(kDYNAMIC)), 3000);
		pak.replace(20, 4, std::string(reinterpret_cast<const char *>(&table), 4));
		uint32_t files = 0, at = 0;
		Check(PakHeader(pak.substr(0, 24), files, at) && files == 2 && at == table, "the pak's header");
		std::vector<PakEntry> entries;
		Check(PakTable(pak.substr(at), files, pak.size(), entries) && entries.size() == 2 && entries[0].name == "Trail.TGA", "the pak's table");
		std::string file;
		Check(Unpack(entries[0], pak.substr(entries[0].offset, entries[0].stored), file) && file == shortPlain, "a stored entry");
		Check(Unpack(entries[1], pak.substr(entries[1].offset, entries[1].stored), file) && file == Plain(), "a packed entry");
		std::string badPak = pak;
		badPak[4] = 3;
		Check(!PakHeader(badPak.substr(0, 24), files, at), "another pak version is refused");
		Check(!PakTable(pak.substr(at, 30), 2, pak.size(), entries), "a cut table is refused");
		Check(!PakTable(pak.substr(at), files, 100, entries), "an entry past the pak's end is refused");

		// TGA: true colour from the bottom row up, alpha from the brightest channel.
		std::string tga(18, '\0');
		tga[2] = 2; tga[12] = 2; tga[14] = 2; tga[16] = 24;
		const unsigned char pixels[] = { 10, 20, 30, 0, 0, 200, /* bottom: BGR */ 255, 0, 0, 5, 5, 5 /* top */ };
		tga.append(reinterpret_cast<const char *>(pixels), sizeof(pixels));
		Image image;
		Check(DecodeTga(tga, image) && image.width == 2 && image.height == 2 && !image.alpha, "a 24-bit TGA");
		Check(image.rgba[0] == 0 && image.rgba[1] == 0 && image.rgba[2] == 255 && image.rgba[3] == 255, "its top row first, RGB order, alpha the brightest");
		Check(image.rgba[8] == 30 && image.rgba[9] == 20 && image.rgba[10] == 10 && image.rgba[11] == 30, "its bottom row last");
		// Run length, 32 bits, top first.
		std::string rle(18, '\0');
		rle[2] = 10; rle[12] = 3; rle[14] = 1; rle[16] = 32; rle[17] = 0x28;
		const unsigned char runs[] = { 0x81, 1, 2, 3, 128, 0x00, 9, 8, 7, 6 };
		rle.append(reinterpret_cast<const char *>(runs), sizeof(runs));
		Check(DecodeTga(rle, image) && image.alpha && image.rgba[0] == 3 && image.rgba[3] == 128 && image.rgba[4] == 3 && image.rgba[8] == 7 && image.rgba[11] == 6, "a run-length 32-bit TGA");
		Check(!DecodeTga(rle.substr(0, rle.size() - 2), image), "a cut TGA is refused");
		Check(!DecodeTga(std::string(17, '\0'), image), "a header alone is refused");

		// DDS: R8G8B8A8 sRGB under a DX10 header, every mip.
		Image wide;
		wide.width = 4; wide.height = 2;
		wide.rgba.assign(4 * 2 * 4, 255);
		for(int i = 0; i < 8; ++i) wide.rgba[i * 4] = static_cast<unsigned char>(i & 1 ? 0 : 255); // red stripes
		const std::string dds = Dds(wide);
		Check(dds.compare(0, 4, "DDS ") == 0 && At32(dds, 4) == 124 && At32(dds, 12) == 2 && At32(dds, 16) == 4 && At32(dds, 28) == 3, "the DDS header: size and three mips");
		Check(At32(dds, 84) == 0x30315844 && At32(dds, 128) == 29 && At32(dds, 132) == 3 && At32(dds, 140) == 1, "DX10, R8G8B8A8_UNORM_SRGB, 2D");
		Check(dds.size() == 148 + 32 + 8 + 4, "the DDS's bytes: header and 4x2, 2x1, 1x1");
		const unsigned char half = static_cast<unsigned char>(dds[148 + 32]);
		Check(half == ToSrgb(0.5f) && half > 180, "a mip halves in linear light (sRGB 188, not 128)");

		// The projection: BZ2's render, the game's numbers; sections of other
		// files under names of their own; BZ2's textures under VRV's names.
		std::map<std::string, std::string> bz2Files = {
			{ "minigun_a.odf", kBZ2_MINIGUN }, { "xbulcar.odf", kBZ2_XBULCAR }, { "xbulgnd.odf", kBZ2_XBULGND },
			{ "trail.tga", "t" }, { "bulhit.tga", "b" }, { "flare.tga", "f" } };
		const Read bz2 = [&bz2Files](const std::string &name) { const auto f = bz2Files.find(vrv::runtime::Lower(name)); return f == bz2Files.end() ? std::string() : f->second; };
		const std::set<std::string> made = { "trail.tga", "bulhit.tga", "flare.tga" };
		const std::string minigun = ProjectFile("minigun_a.odf", kGAME_MINIGUN, bz2, made);
		const Odf m = ParseOdf(minigun);
		Check(minigun.compare(0, strlen(kMARK), kMARK) == 0, "the projected file is marked");
		Check(Get(m, "ordnanceclass", "rendername") == "\"minigun_a.vrvbz2_bold\"", "a thin BZ2 bullet draws bold");
		Check(Get(m, "vrvbz2_bold", "renderbase") == "\"draw_multi\"" && Get(m, "vrvbz2_bold", "rendername3") == "\"minigun_a.render\"", "over its BZ2 section");
		Check(Get(m, "vrvbz2_bold_glow", "renderbase") == "\"draw_tracer\"" && Get(m, "vrvbz2_bold_glow", "startcolor") == "\"0 127 255 255\"" && Get(m, "vrvbz2_bold_glow", "startradius") == "0.4", "a tracer of the trail's colour, 0.4 m");
		Check(Get(m, "vrvbz2_bold_core", "startcolor") == "\"153 204 255 255\"" && Get(m, "vrvbz2_bold_core", "texturename") == "\"spark2.tga\"", "with a pale core, in the game's texture");
		Check(Get(m, "render", "renderbase") == "\"draw_trail\"" && Get(m, "render", "startcolor") == "\"0 127 255 255\"", "the section is BZ2's: a blue trail");
		Check(Get(m, "render", "texturename") == "\"vrvbz2_trail.tga\"", "with BZ2's texture under VRV's name");
		Check(Get(m, "ordnanceclass", "shotspeed") == "333.0" && Get(m, "ordnanceclass", "damagevalue(n)").empty() && minigun.find("damageValue(N) = 99") != minigun.npos, "speed and damage stay the game's");
		Check(ProjectFile("minigun_a.odf", minigun, bz2, made) == minigun, "a projected file is left as it is");
		Check(ProjectFile("minigun_a.odf", kGAME_MINIGUN, bz2) .find("\"trail.tga\"") != std::string::npos, "without VRV's texture BZ2's section keeps the name");
		Check(ProjectFile("cannon_x.odf", "[OrdnanceClass]\r\nrenderName = \"cannon_x.render\"\r\n", bz2, made) == "[OrdnanceClass]\r\nrenderName = \"cannon_x.render\"\r\n", "a file BZ2 lacks stays the game's");

		// Wide, or not a bullet: as BZ2 drew it.
		bz2Files["plasma_a.odf"] = "[OrdnanceClass]\r\nclassLabel = \"bullet\"\r\nrenderName = \"plasma_a.render\"\r\n\r\n[Render]\r\nrenderBase = \"draw_multi\"\r\n"
			"renderName1 = \"plasma_a.light\"\r\nrenderName2 = \"plasma_a.trail\"\r\n\r\n[Light]\r\nrenderBase = \"draw_light\"\r\nstartRadius = 25.0\r\n\r\n"
			"[Trail]\r\nrenderBase = \"draw_twirl_trail\"\r\nstartColor = \"255 255 80 255\"\r\nstartRadius = 0.5\r\nfinishRadius = 0.3\r\n";
		bz2Files["leader_c.odf"] = "[OrdnanceClass]\r\nclassLabel = \"targeting\"\r\nrenderName = \"leader_c.render\"\r\n\r\n[Render]\r\nrenderBase = \"draw_trail\"\r\n"
			"startColor = \"255 255 0 128\"\r\nstartRadius = 0.1\r\n";
		const std::string gamePlain = "[OrdnanceClass]\r\nrenderName = \"x.render\"\r\n";
		Check(Get(ParseOdf(ProjectFile("plasma_a.odf", gamePlain, bz2)), "ordnanceclass", "rendername") == "\"plasma_a.render\"", "a wide trail stays BZ2's alone");
		Check(Get(ParseOdf(ProjectFile("leader_c.odf", gamePlain, bz2)), "ordnanceclass", "rendername") == "\"leader_c.render\"", "only bullets drawn bold");
		int rgba[4];
		Check(Colour("0 127 255", rgba) && rgba[3] == 255 && Colour("300 -4 9 7", rgba) && rgba[0] == 255 && rgba[1] == 0 && rgba[3] == 7 && !Colour("12 x", rgba), "colours read");

		const std::string hit = ProjectFile("xbulcar.odf", kGAME_XBULCAR, bz2, made);
		const Odf h = ParseOdf(hit);
		Check(Get(h, "explosionclass", "particletypes") == "2" && Get(h, "explosionclass", "particleclass1") == "\"xbulcar.core\"", "BZ2's particles");
		Check(Get(h, "explosionclass", "particleclass2") == "\"xbulcar.vrvbz2_xbulgnd_light\"" && Has(h, "vrvbz2_xbulgnd_light"), "another file's section copied under a name of its own");
		Check(Get(h, "vrvbz2_xbulgnd_light", "rendername") == "\"xbulcar.vrvbz2_xbulgnd_flare\"" && Get(h, "vrvbz2_xbulgnd_flare", "texturename") == "\"vrvbz2_flare.tga\"", "what that section names, copied in turn");
		Check(Get(h, "vrvbz2_xbulgnd_light", "flare") == "\"xbulgnd.flare\"", "a key that is no reference is copied as it is");
		Check(Get(h, "explosionclass", "particleinherit1").empty() && Get(h, "explosionclass", "particleclass3").empty(), "the game's particle keys gone");
		Check(Get(h, "explosionclass", "explsound") == "\"wmgr1.wav\"" && Get(h, "explosionclass", "damageradius") == "0.0", "sound and damage stay the game's");
		Check(Get(h, "core", "simulatebase") == "\"sim_null\"" && Get(h, "core", "texturename") == "\"vrvbz2_bulhit.tga\"", "the file's own section is BZ2's");
		int cores = 0;
		for(const auto &part : h.parts) cores += part.name == "core";
		Check(cores == 1, "the game's section of that name replaced, not doubled");

		const std::vector<std::string> names = { "minigun_a.odf", "xbulcar.odf", "ivtank.odf" };
		const auto effectFiles = EffectFiles(names, bz2);
		Check(effectFiles == std::set<std::string>({ "minigun_a", "xbulcar", "xbulgnd" }), "the effect files, with the files their sections name");
		Check(Textures(effectFiles, bz2) == made, "the textures they draw with");
		Check(DdsName(OwnTexture("blast.tga")) == "vrvbz2_blast.dds", "the texture's file");

		// ---------------------------------------------------------------------
		// P1-03 (Audit VI): Unified BZ2 Classic effective source dependency
		// resolver & projection-cache invalidation tests (all 7+ cases).
		// ---------------------------------------------------------------------
		namespace fs = std::filesystem;
		const fs::path tmpRoot = fs::temp_directory_path() / ("VRV-bz2src-p103-" + std::to_string(vrv::projcache::detail::CurrentPid()));
		std::error_code ec;
		fs::remove_all(tmpRoot, ec);
		const fs::path profileDir = tmpRoot / L"Profile";
		const fs::path runtimeDir = tmpRoot / L"Runtime";
		const fs::path cand0 = tmpRoot / L"Cand0";
		const fs::path cand1 = tmpRoot / L"Cand1";
		const fs::path cfgDirA = tmpRoot / L"CfgA";
		const fs::path cfgDirB = tmpRoot / L"CfgB";
		const fs::path looseDir = tmpRoot / L"LooseInstall";
		fs::create_directories(profileDir, ec);
		fs::create_directories(runtimeDir, ec);

		auto writeBytes = [](const fs::path &p, const std::string &data) -> bool {
			std::error_code wec;
			fs::create_directories(p.parent_path(), wec);
			std::ofstream o(p, std::ios::binary | std::ios::trunc);
			return static_cast<bool>(o.write(data.data(), static_cast<std::streamsize>(data.size())));
		};
		auto makePakBytes = [](const std::vector<std::pair<std::string, std::string>> &items) -> std::string {
			std::string blob = "DOCP";
			Put32(blob, 2); Put32(blob, 1); Put32(blob, 0); Put32(blob, static_cast<uint32_t>(items.size())); Put32(blob, 0);
			std::vector<uint32_t> offsets;
			for(const auto &it : items) {
				offsets.push_back(static_cast<uint32_t>(blob.size()));
				blob += it.second;
			}
			const uint32_t tableOff = static_cast<uint32_t>(blob.size());
			for(size_t i = 0; i < items.size(); ++i) {
				Put32(blob, 0);
				blob += static_cast<char>(items[i].first.size());
				blob += items[i].first;
				Put32(blob, offsets[i]);
				Put32(blob, static_cast<uint32_t>(items[i].second.size()));
				Put32(blob, static_cast<uint32_t>(items[i].second.size()));
			}
			blob.replace(20, 4, std::string(reinterpret_cast<const char *>(&tableOff), 4));
			return blob;
		};
		auto buildExtDeps = [](const SourceDependencyEvidence &ev) -> std::vector<vrv::projcache::ExtDep> {
			std::vector<vrv::projcache::ExtDep> outDeps;
			std::set<std::string> seen;
			auto addPath = [&](const fs::path &p) {
				const std::string key = p.u8string();
				if(!seen.insert(key).second) return;
				std::uint64_t sz = 0;
				std::string sha;
				const auto st = vrv::projcache::detail::StreamHashFile(p, sz, sha);
				if(st == vrv::projcache::detail::FileHashStatus::NotFound) outDeps.push_back({ key, false, 0, "" });
				else if(st == vrv::projcache::detail::FileHashStatus::Ok) outDeps.push_back({ key, true, sz, sha });
			};
			for(const auto &p : ev.trackedCandidatePaks) addPath(p);
			for(const auto &p : ev.consumedLooseFiles) addPath(p);
			return outDeps;
		};

		const std::string pakDataV1 = makePakBytes({ { "minigun_a.odf", kBZ2_MINIGUN } });
		const std::string pakDataV2 = makePakBytes({ { "minigun_a.odf", std::string(kBZ2_MINIGUN).replace(std::string(kBZ2_MINIGUN).find("300.0"), 5, "301.0") } });
		Check(pakDataV1.size() == pakDataV2.size(), "P1-03: V1 and V2 PAKs have identical byte size");
		const std::string pakPatch = makePakBytes({ { "xbulcar.odf", kBZ2_XBULCAR } });
		const std::map<std::string, std::string> dummyOut{ { "minigun_a.odf", "projected\n" } };

		// Case 1: No BZ2 installation initially, then one appears
		{
			Source src; SourceDependencyEvidence ev;
			Check(!ResolveSource(profileDir, { cand0, cand1 }, src, ev), "P1-03: initially no BZ2 installation");
			Check(ev.coverageComplete && !ev.found && ev.candidatesChecked.size() == 2, "P1-03: missing state has complete coverage");
			const std::string keyMissing = "p103|" + ev.selectionKey;
			auto pub = vrv::projcache::Publish(runtimeDir, keyMissing, dummyOut, {}, {}, {}, false, {}, buildExtDeps(ev));
			Check(pub.ok, "P1-03: publish cache for missing-BZ2 state");
			pub.lease.Release();
			Check(vrv::projcache::TryLoad(runtimeDir, keyMissing).hit, "P1-03: warm hit while BZ2 still absent");

			// Now cand1 appears as a valid installation!
			Check(writeBytes(cand1 / L"data.pak", pakDataV1), "P1-03: create valid cand1/data.pak");
			Source src2; SourceDependencyEvidence ev2;
			Check(ResolveSource(profileDir, { cand0, cand1 }, src2, ev2), "P1-03: newly appearing cand1 detected");
			Check(ev2.found && ev2.selectedPriority == 1 && ev2.selectedFolder == cand1, "P1-03: selected cand1 at priority 1");
			Check(ev2.selectionKey != ev.selectionKey, "P1-03: selectionKey changes when installation appears");
			Check(!vrv::projcache::TryLoad(runtimeDir, "p103|" + ev2.selectionKey).hit, "P1-03: cache invalidated when BZ2 appears");
		}

		// Case 2: First existing folder is invalid (empty), second is valid; then first becomes valid!
		{
			fs::create_directories(cand0, ec); // exists, but empty/invalid!
			SourceDependencyEvidence ev;
			{
				Source src;
				Check(ResolveSource(profileDir, { cand0, cand1 }, src, ev), "P1-03: skips invalid existing cand0, selects valid cand1");
			}
			Check(ev.coverageComplete && ev.selectedPriority == 1 && ev.selectedFolder == cand1, "P1-03: cand1 selected over invalid cand0");
			Check(ev.consumedPaks.size() == 1 && ev.consumedPaks[0] == (cand1 / L"data.pak"), "P1-03: records consumed data.pak");
			Check(ev.negativePaks.size() >= 2, "P1-03: records negative PAK dependencies (smtex/patch13)");
			const std::string keyCand1 = "p103_c2|" + ev.selectionKey;
			auto pub = vrv::projcache::Publish(runtimeDir, keyCand1, dummyOut, {}, {}, {}, false, {}, buildExtDeps(ev));
			Check(pub.ok, "P1-03: publish cache for cand1");
			pub.lease.Release();
			Check(vrv::projcache::TryLoad(runtimeDir, keyCand1).hit, "P1-03: warm hit on cand1");

			// Case 2b: Missing PAK (patch13.pak) becomes available in cand1 -> invalidates!
			Check(writeBytes(cand1 / L"patch13.pak", pakPatch), "P1-03: add missing patch13.pak to cand1");
			Check(!vrv::projcache::TryLoad(runtimeDir, keyCand1).hit, "P1-03: negative PAK turning positive invalidates via ExtDep");
			{
				Source srcPatch; SourceDependencyEvidence evPatch;
				Check(ResolveSource(profileDir, { cand0, cand1 }, srcPatch, evPatch), "P1-03: resolve with patch13.pak");
				Check(evPatch.consumedPaks.size() == 2 && evPatch.selectionKey != ev.selectionKey, "P1-03: selectionKey reflects newly present patch13.pak");
			}
			Check(fs::remove(cand1 / L"patch13.pak", ec), "P1-03: remove patch13.pak after closing Source");

			// Case 2c: PAK replacement (exact same byte size + restored mtime on data.pak) -> invalidates!
			const auto origTime = fs::last_write_time(cand1 / L"data.pak", ec);
			Check(writeBytes(cand1 / L"data.pak", pakDataV2), "P1-03: replace data.pak same size");
			fs::last_write_time(cand1 / L"data.pak", origTime, ec);
			Check(!vrv::projcache::TryLoad(runtimeDir, keyCand1).hit, "P1-03: same-size PAK replacement with restored mtime invalidates cache");
			Check(writeBytes(cand1 / L"data.pak", pakDataV1), "P1-03: restore data.pak");
			Check(vrv::projcache::TryLoad(runtimeDir, keyCand1).hit, "P1-03: restored data.pak hits again");

			// Case 2d: Newly appearing higher-priority installation in cand0 -> invalidates!
			Check(writeBytes(cand0 / L"data.pak", pakDataV1), "P1-03: populate higher-priority cand0");
			{
				Source src0; SourceDependencyEvidence ev0;
				Check(ResolveSource(profileDir, { cand0, cand1 }, src0, ev0), "P1-03: higher-priority cand0 wins");
				Check(ev0.selectedPriority == 0 && ev0.selectedFolder == cand0, "P1-03: cand0 selected at priority 0");
				Check(ev0.selectionKey != ev.selectionKey, "P1-03: higher-priority cand0 changes selectionKey");
			}
			Check(!vrv::projcache::TryLoad(runtimeDir, keyCand1).hit, "P1-03: higher-priority cand0/data.pak also invalidates old ExtDep");
		}

		// Case 3: Corrupt PAK in cand0 falls back to valid cand1; fixing corrupt PAK invalidates!
		{
			Check(writeBytes(cand0 / L"data.pak", "NOT_A_VALID_BZ2_PAK_HEADER_1234567890"), "P1-03: write corrupt data.pak in cand0");
			Source src; SourceDependencyEvidence ev;
			Check(ResolveSource(profileDir, { cand0, cand1 }, src, ev), "P1-03: corrupt cand0/data.pak falls back to valid cand1");
			Check(ev.coverageComplete && ev.selectedPriority == 1 && ev.selectedFolder == cand1, "P1-03: selected cand1 when cand0 pak corrupt");
			Check(ev.candidatesChecked.size() == 2 && ev.candidatesChecked[0].paks[1].corrupt, "P1-03: corrupt PAK recorded in candidate evidence");
			const std::string keyCorrupt = "p103_corrupt|" + ev.selectionKey;
			auto pub = vrv::projcache::Publish(runtimeDir, keyCorrupt, dummyOut, {}, {}, {}, false, {}, buildExtDeps(ev));
			Check(pub.ok, "P1-03: publish with corrupt cand0 fallback");
			pub.lease.Release();
			Check(vrv::projcache::TryLoad(runtimeDir, keyCorrupt).hit, "P1-03: warm hit while cand0 remains corrupt");

			// Replace corrupt cand0/data.pak with valid PAK -> both selectionKey and ExtDep invalidate!
			Check(writeBytes(cand0 / L"data.pak", pakDataV1), "P1-03: repair cand0/data.pak");
			Check(!vrv::projcache::TryLoad(runtimeDir, keyCorrupt).hit, "P1-03: repairing corrupt PAK invalidates warm cache");
		}

		// Case 4: Configured installation via VRV-bz2.txt (and changing configured installation)
		{
			Check(writeBytes(cfgDirA / L"data.pak", pakDataV1), "P1-03: seed cfgDirA");
			Check(writeBytes(cfgDirB / L"data.pak", pakDataV2), "P1-03: seed cfgDirB");
			Check(writeBytes(profileDir / L"VRV-bz2.txt", cfgDirA.u8string() + "\n"), "P1-03: point VRV-bz2.txt to cfgDirA");
			Source srcA; SourceDependencyEvidence evA;
			Check(ResolveSource(profileDir, { cand0, cand1 }, srcA, evA), "P1-03: resolve configured cfgDirA");
			Check(evA.explicitConfigured && evA.selectedFolder == cfgDirA && evA.selectedPriority == -1, "P1-03: explicit configured path honored");

			Check(writeBytes(profileDir / L"VRV-bz2.txt", cfgDirB.u8string() + "\n"), "P1-03: switch VRV-bz2.txt to cfgDirB");
			Source srcB; SourceDependencyEvidence evB;
			Check(ResolveSource(profileDir, { cand0, cand1 }, srcB, evB), "P1-03: resolve configured cfgDirB");
			Check(evB.explicitConfigured && evB.selectedFolder == cfgDirB && evB.selectionKey != evA.selectionKey,
			      "P1-03: changing configured installation changes selectionKey");

			// Invalid configured folder MUST NOT fall back to default candidates (preserve exact contract!)
			Check(writeBytes(profileDir / L"VRV-bz2.txt", (tmpRoot / L"NonExistentCfg").u8string() + "\n"), "P1-03: invalid VRV-bz2.txt");
			Source srcBad; SourceDependencyEvidence evBad;
			Check(!ResolveSource(profileDir, { cand0, cand1 }, srcBad, evBad), "P1-03: invalid VRV-bz2.txt does NOT fall back to defaults");
			Check(evBad.explicitConfigured && !evBad.found && evBad.candidatesChecked.size() == 1, "P1-03: invalid explicit config recorded cleanly");
		}

		// Case 5: Loose unpacked installation (consumed loose file edits & new loose files invalidate; symlink/incomplete bypasses!)
		{
			Check(writeBytes(looseDir / L"odf" / L"minigun_a.odf", kBZ2_MINIGUN), "P1-03: seed loose minigun_a.odf");
			Check(writeBytes(profileDir / L"VRV-bz2.txt", looseDir.u8string() + "\n"), "P1-03: point VRV-bz2.txt to looseDir");
			Source srcL; SourceDependencyEvidence evL;
			Check(ResolveSource(profileDir, { cand0, cand1 }, srcL, evL), "P1-03: resolve loose unpacked installation");
			Check(evL.coverageComplete && evL.found && evL.usedLooseFiles && !evL.looseInventoryDigest.empty(),
			      "P1-03: loose unpacked installation establishes full dependency coverage");
			Check(!srcL.Read("minigun_a.odf").empty(), "P1-03: read loose minigun_a.odf");
			Check(srcL.Read("missing_optional.odf").empty(), "P1-03: negative loose lookup");
			FinalizeEvidence(srcL, evL);
			Check(evL.consumedLooseFiles.size() == 1 && evL.negativeLooseLookups.size() == 1,
			      "P1-03: consumed loose files and negative lookups recorded");

			const std::string keyLoose = "p103_loose|" + evL.selectionKey;
			auto pub = vrv::projcache::Publish(runtimeDir, keyLoose, dummyOut, {}, {}, {}, false, {}, buildExtDeps(evL));
			Check(pub.ok, "P1-03: publish cache for loose installation");
			pub.lease.Release();
			Check(vrv::projcache::TryLoad(runtimeDir, keyLoose).hit, "P1-03: warm hit on loose installation");

			// Same-size edit with restored mtime on consumed loose file -> invalidates via ExtDep!
			const fs::path looseMinigun = looseDir / L"odf" / L"minigun_a.odf";
			const auto tLoose = fs::last_write_time(looseMinigun, ec);
			std::string edited = kBZ2_MINIGUN;
			edited.replace(edited.find("300.0"), 5, "301.0");
			Check(writeBytes(looseMinigun, edited), "P1-03: same-size edit loose minigun_a.odf");
			fs::last_write_time(looseMinigun, tLoose, ec);
			Check(!vrv::projcache::TryLoad(runtimeDir, keyLoose).hit, "P1-03: same-size loose edit invalidates cache");
			Check(writeBytes(looseMinigun, kBZ2_MINIGUN), "P1-03: restore loose minigun_a.odf");

			// Adding a new loose file changes looseInventoryDigest -> selectionKey invalidates!
			Check(writeBytes(looseDir / L"odf" / L"missing_optional.odf", "[OrdnanceClass]\r\n"), "P1-03: add new loose ODF");
			Source srcL2; SourceDependencyEvidence evL2;
			Check(ResolveSource(profileDir, { cand0, cand1 }, srcL2, evL2), "P1-03: re-resolve loose after new file");
			Check(evL2.selectionKey != evL.selectionKey, "P1-03: new loose file invalidates looseInventoryDigest");
		}

		// Case 6: Unreadable PAK fails closed (coverageComplete == false -> bypass projection cache!)
		{
#if defined(_WIN32)
			Check(writeBytes(profileDir / L"VRV-bz2.txt", cfgDirA.u8string() + "\n"), "P1-03: point to cfgDirA");
			HANDLE excl = CreateFileW((cfgDirA / L"data.pak").c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
			Check(excl != INVALID_HANDLE_VALUE, "P1-03: lock cfgDirA/data.pak exclusively");
			Source srcUnr; SourceDependencyEvidence evUnr;
			ResolveSource(profileDir, { cand0, cand1 }, srcUnr, evUnr);
			CloseHandle(excl);
			Check(!evUnr.coverageComplete, "P1-03: unreadable PAK marks coverageComplete=false to bypass cache");
#endif
		}

		fs::remove_all(tmpRoot, ec);
		std::cout << "Bz2ClassicTests: " << checks << " checks passed\n";
		return 0;
	}
	catch(const std::exception &error)
	{
		std::cerr << "Bz2ClassicTests FAILED: " << error.what() << "\n";
		return 1;
	}
}
