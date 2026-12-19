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

    mViewNo = 1;
    mTypeOption = 0;
    mBufferOption = 0;

    mIconWidth = 128;
    mIconHeight = 128;

    mResolution = RFLResolution_128;
    mExprFlag = RFLExpFlag_Normal;

    mIconMipMap = false;
    mIconBGType = RFLIconBG_Favorite;
    mIconBGColor.r = mIconBGColor.g = mIconBGColor.b = mIconBGColor.a = 0;
    mIconView = RPSysKokeshiManager::cIconView_Front;
    mIconExpression = RFLExp_Normal;
    mIconEdge = false;
    mIconEdgeColor.r = mIconEdgeColor.g = mIconEdgeColor.b = mIconEdgeColor.a =
        0;
    mIconEdgeWidth = 0;
}

/**
 * @brief Destructor
 */
RPSysKokeshiGenInfo::~RPSysKokeshiGenInfo() {}
