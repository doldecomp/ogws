#ifndef RP_SPORTS_TNS_CAMERA_MGR_H
#define RP_SPORTS_TNS_CAMERA_MGR_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis camera manager
 */
class RPTnsCameraMgr {
public:
    /**
     * @brief Camera view (only the view matrix is known)
     */
    struct View {
        char unk0[0x8 - 0x0];
        nw4r::math::MTX34* pViewMtx; // at 0x8
    };

public:
    RPTnsCameraMgr();

    void Create();
    void PostCreate();
    void Reset();
    void PreCalculate();
    void CalcView();
    void UserDraw();

    const nw4r::math::MTX34& GetViewMtx(s32 idx) const {
        return *mpViews[idx]->pViewMtx;
    }

private:
    char unk0[0x18 - 0x0];
    View* mpViews[2]; // at 0x18
    char unk20[0x3C - 0x20];
};

//! @}

#endif
