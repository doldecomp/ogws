#ifndef RP_UTILITY_LYT_FRAME_CURSOR_H
#define RP_UTILITY_LYT_FRAME_CURSOR_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

#include <cstring>

//! @addtogroup rp_utility
//! @{

// Forward declarations
class RPSysLayout;

/**
 * @brief Frame-shaped cursor which surrounds a layout pane
 */
class RPUtlLytFrameCursor : public RPUtlLayoutSimpleBase {
public:
    /**
     * @brief Cursor type
     */
    enum eCursor_Type {
        cCursor_Type_Rounded,    //!< Rounded corners
        cCursor_Type_SharpSmall, //!< Sharp corners, small
        cCursor_Type_SharpLarge, //!< Sharp corners, large

        cCursor_Type_Max
    };

public:
    /**
     * @brief Constructor
     */
    RPUtlLytFrameCursor();

    /**
     * @brief Loads the assets required by this layout
     *
     * @param pArchive Resource archive
     */
    virtual void LoadResource(EGG::Archive* pArchive) { // at 0x8
        LoadResource(pArchive, NULL);
    }

    /**
     * @brief Resets this layout's state
     */
    virtual void Reset(); // at 0xC

    /**
     * @brief Updates this layout's state
     */
    virtual void Calculate(); // at 0x10

    /**
     * @brief Renders this layout's state
     */
    virtual void Draw(); // at 0x14

    /**
     * @brief Loads the assets required by this layout
     *
     * @param pArchive Resource archive
     * @param pHeap Heap to use for allocations
     */
    void LoadResource(EGG::Archive* pArchive, EGG::Heap* pHeap);

    /**
     * @brief Sets whether this cursor is visible
     *
     * @param visible Whether this cursor is visible
     */
    void SetVisible(bool visible);

    /**
     * @brief Tests whether this cursor is visible
     */
    bool GetVisible() const;

    /**
     * @brief Sets this cursor's type
     *
     * @param type Cursor type
     */
    void SetCursorType(eCursor_Type type);

    /**
     * @brief Sets the pane which this cursor hovers
     *
     * @param pPane Target pane
     */
    void SetPane(const nw4r::lyt::Pane* pPane);

    /**
     * @brief Gets the normalized position of this cursor's target pane
     */
    EGG::Vector2f GetPanePos();

private:
    /**
     * @brief Alpha animation state
     */
    enum EAlphaAnim {
        cAlphaAnim_None = 1, //!< No animation
        cAlphaAnim_Out,      //!< Cursor is fading out
        cAlphaAnim_In,       //!< Cursor is fading in
    };

    /**
     * @brief Cursor corner index
     */
    enum ECorner {
        cCorner_TL, //!< Top-left corner
        cCorner_TR, //!< Top-right corner
        cCorner_BL, //!< Bottom-left corner
        cCorner_BR, //!< Bottom-right corner

        cCorner_Max
    };

    /**
     * @brief Target pane information
     */
    struct PaneInfo {
        //! Length of the pane name buffer
        static const int cNameLen = 100;

        //! Whether this information is valid
        bool isValid; // at 0x0
        //! Pane name
        char name[cNameLen]; // at 0x1

        //! Pane size
        nw4r::lyt::Size size; // at 0x68
        //! Pane global scale
        nw4r::math::VEC2 scale; // at 0x70
        //! Pane global position
        nw4r::math::VEC3 pos; // at 0x78

        //! Pane horizontal origin
        u8 basePositionH; // at 0x84
        //! Pane vertical origin
        u8 basePositionV; // at 0x85

        /**
         * @brief Resets this pane information
         */
        void reset();

        /**
         * @brief Sets this pane information
         *
         * @param other Pane information
         */
        void set(PaneInfo other);

        /**
         * @brief Sets this pane information
         *
         * @param pPane Pane
         */
        void set(const nw4r::lyt::Pane* pPane);
    };

private:
    //! Number of frames in the alpha fade-out animation
    static const int cAlphaOutFrame = 60;
    //! Number of frames in the alpha fade-in animation
    static const int cAlphaInFrame = 120;

    //! Number of frames in the cursor animation
    static const int cCursorAnmFrame = 35;

private:
    /**
     * @brief Updates this cursor's corner panes
     *
     * @param type Cursor type
     */
    void CalcCursor(s32 type);

    /**
     * @brief Updates this cursor's alpha animation
     *
     * @return Cursor alpha
     */
    s32 CalcAlphaAnim();

    /**
     * @brief Tests whether any cursor pane is missing
     */
    bool IsPaneMissing() {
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
    bool IsNextPane(const nw4r::lyt::Pane* pPane) {
        PaneInfo info;
        info.set(pPane);

        return std::strcmp(pPane->GetName(), mNextPane.name) == 0;
    }

    /**
     * @brief Initializes this cursor's alpha animation
     */
    void InitAlphaAnim() {
        mIsAlphaAnim = TRUE;

        mPrevPane.reset();
        mNextPane.reset();
    }

    /**
     * @brief Resets this cursor's alpha animation
     */
    void ResetAlphaAnim() {
        mAlphaAnim = cAlphaAnim_None;
        mAlphaAnimTimer = 0;

        mNextPane.reset();
        mPrevPane.reset();
        mAnimInPane.reset();
    }

    /**
     * @brief Gets this cursor's next target pane
     */
    PaneInfo GetNextPane() {
        return mNextPane;
    }

    /**
     * @brief Gets this cursor's previous target pane
     */
    PaneInfo GetPrevPane() {
        return mPrevPane;
    }

    /**
     * @brief Tests whether there was a previous target pane
     */
    bool IsValidPrevPane() {
        return GetPrevPane().isValid;
    }

private:
    //! Cursor animation amplitude
    static const f32 cAnmAmplitude;
    //! Corner pane names for each cursor type
    static const char* cCornerPaneNames[cCursor_Type_Max][cCorner_Max];

    //! Default target pane size
    static nw4r::lyt::Size sDefaultPaneSize;
    //! Default target pane scale
    static nw4r::math::VEC2 sDefaultPaneScale;
    //! Default target pane position
    static nw4r::math::VEC3 sDefaultPanePos;

    //! Whether this cursor is visible
    BOOL mIsVisible; // at 0x8
    //! Whether this cursor was visible on the previous frame
    BOOL mPrevIsVisible; // at 0xC

    //! Cursor type
    eCursor_Type mCursorType; // at 0x10

    //! Whether alpha animation is enabled
    BOOL mIsAlphaAnim; // at 0x14
    //! Alpha animation state
    s32 mAlphaAnim; // at 0x18
    //! Alpha animation timer
    s32 mAlphaAnimTimer; // at 0x1C

    //! Previous target pane
    PaneInfo mPrevPane; // at 0x20
    //! Next target pane
    PaneInfo mNextPane; // at 0xA8
    //! Target pane to use after animating inward
    PaneInfo mAnimInPane; // at 0x130

    //! Root pane of each cursor type
    nw4r::lyt::Pane* mpCursors[cCursor_Type_Max]; // at 0x1B8
    //! Pane this cursor hovers over
    PaneInfo mHoverPane; // at 0x1C4

    //! Cursor animation timer
    s32 mAnmTimer; // at 0x24C
    //! Cursor animation length
    s32 mAnmFrame; // at 0x250
    //! Cursor layout
    RPSysLayout* mpLayout; // at 0x254
};

//! @}

#endif
