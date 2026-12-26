#include <Pack/RPGraphics.h>

#include <egg/math.h>

#include <nw4r/g3d.h>

/**
 * @brief Allocator used for model-related allocations
 */
RPGrpModelResManager* RPGrpModelResManager::spCurrent = NULL;

/**
 * @brief Constructor
 */
RPGrpModelResManager::RPGrpModelResManager() {}

/**
 * @brief Initializes the manager state
 */
void RPGrpModelResManager::Configure() {
    mBufferMax = 0;
    mpData = NULL;
}

/**
 * @brief Allocates memory to hold the specified amount of resources
 *
 * @param num Resource list capacity
 */
void RPGrpModelResManager::CreateResourceList(u16 num) {
    if (mBufferMax > 0) {
        return;
    }

    if (num <= 0) {
        return;
    }

    mpData = new Data[num];
    mBufferMax = num;

    for (int i = 0; i < num; i++) {
        RPGrpHandle handle = static_cast<RPGrpHandle>(i);
        mpData[handle].Reset();
    }
}

/**
 * @brief Releases the specified resource
 *
 * @param handle Resource handle
 */
void RPGrpModelResManager::Terminate(RPGrpHandle handle) {
    switch (mpData[handle].type) {
    case Type_ResFile: {
        nw4r::g3d::ResFile file = GetData<Type_ResFile>(handle);

        file.Release();
        file.Terminate();
        break;
    }

    default: {
        break;
    }
    }

    mpData[handle].Reset();
}

/**
 * @brief Releases all resources
 */
void RPGrpModelResManager::TerminateAll() {
    for (RPGrpHandle handle = 0; handle < mBufferMax; handle++) {
        Terminate(handle);
    }
}

/**
 * @brief Searches the resource list for the specified data
 *
 * @param pBinary Binary resource data
 * @return Resource handle, or -1 if not found
 */
int RPGrpModelResManager::SearchData(void* pBinary) const {
    for (int i = 0; i < mBufferMax; i++) {
        if (mpData[i].pBinary == pBinary) {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Creates a new resource from the specified data
 *
 * @param type Resource type
 * @param pBinary Binary resource data
 * @param userData User-specific data
 * @return New resource handle
 */
RPGrpHandle RPGrpModelResManager::CreateData(Type type, void* pBinary,
                                             u32 userData) {
    for (int i = 0; i < mBufferMax; i++) {
        if (mpData[i].pBinary == pBinary) {
            return static_cast<RPGrpHandle>(i);
        }
    }

    RPGrpHandle handle = static_cast<RPGrpHandle>(mBufferMax);
    while (handle > 0 && GetType(--handle) != Type_None) {
        ;
    }

    InternalCreateData(handle, type, pBinary, userData);
    return handle;
}

/**
 * @brief Gets the raw data of the specified resource subfile
 *
 * @param type Subfile type
 * @param handle File resource handle
 * @param pName Subfile name
 */
void* RPGrpModelResManager::GetPtr(Type type, RPGrpHandle handle,
                                   const char* pName) const {
    switch (type) {
    case Type_ResMdl: {
        return const_cast<nw4r::g3d::ResMdlData*>(
            GetData<Type_ResMdl>(handle, pName).ptr());
    }

    case Type_ResPltt: {
        return const_cast<nw4r::g3d::ResPlttData*>(
            GetData<Type_ResPltt>(handle, pName).ptr());
    }

    case Type_ResTex: {
        return const_cast<nw4r::g3d::ResTexData*>(
            GetData<Type_ResTex>(handle, pName).ptr());
    }

    case Type_ResAnmChr: {
        return const_cast<nw4r::g3d::ResAnmChrData*>(
            GetData<Type_ResAnmChr>(handle, pName).ptr());
    }

    case Type_ResAnmVis: {
        return const_cast<nw4r::g3d::ResAnmVisData*>(
            GetData<Type_ResAnmVis>(handle, pName).ptr());
    }

    case Type_ResAnmClr: {
        return const_cast<nw4r::g3d::ResAnmClrData*>(
            GetData<Type_ResAnmClr>(handle, pName).ptr());
    }

    case Type_ResAnmTexPat: {
        return const_cast<nw4r::g3d::ResAnmTexPatData*>(
            GetData<Type_ResAnmTexPat>(handle, pName).ptr());
    }

    case Type_ResAnmTexSrt: {
        return const_cast<nw4r::g3d::ResAnmTexSrtData*>(
            GetData<Type_ResAnmTexSrt>(handle, pName).ptr());
    }

    case Type_ResAnmShp: {
        return const_cast<nw4r::g3d::ResAnmShpData*>(
            GetData<Type_ResAnmShp>(handle, pName).ptr());
    }

    case Type_ResAnmScn: {
        return const_cast<nw4r::g3d::ResAnmScnData*>(
            GetData<Type_ResAnmScn>(handle, pName).ptr());
    }

    default: {
        return NULL;
    }
    }
}

/**
 * @brief Gets the raw data of the specified resource subfile
 *
 * @param type Subfile type
 * @param handle File resource handle
 * @param index Subfile index
 */
void* RPGrpModelResManager::GetPtr(Type type, RPGrpHandle handle,
                                   int index) const {
    switch (type) {
    case Type_ResMdl: {
        return GetData<Type_ResFile>(handle).GetResMdl(index).ptr();
    }

    case Type_ResPltt: {
        return GetData<Type_ResFile>(handle).GetResPltt(index).ptr();
    }

    case Type_ResTex: {
        return GetData<Type_ResFile>(handle).GetResTex(index).ptr();
    }

    case Type_ResAnmChr: {
        return GetData<Type_ResFile>(handle).GetResAnmChr(index).ptr();
    }

    case Type_ResAnmVis: {
        return GetData<Type_ResFile>(handle).GetResAnmVis(index).ptr();
    }

    case Type_ResAnmClr: {
        return GetData<Type_ResFile>(handle).GetResAnmClr(index).ptr();
    }

    case Type_ResAnmTexPat: {
        return GetData<Type_ResFile>(handle).GetResAnmTexPat(index).ptr();
    }

    case Type_ResAnmTexSrt: {
        return GetData<Type_ResFile>(handle).GetResAnmTexSrt(index).ptr();
    }

    case Type_ResAnmShp: {
        return GetData<Type_ResFile>(handle).GetResAnmShp(index).ptr();
    }

    case Type_ResAnmScn: {
        return GetData<Type_ResFile>(handle).GetResAnmScn(index).ptr();
    }

    default: {
        return NULL;
    }
    }
}

void RPGrpModelResManager::InternalCreateData(RPGrpHandle handle, Type type,
                                              void* pBinary, u32 userData) {
    Data& data = mpData[handle];
    data.pBinary = pBinary;
    data.type = type;
    data.userData = userData;

    switch (type) {
    case Type_ResFile: {
        nw4r::g3d::ResFile* pResFile = new nw4r::g3d::ResFile(data.pBinary);
        pResFile->CheckRevision();
        pResFile->Init();
        pResFile->Bind(*pResFile);

        for (int i = 0; i < pResFile->GetResAnmScnNumEntries(); i++) {
            nw4r::g3d::ResAnmScn scn = pResFile->GetResAnmScn(i);
            scn.Bind(scn);
        }

        data.pRes = pResFile;
        break;
    }

    case Type_ResMdl: {
        nw4r::g3d::ResMdl* pObject = new nw4r::g3d::ResMdl();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResMdl(pBinary);
        break;
    }

    case Type_ResPltt: {
        nw4r::g3d::ResPltt* pObject = new nw4r::g3d::ResPltt();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResPltt(pBinary);
        break;
    }

    case Type_ResTex: {
        nw4r::g3d::ResTex* pObject = new nw4r::g3d::ResTex();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResTex(pBinary);
        break;
    }

    case Type_ResAnmChr: {
        nw4r::g3d::ResAnmChr* pObject = new nw4r::g3d::ResAnmChr();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmChr(pBinary);
        break;
    }

    case Type_ResAnmVis: {
        nw4r::g3d::ResAnmVis* pObject = new nw4r::g3d::ResAnmVis();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmVis(pBinary);
        break;
    }

    case Type_ResAnmClr: {
        nw4r::g3d::ResAnmClr* pObject = new nw4r::g3d::ResAnmClr();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmClr(pBinary);
        break;
    }

    case Type_ResAnmTexPat: {
        nw4r::g3d::ResAnmTexPat* pObject = new nw4r::g3d::ResAnmTexPat();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmTexPat(pBinary);
        break;
    }

    case Type_ResAnmTexSrt: {
        nw4r::g3d::ResAnmTexSrt* pObject = new nw4r::g3d::ResAnmTexSrt();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmTexSrt(pBinary);
        break;
    }

    case Type_ResAnmShp: {
        nw4r::g3d::ResAnmShp* pObject = new nw4r::g3d::ResAnmShp();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmShp(pBinary);
        break;
    }

    case Type_ResAnmScn: {
        nw4r::g3d::ResAnmScn* pObject = new nw4r::g3d::ResAnmScn();
        data.pRes = pObject;
        *pObject = nw4r::g3d::ResAnmScn(pBinary);
        break;
    }

    case Type_Image: {
        ResType<Type_Image>::TRes* pObject = new ResType<Type_Image>::TRes;
        data.pRes = pObject;
        *pObject = static_cast<EGG::ResTIMG*>(pBinary);
        break;
    }

    default: {
        break;
    }
    }
}

/**
 * @brief Tests whether the specified resource subfile exists
 *
 * @param type Subfile type
 * @param handle File resource handle
 * @param pName Subfile name
 */
bool RPGrpModelResManager::HasFile(Type type, RPGrpHandle handle,
                                   const char* pName) const {
    switch (type) {
    case Type_ResMdl: {
        return GetData<Type_ResMdl>(handle, pName).IsValid();
    }

    case Type_ResPltt: {
        return GetData<Type_ResPltt>(handle, pName).IsValid();
    }

    case Type_ResTex: {
        return GetData<Type_ResTex>(handle, pName).IsValid();
    }

    case Type_ResAnmChr: {
        return GetData<Type_ResAnmChr>(handle, pName).IsValid();
    }

    case Type_ResAnmVis: {
        return GetData<Type_ResAnmVis>(handle, pName).IsValid();
    }

    case Type_ResAnmClr: {
        return GetData<Type_ResAnmClr>(handle, pName).IsValid();
    }

    case Type_ResAnmTexPat: {
        return GetData<Type_ResAnmTexPat>(handle, pName).IsValid();
    }

    case Type_ResAnmTexSrt: {
        return GetData<Type_ResAnmTexSrt>(handle, pName).IsValid();
    }

    case Type_ResAnmShp: {
        return GetData<Type_ResAnmShp>(handle, pName).IsValid();
    }

    case Type_ResAnmScn: {
        return GetData<Type_ResAnmScn>(handle, pName).IsValid();
    }

    default: {
        return false;
    }
    }
}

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
void RPGrpModelResManager::GetResultTransform(
    RPGrpHandle handle, u16 idx, f32 frame, EGG::Matrix34f* pRotTrans,
    EGG::Vector3f* pTrans, EGG::Vector3f* pRotate, EGG::Vector3f* pScale) {

    switch (mpData[handle].type) {
    case Type_ResAnmChr: {
        InternalGetResultTransform(GetData<Type_ResAnmChr>(handle), idx, frame,
                                   pRotTrans, pTrans, pRotate, pScale);
        break;
    }

    default: {
        break;
    }
    }
}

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
void RPGrpModelResManager::InternalGetResultTransform(
    const nw4r::g3d::ResAnmChr chr, u16 idx, f32 frame,
    EGG::Matrix34f* pRotTrans, EGG::Vector3f* pTrans, EGG::Vector3f* pRotate,
    EGG::Vector3f* pScale) {

    nw4r::g3d::ChrAnmResult result;
    chr.GetAnmResult(&result, idx, frame);

    if (pRotTrans != NULL) {
        result.GetRotTrans(pRotTrans);
    }

    if (pScale != NULL) {
        result.GetScale(pScale);
    }

    if (pTrans != NULL) {
        result.GetTranslate(pTrans);
    }

    if (pRotate != NULL) {
        result.GetRotateDeg(pRotate);
    }
}
