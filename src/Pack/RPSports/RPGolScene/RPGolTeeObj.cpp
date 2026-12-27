#include <Pack/RPSports/RPGolScene/RPGolModel.h>

static const char* sResource = "G3D/glf_teeOBJ.brres";
static const char* sModel = "glf_teeOBJ";

extern "C" void fn_802B5638(RPGolModel* tee, void* a, void* b) {
    RPGrpHandle handle = RPGolResourceManager::createModel(
        sResource, RPGolResourceManager::EArchive_GameCommon);
    tee->CreatePlaced(a, b, handle, sModel, 0, 0, 1, 0, 0);
}
