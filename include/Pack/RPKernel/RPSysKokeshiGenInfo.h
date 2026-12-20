#ifndef RP_KERNEL_KOKESHI_GEN_INFO_H
#define RP_KERNEL_KOKESHI_GEN_INFO_H
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>

#include <RVLFaceLib.h>

#include <revolution/GX.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Mii generation parameters
 */
class RPSysKokeshiGenInfo {
private:
    //! Type of Mii to generate
    RPSysKokeshiManager::GenType mGenType; // at 0x0
    //! Player index
    u8 mPlayerNo; // at 0x4
    //! Mii storage location
    RPSysKokeshiLocation mLocation; // at 0x8

    //! Body model to use
    u16 mBodyType; // at 0x18
    //! Hand model to use
    u32 mHandType; // at 0x1C

    //! Number of views to allocate
    u8 mViewNum; // at 0x20
    //! RP model type option flags
    u32 mTypeOption; // at 0x24
    //! NW4R model buffer option flags
    u32 mBufferOption; // at 0x28

    //! Texture width for icons
    u16 mWidth; // at 0x2C
    //! Texture height for icons
    u16 mHeight; // at 0x2E

    //! Resolution for models and textures
    RFLResolution mResolution; // at 0x30
    //! Set of facial expressions to support
    u32 mExpressionFlag; // at 0x34

    //! Render icons at double size and downscale
    BOOL mOverSampling; // at 0x38
    //! Background type to use for icons
    RFLIconBGType mIconBGType; // at 0x3C
    //! Background color to use for icons
    GXColor mIconBGColor; // at 0x40
    //! Camera viewpoint to use for icons
    RPSysKokeshiManager::IconView mIconView; // at 0x44
    //! Facial expression to use for icons
    RFLExpression mIconExpression; // at 0x48
    //! Draw an edge outline around icons
    BOOL mEdge; // at 0x4C
    //! Edge color to use for icons
    GXColor mEdgeColor; // at 0x50
    //! Width of the icon edge, in pixels
    u16 mEdgeWidth; // at 0x54

public:
    /**
     * @brief Constructor
     */
    RPSysKokeshiGenInfo();

    /**
     * @brief Destructor
     */
    virtual ~RPSysKokeshiGenInfo(); // at 0x8

    /**
     * @brief Gets the type of Mii to generate
     */
    RPSysKokeshiManager::GenType GetGenType() const {
        return mGenType;
    }
    /**
     * @brief Sets the type of Mii to generate
     *
     * @param genType Generation type
     */
    void SetGenType(RPSysKokeshiManager::GenType genType) {
        mGenType = genType;
    }

    /**
     * @brief Gets the player index
     */
    u8 GetPlayerNo() const {
        return mPlayerNo;
    }
    /**
     * @brief Sets the player index
     *
     * @param playerNo Player index
     */
    void SetPlayerNo(u8 playerNo) {
        mPlayerNo = playerNo;
    }

    /**
     * @brief Gets the Mii storage location
     */
    const RPSysKokeshiLocation& GetLocation() const {
        return mLocation;
    }
    /**
     * @brief Sets the Mii storage location
     *
     * @param location Mii storage location
     */
    void SetLocation(const RPSysKokeshiLocation& location) {
        mLocation = location;
    }

    /**
     * @brief Gets the body model type to use
     */
    u16 GetBodyType() const {
        return mBodyType;
    }
    /**
     * @brief Sets the body model type to use
     *
     * @param bodyType Body model type
     */
    void SetBodyType(u16 bodyType) {
        mBodyType = bodyType;
    }

    /**
     * @brief Gets the hand model type to use
     */
    u32 GetHandType() const {
        return mHandType;
    }
    /**
     * @brief Sets the hand model type to use
     *
     * @param handType Hand model type
     */
    void SetHandType(u32 handType) {
        mHandType = handType;
    }

    /**
     * @brief Gets the number of model views to allocate
     */
    u8 GetViewNum() const {
        return mViewNum;
    }
    /**
     * @brief Sets the number of model views to allocate
     *
     * @param viewNum Model view count
     */
    void SetViewNum(u8 viewNum) {
        mViewNum = viewNum;
    }

    /**
     * @brief Gets the model type option flags
     */
    u32 GetTypeOption() const {
        return mTypeOption;
    }
    /**
     * @brief Sets the model type option flags
     *
     * @param typeOption Model type option flags
     */
    void SetTypeOption(u32 typeOption) {
        mTypeOption = typeOption;
    }

    /**
     * @brief Gets the model buffer option flags
     */
    u32 GetBufferOption() const {
        return mBufferOption;
    }
    /**
     * @brief Sets the model buffer option flags
     *
     * @param bufferOption Model buffer option flags
     */
    void SetBufferOption(u32 bufferOption) {
        mBufferOption = bufferOption;
    }

    /**
     * @brief Gets the texture width for icons
     */
    u16 GetWidth() const {
        return mWidth;
    }
    /**
     * @brief Sets the texture width for icons
     *
     * @param width Texture width
     */
    void SetWidth(u16 width) {
        mWidth = width;
    }

    /**
     * @brief Gets the texture height for icons
     */
    u16 GetHeight() const {
        return mHeight;
    }
    /**
     * @brief Sets the texture height for icons
     *
     * @param height Texture height
     */
    void SetHeight(u16 height) {
        mHeight = height;
    }

    /**
     * @brief Gets the resolution for models and textures
     */
    RFLResolution GetResolution() const {
        return mResolution;
    }
    /**
     * @brief Sets the resolution for models and textures
     *
     * @param resolution Resolution
     */
    void SetResolution(RFLResolution resolution) {
        mResolution = resolution;
    }

    /**
     * @brief Gets the set of facial expressions to support
     */
    u32 GetExpressionFlag() const {
        return mExpressionFlag;
    }
    /**
     * @brief Sets the set of facial expressions to support
     *
     * @param exprFlag Expression flags
     */
    void SetExpressionFlag(u32 exprFlag) {
        mExpressionFlag = exprFlag;
    }

    /**
     * @brief Tests whether to render icons at double size and downscaled
     */
    bool IsOverSampling() const {
        return mOverSampling;
    }
    /**
     * @brief Sets whether to render icons at double size and downscaled
     *
     * @param overSample Whether to enable texture oversampling
     */
    void SetOverSampling(bool overSample) {
        mOverSampling = overSample;
    }

    /**
     * @brief Gets the background type to use for icons
     */
    RFLIconBGType GetIconBGType() const {
        return mIconBGType;
    }
    /**
     * @brief Sets the background type to use for icons
     *
     * @param bgType Background type
     */
    void SetIconBGType(RFLIconBGType bgType) {
        mIconBGType = bgType;
    }

    /**
     * @brief Gets the background color to use for icons
     */
    const GXColor& GetIconBGColor() const {
        return mIconBGColor;
    }
    /**
     * @brief Sets the background color to use for icons
     *
     * @param color Background color
     */
    void SetIconBGColor(const GXColor& color) {
        mIconBGColor = color;
    }

    /**
     * @brief Gets the camera view to use for icons
     */
    RPSysKokeshiManager::IconView GetIconView() const {
        return mIconView;
    }
    /**
     * @brief Sets the camera view to use for icons
     *
     * @param view Icon camera view
     */
    void SetIconView(RPSysKokeshiManager::IconView view) {
        mIconView = view;
    }

    /**
     * @brief Get the expression to use for icons
     */
    RFLExpression GetIconExpression() const {
        return mIconExpression;
    }
    /**
     * @brief Sets the expression to use for icons
     *
     * @param expression Icon expression
     */
    void SetIconExpression(RFLExpression expression) {
        mIconExpression = expression;
    }

    /**
     * @brief Tests whether to draw an edge outline around icons
     */
    bool IsEdge() const {
        return mEdge;
    }
    /**
     * @brief Sets whether to draw an edge outline around icons
     *
     * @param edge Whether to draw an edge outline
     */
    void SetEdge(bool edge) {
        mEdge = edge;
    }

    /**
     * @brief Gets the edge color to use for icons
     */
    const GXColor& GetEdgeColor() const {
        return mEdgeColor;
    }
    /**
     * @brief Sets the edge color to use for icons
     *
     * @param color Icon edge color
     */
    void SetEdgeColor(const GXColor& color) {
        mEdgeColor = color;
    }

    /**
     * @brief Gets the width of the icon edge, in pixels
     */
    u16 GetEdgeWidth() const {
        return mEdgeWidth;
    }
    /**
     * @brief Sets the width of the icon edge, in pixels
     *
     * @param width Icon edge width
     */
    void SetEdgeWidth(u16 width) {
        mEdgeWidth = width;
    }
};

//! @}

#endif
