// T-647: the baked mesh reader and the picture it draws (src/shared/MeshIcon.h).
// argv[1], when given: a folder of installed .msh files, each of which must read
// or be refused without crashing, and the meshes listed in argv[2] must make a picture.
// VRV_MESH_SHEET: a folder to write each picture to.
#define _CRT_SECURE_NO_WARNINGS
#include "MeshIcon.h"
#include "MeshFixture.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>

using namespace vrv::meshicon;
namespace crosshair = vrv::crosshair;
namespace fs = std::filesystem;

static int g_failed = 0;
static void Check(bool ok, const char *what) {
    printf("%s: %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++g_failed;
}

static std::string ReadAll(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return in ? std::string(std::istreambuf_iterator<char>(in), {}) : std::string();
}

int main(int argc, char **argv) {
    const std::string sample = meshfixture::Sample();
    Mesh mesh;
    Check(Read(sample, mesh), "a written mesh reads");
    Check(mesh.surfaces.size() == 3, "body, top and the XSI node; no pad, collision, effect or plate");
    bool topMoved = false, bodyMoved = false;
    for (const Surface &s : mesh.surfaces) {
        if (s.material == "top.material" && mesh.corners[s.first].y > 4.f) topMoved = true;
        if (s.material == "body.material" && mesh.corners[s.first].y == 1.f) bodyMoved = true;
    }
    Check(topMoved, "a child takes its parent's matrix");
    Check(bodyMoved, "a node takes its own matrix");
    bool xsi = false;
    for (const Surface &s : mesh.surfaces) if (s.texture == "wall01.pic") xsi = true;
    Check(xsi, "a mesh baked from XSI names its texture in the mesh");
    // A list that stops at the end of the file without closing still reads.
    std::string open = sample;
    Check(Read(open.substr(0, open.size() - 8) + std::string((const char *)&kEOF, 4), mesh) && mesh.surfaces.size() == 3, "lists left open at kEOF");

    // Damage: never out of bounds, whatever it reads as.
    Mesh damaged;
    for (size_t cut = 0; cut < sample.size(); ++cut) Read(sample.substr(0, cut), damaged);
    uint32_t seed = 12345;
    for (int i = 0; i < 20000; ++i) {
        std::string bad = sample;
        for (int k = 0; k < 4; ++k) {
            seed = seed * 1664525u + 1013904223u;
            bad[(seed >> 8) % bad.size()] = (char)(seed >> 24);
        }
        Read(bad, damaged);
    }
    Check(true, "every cut and 20000 damaged files read without a crash");
    Check(!Read("DOCB", damaged) && !Read(std::string(100, 'x'), damaged), "what is no mesh is refused");
    std::string later = sample;
    later[4] = 2;
    Check(!Read(later, damaged), "another version is refused");

    // The picture.
    Read(sample, mesh);
    const auto colourless = Draw(mesh, {});
    Check(colourless.w == kSIDE && colourless.h == kSIDE && colourless.srgb, "64 x 64, sRGB");
    int opaque = 0;
    for (int i = 0; i < kSIDE * kSIDE; ++i) if (colourless.rgba[i * 4 + 3] == 255) ++opaque;
    Check(opaque > 100 && opaque < kSIDE * kSIDE, "it shows something, and not all of the square");
    Check(colourless.rgba[0 + 3] == 0, "its corner is clear");
    crosshair::Picture red;
    red.w = red.h = 4;
    red.rgba.assign(64, 0);
    for (int i = 0; i < 16; ++i) { red.rgba[i * 4] = 255; red.rgba[i * 4 + 3] = 255; }
    const auto textured = Draw(mesh, std::vector<crosshair::Picture>(mesh.surfaces.size(), red));
    bool isRed = false, noGreen = true;
    for (int i = 0; i < kSIDE * kSIDE; ++i) {
        if (textured.rgba[i * 4 + 3] != 255) continue;
        if (textured.rgba[i * 4] > 100) isRed = true;
        if (textured.rgba[i * 4 + 1]) noGreen = false;
    }
    Check(isRed && noGreen, "a texture colours it");
    const std::string dds = Dds(colourless);
    crosshair::Picture back;
    Check(crosshair::DecodeDds(dds, back) && back.w == kSIDE && back.rgba == colourless.rgba, "its DDS reads back");
    size_t expected = 148;
    for (int side = kSIDE; side >= 1; side /= 2) expected += (size_t)side * side * 4;
    Check(dds.size() == expected, "with 7 mips, as the game's own icons");

    // A mip of a texture.
    crosshair::Picture big;
    big.w = big.h = 8;
    big.rgba.assign(8 * 8 * 4, 10);
    const std::string texture = Dds(big);
    crosshair::Picture tiny;
    Check(crosshair::DecodeDds(texture, tiny, 4) && tiny.w == 4 && tiny.h == 4, "a smaller mip when one is asked for");
    Check(crosshair::DecodeDds(texture, tiny) && tiny.w == 8, "the top one otherwise");

    Check(MaterialTexture("[solid]\ndiffuse = 1 1 1 1\n\n[texture]\r\ndiffuse = IVRECY00.dds\r\nnormal = x.dds\n") == "ivrecy00.dds", "a material's diffuse texture");
    Check(MaterialTexture("[solid]\ndiffuse = 1 1 1 1\n").empty(), "a material with none");
    std::string made;
    bool asked = false;
    Check(Make(sample, [&](const std::string &name) { if (name == "wall01.dds") asked = true; return std::string(); }, made) && asked && !made.empty(), "Make asks for the XSI node's texture and works without it");
    std::map<std::string, unsigned> reads;
    const auto shared = meshfixture::Sample(true);
    const auto redDds = Dds(red);
    Check(Make(shared, [&](const std::string &name) {
        ++reads[name];
        if (name == "body.material" || name == "xsi.material") return std::string("[texture]\ndiffuse = common.dds\n");
        return name == "common.dds" ? redDds : std::string();
    }, made) && made == Dds(textured), "sharing one material and DDS preserves the complete icon bytes");
    Check(reads["body.material"] == 1 && reads["common.dds"] == 1,
          "each shared material and diffuse DDS is fetched once per generated icon");
    Check(!Make("nothing", [](const std::string &) { return std::string(); }, made), "Make refuses what is no mesh");

    // The installed game and packs.
    if (argc > 1) {
        std::map<std::string, fs::path> files;
        int read = 0, refused = 0;
        std::istringstream roots(argv[1]);
        std::string root;
        while (std::getline(roots, root, ';')) {
            std::error_code ec;
            for (fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end; it != end; it.increment(ec)) {
                if (ec) break;
                if (!it->is_regular_file(ec)) continue;
                auto ext = it->path().extension().string();
                for (auto &c : ext) c = (char)tolower((unsigned char)c);
                auto name = it->path().filename().string();
                for (auto &c : name) c = (char)tolower((unsigned char)c);
                if (ext == ".msh" || ext == ".material" || ext == ".dds") files.emplace(name, it->path());
            }
        }
        for (const auto &file : files) {
            if (file.first.size() < 4 || file.first.compare(file.first.size() - 4, 4, ".msh")) continue;
            Mesh m;
            if (Read(ReadAll(file.second), m)) ++read; else if (++refused <= 12) printf("  refused: %s\n", file.first.c_str());
        }
        printf("  %d meshes read, %d refused\n", read, refused);
        Check(read > 100, "the installed meshes read");
        if (argc > 2) {
            const char *sheet = getenv("VRV_MESH_SHEET");
            std::istringstream list(argv[2]);
            std::string name;
            int drawn = 0, missing = 0;
            while (std::getline(list, name, ',')) {
                const auto mesh2 = files.find(name + ".msh");
                std::string out;
                if (mesh2 == files.end() || !Make(ReadAll(mesh2->second), [&](const std::string &n) { const auto f = files.find(n); return f == files.end() ? std::string() : ReadAll(f->second); }, out)) {
                    printf("  NOT DRAWN: %s\n", name.c_str());
                    ++missing;
                    continue;
                }
                ++drawn;
                if (sheet && *sheet) {
                    std::ofstream to(fs::path(sheet) / (name + ".dds"), std::ios::binary);
                    to.write(out.data(), (std::streamsize)out.size());
                }
            }
            printf("  %d pictures drawn\n", drawn);
            Check(missing == 0, "the mesh of every kind with no icon makes a picture");
        }
    } else {
        printf("NOT RUN: installed meshes\n");
    }
    printf("%d failure(s)\n", g_failed);
    return g_failed ? 1 : 0;
}
