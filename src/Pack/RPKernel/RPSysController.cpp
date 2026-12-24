#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>

#include <egg/core.h>

#include <revolution/KPAD.h>
#include <revolution/WPAD.h>

#include <cmath>
#include <cstring>

//! Sensor height when the bar is above the TV
#define SENSOR_HEIGHT_TOP 0.15f
//! Sensor height when the bar is below the TV
#define SENSOR_HEIGHT_BOTTOM -0.35f

//! KPAD button repeat delay frequency
#define KPAD_DELAY_FREQ 1.5f
//! KPAD button repeat pulse frequency
#define KPAD_PULSE_FREQ 12.0f

/**
 * @brief Default play radius parameters for each extended status
 */
const f32 RPSysCoreController::cDefaultExStatusPlayRadius[cExStatus_Max] = {
    0.01f, // cExStatus_0
    0.1f,  // cExStatus_1
    0.1f,  // cExStatus_2
    0.1f,  // cExStatus_3
};

/**
 * @brief Default sensitivity parameters for each extended status
 */
const f32 RPSysCoreController::cDefaultExStatusSensitivity[cExStatus_Max] = {
    0.1f,   // cExStatus_0
    0.015f, // cExStatus_1
    0.05f,  // cExStatus_2
    0.02f,  // cExStatus_3
};

/**
 * @brief Next player index
 */
s16 RPSysCoreController::sNextPlayerNo = 0;

/**
 * @brief Active (main player) controller
 */
RPSysCoreController* RPSysCoreController::spActiveController = NULL;

/**
 * @brief Active (main player) controller address
 */
RPSysCoreAddress RPSysCoreController::sActiveAddress;

/**
 * @brief Whether a controller has disconnected in this scene
 */
bool RPSysCoreController::sDisconnectOccurred = false;

/**
 * @brief Sensor bar height level
 */
f32 RPSysCoreController::sSensorHeight = SENSOR_HEIGHT_TOP;

/******************************************************************************
 *
 * ParamStack
 *
 ******************************************************************************/

/**
 * @brief Constructor
 */
RPSysCoreController::ParamStack::ParamStack()
    : mSP(0), mInitialPlayRadius(0.0f), mInitialSensitivity(0.0f) {

    for (int i = 0; i < cMaxNumStack; i++) {
        mPlayRadiusStack[i] = 0.0f;
        mSensitivityStack[i] = 0.0f;
    }
}

/**
 * @brief Clears the parameter stack
 */
void RPSysCoreController::ParamStack::reset() {
    mSP = 0;

    for (int i = 0; i < cMaxNumStack; i++) {
        mPlayRadiusStack[i] = 0.0f;
        mSensitivityStack[i] = 0.0f;
    }

    mPlayRadiusStack[0] = mInitialPlayRadius;
    mSensitivityStack[0] = mInitialSensitivity;
}

/**
 * @brief Sets the initial parameters
 *
 * @param playRadius DPD play radius
 * @param sensitivity DPD sensitivity
 */
void RPSysCoreController::ParamStack::configure(f32 playRadius,
                                                f32 sensitivity) {
    mInitialPlayRadius = playRadius;
    mInitialSensitivity = sensitivity;
}

/**
 * @brief Sets the current parameters
 *
 * @param playRadius DPD play radius
 * @param sensitivity DPD sensitivity
 */
void RPSysCoreController::ParamStack::set(f32 playRadius, f32 sensitivity) {
    RP_ASSERT(mSP >= 0 && mSP < cMaxNumStack);

    mPlayRadiusStack[mSP] = playRadius;
    mSensitivityStack[mSP] = sensitivity;
}

/**
 * @brief Pushes the current parameter set onto this stack
 */
void RPSysCoreController::ParamStack::push() {
    ++mSP;

    RP_ASSERT(mSP >= 0 && mSP < cMaxNumStack);

    if (mSP >= 0 && mSP < cMaxNumStack) {
        mPlayRadiusStack[mSP] = mInitialPlayRadius;
        mSensitivityStack[mSP] = mInitialSensitivity;
    }
}

/**
 * @brief Pops the top parameter set from this stack
 */
void RPSysCoreController::ParamStack::pop() {
    if (mSP > 0) {
        mSP--;
    }
}

/******************************************************************************
 *
 * ExStatus
 *
 ******************************************************************************/

/**
 * @brief Performs smoothing on an acceleration component
 *
 * @param pAcc Value to modify
 * @param acc2 Smoothing target
 * @param playRadius Smoothing threshold
 * @param sensitivity Smoothing rate
 */
static void CalcAcc(f32* pAcc, f32 acc2, f32 playRadius, f32 sensitivity) {
    f32 f1;
    f32 f2 = acc2 - *pAcc;

    if (f2 < 0.0f) {
        f1 = -f2;
    } else {
        f1 = f2;
    }

    if (f1 >= playRadius) {
        f1 = 1.0f;
    } else {
        f1 /= playRadius;
        f1 *= f1;
        f1 *= f1;
    }

    f1 *= sensitivity;
    *pAcc += f1 * f2;
}

/**
 * @brief Constructor
 */
RPSysCoreController::ExStatus::ExStatus()
    : mPlayRadius(0.0f), mSensitivity(1.0f) {

    std::memset(mCoreStatus, 0, sizeof(mCoreStatus));
}

/**
 * @brief Sets the current parameters
 *
 * @param playRadius Acceleration smoothing threshold
 * @param sensitivity Acceleration smoothing rate
 */
void RPSysCoreController::ExStatus::set(f32 playRadius, f32 sensitivity) {
    mPlayRadius = playRadius;
    mSensitivity = sensitivity;
}

/**
 * @brief Updates the controller input state
 *
 * @param pStatusArray Controller sample set
 * @param count Number of controller samples
 */
void RPSysCoreController::ExStatus::calc(const EGG::CoreStatus* pStatusArray,
                                         s32 count) {
    Vec prev = mCoreStatus[0].acc;

    for (s32 i = count - 1; i >= 0; i--) {
        RP_ASSERT(i < KPAD_MAX_READ_BUFS);

        EGG::CoreStatus* pOut = &mCoreStatus[i];
        Vec acc = prev;

        CalcAcc(&acc.x, pStatusArray[i].acc.x, mPlayRadius, mSensitivity);
        CalcAcc(&acc.y, pStatusArray[i].acc.y, mPlayRadius, mSensitivity);
        CalcAcc(&acc.z, pStatusArray[i].acc.z, mPlayRadius, mSensitivity);
        pOut->acc = acc;

        pOut->acc_value =
            std::sqrtf(acc.x * acc.x + acc.y * acc.y + acc.z * acc.z);

        prev.x -= acc.x;
        prev.y -= acc.y;
        prev.z -= acc.z;

        pOut->acc_speed =
            std::sqrtf(prev.x * prev.x + prev.y * prev.y + prev.z * prev.z);

        prev = acc;
    }
}

/******************************************************************************
 *
 * RPSysCoreAddress
 *
 ******************************************************************************/

/**
 * @brief Controller address work buffer
 */
u8 RPSysCoreAddress::sAddrWork[WPAD_ADDR_LEN] = {};

/**
 * @brief Constructor
 */
RPSysCoreAddress::RPSysCoreAddress() {
    reset();
}

/**
 * @brief Clears the controller address
 */
void RPSysCoreAddress::reset() {
    for (int i = 0; i < WPAD_ADDR_LEN; i++) {
        mData[i] = 0;
    }
}

/**
 * @brief Attempts to read the address of the specified controller
 *
 * @param chan Controller remote channel
 * @return Success
 */
bool RPSysCoreAddress::read(s32 chan) {
    int attempts = 0;
    bool success = false;

    do {
        WPADGetAddress(chan, sAddrWork);
        attempts++;
        success = false;

        for (int j = 0; j < WPAD_ADDR_LEN; j++) {
            mData[j] = sAddrWork[j];
        }

        for (int j = 0; j < WPAD_ADDR_LEN; j++) {
            if (mData[j] != 0) {
                success = true;
                break;
            }
        }
    } while (!success && attempts < cReadRetryNum);

    return success;
}

/**
 * @brief Sets the value of this controller address
 *
 * @param pData New controller address
 */
void RPSysCoreAddress::set(const u8* pData) {
    std::memcpy(mData, pData, sizeof(mData));
}

/**
 * @brief Gets the specified digit of this address
 *
 * @param idx Digit index
 */
u8 RPSysCoreAddress::get(int idx) const {
    RP_ASSERT(idx >= 0 && idx < WPAD_ADDR_LEN);
    return mData[idx];
}

/**
 * @brief Tests whether this controller address is valid
 */
bool RPSysCoreAddress::isValid() const {
    bool valid = false;

    for (int i = 0; i < WPAD_ADDR_LEN; i++) {
        if (mData[i] != 0) {
            valid = true;
            break;
        }
    }

    return valid;
}

/**
 * @brief Tests whether two controller addresses are equivalent
 *
 * @param other Other controller address
 */
bool RPSysCoreAddress::isSame(const RPSysCoreAddress& other) const {
    bool same = true;

    for (int i = 0; i < WPAD_ADDR_LEN; i++) {
        if (mData[i] != other.mData[i]) {
            same = false;
            break;
        }
    }

    return same;
}

/******************************************************************************
 *
 * RPSysCoreInfo
 *
 ******************************************************************************/

/**
 * @brief Constructor
 */
RPSysCoreInfo::RPSysCoreInfo() {
    reset();
}

/**
 * @brief Clears this controller information
 */
void RPSysCoreInfo::reset() {
    std::memset(this, 0, sizeof(*this));
    mFlags = 0; // double clear :p
}

/**
 * @brief Tests whether the controller battery level is low
 */
bool RPSysCoreInfo::isLowBattery() const {
    bool isLow = false;

    if (mFlags & cFlag_GetInfoSuccess) {
        switch (battery) {
        case 0:
        case 1: {
            isLow = true;
            break;
        }

        default: {
            break;
        }
        }
    }

    return isLow;
}

/******************************************************************************
 *
 * RPSysCoreController
 *
 ******************************************************************************/

/**
 * @brief Creates a new controller object
 */
EGG::CoreController* RPSysCoreController::createCoreController() {
    RPSysCoreController* pController = new RPSysCoreController(sNextPlayerNo++);

    if (spActiveController == NULL) {
        pController->becomeActiveController();
    }

    return pController;
}

/**
 * @brief Initializes the controller system
 */
void RPSysCoreController::initialize() {
    RPSysCoreControllerMgr::setCoreControllerFactory(createCoreController);
    RPSysCoreControllerMgr::create();

    f32 delay = 1.0f / KPAD_DELAY_FREQ;
    f32 pulse = 1.0f / KPAD_PULSE_FREQ;

    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        KPADSetSensorHeight(i, sSensorHeight);
        KPADSetBtnRepeat(i, delay, pulse);
    }

    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->createRumbleMgr();
    }

    sDisconnectOccurred = false;
}

/**
 * @brief Tests whether the sensor bar is positioned above the TV
 */
bool RPSysCoreController::isSensorBarTop() {
    return WPADGetSensorBarPosition() == WPAD_SENSOR_BAR_TOP;
}

/**
 * @brief Applies global controller settings
 */
void RPSysCoreController::applySetting() {
    if (isSensorBarTop()) {
        sSensorHeight = SENSOR_HEIGHT_TOP;
    } else {
        sSensorHeight = SENSOR_HEIGHT_BOTTOM;
    }

    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        KPADSetSensorHeight(i, sSensorHeight);
    }
}

/**
 * @brief Prepares the controller system for a scene reset
 */
void RPSysCoreController::sceneReset() {
    RP_GET_INSTANCE(RPSysCoreControllerMgr)->sceneReset();
}

/**
 * @brief Forcibly turns on the sensor bar
 */
void RPSysCoreController::forceSensorBarPowerOn() {
    WPADSetSensorBarPower(TRUE);
}

/**
 * @brief Prepares the controller system for a new scene
 */
void RPSysCoreController::initScene() {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->mPosParamStack.reset();
        RP_GET_CORE_CTRL(i)->mHoriParamStack.reset();
        RP_GET_CORE_CTRL(i)->mDistParamStack.reset();
        RP_GET_CORE_CTRL(i)->mAccParamStack.reset();
        RP_GET_CORE_CTRL(i)->resetDpdCtrlStack();
    }

    forceSensorBarPowerOn();
    sDisconnectOccurred = false;
}

/**
 * @brief Constructor
 *
 * @param playerNo Player ID
 */
RPSysCoreController::RPSysCoreController(s32 playerNo) {
    mWPADProbeResult = WPAD_ERR_NO_CONTROLLER;
    mEvent = cEvent_None;
    mPlayerNo = playerNo;

    mCursorTrig = 0;
    mCursorHoldTime = 0;
    mPrevCursorHold = 0;
    mCursorButtons = cCursorButtons;
    mCursorRepeatDelay = cCursorRepeatDelay;
    mCursorRepeatRate = cCursorRepeatRate;

    mOutOfScreen = cOutOfScreen_None;
    mAccVYMin = 0.0f;
    mAccVYMax = 0.0f;
    mAccVYValidNum = 0;

    resetDpdCtrlStack();

    mPosParamStack.configure(0.06f, 1.0f);
    mHoriParamStack.configure(0.0f, 1.0f);
    mDistParamStack.configure(0.0f, 1.0f);
    mAccParamStack.configure(0.0f, 1.0f);

    for (int i = 0; i < cExStatus_Max; i++) {
        setExAccParam(i, cDefaultExStatusPlayRadius[i],
                      cDefaultExStatusSensitivity[i]);
    }
}

/**
 * @brief Destructor
 */
RPSysCoreController::~RPSysCoreController() {}

/**
 * @brief Sets the parameters for the specified extended status
 *
 * @param idx Extended status index
 * @param threshold Smoothing threshold
 * @param rate Smoothing rate
 */
void RPSysCoreController::setExAccParam(int idx, f32 threshold, f32 rate) {
    RP_ASSERT(idx >= 0 && idx < cExStatus_Max);

    mExStatus[idx].set(threshold, rate);
}

/**
 * @brief Accesses the specified core status
 *
 * @param idx Extended status index
 * @param sample Core status sample index
 */
EGG::CoreStatus* RPSysCoreController::getExCoreStatus(int idx, int sample) {
    RP_ASSERT(idx >= 0 && idx < cExStatus_Max);
    RP_ASSERT(sample >= 0 && sample < KPAD_MAX_READ_BUFS);

    return mExStatus[idx].getCoreStatus(sample);
}

/**
 * @brief Performs processing at the beginning of the frame
 *
 * @param pStatus GameCube controller status (for debugging?)
 */
void RPSysCoreController::beginFrame(PADStatus* pStatus) {
    s32 devType;
    mWPADProbeResult = WPADProbe(mChannelID, &devType);

    if (mDpdCtrlStack[mDpdCtrlSP]) {
        KPADEnableDPD(mChannelID);
    } else {
        KPADDisableDPD(mChannelID);
    }

    KPADSetPosParam(mChannelID, //
                    mPosParamStack.getPlayRadius(),
                    mPosParamStack.getSensitivity());

    KPADSetHoriParam(mChannelID, //
                     mHoriParamStack.getPlayRadius(),
                     mHoriParamStack.getSensitivity());

    KPADSetDistParam(mChannelID, //
                     mDistParamStack.getPlayRadius(),
                     mDistParamStack.getSensitivity());

    KPADSetAccParam(mChannelID, //
                    mAccParamStack.getPlayRadius(),
                    mAccParamStack.getSensitivity());

    EGG::CoreController::beginFrame(pStatus);

    if (mWPADProbeResult == WPAD_ERR_NO_CONTROLLER) {
        getCoreStatus()->hold = 0;
        getCoreStatus()->trig = 0;
        getCoreStatus()->release = 0;
    }

    mCursorTrig = 0;
    u32 nowHold = mCursorButtons & getCoreStatus()->hold;

    if (nowHold == 0) {
        mPrevCursorHold = 0;
        mCursorHoldTime = 0;
    } else {
        u32 prevHold = mPrevCursorHold;

        if (prevHold == nowHold) {
            u32 time = ++mCursorHoldTime;

            if (time == mCursorRepeatDelay ||
                (time > mCursorRepeatDelay &&
                 (time - mCursorRepeatDelay) % mCursorRepeatRate == 0)) {

                mCursorTrig = nowHold;
            }
        } else {
            mPrevCursorHold = nowHold;
            mCursorHoldTime = 0;

            mCursorTrig = nowHold & (0xFFFFFFFF ^ prevHold);
        }
    }

    for (int i = 0; i < cExStatus_Max; i++) {
        mExStatus[i].calc(mCoreStatus, mKPADReadLength);
    }

    updateAccVYMinMax();
}

/**
 * @brief Becomes the active (main player) controller
 */
void RPSysCoreController::becomeActiveController() {
    spActiveController = this;
    sActiveAddress = mAddress;
}

/**
 * @brief Shuts down the controller system
 *
 * @param forIpl Whether the program is exiting to the IPL
 */
void RPSysCoreController::shutdownSystem(bool /* forIpl */) {}

/**
 * @brief Turns off the rumble motor in all controllers
 */
void RPSysCoreController::stopMotorAll() {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->stopMotor();
    }
}

/**
 * @brief Starts the specified rumble pattern
 *
 * @param pattern Rumble pattern
 */
void RPSysCoreController::rumble(ERumblePattern pattern) {
    switch (pattern) {
    case cRumblePattern_Cursor: {
        startPatternRumble("****--------", sizeof("****--------") - 1);
        break;
    }

    case cRumblePattern_Connect:
    case cRumblePattern_2:
    case cRumblePattern_Change: {
        startPatternRumble("***-***---*", sizeof("***-***---*") - 1);
        break;
    }

    default: {
        break;
    }
    }
}

/**
 * @brief Tests whether this controller's base device (no extension) is a
 * Wii Remote controller
 */
bool RPSysCoreController::isCoreBaseDevice() const {
    bool isCore = false;

    if (mWPADProbeResult != WPAD_ERR_NO_CONTROLLER) {
        switch (getDevType()) {
        case EGG::cDEV_CORE:
        case EGG::cDEV_FREESTYLE:
        case EGG::cDEV_CLASSIC:
        case EGG::cDEV_FUTURE:
        case EGG::cDEV_NOT_SUPPORTED:
        case EGG::cDEV_UNKNOWN: {
            isCore = true;
            break;
        }

        case EGG::cDEV_NOT_FOUND:
        case EGG::cDEV_NULL:
        default: {
            break;
        }
        }
    }

    return isCore;
}

/**
 * @brief Enables pairing of controllers
 */
void RPSysCoreController::enableConnection() {
    RP_GET_INSTANCE(RPSysCoreControllerMgr)->enableConnection();
}

/**
 * @brief Disables pairing of controllers
 */
void RPSysCoreController::disableConnection() {
    RP_GET_INSTANCE(RPSysCoreControllerMgr)->disableConnection();
}

/**
 * @brief Assigns a new WPAD channel and address to this controller
 *
 * @param chan New WPAD channel
 * @param address New controller address
 */
void RPSysCoreController::set(s32 chan, const RPSysCoreAddress& address) {
    RP_ASSERT(chan >= WPAD_CHAN0 && chan <= WPAD_CHAN3);

    mChannelID = chan;
    mAddress = address;
}

/**
 * @brief Toggles whether DPD control is enabled
 *
 * @param enable Whether to enable DPD control
 */
void RPSysCoreController::enableDpdCtrl(bool enable) {
    if (mDpdCtrlSP >= 0 && mDpdCtrlSP < cMaxNumDpdCtrlStack) {
        mDpdCtrlStack[mDpdCtrlSP] = enable;
    }
}

/**
 * @brief Disables DPD control for all controllers
 */
void RPSysCoreController::disableDpdCtrlAll() {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->enableDpdCtrl(false);
    }
}

/**
 * @brief Resets the state of the DPD control stack
 */
void RPSysCoreController::resetDpdCtrlStack() {
    mDpdCtrlSP = 0;

    for (int i = 0; i < cMaxNumDpdCtrlStack; i++) {
        mDpdCtrlStack[i] = true;
    }
}

/**
 * @brief Pushes a new value to the DPD control stack
 *
 * @param enable Whether to enable DPD control
 */
void RPSysCoreController::pushDpdCtrlStack(bool enable) {
    ++mDpdCtrlSP;
    RP_ASSERT(mDpdCtrlSP >= 0 && mDpdCtrlSP < cMaxNumDpdCtrlStack);

    if (mDpdCtrlSP >= 0 && mDpdCtrlSP < cMaxNumDpdCtrlStack) {
        mDpdCtrlStack[mDpdCtrlSP] = enable;
    }
}

/**
 * @brief Pushes a new value to the DPD control stack for all controllers
 *
 * @param enable Whether to enable DPD control
 */
void RPSysCoreController::pushDpdCtrlStackAll(bool enable) {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->pushDpdCtrlStack(enable);
    }
}

/**
 * @brief Pops the top value from the DPD control stack
 */
void RPSysCoreController::popDpdCtrlStack() {
    if (mDpdCtrlSP > 0) {
        mDpdCtrlSP--;
    }

    RP_ASSERT(mDpdCtrlSP >= 0 && mDpdCtrlSP < cMaxNumDpdCtrlStack);
}

/**
 * @brief Pops the top value from the DPD control stack for all controllers
 */
void RPSysCoreController::popDpdCtrlStackAll() {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->popDpdCtrlStack();
    }
}

/**
 * @brief Tests whether DPD control was enabled at the previous stack level
 */
bool RPSysCoreController::isPrevDpdCtrlEnable() {
    s16 prev = mDpdCtrlSP - 1;

    if (prev < 0) {
        prev = 0;
    }

    return mDpdCtrlStack[prev];
}

/**
 * @brief Sets the KPAD position parameters
 *
 * @param playRadius Play radius parameter
 * @param sensitivity Sensitivity parameter
 */
void RPSysCoreController::setPosParam(f32 playRadius, f32 sensitivity) {
    mPosParamStack.set(playRadius, sensitivity);
}

/**
 * @brief Sets the KPAD horizon parameters
 *
 * @param playRadius Play radius parameter
 * @param sensitivity Sensitivity parameter
 */
void RPSysCoreController::setHoriParam(f32 playRadius, f32 sensitivity) {
    mHoriParamStack.set(playRadius, sensitivity);
}

/**
 * @brief Sets the KPAD distance parameters
 *
 * @param playRadius Play radius parameter
 * @param sensitivity Sensitivity parameter
 */
void RPSysCoreController::setDistParam(f32 playRadius, f32 sensitivity) {
    mDistParamStack.set(playRadius, sensitivity);
}

/**
 * @brief Sets the KPAD acceleration parameters
 *
 * @param playRadius Play radius parameter
 * @param sensitivity Sensitivity parameter
 */
void RPSysCoreController::setAccParam(f32 playRadius, f32 sensitivity) {
    mAccParamStack.set(playRadius, sensitivity);
}

/**
 * @brief Pushes the current KPAD parameter set onto the stack for all
 * controllers
 */
void RPSysCoreController::pushKPADParamStackAll() {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->mPosParamStack.push();
        RP_GET_CORE_CTRL(i)->mHoriParamStack.push();
        RP_GET_CORE_CTRL(i)->mDistParamStack.push();
        RP_GET_CORE_CTRL(i)->mAccParamStack.push();
    }
}

/**
 * @brief Pops the top KPAD parameter set from the stack for all controllers
 */
void RPSysCoreController::popKPADParamStackAll() {
    for (int i = 0; i < RP_MAX_CONTROLLERS; i++) {
        RP_GET_CORE_CTRL(i)->mPosParamStack.pop();
        RP_GET_CORE_CTRL(i)->mHoriParamStack.pop();
        RP_GET_CORE_CTRL(i)->mDistParamStack.pop();
        RP_GET_CORE_CTRL(i)->mAccParamStack.pop();
    }
}

/**
 * @brief Updates the vertical Y acceleration statistics
 */
void RPSysCoreController::updateAccVYMinMax() {
    if (getCoreStatus()->getDPDValidFlag() == 2) {
        if (mAccVYValidNum < cMaxAccVYValidNum) {
            mAccVYValidNum++;
        }

        mAccVYMin += (getCoreStatus()->acc_vertical.y - mAccVYMin) * 0.05f;
        mAccVYMax += (getCoreStatus()->acc_vertical.y - mAccVYMax) * 0.05f;
    } else {
        mAccVYValidNum = 0;
    }

    if (mAccVYValidNum >= cMaxAccVYValidNum) {
        if (getCoreStatus()->acc_vertical.y < mAccVYMin) {
            mAccVYMin = getCoreStatus()->acc_vertical.y;
        }

        if (getCoreStatus()->acc_vertical.y > mAccVYMax) {
            mAccVYMax = getCoreStatus()->acc_vertical.y;
        }
    }

    if (getCoreStatus()->getDPDValidFlag() == 0) {
        if (getCoreStatus()->acc_vertical.y > (mAccVYMin + mAccVYMax) * 0.5f) {
            mOutOfScreen = cOutOfScreen_Top;
        } else {
            mOutOfScreen = cOutOfScreen_Bottom;
        }
    } else {
        mOutOfScreen = cOutOfScreen_None;
    }
}

/**
 * @brief WPADGetInfoAsync callback
 *
 * @param chan Remote channel
 * @param result WPAD library result
 */
void RPSysCoreController::getInfoCallback(s32 chan, s32 result) {
    RPSysCoreController* p =
        RP_GET_INSTANCE(RPSysCoreControllerMgr)->findController(chan);

    if (p == NULL) {
        return;
    }

    if (result == WPAD_ERR_OK) {
        p->mCoreInfo.mFlags |= RPSysCoreInfo::cFlag_GetInfoSuccess;
    }

    p->mCoreInfo.mFlags |= RPSysCoreInfo::cFlag_GetInfoFinish;
}

/**
 * @brief Attempts to read the controller information
 *
 * @return Success
 */
bool RPSysCoreController::requestCoreInfoAsync() {
    bool success = false;
    mCoreInfo.reset();

    s32 result = WPADGetInfoAsync(mChannelID, &mCoreInfo, getInfoCallback);
    if (result == WPAD_ERR_OK) {
        success = true;
    } else {
        mCoreInfo.mFlags |= RPSysCoreInfo::cFlag_GetInfoFinish;
    }

    return success;
}
