#include <Pack/RPKernel.h>

#include <RVLFaceLib.h>

/**
 * @brief Constructor
 */
RPSysKokeshiGenInfo::RPSysKokeshiGenInfo() {
    mGenType = RPSysKokeshiManager::cGenType_Invalid;
    mPlayerNo = 0;

    mBodyType = 0;
    mHandType = RPSysKokeshiManager::cHandType_Sphere;

    mViewNum = 1;
    mTypeOption = 0;
    mBufferOption = 0;

    mWidth = 128;
    mHeight = 128;

    mResolution = RFLResolution_128;
    mExpressionFlag = RFLExpFlag_Normal;

    mOverSampling = false;
    mIconBGType = RFLIconBG_Favorite;
    mIconBGColor.r = mIconBGColor.g = mIconBGColor.b = mIconBGColor.a = 0;
    mIconView = RPSysKokeshiManager::cIconView_Front;
    mIconExpression = RFLExp_Normal;
    mEdge = false;
    mEdgeColor.r = mEdgeColor.g = mEdgeColor.b = mEdgeColor.a = 0;
    mEdgeWidth = 0;
}

/**
 * @brief Destructor
 */
RPSysKokeshiGenInfo::~RPSysKokeshiGenInfo() {}
