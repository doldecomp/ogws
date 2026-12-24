#ifndef RP_KERNEL_CONTROLLER_H
#define RP_KERNEL_CONTROLLER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>

#include <egg/core.h>

#include <revolution/KPAD.h>
#include <revolution/WPAD.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Helper macro to access core controllers
 */
#define RP_GET_CORE_CTRL(N)                                                    \
    static_cast<RPSysCoreController*>(                                         \
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(N))

/******************************************************************************
 *
 * RPSysCoreAddress
 *
 ******************************************************************************/

/**
 * @brief Wii Remote controller MAC address
 */
class RPSysCoreAddress {
public:
    /**
     * @brief Constructor
     */
    RPSysCoreAddress();

    /**
     * @brief Clears the controller address
     */
    void reset();

    /**
     * @brief Attempts to read the address of the specified controller
     *
     * @param chan Controller remote channel
     * @return Success
     */
    bool read(s32 chan);

    /**
     * @brief Sets the value of this controller address
     *
     * @param pData New controller address
     */
    void set(const u8* pData);

    /**
     * @brief Gets the specified digit of this address
     *
     * @param idx Digit index
     */
    u8 get(int idx) const;

    /**
     * @brief Tests whether this controller address is valid
     */
    bool isValid() const;

    /**
     * @brief Tests whether two controller addresses are equivalent
     *
     * @param other Other controller address
     */
    bool isSame(const RPSysCoreAddress& other) const;

private:
    //! Maximum number of attempts at reading a controller's address
    static const int cReadRetryNum = 1000;

private:
    //! Controller address work buffer
    static u8 sAddrWork[WPAD_ADDR_LEN];

    //! Remote address
    u8 mData[WPAD_ADDR_LEN]; // at 0x0
};

/******************************************************************************
 *
 * RPSysCoreInfo
 *
 ******************************************************************************/

/**
 * @brief Wii Remote controller information
 */
class RPSysCoreInfo : public WPADInfo {
    // Controller manages the flags
    friend class RPSysCoreController;

public:
    /**
     * @brief Constructor
     */
    RPSysCoreInfo();

    /**
     * @brief Clears this controller information
     */
    void reset();

    /**
     * @brief Tests whether the controller battery level is low
     */
    bool isLowBattery() const;

    /**
     * @brief Tests whether the latest information request has finished
     */
    bool isGetInfoFinish() const {
        return mFlags & cFlag_GetInfoFinish;
    }

private:
    /**
     * @brief Information flags
     */
    enum {
        cFlag_GetInfoSuccess = 1 << 0, //!< WPADGetInfoAsync succeeded
        cFlag_GetInfoFinish = 1 << 1,  //!< WPADGetInfoAsync finished
    };

private:
    //! Information flags
    u16 mFlags; // at 0x18
};

/******************************************************************************
 *
 * RPSysCoreController
 *
 ******************************************************************************/

/**
 * @brief Wii Remote controller state
 */
class RPSysCoreController : public EGG::CoreController,
                            public IRPSysHostIOSocket {
    // Manager accesses internal state
    friend class RPSysCoreControllerMgr;

public:
    /**
     * @brief Screen edge where the pointer was lost
     */
    enum EOutOfScreen {
        cOutOfScreen_None,   //!< Pointer is on-screen
        cOutOfScreen_Bottom, //!< Pointer went below the screen
        cOutOfScreen_Top,    //!< Pointer went above the screen
    };

    /**
     * @brief Rumble pattern
     */
    enum ERumblePattern {
        cRumblePattern_Cursor,  //!< Cursor action
        cRumblePattern_Connect, //!< Controller connected
        cRumblePattern_2,
        cRumblePattern_Change, //!< Active player change
    };

    /**
     * @brief KPAD parameter stack
     */
    class ParamStack {
    public:
        /**
         * @brief Constructor
         */
        ParamStack();

        /**
         * @brief Clears the parameter stack
         */
        void reset();

        /**
         * @brief Sets the initial parameters
         *
         * @param playRadius DPD play radius
         * @param sensitivity DPD sensitivity
         */
        void configure(f32 playRadius, f32 sensitivity);

        /**
         * @brief Sets the current parameters
         *
         * @param playRadius DPD play radius
         * @param sensitivity DPD sensitivity
         */
        void set(f32 playRadius, f32 sensitivity);

        /**
         * @brief Pushes the current parameter set onto this stack
         */
        void push();

        /**
         * @brief Pops the top parameter set from this stack
         */
        void pop();

        /**
         * @brief Gets the current play radius parameter
         */
        f32 getPlayRadius() const {
            return mPlayRadiusStack[mSP];
        }

        /**
         * @brief Gets the current sensitivity parameter
         */
        f32 getSensitivity() const {
            return mSensitivityStack[mSP];
        }

    private:
        //! Stack capacity
        static const int cMaxNumStack = 8;

    private:
        //! Stack size
        s16 mSP; // at 0x0

        //! Initial play radius parameter
        f32 mInitialPlayRadius; // at 0x4
        //! Initial sensitivity parameter
        f32 mInitialSensitivity; // at 0x8

        //! Play radius parameter stack
        f32 mPlayRadiusStack[cMaxNumStack]; // at 0xC
        //! Sensitivity parameter stack
        f32 mSensitivityStack[cMaxNumStack]; // at 0x2C
    };

    /**
     * @brief CoreStatus extension with acceleration smoothing
     */
    class ExStatus {
    public:
        /**
         * @brief Constructor
         */
        ExStatus();

        /**
         * @brief Sets the current parameters
         *
         * @param playRadius Acceleration smoothing threshold
         * @param sensitivity Acceleration smoothing rate
         */
        void set(f32 playRadius, f32 sensitivity);

        /**
         * @brief Gets the specified core status
         *
         * @param idx Core status index
         */
        EGG::CoreStatus* getCoreStatus(int idx) {
            return &mCoreStatus[idx];
        }

        /**
         * @brief Updates the controller input state
         *
         * @param pStatusArray Controller sample set
         * @param count Number of controller samples
         */
        void calc(const EGG::CoreStatus* pStatusArray, s32 count);

    private:
        //! Smoothing threshold
        f32 mPlayRadius; // at 0x0
        //! Smoothing rate
        f32 mSensitivity; // at 0x4

        //! Input samples
        EGG::CoreStatus mCoreStatus[KPAD_MAX_READ_BUFS]; // at 0x8
    };

    //! Buttons considered for cursor auto-repeat
    static const u32 cCursorButtons =
        EGG::cCORE_BUTTON_UP | EGG::cCORE_BUTTON_DOWN |    //
        EGG::cCORE_BUTTON_LEFT | EGG::cCORE_BUTTON_RIGHT | //
        EGG::cCORE_FSSTICK_UP | EGG::cCORE_FSSTICK_DOWN |  //
        EGG::cCORE_FSSTICK_LEFT | EGG::cCORE_FSSTICK_RIGHT;

public:
    /**
     * @brief Initializes the controller system
     */
    static void initialize();

    /**
     * @brief Tests whether the sensor bar is positioned above the TV
     */
    static bool isSensorBarTop();

    /**
     * @brief Applies global controller settings
     */
    static void applySetting();

    /**
     * @brief Prepares the controller system for a scene reset
     */
    static void sceneReset();

    /**
     * @brief Forcibly turns on the sensor bar
     */
    static void forceSensorBarPowerOn();

    /**
     * @brief Prepares the controller system for a new scene
     */
    static void initScene();

    /**
     * @brief Constructor
     *
     * @param playerNo Player ID
     */
    explicit RPSysCoreController(s32 playerNo);

    /**
     * @brief Destructor
     */
    virtual ~RPSysCoreController() override; // at 0x14

    /**
     * @brief Sets the KPAD position parameters
     *
     * @param playRadius Play radius parameter
     * @param sensitivity Sensitivity parameter
     */
    virtual void setPosParam(f32 playRadius,
                             f32 sensitivity) override; // at 0x8

    /**
     * @brief Sets the KPAD horizon parameters
     *
     * @param playRadius Play radius parameter
     * @param sensitivity Sensitivity parameter
     */
    virtual void setHoriParam(f32 playRadius,
                              f32 sensitivity) override; // at 0xC

    /**
     * @brief Sets the KPAD distance parameters
     *
     * @param playRadius Play radius parameter
     * @param sensitivity Sensitivity parameter
     */
    virtual void setDistParam(f32 playRadius,
                              f32 sensitivity) override; // at 0x10

    /**
     * @brief Sets the KPAD acceleration parameters
     *
     * @param playRadius Play radius parameter
     * @param sensitivity Sensitivity parameter
     */
    virtual void setAccParam(f32 playRadius,
                             f32 sensitivity) override; // at 0x14

    /**
     * @brief Performs processing at the beginning of the frame
     *
     * @param pStatus GameCube controller status (for debugging?)
     */
    virtual void beginFrame(PADStatus* pStatus = NULL) override; // at 0x18

    /**
     * @brief Sets the parameters for the specified extended status
     *
     * @param idx Extended status index
     * @param threshold Smoothing threshold
     * @param rate Smoothing rate
     */
    void setExAccParam(int idx, f32 threshold, f32 rate);

    /**
     * @brief Accesses the specified core status
     *
     * @param idx Extended status index
     * @param sample Core status sample index
     */
    EGG::CoreStatus* getExCoreStatus(int idx, int sample);

    /**
     * @brief Shuts down the controller system
     *
     * @param forIpl Whether the program is exiting to the IPL
     */
    static void shutdownSystem(bool forIpl);

    /**
     * @brief Turns off the rumble motor in all controllers
     */
    static void stopMotorAll();

    /**
     * @brief Starts the specified rumble pattern
     *
     * @param pattern Rumble pattern
     */
    void rumble(ERumblePattern pattern);

    /**
     * @brief Tests whether this controller's base device (no extension) is a
     * Wii Remote controller
     */
    bool isCoreBaseDevice() const;

    /**
     * @brief Enables pairing of controllers
     */
    static void enableConnection();

    /**
     * @brief Disables pairing of controllers
     */
    static void disableConnection();

    /**
     * @brief Toggles whether DPD control is enabled
     *
     * @param enable Whether to enable DPD control
     */
    void enableDpdCtrl(bool enable);

    /**
     * @brief Disables DPD control for all controllers
     */
    static void disableDpdCtrlAll();

    /**
     * @brief Resets the state of the DPD control stack
     */
    void resetDpdCtrlStack();

    /**
     * @brief Pushes a new value to the DPD control stack
     *
     * @param enable Whether to enable DPD control
     */
    void pushDpdCtrlStack(bool enable);

    /**
     * @brief Pushes a new value to the DPD control stack for all controllers
     *
     * @param enable Whether to enable DPD control
     */
    static void pushDpdCtrlStackAll(bool enable);

    /**
     * @brief Pops the top value from the DPD control stack
     */
    void popDpdCtrlStack();

    /**
     * @brief Pops the top value from the DPD control stack for all controllers
     */
    static void popDpdCtrlStackAll();

    /**
     * @brief Tests whether DPD control was enabled at the previous stack level
     */
    bool isPrevDpdCtrlEnable();

    /**
     * @brief Pushes the current KPAD parameter set onto the stack for all
     * controllers
     */
    static void pushKPADParamStackAll();

    /**
     * @brief Pops the top KPAD parameter set from the stack for all controllers
     */
    static void popKPADParamStackAll();

    /**
     * @brief Attempts to read the controller information
     *
     * @return Success
     */
    bool requestCoreInfoAsync();

    /**
     * @brief Accesses the active (main player) controller
     */
    static RPSysCoreController* getActiveController() {
        return spActiveController;
    }

    /**
     * @brief Tests whether a controller has disconnected in this scene
     */
    static bool isDisconnectOccurred() {
        return sDisconnectOccurred;
    }

    /**
     * @brief Gets this controller's player index
     */
    s32 getPlayerNo() const {
        return mPlayerNo;
    }

    /**
     * @brief Gets this controller's pressed cursor buttons
     */
    u32 getCursorTrig() const {
        return mCursorTrig;
    }

    /**
     * @brief Gets the screen edge where the pointer was lost
     */
    EOutOfScreen getOutOfScreen() const {
        return mOutOfScreen;
    }

    /**
     * @brief Accesses this controller's information
     */
    const RPSysCoreInfo& getCoreInfo() const {
        return mCoreInfo;
    }

    /**
     * @brief Accesses this controller's MAC address
     */
    RPSysCoreAddress& getAddress() {
        return mAddress;
    }
    /**
     * @brief Accesses this controller's MAC address (const-view)
     */
    const RPSysCoreAddress& getAddress() const {
        return mAddress;
    }

private:
    /**
     * @brief Controller event
     */
    enum EEvent {
        cEvent_None,       //!< Nothing happened
        cEvent_Connect,    //!< Connected this frame
        cEvent_Disconnect, //!< Disconnected this frame
    };

    /**
     * @brief Extended status ID
     */
    enum EExStatus {
        cExStatus_0,
        cExStatus_1,
        cExStatus_2,
        cExStatus_3,

        cExStatus_Max,
    };

    //! DPD control stack size
    static const int cMaxNumDpdCtrlStack = 8;

    //! Number of samples required to update the vertical-Y acceleration range
    static const u32 cMaxAccVYValidNum = 100;

    //! Cursor auto-repeat delay, in frames
    static const u32 cCursorRepeatDelay = 40;
    //! Cursor auto-repeat rate, in frames
    static const u32 cCursorRepeatRate = 5;

private:
    /**
     * @brief Creates a new controller object
     */
    static EGG::CoreController* createCoreController();

    /**
     * @brief Becomes the active (main player) controller
     */
    void becomeActiveController();

    /**
     * @brief Assigns a new WPAD channel and address to this controller
     *
     * @param chan New WPAD channel
     * @param address New controller address
     */
    void set(s32 chan, const RPSysCoreAddress& address);

    /**
     * @brief Updates the vertical Y acceleration statistics
     */
    DECOMP_INLINE void updateAccVYMinMax();

    /**
     * @brief WPADGetInfoAsync callback
     *
     * @param chan Remote channel
     * @param result WPAD library result
     */
    static void getInfoCallback(s32 chan, s32 result);

private:
    //! Default play radius parameters for each extended status
    static const f32 cDefaultExStatusPlayRadius[cExStatus_Max];
    //! Default sensitivity parameters for each extended status
    static const f32 cDefaultExStatusSensitivity[cExStatus_Max];

    //! Next player index
    static s16 sNextPlayerNo;

    //! Active (main player) controller
    static RPSysCoreController* spActiveController;
    //! Active (main player) controller address
    static RPSysCoreAddress sActiveAddress;

    //! Whether a controller has disconnected in this scene
    static bool sDisconnectOccurred;

    //! Sensor bar height level
    static f32 sSensorHeight;

    //! Last result from WPADProbe
    s32 mWPADProbeResult; // at 0x900
    //! Controller event
    EEvent mEvent; // at 0x904
    //! Assigned player ID
    s32 mPlayerNo; // at 0x908

    //! Pressed cursor buttons
    u32 mCursorTrig; // at 0x90C
    //! How long the cursor buttons have been held
    u32 mCursorHoldTime; // at 0x910
    //! Cursor buttons held during the previous frame
    u32 mPrevCursorHold; // at 0x914
    //! Controller buttons to consider for cursor auto-repeat
    u32 mCursorButtons; // at 0x918
    //! Delay for cursor auto-repeat
    u32 mCursorRepeatDelay; // at 0x91C
    //! Rate for cursor auto-repeat
    u32 mCursorRepeatRate; // at 0x920

    //! Screen edge where the pointer was lost
    EOutOfScreen mOutOfScreen; // at 0x924
    //! Minimum vertical Y acceleration
    f32 mAccVYMin; // at 0x928
    //! Maximum vertical Y acceleration
    f32 mAccVYMax; // at 0x92C
    //! Number of vertical Y samples taken for averaging
    u16 mAccVYValidNum; // at 0x930

    //! DPD control stack size
    s16 mDpdCtrlSP; // at 0x932
    //! DPD control stack space
    bool mDpdCtrlStack[cMaxNumDpdCtrlStack]; // at 0x934

    //! KPAD position parameter stack
    ParamStack mPosParamStack; // at 0x93C
    //! KPAD horizon parameter stack
    ParamStack mHoriParamStack; // at 0x988
    //! KPAD distance parameter stack
    ParamStack mDistParamStack; // at 0x9D4
    //! KPAD acceleration parameter stack
    ParamStack mAccParamStack; // at 0xA20

    //! Controller information
    RPSysCoreInfo mCoreInfo; // at 0xA6C
    //! Extended controller status
    ExStatus mExStatus[cExStatus_Max]; // at 0xA88
    //! MAC address
    RPSysCoreAddress mAddress; // at 0x2BA8
};

//! @}

#endif
