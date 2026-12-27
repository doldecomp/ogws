#ifndef RP_SPORTS_LAYOUT_UTILITY_H
#define RP_SPORTS_LAYOUT_UTILITY_H
#include <Pack/types_pack.h>
#include <nw4r/lyt/lyt_pane.h>
#include <nw4r/math.h>

class RPSportsLayoutUtility {
public:
    static nw4r::math::VEC2 GetPaneCenter(const nw4r::lyt::Pane* pPane);
    static void NormalizePosition(nw4r::math::VEC2* pOut, nw4r::math::VEC2 pos);
    static void ToVec3(nw4r::math::VEC2 pos, nw4r::math::VEC3* pOut, f32 z);
    static u32 GetPlayerMask(s32 player);
};

#endif
