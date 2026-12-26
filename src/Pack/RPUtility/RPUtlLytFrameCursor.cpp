#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <egg/gfxe.h>
#include <egg/math.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

/******************************************************************************
 *
 * PaneInfo
 *
 ******************************************************************************/

/**
 * @brief Resets this pane information
 */
void RPUtlLytFrameCursor::PaneInfo::reset() {
    isValid = false;
    std::strcpy(name, "");
}

/**
 * @brief Sets this pane information
 *
 * @param other Pane information
 */
void RPUtlLytFrameCursor::PaneInfo::set(PaneInfo other) {
    isValid = other.isValid;
    std::strcpy(name, other.name);

    size.width = other.size.width;
    size.height = other.size.height;

    scale.x = other.scale.x;
    scale.y = other.scale.y;

    pos.x = other.pos.x;
    pos.y = other.pos.y;
    pos.z = other.pos.z;

    basePositionH = other.basePositionH;
    basePositionV = other.basePositionV;
}

/**
 * @brief Sets this pane information
 *
 * @param pPane Pane
 */
void RPUtlLytFrameCursor::PaneInfo::set(const nw4r::lyt::Pane* pPane) {
    isValid = true;

    // @bug Unsafe string operations
#if defined(BUG_FIX)
    std::strncpy(name, pPane->GetName(), cNameLen - 1);
    name[cNameLen - 1] = '\0';
#else
    std::strcpy(name, pPane->GetName());
#endif

    size.width = pPane->GetSize().width;
    size.height = pPane->GetSize().height;

    nw4r::math::MTX34 mtx = pPane->GetGlobalMtx();

    pos.x = mtx._03;
    pos.y = mtx._13;

    // @bug Pane Z-coordinate is ignored?
#if defined(BUG_FIX)
    pos.z = mtx._23;
#endif

    scale.x = mtx._00;
    scale.y = mtx._11;

    basePositionH = pPane->GetBasePositionH();
    basePositionV = pPane->GetBasePositionV();
}

/******************************************************************************
 *
 * RPUtlLytFrameCursor
 *
 ******************************************************************************/

/**
 * @brief Constructor
 */
RPUtlLytFrameCursor::RPUtlLytFrameCursor() {
    for (int i = 0; i < cCursor_Type_Max; i++) {
        mpCursors[i] = NULL;
    }
}

/**
 * @brief Loads the assets required by this layout
 *
 * @param pArchive Resource archive
 * @param pHeap Heap to use for allocations
 */
void RPUtlLytFrameCursor::LoadResource(EGG::Archive* pArchive,
                                       EGG::Heap* pHeap) {
    if (RP_GET_INSTANCE(RPSysProjectLocal)->getPackType() ==
        RPSysSceneCreator::cPackType_HealthPack) {

        mountArchive(pArchive, "HealthCPadCursor.arc", mpAccessor);
    } else {
        mountArchive(pArchive, "cPadCursor.arc", mpAccessor);
    }

    mpLayout = RPSysLayout::create(pHeap, mpAccessor, "cPadCursor_00.brlyt");

    mpCursors[cCursor_Type_Rounded] = mpLayout->findPane("N_cPadCursor_00");
    mpCursors[cCursor_Type_SharpSmall] = mpLayout->findPane("N_cPadCursor_01");
    mpCursors[cCursor_Type_SharpLarge] = mpLayout->findPane("N_cPadCursor_02");

    if (!IsPaneMissing()) {
        for (int i = 0; i < cCursor_Type_Max; i++) {
            mpCursors[i]->SetLocationAdjust(true);
        }
    }
}

/**
 * @brief Resets this layout's state
 */
void RPUtlLytFrameCursor::Reset() {
    if (!IsPaneMissing()) {
        SetVisible(false);
        SetCursorType(cCursor_Type_Rounded);

        mHoverPane.size.width = sDefaultPaneSize.width;
        mHoverPane.size.height = sDefaultPaneSize.height;

        mHoverPane.scale.x = sDefaultPaneScale.x;
        mHoverPane.scale.y = sDefaultPaneScale.y;

        mHoverPane.pos.x = sDefaultPanePos.x;
        mHoverPane.pos.y = sDefaultPanePos.y;
        mHoverPane.pos.z = sDefaultPanePos.z;

        mAnmTimer = 0;
        mAnmFrame = cCursorAnmFrame;

        mPrevIsVisible = false;

        InitAlphaAnim();
        ResetAlphaAnim();
    }
}

/**
 * @brief Updates this layout's state
 */
void RPUtlLytFrameCursor::Calculate() {
    if (!IsPaneMissing()) {
        if (mIsAlphaAnim == true) {
            if (mPrevIsVisible == true && mIsVisible == false) {
                mAlphaAnim = cAlphaAnim_Out;
                mAlphaAnimTimer = cAlphaOutFrame;
            } else if (mIsVisible == true && mPrevIsVisible == false) {
                mAlphaAnim = cAlphaAnim_In;
                mAlphaAnimTimer = 0;
            }
        }

        if (mIsVisible == true || mAlphaAnim == cAlphaAnim_Out ||
            mAlphaAnim == cAlphaAnim_In) {

            CalcCursor(mCursorType);
        }

        mpLayout->calc();
        mPrevIsVisible = mIsVisible;
    }
}

/**
 * @brief Renders this layout's state
 */
void RPUtlLytFrameCursor::Draw() {
    if (!IsPaneMissing()) {
        if (mIsVisible == true || mAlphaAnim == cAlphaAnim_Out) {
            mpLayout->draw();
        }
    }
}

/**
 * @brief Sets whether this cursor is visible
 *
 * @param visible Whether this cursor is visible
 */
void RPUtlLytFrameCursor::SetVisible(bool visible) {
    if (!IsPaneMissing()) {
        if (visible == true) {
            mIsVisible = true;
        } else {
            mIsVisible = false;
        }
    }
}

/**
 * @brief Tests whether this cursor is visible
 */
bool RPUtlLytFrameCursor::GetVisible() const {
    return mIsVisible == true;
}

/**
 * @brief Sets this cursor's type
 *
 * @param type Cursor type
 */
void RPUtlLytFrameCursor::SetCursorType(eCursor_Type type) {
    mCursorType = type;

    for (int i = 0; i < cCursor_Type_Max; i++) {
        mpCursors[i]->SetVisible(false);
    }

    mpCursors[mCursorType]->SetVisible(true);
}

/**
 * @brief Sets the pane which this cursor hovers
 *
 * @param pPane Target pane
 */
void RPUtlLytFrameCursor::SetPane(const nw4r::lyt::Pane* pPane) {
    if (!IsPaneMissing()) {
        // Unused variables
        PaneInfo info1;
        PaneInfo info2;

        if (mIsVisible != true && mAlphaAnim != cAlphaAnim_Out) {
            return;
        }

        if (mIsAlphaAnim == true) {
            if (GetNextPane().isValid && mAlphaAnim == cAlphaAnim_Out) {
                mAnimInPane.set(pPane);
                mHoverPane.set(mNextPane);
                return;
            }

            if (GetNextPane().isValid && !IsNextPane(pPane)) {
                mAlphaAnimTimer = 0;

                mPrevPane.set(mNextPane);
                mNextPane.set(pPane);
                mHoverPane.set(mPrevPane);

                mAlphaAnim = cAlphaAnim_None;
                return;
            }

            if (mAlphaAnim == cAlphaAnim_None) {
                mNextPane.set(pPane);

                if (mAlphaAnimTimer > 0 && IsValidPrevPane()) {
                    mHoverPane = mPrevPane;
                    return;
                }

                mHoverPane = mNextPane;
                return;
            } else if (GetNextPane().isValid && mAlphaAnim == cAlphaAnim_In) {
                mHoverPane.set(pPane);
                mNextPane.set(pPane);
                mAnimInPane.set(pPane);
                return;
            }
        }

        mHoverPane.set(pPane);
    }
}

DECOMP_FORCELITERAL(RPUtlLytFrameCursor_cpp,
                    1.0f);

/**
 * @brief Updates this cursor's corner panes
 *
 * @param type Cursor type
 */
void RPUtlLytFrameCursor::CalcCursor(s32 type) {
    mAnmTimer++;
    if (mAnmTimer < 0 || mAnmTimer > mAnmFrame) {
        mAnmTimer = 0;
    }

    s32 half = mAnmFrame / 2;
    s32 timer = mAnmTimer;

    if (timer > half) {
        timer = mAnmFrame - timer;
    }

    f32 ratio = static_cast<f32>(timer) / static_cast<f32>(half);
    f32 offset = -cAnmAmplitude + 2.0f * (cAnmAmplitude * ratio);

    nw4r::math::VEC2 center;

    if (mHoverPane.basePositionH == nw4r::lyt::HORIZONTALPOSITION_LEFT) {
        center.x = mHoverPane.pos.x +
                   mHoverPane.size.width / 2.0f * mHoverPane.scale.x;

    } else if (mHoverPane.basePositionH ==
               nw4r::lyt::HORIZONTALPOSITION_CENTER) {

        center.x = mHoverPane.pos.x;

    } else /* nw4r::lyt::HORIZONTALPOSITION_RIGHT */ {
        center.x = mHoverPane.pos.x +
                   -(mHoverPane.size.width / 2.0f * mHoverPane.scale.x);
    }

    if (mHoverPane.basePositionV == nw4r::lyt::VERTICALPOSITION_TOP) {
        center.y = mHoverPane.pos.y +
                   -(mHoverPane.size.height / 2.0f * mHoverPane.scale.y);

    } else if (mHoverPane.basePositionV == nw4r::lyt::VERTICALPOSITION_CENTER) {
        center.y = mHoverPane.pos.y;

    } else /* nw4r::lyt::VERTICALPOSITION_BOTTOM */ {
        center.y = mHoverPane.pos.y +
                   mHoverPane.size.height / 2.0f * mHoverPane.scale.y;
    }

    for (int i = 0; i < cCorner_Max; i++) {
        nw4r::lyt::Pane* pPane = mpLayout->findPane(cCornerPaneNames[type][i]);

        if (mIsAlphaAnim == true) {
            pPane->SetAlpha(CalcAlphaAnim());
        }

        nw4r::math::VEC3 pos;

        if (i % 2 == 0) {
            pos.x =
                center.x +
                -(mHoverPane.size.width / 2.0f * mHoverPane.scale.x + offset);
        } else {
            pos.x =
                center.x +
                (mHoverPane.size.width / 2.0f * mHoverPane.scale.x + offset);
        }

        if (i / 2 == 0) {
            pos.y =
                center.y +
                (mHoverPane.size.height / 2.0f * mHoverPane.scale.y + offset);
        } else {
            pos.y =
                center.y +
                -(mHoverPane.size.height / 2.0f * mHoverPane.scale.y + offset);
        }

        pos.z = 0.0f;
        pPane->SetTranslate(pos);
    }
}

/**
 * @brief Updates this cursor's alpha animation
 *
 * @return Cursor alpha
 */
s32 RPUtlLytFrameCursor::CalcAlphaAnim() {
    if (mAlphaAnim == cAlphaAnim_None) {
        s32 alpha = 255;
        u32 maxAlpha = 255;
        s32 frameNum = 0;

        if (mAlphaAnimTimer > 0) {
            // Potential division by zero??
            alpha =
                maxAlpha * (static_cast<s32>(EGG::Mathf::abs(mAlphaAnimTimer)) /
                            static_cast<f32>(frameNum));
            mAlphaAnimTimer--;
        }

        return alpha;
    }

    if (mAlphaAnim == cAlphaAnim_Out) {
        s32 alpha = 255;
        u32 maxAlpha = 255;
        s32 frameNum = cAlphaOutFrame;

        if (mAlphaAnimTimer > 0) {
            alpha = maxAlpha * (mAlphaAnimTimer / static_cast<f32>(frameNum));
            mAlphaAnimTimer--;
        } else {
            mAlphaAnim = cAlphaAnim_None;
            InitAlphaAnim();
        }

        return alpha;
    }

    if (mAlphaAnim == cAlphaAnim_In) {
        s32 alpha = 255;
        u32 maxAlpha = 255;
        s32 frameNum = cAlphaInFrame;

        if (mAlphaAnimTimer < cAlphaInFrame) {
            alpha = maxAlpha * (mAlphaAnimTimer / static_cast<f32>(frameNum));
            mAlphaAnimTimer++;
        } else {
            mAlphaAnim = cAlphaAnim_None;
            mAlphaAnimTimer = 0;
            mNextPane.set(mAnimInPane);
        }

        return alpha;
    }

    return 255;
}

/**
 * @brief Gets the normalized position of this cursor's target pane
 */
EGG::Vector2f RPUtlLytFrameCursor::GetPanePos() {
    EGG::Vector2f pos(0.0f, 0.0f);

    if (GetNextPane().isValid) {
        pos.x =
            mNextPane.pos.x / static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
        pos.y =
            mNextPane.pos.y / static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
    }

    return pos;
}

/**
 * @brief Tests whether any cursor pane is missing
 */
bool RPUtlLytFrameCursor::IsPaneMissing() {
    for (int i = 0; i < cCursor_Type_Max; i++) {
        if (mpCursors[i] == NULL) {
            return true;
        }
    }

    return false;
}

/**
 * @brief Tests whether the specified pane is the target pane
 *
 * @param pPane Pane
 */
bool RPUtlLytFrameCursor::IsNextPane(const nw4r::lyt::Pane* pPane) {
    PaneInfo info;
    info.set(pPane);

    return std::strcmp(pPane->GetName(), mNextPane.name) == 0;
}

/**
 * @brief Initializes this cursor's alpha animation
 */
void RPUtlLytFrameCursor::InitAlphaAnim() {
    mIsAlphaAnim = true;

    mPrevPane.reset();
    mNextPane.reset();
}

/**
 * @brief Resets this cursor's alpha animation
 */
void RPUtlLytFrameCursor::ResetAlphaAnim() {
    mAlphaAnim = cAlphaAnim_None;
    mAlphaAnimTimer = 0;

    mNextPane.reset();
    mPrevPane.reset();
    mAnimInPane.reset();
}

/**
 * @brief Corner pane names for each cursor type
 */
// clang-format off
const char* RPUtlLytFrameCursor::cCornerPaneNames[cCursor_Type_Max][cCorner_Max] = {
    {"P_cPadCuTL_00", "P_cPadCuTR_00", "P_cPadCuBL_00", "P_cPadCuBR_00"},
    {"P_cPadCuTL_01", "P_cPadCuTR_01", "P_cPadCuBL_01", "P_cPadCuBR_01"},
    {"P_cPadCuTL_02", "P_cPadCuTR_02", "P_cPadCuBL_02", "P_cPadCuBR_02"},
};
// clang-format on

/**
 * @brief Default cursor size
 */
nw4r::lyt::Size RPUtlLytFrameCursor::sDefaultPaneSize(1000.0f, 1000.0f);

/**
 * @brief Default cursor scale
 */
nw4r::math::VEC2 RPUtlLytFrameCursor::sDefaultPaneScale(1.0f, 1.0f);

/**
 * @brief Default cursor position
 */
nw4r::math::VEC3 RPUtlLytFrameCursor::sDefaultPanePos(100.0f, 100.0f, 0.0f);

/**
 * @brief Cursor animation amplitude
 */
const f32 RPUtlLytFrameCursor::cAnmAmplitude = 2.0f;
