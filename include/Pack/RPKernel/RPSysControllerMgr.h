#ifndef RP_KERNEL_CONTROLLER_MGR_H
#define RP_KERNEL_CONTROLLER_MGR_H
#include <Pack/types_pack.h>

#include <egg/core.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysCoreAddress;
class RPSysCoreController;
class RPSysPairingMgr;

/**
 * @brief Wii Remote controller manager
 */
class RPSysCoreControllerMgr : public EGG::CoreControllerMgr {
public:
    /**
     * @brief Controller search type
     */
    enum ESearchType {
        cSearchType_Address, //!< Assign controllers by address
        cSearchType_Channel, //!< Assign controllers by remote channel
    };

public:
    /**
     * @brief Accesses the class instance (RP_GET_INSTANCE(T))
     */
    static RPSysCoreControllerMgr* GetInstance() {
        return spInstance;
    }

    /**
     * @brief Initializes the controller manager singleton
     */
    static void create();

    /**
     * @brief Performs processing at the beginning of the frame
     */
    virtual void beginFrame() override; // at 0x8

    /**
     * @brief Performs processing at the end of the frame
     */
    virtual void endFrame() override; // at 0xC

    /**
     * @brief Finds the controller using the specified channel
     *
     * @param chan Remote channel
     */
    RPSysCoreController* findController(s32 chan) const;

    /**
     * @brief Prepares the controller system for a scene reset
     */
    void sceneReset();

    /**
     * @brief Enables pairing of controllers
     */
    void enableConnection() const;

    /**
     * @brief Disables pairing of controllers
     */
    void disableConnection() const;

    /**
     * @brief Sets this manager's controller search type
     */
    void setSearchType(ESearchType type) {
        mSearchType = type;
    }

    /**
     * @brief Tests whether DPD control is enabled for the specified channel
     *
     * @param chan Remote channel
     */
    static bool isDpdCtrlEnable(s32 chan) {
        return sDpdCtrlEnableFlag & (1 << chan);
    }

private:
    //! Minumum required work memory size
    static const u32 cMinWorkMemorySize = OS_MEM_KB_TO_B(1024);

private:
    /**
     * @brief Constructor
     */
    RPSysCoreControllerMgr();

    /**
     * @brief Controller connect callback
     *
     * @param arg Callback argument
     */
    static void connectCallback(const EGG::CoreControllerConnectArg& arg);

    /**
     * @brief WPAD clear device callback
     *
     * @param result WPAD sync result
     */
    static void clearDeviceCallback(s32 result);

    /**
     * @brief WPAD DPD control callback
     *
     * @param chan Remote channel
     * @param result WPAD DPD command
     */
    static void controlDpdCallback(s32 chan, s32 result);

    /**
     * @brief Finds the controller which last used the specified address
     *
     * @param addr Remote address
     * @param maxSearchNum Maximum number of controllers to search
     */
    RPSysCoreController* findControllerByAddress(const RPSysCoreAddress& addr,
                                                 int maxSearchNum) const;

    /**
     * @brief Finds the first controller which is available for a new connection
     *
     * @param connectOn Bitfield of newly connected controllers
     * @param connected Bitfield of controllers currently connected
     */
    RPSysCoreController* findFreeController(u16 connectOn, u16 connected) const;

private:
    //! Bitfield of controllers currently connected
    static u16 sConnectionFlag;
    //! Bitfield of controllers connected during the previous frame
    static u16 sPrevConnectionFlag;

    //! Bitfield of controllers with DPD control enabled
    static u16 sDpdCtrlEnableFlag;

    //! Whether WPADClearDevice has completed
    static bool sClearDeviceFlag;

    //! Class singleton instance
    static RPSysCoreControllerMgr* spInstance;

    //! Controller search type
    ESearchType mSearchType; // at 0x60

    //! Controller pairing manager
    RPSysPairingMgr* mpPairingMgr; // at 0x64
};

//! @}

#endif
