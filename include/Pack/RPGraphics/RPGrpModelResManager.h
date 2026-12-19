#ifndef RP_GRAPHICS_MODEL_RES_MANAGER_H
#define RP_GRAPHICS_MODEL_RES_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>

#include <egg/gfx.h>
#include <egg/math.h>

#include <nw4r/g3d.h>

//! @addtogroup rp_graphics
//! @{

//! Resource file handle
typedef u16 RPGrpHandle;

/**
 * @brief Model resource manager
 */
class RPGrpModelResManager {
public:
    /**
     * @brief Resource file type
     */
    enum Type {
        Type_None,

        // TODO(kiwi) My best guess is raw data outside of ResFile
        Type_Mdl,
        Type_Pltt,
        Type_Tex,
        Type_AnmChr,
        Type_AnmVis,
        Type_AnmClr,
        Type_AnmTexPat,
        Type_AnmTexSrt,
        Type_AnmShp,
        Type_AnmScn,

        //! JSystem texture (.bti)
        Type_Image,

        Type_ResFile,
        Type_ResMdl,
        Type_ResPltt,
        Type_ResTex,
        Type_ResAnmChr,
        Type_ResAnmVis,
        Type_ResAnmClr,
        Type_ResAnmTexPat,
        Type_ResAnmTexSrt,
        Type_ResAnmShp,
        Type_ResAnmScn,

        Type_Max
    };

private:
    // Forward declarations
    struct Data;
    template <int N> struct Int2Type;
    template <Type E, typename TInt2Type = Int2Type<E> > struct ResType;

private:
    //! Resource file list
    Data* mpData; // at 0x0
    //! Capacity of the resource list
    u16 mBufferMax; // at 0x4

public:
    /**
     * @brief Gets the currently active instance
     */
    static RPGrpModelResManager* GetCurrent() {
        return spCurrent;
    }

    /**
     * @brief Constructor
     */
    RPGrpModelResManager();

    /**
     * @brief Destructor
     */
    virtual ~RPGrpModelResManager() {} // at 0x8

    /**
     * @brief Becomes the currently active instance
     */
    void BecomeCurrent() {
        spCurrent = this;
    }

    /**
     * @brief Clears the currently active instance
     */
    static void SetCurrentNull() {
        spCurrent = NULL;
    }

    /**
     * @brief Initializes the manager state
     */
    void Configure();

    /**
     * @brief Allocates memory to hold the specified amount of resources
     *
     * @param num Resource list capacity
     */
    void CreateResourceList(u16 num);

    /**
     * @brief Releases the specified resource
     *
     * @param handle Resource handle
     */
    void Terminate(RPGrpHandle handle);

    /**
     * @brief Releases all resources
     */
    void TerminateAll();

    /**
     * @brief Searches the resource list for the specified data
     *
     * @param pBinary Binary resource data
     * @return Resource handle, or -1 if not found
     */
    int SearchData(void* pBinary) const;

    /**
     * @brief Attempts to create a new resource from the specified data
     * @details If the resource already exists, this function returns the
     * existing handle.
     *
     * @param type Resource type
     * @param pBinary Binary resource data
     * @param userData User-specific data
     * @return New resource handle
     */
    RPGrpHandle CreateData(Type type, void* pBinary, u32 userData = 0);

    /**
     * @brief Attempts to create a new resource from the specified subfile
     * @details If the resource already exists, this function returns the
     * existing handle.
     *
     * @param type Subfile type
     * @param fileHandle File resource handle
     * @param pName Subfile name
     * @return New resource handle
     */
    RPGrpHandle CreateData(Type type, RPGrpHandle fileHandle,
                           const char* pName) {
        return CreateData(type, GetPtr(type, fileHandle, pName));
    }

    /**
     * @brief Gets the raw data of the specified resource subfile
     *
     * @param type Subfile type
     * @param handle File resource handle
     * @param pName Subfile name
     */
    void* GetPtr(Type type, RPGrpHandle handle, const char* pName) const;

    /**
     * @brief Gets the raw data of the specified resource subfile
     *
     * @param type Subfile type
     * @param handle File resource handle
     * @param index Subfile index
     */
    void* GetPtr(Type type, RPGrpHandle handle, int index) const;

    /**
     * @brief Tests whether the specified resource subfile exists
     *
     * @param type Subfile type
     * @param handle File resource handle
     * @param pName Subfile name
     */
    bool HasFile(Type type, RPGrpHandle handle, const char* pName) const;

    /**
     * @brief Gets an animation's transform result at the specified frame
     *
     * @param handle Animation resource handle
     * @param idx Animation node index
     * @param frame Animation frame
     * @param[out] pRotTrans Transformation matrix
     * @param[out] pTrans X/Y/Z translation
     * @param[out] pRotate X/Y/Z rotation (in degrees)
     * @param[out] pScale X/Y/Z scale
     */
    void GetResultTransform(RPGrpHandle handle, u16 idx, f32 frame,
                            EGG::Matrix34f* pRotTrans, EGG::Vector3f* pTrans,
                            EGG::Vector3f* pRotate, EGG::Vector3f* pScale);

    /**
     * @brief Gets an animation's transform result at the specified frame
     *
     * @param handle Animation resource handle
     * @param pName Animation node name
     * @param frame Animation frame
     * @param[out] pRotTrans Transformation matrix
     * @param[out] pTrans X/Y/Z translation
     * @param[out] pRotate X/Y/Z rotation (in degrees)
     * @param[out] pScale X/Y/Z scale
     */
    inline void GetResultTransform(RPGrpHandle handle, const char* pName,
                                   u16 idx, f32 frame,
                                   EGG::Matrix34f* pRotTrans,
                                   EGG::Vector3f* pTrans,
                                   EGG::Vector3f* pRotate,
                                   EGG::Vector3f* pScale);

    /**
     * @brief Gets the type of the resource acquired through the handle
     *
     * @param handle Resource handle
     */
    Type GetType(RPGrpHandle handle) const {
        RP_ASSERT(handle < mBufferMax);
        return mpData[handle].type;
    }

    /**
     * @brief Gets the specified NW4R resource using the file handle
     * @details The handle must refer to a resource of the requested type.
     *
     * @tparam E Resource type
     * @param handle File resource handle
     */
    template <Type E>                //
    inline typename ResType<E>::TRes //
    GetData(RPGrpHandle handle) const;

    /**
     * @brief Gets the specified NW4R resource using the file handle
     * @details This function accesses the resource at the specified index.
     *
     * @tparam E Resource type
     * @param handle File resource handle
     * @param idx Resource index
     */
    template <Type E>                //
    inline typename ResType<E>::TRes //
    GetData(RPGrpHandle handle, int idx) const;

    /**
     * @brief Gets the specified NW4R resource using the file handle
     * @details This function accesses the resource with the specified name.
     *
     * @tparam E Resource type
     * @param handle File resource handle
     * @param pName Resource name
     */
    template <Type E>                //
    inline typename ResType<E>::TRes //
    GetData(RPGrpHandle handle, const char* pName) const;

    /**
     * @brief Gets the specified NW4R resource using the file handle
     * @details This function accesses the resource at index zero.
     *
     * @tparam E Resource type
     * @param handle File resource handle
     */
    template <Type E> //
    inline bool HasFile(RPGrpHandle handle) const {
        return GetData<E>(handle).IsValid();
    }

    /**
     * @brief Gets the specified NW4R resource using the file handle
     * @details This function accesses the resource at the specified index.
     *
     * @tparam E Resource type
     * @param handle File resource handle
     * @param idx Resource index
     */
    template <Type E> //
    inline bool HasFile(RPGrpHandle handle, int idx) const {
        return GetData<E>(handle, idx).IsValid();
    }

    /**
     * @brief Gets the specified NW4R resource using the file handle
     * @details This function accesses the resource with the specified name.
     *
     * @tparam E Resource type
     * @param handle File resource handle
     * @param pName Resource name
     */
    template <Type E> //
    inline bool HasFile(RPGrpHandle handle, const char* pName) const {
        return GetData<E>(handle, pName).IsValid();
    }

private:
    /**
     * @brief Generic resource data
     */
    struct Data {
        //! File type
        Type type; // at 0x0
        //! Raw file data
        void* pBinary; // at 0x4
        //! NW4R resource
        void* pRes; // at 0x8
        //! User-specific data
        u32 userData; // at 0xC

        /**
         * @brief Clears this data
         */
        void Reset() {
            pBinary = NULL;
            pRes = NULL;
            type = Type_None;
            userData = 0;
        }
    };

private:
    /**
     * @brief Creates a new resource from the specified data
     *
     * @param handle Handle for the new resource
     * @param type Resource type
     * @param pBinary Binary resource data
     * @param userData User-specific data
     */
    void InternalCreateData(RPGrpHandle handle, Type type, void* pBinary,
                            u32 userData = 0);

    /**
     * @brief Gets an animation's transform result at the specified frame
     *
     * @param chr Animation resource
     * @param idx Animation node index
     * @param frame Animation frame
     * @param[out] pRotTrans Transformation matrix
     * @param[out] pTrans X/Y/Z translation
     * @param[out] pRotate X/Y/Z rotation (in degrees)
     * @param[out] pScale X/Y/Z scale
     */
    static void InternalGetResultTransform(const nw4r::g3d::ResAnmChr chr,
                                           u16 idx, f32 frame,
                                           EGG::Matrix34f* pRotTrans,
                                           EGG::Vector3f* pTrans,
                                           EGG::Vector3f* pRotate,
                                           EGG::Vector3f* pScale);

private:
    //! Allocator used for model-related allocations
    static RPGrpModelResManager* spCurrent;
};

/******************************************************************************
 *
 * ResType
 *
 ******************************************************************************/

/**
 * @brief Traits for RPGrpModelResManager::Type values
 */
template <RPGrpModelResManager::Type E, typename TInt2Type>
struct RPGrpModelResManager::ResType {
    typedef typename TInt2Type::TRes TRes;
};

/******************************************************************************
 *
 * Int2Type specializations
 *
 ******************************************************************************/

// Int2Type for nw4r::g3d::ResFile
template <>
struct RPGrpModelResManager::Int2Type<RPGrpModelResManager::Type_ResFile> {
    typedef const nw4r::g3d::ResFile TRes;
};

// Int2Type for JSystem textures (.bti)
template <>
struct RPGrpModelResManager::Int2Type<RPGrpModelResManager::Type_Image> {
    typedef EGG::ResTIMG* TRes;
};

// Int2Type for nw4r::g3d resources
#define X(Y)                                                                   \
    template <>                                                                \
    struct RPGrpModelResManager::Int2Type<RPGrpModelResManager::Type_##Y> {    \
        typedef const nw4r::g3d::Y TRes;                                       \
    };

X(ResMdl)
X(ResPltt)
X(ResTex)
X(ResAnmChr)
X(ResAnmVis)
X(ResAnmClr)
X(ResAnmTexPat)
X(ResAnmTexSrt)
X(ResAnmShp)
X(ResAnmScn)

#undef X

/******************************************************************************
 *
 * GetData
 *
 ******************************************************************************/

// GetData for accessing resources by handle
template <RPGrpModelResManager::Type E>
inline typename RPGrpModelResManager::ResType<E>::TRes
RPGrpModelResManager::GetData(RPGrpHandle handle) const {
    RP_ASSERT(handle < mBufferMax);
    RP_ASSERT(mpData[handle].type == E);

    return *static_cast<typename ResType<E>::TRes*>(mpData[handle].pRes);
}

// GetData for accessing resources by name/index
#define X(Y)                                                                   \
    template <>                                                                \
    inline RPGrpModelResManager::ResType<RPGrpModelResManager::Type_##Y>::TRes \
    RPGrpModelResManager::GetData<RPGrpModelResManager::Type_##Y>(             \
        RPGrpHandle handle, int idx) const {                                   \
                                                                               \
        return GetData<Type_ResFile>(handle).Get##Y(idx);                      \
    }                                                                          \
                                                                               \
    template <>                                                                \
    inline RPGrpModelResManager::ResType<RPGrpModelResManager::Type_##Y>::TRes \
    RPGrpModelResManager::GetData<RPGrpModelResManager::Type_##Y>(             \
        RPGrpHandle handle, const char* pName) const {                         \
                                                                               \
        RP_ASSERT_MSG(GetData<Type_ResFile>(handle).Get##Y(pName).IsValid(),   \
                      "File not found.");     \
                                                                               \
        return GetData<Type_ResFile>(handle).Get##Y(pName);                    \
    }

X(ResMdl)
X(ResPltt)
X(ResTex)
X(ResAnmChr)
X(ResAnmVis)
X(ResAnmClr)
X(ResAnmTexPat)
X(ResAnmTexSrt)
X(ResAnmShp)
X(ResAnmScn)

#undef X

/******************************************************************************
 *
 * Inline functions
 *
 ******************************************************************************/

/**
 * @brief Gets an animation's transform result at the specified frame
 *
 * @param handle Animation resource handle
 * @param pName Animation node name
 * @param frame Animation frame
 * @param[out] pRotTrans Transformation matrix
 * @param[out] pTrans X/Y/Z translation
 * @param[out] pRotate X/Y/Z rotation (in degrees)
 * @param[out] pScale X/Y/Z scale
 */
inline void RPGrpModelResManager::GetResultTransform(
    RPGrpHandle handle, const char* pName, u16 idx, f32 frame,
    EGG::Matrix34f* pRotTrans, EGG::Vector3f* pTrans, EGG::Vector3f* pRotate,
    EGG::Vector3f* pScale) {

    const nw4r::g3d::ResAnmChr chr =
        GetCurrent()->GetData<Type_ResAnmChr>(handle, pName);

    return InternalGetResultTransform(chr, idx, frame, pRotTrans, pTrans,
                                      pRotate, pScale);
}

//! @}

#endif
