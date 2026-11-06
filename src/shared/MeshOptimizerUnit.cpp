// meshoptimizer (third_party, MIT) as its authors write it: the two files the LOD
// maker needs, one object in every DLL that links MeshLod.cpp. Its code stays
// untouched, so its warnings stay out of the build log.
#pragma warning(push, 0)
#include "../../third_party/meshoptimizer/allocator.cpp"
#include "../../third_party/meshoptimizer/simplifier.cpp"
#pragma warning(pop)
