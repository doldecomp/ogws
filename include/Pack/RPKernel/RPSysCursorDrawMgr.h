#ifndef RP_KERNEL_CURSOR_DRAW_MGR_H
#define RP_KERNEL_CURSOR_DRAW_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPSingleton.h>

#include <egg/core.h>
#include <egg/math.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysEffect;

/**
 * @brief Cursor draw manager
 */
class RPSysCursorDrawMgr : public IRPSysHostIOSocket {
    RP_SINGLETON_DECL_EX(RPSysCursorDrawMgr);

public:
    /**
     * @brief Player slot index
     */
    enum EPlayer {
        cPlayer_P1, //!< Player 1
        cPlayer_P2, //!< Player 2
        cPlayer_P3, //!< Player 3
        cPlayer_P4, //!< Player 4

        cPlayer_Max
    };

public:
    /**
     * @brief Pushes a new DPD cursor configuration to the stack
     */
    void startDpdCheck();

    /**
     * @brief Pops the top DPD cursor configuration from the stack
     */
    void finishDpdCheck();

    /**
     * @brief Creates the active (main player) cursor
     */
    void createActiveCursor();

    /**
     * @brief Fades away the active (main player) cursor
     */
    void fadeActiveCursor();

    /**
     * @brief Gets the screen position of the active (main player) cursor
     */
    const EGG::Vector2f& getActiveCursorPos() const;

    /**
     * @brief Gets the DPD valid flag of the active (main player) cursor
     */
    s32 getActiveCursorValid() const;

    /**
     * @brief Gets the player index of the active (main player) cursor
     *
     * @return Player slot index, or -1 if no such cursor exists
     */
    s32 getActiveCursorPlayer() const;

    /**
     * @brief Creates the cursor for the specified player
     *
     * @param player Player slot index
     */
    void createPlayerCursor(EPlayer player);

    /**
     * @brief Fades away the specified player cursor
     *
     * @param player Player slot index
     */
    void fadePlayerCursor(EPlayer player);

    /**
     * @brief Gets the position of the specified player cursor
     *
     * @param player Player slot index
     */
    const EGG::Vector2f& getPlayerCursorPos(EPlayer player) const;

    /**
     * @brief Gets the controller channel used by the specified player cursor
     *
     * @param player Player slot index
     * @return Controller channel, or -1 if no such cursor exists
     */
    s32 getPlayerCursorChannel(EPlayer player) const;

    /**
     * @brief Forces a player cursor to the specified screen position
     *
     * @param rPos New cursor position
     * @param player Player slot index
     * @param clearHorizon Whether to reset the cursor horizon to zero
     */
    void setPlayerCursorPos(const EGG::Vector2f& rPos, EPlayer player,
                            bool clearHorizon);

    /**
     * @brief Clears this manager's state
     */
    void init();

    /**
     * @brief Performs logic that must occur before the scene is updated
     */
    void preUpdate();

    /**
     * @brief Performs logic that must occur after the scene is updated
     */
    void postUpdate();

private:
    /**
     * @brief Cursor flags
     */
    enum {
        cFlag_DpdCheckEnable, //!< DPD cursor updates are enabled

        cFlag_Player1CursorEnable = 4, //!< P1's cursor is enabled
        cFlag_Player2CursorEnable,     //!< P2's cursor is enabled
        cFlag_Player3CursorEnable,     //!< P3's cursor is enabled
        cFlag_Player4CursorEnable,     //!< P4's cursor is enabled
        cFlag_ActiveCursorEnable, //!< Active (main player) cursor is enabled

        cFlag_9,
        cFlag_10,
        cFlag_11,
    };

    //! Flags which are kept when player cursors are in use
    static const u32 cPlayerFlagMask = (1 << cFlag_ActiveCursorEnable) - 1;

    //! Capacity of the cursor flag stack
    static const int cMaxNumFlagStack = 5;
    //! Default time before hidden cursors re-appear, in frames
    static const u32 cDefaultMaxHideTime = 90;
    //! Default alpha value for disabled cursors
    static const u8 cDefaultDisabledAlpha = 96;

private:
    /**
     * @brief Pushes the current controller parameter set to the stack
     */
    void stackControllerSetting();

    /**
     * @brief Pops the top controller parameter set from the stack
     */
    void popControllerSetting();

    /**
     * @brief Performs pre-update logic for the active (main player) cursor
     */
    void preUpdateActive();

    /**
     * @brief Performs pre-update logic for player cursors
     */
    void preUpdatePlayer();

    /**
     * @brief Gets the number of remotes to poll for cursor data
     */
    s32 getRemoteNum() const;

    /**
     * @brief Hides player cursors whose controller is not supported
     */
    void checkPlayerCursorDevice();

    /**
     * @brief Performs post-update logic for the active (main player) cursor
     */
    void postUpdateActive();

    /**
     * @brief Performs post-update logic for player cursors
     */
    void postUpdatePlayer();

    /**
     * @brief Updates the state of an unused cursor
     *
     * @param idx Controller index
     */
    void updateUnusedController(int idx);

    /**
     * @brief Creates the cursor effect of the specified cursor
     *
     * @param idx Cursor index
     */
    void createCursor(int idx);

    /**
     * @brief Creates the blur effect of the specified cursor
     *
     * @param idx Cursor index
     */
    void createBlur(int idx);

    /**
     * @brief Creates the shadow effect of the specified cursor
     *
     * @param idx Cursor index
     */
    void createShadow(int idx);

    /**
     * @brief Kills all effects of the specified cursor
     *
     * @param idx Cursor index
     */
    void killCursor(int idx);

    /**
     * @brief Configures the effect draw settings of the specified cursor
     *
     * @param idx Cursor index
     * @param visible Whether the cursor should be visible
     * @param enabled Whether the cursor should be enabled (not faded)
     */
    void drawCursor(s32 idx, bool visible, bool enabled);

    /**
     * @brief Updates the specified cursor to match the latest DPD data
     *
     * @param idx Cursor index
     * @param player Player index
     */
    void updateCursor(s32 idx, s32 player);

    /**
     * @brief Tests whether DPD cursors are in use
     */
    bool isDpdCheckEnable() const {
        return mCursorFlagStack[0].onBit(cFlag_DpdCheckEnable);
    }

    /**
     * @brief Tests whether the active (main player) cursor exists
     */
    bool checkActiveCursorEnable() {
        return mCursorFlagStack[0] &
               (1 << cFlag_ActiveCursorEnable | 1 << cFlag_9 | 1 << cFlag_10 |
                1 << cFlag_11);
    }

    /**
     * @brief Tests whether any player cursor exists
     */
    bool checkPlayerCursorEnable() {
        return mCursorFlagStack[0] & (1 << cFlag_Player1CursorEnable |
                                      1 << cFlag_Player2CursorEnable |
                                      1 << cFlag_Player3CursorEnable |
                                      1 << cFlag_Player4CursorEnable);
    }

    /**
     * @brief Tests whether the active (main player) cursor is enabled
     */
    bool isActiveCursorEnable() const {
        return mCursorFlagStack[0] & 1 << cFlag_ActiveCursorEnable;
    }

    /**
     * @brief Tests whether the specified player cursor is enabled
     *
     * @param player Player slot index
     */
    bool isPlayerCursorEnable(EPlayer player) const {
        return mCursorFlagStack[0].onBit(cFlag_Player1CursorEnable + player);
    }

private:
    //! Position way outside of the screen boundaries
    static const EGG::Vector2f cOutOfScreenPos;

    //! Cursor flag stack
    EGG::TBitFlag<u32> mCursorFlagStack[cMaxNumFlagStack]; // at 0x8

    //! Index of the active (main player) cursor
    s32 mActiveCursorIndex; // at 0x1C
    //! Index of each player cursor
    s32 mCursorIndex[cPlayer_Max]; // at 0x20

    //! DPD valid flag for each cursor
    s32 mCursorValid[cPlayer_Max]; // at 0x30
    //! Horizon for each cursor
    f32 mCursorHorizon[cPlayer_Max]; // at 0x40

    //! Hidden timer for each cursor
    u32 mCursorHideTime[cPlayer_Max]; // at 0x50
    //! Time before hidden cursors re-appear, in frames
    u32 mCursorHideTimeMax; // at 0x60

    //! Alpha value for disabled cursors
    u8 mDisabledAlpha; // at 0x64

    //! Cursor screen position
    EGG::Vector2f mCursorPos[cPlayer_Max]; // at 0x68

    //! Normal cursor effect
    RPSysEffect* mpCursorEffect[cPlayer_Max]; // at 0x88
    //! Blur cursor effect
    RPSysEffect* mpBlurEffect[cPlayer_Max]; // at 0x98
    //! Shadow cursor effect
    RPSysEffect* mpShadowEffect[cPlayer_Max]; // at 0xA8
};

//! @}

#endif
