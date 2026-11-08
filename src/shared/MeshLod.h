#ifndef VRV_MESH_LOD_H
#define VRV_MESH_LOD_H
// Level-of-detail models for the engine's [Lod1]/[Lod2] (T-679).
//
// The engine draws an ODF's [Lod1]/[Lod2] geometryName instead of its model
// when the object is far from the camera that draws it (the Satellite view's
// too), and LOD models carry no animation. No installed ODF names one: the
// lines are there, commented out. VRV makes them from the model itself: the
// baked mesh (DOCB, the .msh the engine wrote from the .xsi or .fbx) is read
// into one static mesh in model space, made coarser, and written back as a
// baked mesh of one node that names the model's own .material files, so the
// textures, the team colour and the shine stay the model's.
//
// The baked mesh starts with the model's combined geometry (the reader and
// writer below follow it; a mesh the engine baked from an .xsi of one node
// has exactly this layout):
//   header: "DOCB", 1, 1, 32 zero bytes, 0x7d7e92c7, the length after byte 52
//   name (16-bit length with the terminator, the bytes, 0), radius, matrix
//   (16 floats, rows; the bounding box centre in the last), half extents,
//   7 words (0, 1.0f, 1, 0, 1, 1, 0)
//   positions, normals, texture coordinates, colours: a count, then 12, 12,
//   8 and 4 bytes each
//   faces: a count, then 10 16-bit words: material, three positions, three
//   normals, three texture coordinates
//   materials: a count, then three words (0x00650000, a vertex count, an
//   index count) and a material record: 0x9709513e, the .material name, 17
//   floats, optionally 0x7951fc0b + texture name + 2 words, optionally
//   0x9709513f
//   weights: one list per position: a count, then (float weight, 16-bit bone)
//   surfaces: a count, then (node, vertices, indices, first triangle) and a
//   material record; their indices (16-bit, each surface from 0); one plane
//   per face (normal, -normal.point); the bones (16 floats each)
//   the node poses: a count, then (0, flags, rotation w x y z, position);
//   the animations (a count; 0 here)
//   the node tree: name, index, 1, flags (0x00650000), matrix, 0, planes,
//   vertices (position, normal, texture coordinate), surfaces as above,
//   indices, 0xa93eb864; the file ends with 0xe3bb47f1.
// Positions of a rigid model are kept in each node's own space: a bone is
// the inverse of its node's rest pose, so the model point is the position
// times the inverse of its bone. A skinned model (and a few rigid ones) keeps
// them in model space already; the header's bounding box tells which (checked
// on every installed mesh: 618 by the bones, 24 as they are, none neither).
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace vrv { namespace meshlod {

struct Vertex { float p[3], n[3], uv[2]; };
struct Part {
    std::string material;          // the .material name the engine resolves
    std::string record;            // the whole material record as the model has it
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices; // triangles, into vertices
};
struct Mesh { std::vector<Part> parts; };

size_t Triangles(const Mesh &mesh);
// The model's combined geometry in model space, one part per material, in
// the engine's order (by name). False, with the reason, for anything else.
bool Read(const std::string &bytes, Mesh &mesh, std::string &why);
// A baked model with a "deploy" animation. Its rest pose is that animation's first frame, the
// folded one, and a copy cannot unfold: such a model keeps its own mesh at any range (T-690).
bool Unfolds(const std::string &bytes);
// A mesh whose nodes the engine turns to aim (a "turret" node, or a "barrel"
// one): a still copy would point the hull's way while the real weapon shoots
// elsewhere, so the craft keeps its own mesh at any range (T-706).
bool Turns(const std::string &bytes);
// Keep is the share of triangles wanted; error the deformation allowed, as a
// share of the model's size. Texture seams, material borders and hard edges
// stay where they are. Prune drops small loose pieces (antennas, rails) that
// would only flicker far away.
Mesh Simplify(const Mesh &mesh, float keep, float error, bool prune);
// The meshes VRV gives [Lod1] (Level 1) and [Lod2] (Level 2). The error each
// allows is about 3 pixels of a 1080-line screen at the distance it starts
// (ProjectLods: 12 and 30 times the model's radius).
Mesh Level(const Mesh &mesh, int level);
// A baked mesh of one node named Root, which the engine loads as it loads its own.
std::string Write(const Mesh &mesh, const std::string &root);

// Where the LOD files live. They are 110 MB and take seconds to make, so they
// are made once into a folder that outlives the mission (the profile's
// LodCache) and only the ODF lines are projected each mission. Known says what
// the store holds, by mesh file and that mesh's size: the two LOD names and the
// model's radius, or nothing for a model that gets none.
struct Store {
    std::function<size_t(const std::string &)> size;                        // a game mesh's size, 0 when there is none
    std::function<bool(const std::string &, const std::string &)> write;    // keep a made file; false when it cannot
    std::function<bool(const std::string &)> has;                           // a file the list names is really there
    std::map<std::string, std::string> known;
    bool changed = false;
};
// The store's list as a file, and back. A list of another version is empty:
// everything is made again, under the same names.
std::string StoreText(const Store &store);
void StoreLoad(const std::string &text, Store &store);

// Every ODF of Odfs (name -> text, the game's every ODF) whose model
// (geometryName, its own or inherited) is big enough gets [Lod1] and [Lod2] in
// Projected, naming two meshes made from it and kept in Store, unless it or a
// class it inherits from already names one. Read gives a game file's bytes
// (empty when there is none). The lines depend only on the game's files, so
// every machine of a network game gets the same. Returns the ODFs that got
// them; Log gets one line per model that could not be made.
struct Stats { int odfs = 0, models = 0, refused = 0, made = 0; size_t triangles = 0, lod1 = 0, lod2 = 0, bytes = 0; };
Stats ProjectLods(const std::map<std::string, std::string> &odfs, std::map<std::string, std::string> &projected,
    const std::function<std::string(const std::string &)> &read, Store &store, const std::function<void(const std::string &)> &log);

} }
#endif
