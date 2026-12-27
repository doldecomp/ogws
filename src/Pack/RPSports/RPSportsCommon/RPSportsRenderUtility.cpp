#include <Pack/RPSports/RPSportsCommon/RPSportsRenderUtility.h>

namespace RPSportsRenderUtility {
RPGrpRenderer::RenderPassState GetRenderPass() {
    return RPGrpRenderer::sRenderPass;
}

u8 GetCurrentViewNo() {
    return RPGrpRenderer::sCurrentViewNo;
}
}
