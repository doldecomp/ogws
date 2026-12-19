#ifndef RP_KERNEL_KOKESHI_H
#define RP_KERNEL_KOKESHI_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/RPSysAvatar.h>

#include <egg/math.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Mii avatar doll
 */
class RPSysKokeshi : public RPSysAvatar {
public:
    /**
     * @brief Constructor
     *
     * @param pGenInfo Mii generation parameters
     */
    explicit RPSysKokeshi(const RPSysKokeshiGenInfo* pGenInfo);

    /**
     * @brief Destructor
     */
    virtual ~RPSysKokeshi() override; // at 0x8

    /**
     * @brief Loads the assets necessary for this avatar
     *
     * @param pOverloadInfo Avatar overload parameters
     */
    virtual void LoadResource(const RPSysKokeshiOverloadInfo* pOverloadInfo =
                                  NULL) override; // at 0xC

    /**
     * @brief Applies all lightmap textures to this avatar
     *
     * @param scene Model scene index
     */
    virtual void ApplyLightTexture(u8 scene) override; // at 0x10

    /**
     * @brief Gets the transformation matrix of the head joint
     *
     * @param[out] pDst Transformation matrix
     */
    void GetHeadJointMtx(EGG::Matrix34f* pDst);

    /**
     * @brief Gets the transformation matrix of the left hand joint
     *
     * @param[out] pDst Transformation matrix
     */
    void GetLeftHandJointMtx(EGG::Matrix34f* pDst);

    /**
     * @brief Gets the transformation matrix of the right hand joint
     *
     * @param[out] pDst Transformation matrix
     */
    void GetRightHandJointMtx(EGG::Matrix34f* pDst);

    /**
     * @brief Gets this doll's head model
     */
    RPGrpModel* GetHeadModel() const {
        return mpHeadModel;
    }

    /**
     * @brief Gets this doll's body model
     */
    RPGrpModel* GetBodyModel() const {
        return mpBodyModel;
    }

    /**
     * @brief Gets this doll's left-hand model
     */
    RPGrpModel* GetLeftHandModel() const {
        return mpLeftHandModel;
    }

    /**
     * @brief Gets this doll's right-hand model
     */
    RPGrpModel* GetRightHandModel() const {
        return mpRightHandModel;
    }

private:
    /**
     * @brief Performs post-constructor initialization
     */
    void Construct();

private:
    //! Face model
    RPGrpModel* mpHeadModel; // at 0xA4
    //! Avatar body model
    RPGrpModel* mpBodyModel; // at 0xA8
    //! Left-hand model
    RPGrpModel* mpLeftHandModel; // at 0xAC
    //! Right-hand model
    RPGrpModel* mpRightHandModel; // at 0xB0
};

//! @}

#endif
