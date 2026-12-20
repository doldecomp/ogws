#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

#include <revolution/GX.h>

#include <cstdio>
#include <cstring>

/**
 * @brief Player slot TEV colors
 */
const GXColor RPSysLayout::cPlayerColors[RP_MAX_CONTROLLERS] = {
    {0, 140, 255, 255},
    {255, 56, 56, 255},
    {16, 189, 13, 255},
    {255, 156, 0, 255},
};

/**
 * @brief CPU TEV color
 */
const GXColor RPSysLayout::cCpuColor = {175, 170, 152, 255};

/**
 * @brief Constructor
 */
RPSysLayout::RPSysLayout()
    : mFlags(0),
      mBaseScale(1.0f, 1.0f, 1.0f),
      mLocationAdjustScale(1.0f, 1.0f, 1.0f),
      mpNWLayout(NULL) {

    NW4R_UT_LIST_INIT(mAnmObjList, RPSysLytAnmObj);
    NW4R_UT_LIST_INIT(mDynamicAnmList, RPSysLytDynamicAnm);
}

/**
 * @brief Initializes the layout system
 */
void RPSysLayout::initialize() {
    nw4r::lyt::LytInit();
}

/**
 * @brief Parses the length portion of a dynamic animation string
 *
 * @param pLenStr Length encoded in text form
 */
s16 RPSysLayout::parseDynamicAnmLength(const char* pLenStr) {
    RP_ASSERT(pLenStr != NULL);

    s16 length = 0;

    for (s16 i = 0; i < cDynLen - 1; i++, pLenStr++) {
        s16 base = 1;
        for (s16 j = 0; j < (cDynLen - 1) - 1 - i; j++) {
            base *= 10;
        }

        if (*pLenStr >= '0' && *pLenStr <= '9') {
            length += (*pLenStr - '0') * base;
        }
    }

    return length;
}

/**
 * @brief Attempts to parse a dynamic animation string from a pane
 * @details The string must be stored in the pane's userdata field
 *
 * @param pPane Pane to check
 * @param[out] pDirection Dynamic animation direction
 * @param[out] pLength Dynamic animation length
 * @return Success
 */
bool RPSysLayout::checkDynamicAnmPane(
    nw4r::lyt::Pane* pPane, RPSysLytDynamicAnm::EDirection* pDirection,
    s16* pLength) {

    bool isDynAnm = false;
    const char* pUserData = pPane->GetUserData();
    const char* pUserDataEnd = pUserData + NW4R_LYT_PANE_USERDATA_LEN;

    while (pUserData != pUserDataEnd) {
        switch (*pUserData) {
        case 'u': {
            *pDirection = RPSysLytDynamicAnm::cDirection_Up;
            *pLength = parseDynamicAnmLength(pUserData + 1);
            pUserData += cDynLen;
            isDynAnm = true;
            break;
        }

        case 'd': {
            *pDirection = RPSysLytDynamicAnm::cDirection_Down;
            *pLength = parseDynamicAnmLength(pUserData + 1);
            pUserData += cDynLen;
            isDynAnm = true;
            break;
        }

        case 'l': {
            *pDirection = RPSysLytDynamicAnm::cDirection_Left;
            *pLength = parseDynamicAnmLength(pUserData + 1);
            pUserData += cDynLen;
            isDynAnm = true;
            break;
        }

        case 'r': {
            *pDirection = RPSysLytDynamicAnm::cDirection_Right;
            *pLength = parseDynamicAnmLength(pUserData + 1);
            pUserData += cDynLen;
            isDynAnm = true;
            break;
        }

        // This seems to a workaround for many layouts having "43" as the
        // userdata field. (Maybe artists noting a 4:3 aspect ratio?)
        case '4': {
            pUserData += 2;
            break;
        }

        case '\0': {
            // Force the loop to break next iteration
            pUserData = pUserDataEnd;
            break;
        }

        default: {
            RP_PANIC("Unknown Code(%02X)", *pUserData);
            break;
        }
        }
    }

    return isDynAnm;
}

/**
 * @brief Create dynamic animation objects for the specified pane
 * @note If the pane contains no dynamic animations, nothing will happen.
 *
 * @param pHeap Heap to use for allocations
 * @param pPane Pane expected to contain a dynamic animation
 */
void RPSysLayout::createDynamicAnm(EGG::Heap* pHeap, nw4r::lyt::Pane* pPane) {
    RPSysLytDynamicAnm::EDirection dir = RPSysLytDynamicAnm::cDirection_None;
    s16 length = 0;

    if (checkDynamicAnmPane(pPane, &dir, &length)) {
        RPSysLytDynamicAnm* pDynamicAnm =
            new (pHeap) RPSysLytDynamicAnm(pPane, dir, length);

        appendDynamicAnm(pDynamicAnm);
    }

    NW4R_UT_LINKLIST_FOREACH (it, pPane->GetChildList(), {
        nw4r::lyt::Pane* pChild = &*it;
        createDynamicAnm(pHeap, pChild);
    })
}

/**
 * @brief Allocates a large textbox buffer for the pane and its children
 *
 * @param pPane Root pane
 */
void RPSysLayout::allocStringBuffer(nw4r::lyt::Pane* pPane) {
    nw4r::lyt::TextBox* pTextBox =
        nw4r::ut::DynamicCast<nw4r::lyt::TextBox*>(pPane);

    if (pTextBox != NULL) {
        const wchar_t* pString = pTextBox->GetString();
        pTextBox->AllocStringBuffer(cStringBufferMax - 1);

        if (pString != NULL) {
            pTextBox->SetString(pString);
        }
    }

    NW4R_UT_LINKLIST_FOREACH (it, pPane->GetChildList(), {
        allocStringBuffer(&*it); //
    })
}

/**
 * @brief Creates a layout from the specified binary file
 *
 * @param pHeap Heap to use for allocations
 * @param pAccessor Layout resource accessor
 * @param pName Binary layout file name
 */
RPSysLayout* RPSysLayout::create(EGG::Heap* pHeap,
                                 RPSysLytResAccessor* pAccessor,
                                 const char* pName) {

    RP_ASSERT(pAccessor != NULL);
    RP_ASSERT(pName != NULL);

    if (pHeap == NULL) {
        pHeap = EGG::Heap::getCurrentHeap();
    }

    RPSysLayout* p = new (pHeap) RPSysLayout();

    if (p != NULL) {
        p->mpDrawInfo = new (pHeap) nw4r::lyt::DrawInfo();

        p->mpNWLayout = new (pHeap) nw4r::lyt::Layout();
        RP_ASSERT(p->mpNWLayout != NULL);

        // Take ownership of any layout allocations
        RPSysLytAllocator allocator(pHeap);
        nw4r::lyt::Layout::SetAllocator(&allocator);
        {
            void* pBinary = pAccessor->getResource(
                nw4r::lyt::ArcResourceAccessor::RES_TYPE_NAME, pName);

            RP_ASSERT(pBinary != NULL);

            p->mpNWLayout->Build(pBinary, pAccessor->mpNWAccessor);

            allocStringBuffer(p->getRootPane());
        }
        nw4r::lyt::Layout::SetAllocator(NULL);

        p->createDynamicAnm(pHeap, p->getRootPane());
        p->mpNWLayout->SetTagProcessor(RP_GET_INSTANCE(RPSysTagProcessor));

        p->mpDrawInfo->SetViewRect(p->mpNWLayout->GetLayoutRect());
        nw4r::math::MTX34 ident;
        nw4r::math::MTX34Identity(&ident);
        p->mpDrawInfo->SetViewMtx(ident);
        p->mpDrawInfo->SetLocationAdjust(true);
    }

    return p;
}

/**
 * @brief Creates a animation object from the specified binary file
 *
 * @param pHeap Heap to use for allocations
 * @param pAccessor Layout resource accessor
 * @param pName Binary animation file name
 */
RPSysLytAnmObj* RPSysLayout::createAnmObj(EGG::Heap* pHeap,
                                          RPSysLytResAccessor* pAccessor,
                                          const char* pName) {
    RP_ASSERT(pAccessor != NULL);
    RP_ASSERT(pName != NULL);

    if (pHeap == NULL) {
        pHeap = EGG::Heap::getCurrentHeap();
    }

    RPSysLytAnmObj* p = new (pHeap) RPSysLytAnmObj();

    if (p != NULL) {
        // Take ownership of any layout allocations
        RPSysLytAllocator allocator(pHeap);
        nw4r::lyt::Layout::SetAllocator(&allocator);
        {
            void* pBinary = pAccessor->getResource(
                nw4r::lyt::ArcResourceAccessor::RES_TYPE_NAME, pName);

            RP_ASSERT(pBinary != NULL);

            p->mpAnimTrans = mpNWLayout->CreateAnimTransform(
                pBinary, pAccessor->mpNWAccessor);

            p->mFrameCtrl.init(p->mpAnimTrans->GetFrameMax() - 1.0f);

            p->mNumAnimLinks = p->mpAnimTrans->GetAnimResource()->animContNum;
            p->mpAnimLinks =
                new (pHeap) nw4r::lyt::AnimationLink[p->mNumAnimLinks];
        }
        nw4r::lyt::Layout::SetAllocator(NULL);

        if (p->mpAnimTrans->IsLoopData()) {
            p->setPlayMode(RPSysFrameCtrl::cPlayMode_Loop);
        } else {
            p->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
        }

        appendAnmObj(p);
    }

    return p;
}

/**
 * @brief Binds a new animation object to this layout
 *
 * @param pAnmObj Animation object
 */
void RPSysLayout::bindAnmObj(RPSysLytAnmObj* pAnmObj) {
    RP_ASSERT(mpNWLayout != NULL);
    RP_ASSERT(pAnmObj != NULL);

    mpNWLayout->BindAnimation(pAnmObj->mpAnimTrans);
}

/**
 * @brief Unbinds an animation object from this layout
 *
 * @param pAnmObj Animation object
 */
void RPSysLayout::unbindAnmObj(RPSysLytAnmObj* pAnmObj) {
    RP_ASSERT(mpNWLayout != NULL);
    RP_ASSERT(pAnmObj != NULL);

    mpNWLayout->UnbindAnimation(pAnmObj->mpAnimTrans);
}

/**
 * @brief Unbinds all animation objects from this layout
 */
void RPSysLayout::unbindAllAnmObj() {
    mpNWLayout->UnbindAllAnimation();
}

/**
 * @brief Binds a new animation object to the specified pane
 * @details This function searches the pane tree of this layout
 *
 * @param pAnmObj Animation object
 * @param pName Pane name
 * @param recursive Whether to recursively resolve the animation target
 */
void RPSysLayout::bindAnmObjToPane(RPSysLytAnmObj* pAnmObj, const char* pName,
                                   bool recursive) {
    nw4r::lyt::Pane* pPane = findPane(pName);

    if (pPane != NULL) {
        pPane->BindAnimation(pAnmObj->mpAnimTrans, recursive);
    }
}

/**
 * @brief Binds a new animation object to the specified pane
 *
 * @param pAnmObj Animation object
 * @param pPane Target pane
 * @param recursive Whether to recursively resolve the animation target
 */
void RPSysLayout::bindAnmObjToPane(RPSysLytAnmObj* pAnmObj,
                                   nw4r::lyt::Pane* pPane, bool recursive) {
    RP_ASSERT(pAnmObj != NULL);
    RP_ASSERT(pPane != NULL);

    pPane->BindAnimation(pAnmObj->mpAnimTrans, recursive);
}

/**
 * @brief Finds the position of the ID suffix in the specified name
 *
 * @param pName Name string
 * @return Index of the ID suffix
 */
s32 RPSysLayout::findID(const char* pName) {
    s32 len = NW4R_LYT_RES_NAME_LEN;

    for (int i = 0; i < NW4R_LYT_RES_NAME_LEN; i++) {
        if (pName[i] == '\0') {
            len = i;
            break;
        }
    }

    len -= cIDLen;
    if (len < 0) {
        len = 0;
    }

    return len;
}

/**
 * @brief Tests whether a name ends with the specified ID
 *
 * @param pName Name string
 * @param id ID suffix
 */
bool RPSysLayout::checkID(const char* pName, u32 id) {
    bool same = false;

    char idStr[cIDLen + 1];
    std::snprintf(idStr, sizeof(idStr), "%02d", id);

    if (readID(pName + findID(pName)) == readID(idStr)) {
        same = true;
    }

    return same;
}

/**
 * @brief Replaces the ID suffix of the specified name
 *
 * @param[out] pDst Output buffer
 * @param pName Name string
 * @param pID New ID suffix
 */
void RPSysLayout::changeID(char* pDst, const char* pName, const char* pID) {
    pDst[NW4R_LYT_RES_NAME_LEN] = '\0';
    std::strncpy(pDst, pName, NW4R_LYT_RES_NAME_LEN);

    s32 idIndex = findID(pDst);

    for (int i = 0; i < cIDLen; i++) {
        int dstIndex = idIndex + i;
        RP_ASSERT(dstIndex >= 0);
        RP_ASSERT(dstIndex < NW4R_LYT_RES_NAME_LEN);

        pDst[dstIndex] = pID[i];
    }
}

/**
 * @brief Forcibly binds a new animation object to the specified pane
 * @details This function allows binding an animation object that shares a
 * name prefix with the pane.
 *
 * As long as the names match up to the last two characters, this function
 * will correctly find the pane.
 *
 * This function is used to bind animations targeting panes such as
 * `P_MyPane_00` to any pane of the format `P_MyPane_XX`.
 *
 * NW4R requires an exact name match to bind, so this function reimplements
 * `AnimTransformBasic::Bind`.
 *
 * @param pAnmObj Animation object
 * @param pPane Target pane
 * @param recursive Whether to recursively resolve the animation target
 */
void RPSysLayout::forceBindAnmObjToPane(RPSysLytAnmObj* pAnmObj,
                                        nw4r::lyt::Pane* pPane,
                                        bool recursive) {
    RP_ASSERT(pAnmObj != NULL);
    RP_ASSERT(pPane != NULL);

    const nw4r::lyt::res::AnimationBlock* pRes =
        pAnmObj->mpAnimTrans->GetAnimResource();

    const u32* const pContentOffsetTbl =
        nw4r::lyt::detail::ConvertOffsToPtr<u32>(pRes,
                                                 pRes->animContOffsetsOffset);

    const char* pID = pPane->GetName() + findID(pPane->GetName());

    for (u16 idx = 0; idx < pRes->animContNum; idx++) {
        const nw4r::lyt::res::AnimationContent& content =
            *nw4r::lyt::detail::ConvertOffsToPtr<
                nw4r::lyt::res::AnimationContent>(pRes, pContentOffsetTbl[idx]);

        nw4r::lyt::AnimationLink* pAnmLink = &pAnmObj->mpAnimLinks[idx];
        RP_ASSERT(idx < pAnmObj->mNumAnimLinks);

        // Transplant the ID from the pane name to the animation target name
        char nameWork[NW4R_LYT_RES_NAME_LEN + 1];
        changeID(nameWork, content.name, pID);

        // Now the bind will find the specified pane (if it really exists)
        if (content.type == nw4r::lyt::res::AnimationContent::ANIMTYPE_PANE) {
            nw4r::lyt::Pane* pResult =
                pPane->FindPaneByName(nameWork, recursive);

            if (pResult != NULL) {
                pAnmLink->SetAnimTransform(pAnmObj->mpAnimTrans, idx);
                pResult->AddAnimationLink(pAnmLink);
            }
        } else /* nw4r::lyt::res::AnimationContent::ANIMTYPE_MATERIAL */ {
            nw4r::lyt::Material* pResult =
                pPane->FindMaterialByName(nameWork, recursive);

            if (pResult != NULL) {
                pAnmLink->SetAnimTransform(pAnmObj->mpAnimTrans, idx);
                pResult->AddAnimationLink(pAnmLink);
            }
        }
    }
}

/**
 * @brief Unbinds an animation object from the specified pane
 *
 * @param pAnmObj Animation object
 * @param pPane Target pane
 * @param recursive Whether to also unbind the animation from all children
 */
void RPSysLayout::unbindAnmObjToPane(RPSysLytAnmObj* pAnmObj,
                                     nw4r::lyt::Pane* pPane, bool recursive) {
    RP_ASSERT(pAnmObj != NULL);
    RP_ASSERT(pPane != NULL);

    pPane->UnbindAnimation(pAnmObj->mpAnimTrans, recursive);
}

/**
 * @brief Attempts to dynamic-cast the specified pane to a textbox pane
 *
 * @param pPane Target pane
 * @return Textbox if the cast is valid, otherwise NULL
 */
RPSysLytTextBox* RPSysLayout::castToTextBox(nw4r::lyt::Pane* pPane) {
    RPSysLytTextBox* pTextBox = NULL;

    if (pPane != NULL) {
        pTextBox = nw4r::ut::DynamicCast<RPSysLytTextBox*>(pPane);
    }

    return pTextBox;
}

/**
 * @brief Attempts to dynamic-cast the specified pane to a picture pane
 *
 * @param pPane Target pane
 * @return Picture if the cast is valid, otherwise NULL
 */
RPSysLytPicture* RPSysLayout::castToPicture(nw4r::lyt::Pane* pPane) {
    RPSysLytPicture* pPicture = NULL;

    if (pPane != NULL) {
        pPicture = nw4r::ut::DynamicCast<RPSysLytPicture*>(pPane);
    }

    return pPicture;
}

/**
 * @brief Attempts to dynamic-cast the specified pane to a window pane
 *
 * @param pPane Target pane
 * @return Window if the cast is valid, otherwise NULL
 */
RPSysLytWindow* RPSysLayout::castToWindow(nw4r::lyt::Pane* pPane) {
    RPSysLytWindow* pWindow = NULL;

    if (pPane != NULL) {
        pWindow = nw4r::ut::DynamicCast<RPSysLytWindow*>(pPane);
    }

    return pWindow;
}

/**
 * @brief Attempts to dynamic-cast the specified pane to a bounding pane
 *
 * @param pPane Target pane
 * @return Picture if the cast is valid, otherwise NULL
 */
RPSysLytBounding* RPSysLayout::castToBounding(nw4r::lyt::Pane* pPane) {
    RPSysLytBounding* pBounding = NULL;

    if (pPane != NULL) {
        pBounding = nw4r::ut::DynamicCast<RPSysLytBounding*>(pPane);
    }

    return pBounding;
}

/**
 * @brief Searches recursively for a pane in this layout matching the
 * specified name
 *
 * @param pName Pane name
 */
nw4r::lyt::Pane* RPSysLayout::findPane(const char* pName) {
    RP_ASSERT(pName != NULL);

    return getRootPane()->FindPaneByName(pName, true);
}

/**
 * @brief Searches recursively for a textbox pane in this layout matching
 * the specified name
 *
 * @param pName Textbox name
 */
RPSysLytTextBox* RPSysLayout::findTextBox(const char* pName) {
    RP_ASSERT(pName != NULL);
    RPSysLytTextBox* pTextBox = NULL;

    nw4r::lyt::Pane* pPane = findPane(pName);
    if (pPane != NULL) {
        pTextBox = castToTextBox(pPane);
    }

    return pTextBox;
}

/**
 * @brief Searches recursively for a picture pane in this layout matching
 * the specified name
 *
 * @param pName Picture name
 */
RPSysLytPicture* RPSysLayout::findPicture(const char* pName) {
    RP_ASSERT(pName != NULL);
    RPSysLytPicture* pPicture = NULL;

    nw4r::lyt::Pane* pPane = findPane(pName);
    if (pPane != NULL) {
        pPicture = castToPicture(pPane);
    }

    return pPicture;
}

/**
 * @brief Searches recursively for a window pane in this layout matching
 * the specified name
 *
 * @param pName Window name
 */
RPSysLytWindow* RPSysLayout::findWindow(const char* pName) {
    RP_ASSERT(pName != NULL);
    RPSysLytWindow* pWindow = NULL;

    nw4r::lyt::Pane* pPane = findPane(pName);
    if (pPane != NULL) {
        pWindow = castToWindow(pPane);
    }

    return pWindow;
}

/**
 * @brief Searches recursively for a bounding pane in this layout matching
 * the specified name
 *
 * @param pName Bounding name
 */
RPSysLytBounding* RPSysLayout::findBounding(const char* pName) {
    RP_ASSERT(pName != NULL);
    RPSysLytBounding* pBounding = NULL;

    nw4r::lyt::Pane* pPane = findPane(pName);
    if (pPane != NULL) {
        pBounding = castToBounding(pPane);
    }

    return pBounding;
}

/**
 * @brief Searches recursively for a group in this layout matching the
 * specified name
 *
 * @param pName Group name
 */
nw4r::lyt::Group* RPSysLayout::findGroup(const char* pName) {
    RP_ASSERT(pName != NULL);
    return mpNWLayout->GetGroupContainer()->FindGroupByName(pName);
}

/**
 * @brief Appends a new dynamic animation to this layout
 *
 * @param pDynamicAnm Dynamic animation
 */
void RPSysLayout::appendDynamicAnm(RPSysLytDynamicAnm* pDynamicAnm) {
    nw4r::ut::List_Append(&mDynamicAnmList, pDynamicAnm);
}

/**
 * @brief Appends a new animation object to this layout
 *
 * @param pAnmObj Animation object
 */
void RPSysLayout::appendAnmObj(RPSysLytAnmObj* pAnmObj) {
    nw4r::ut::List_Append(&mAnmObjList, pAnmObj);
}

/**
 * @brief Removes an animation object from this layout
 *
 * @param pAnmObj Animation object
 */
void RPSysLayout::removeAnmObj(RPSysLytAnmObj* pAnmObj) {
    nw4r::ut::List_Remove(&mAnmObjList, pAnmObj);
}

/**
 * @brief Resets the state of this layout and any animations it owns
 */
void RPSysLayout::reset() {
    mFlags = 0;

    NW4R_UT_LIST_FOREACH (RPSysLytAnmObj, it, mAnmObjList, {
        it->mFrameCtrl.reset(); //
    })

    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        it->reset(); //
    })

    mpNWLayout->Animate();
    mpNWLayout->CalculateMtx(*mpDrawInfo);
}

/**
 * @brief Updates the state of this layout and any animations it owns
 * @note This function must be ran at least once after reset/construction
 */
void RPSysLayout::calc() {
    RP_ASSERT(mpNWLayout != NULL);

    NW4R_UT_LIST_FOREACH (RPSysLytAnmObj, it, mAnmObjList, {
        it->calc(); //
    })

    mpNWLayout->Animate();

    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        it->calc(); //
    })

    mBaseScale.x = RPGrpScreen::GetSizeXRatio();

    RP_ASSERT(mBaseScale.x >= 0.000001f);
    mLocationAdjustScale.x = 1.0f / mBaseScale.x;

    // Fix the stretch effect on panes with location adjust enabled
    mpDrawInfo->SetLocationAdjustScale(
        nw4r::math::VEC2(mLocationAdjustScale.x, 1.0f));

    // Scale the root pane to position all panes for the aspect ratio
    nw4r::math::VEC2 paneScale(mBaseScale.x, 1.0f);
    getRootPane()->SetScale(paneScale);

    mpNWLayout->CalculateMtx(*mpDrawInfo);
    mFlags |= cFlag_IsConfigured;
}

/**
 * @brief Configures the GX render state for layout drawing
 */
void RPSysLayout::drawInit() {
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_FALSE, GX_NEVER, GX_FALSE);
    GXSetClipMode(GX_CLIP_ENABLE);
}

/**
 * @brief Draws the contents of this layout
 */
void RPSysLayout::draw() {
    RP_ASSERT(mpNWLayout != NULL);

    if (mFlags & cFlag_IsConfigured) {
        mpNWLayout->Draw(*mpDrawInfo);
    }
}

/**
 * @brief Attempts to change the font color of the specified textbox by
 * fetching an alternate version matching the ID
 *
 * @param pTextBox Textbox whose font color should be changed
 * @param id ID suffix of the textbox to fetch
 * @return Success
 */
bool RPSysLayout::changeFontColor(RPSysLytTextBox* pTextBox, u32 id) {
    // @bug Null-pointer check occurs after usage, even in debug
#if defined(BUG_FIX)
    if (pTextBox == NULL) {
        return false;
    }
#endif

    bool success = false;

    // Before the null check?
    const char* pGroupName = pTextBox->GetName();
    RP_ASSERT_MSG(pTextBox != NULL, "cannot find TextBox[%s]", pGroupName);

    if (pTextBox != NULL) {
        nw4r::lyt::Group* pGroup = findGroup(pGroupName);
        RP_ASSERT_MSG(pGroup != NULL, "TextBox[%s]:cannot find Color Group", pGroupName);

        if (pGroup != NULL) {
            NW4R_UT_LINKLIST_FOREACH (it, pGroup->GetPaneList(), {
                const RPSysLytTextBox* pChild = castToTextBox(it->mTarget);

                if (pChild != NULL && checkID(pChild->GetName(), id)) {
                    pTextBox->copyFontColor(*pChild);
                    success = true;
                }

                if (success) {
                    break;
                }
            })

            RP_ASSERT_MSG(success, "TextBox[%s]:cannot find Color Pane[%02d]",
                          pGroupName, id);
        }
    }

    return success;
}

/**
 * @brief Tests whether a point falls within the specified bounding pane
 *
 * @param pBounding Bounding pane
 * @param point Point to test
 */
bool RPSysLayout::isInsideBounding(RPSysLytBounding* pBounding,
                                   const EGG::Vector2f& point) {
    RP_ASSERT(pBounding != NULL);
    RP_ASSERT(mpNWLayout != NULL);

    bool inside = false;

    if (mFlags & cFlag_IsConfigured) {
        inside = pBounding->isInsideBounding(*mpDrawInfo, point);
    }

    return inside;
}

/**
 * @brief Moves the specified pane to the front of its parent's children
 *
 * @param pChild Child pane
 */
void RPSysLayout::becomeYoungestChild(nw4r::lyt::Pane* pChild) {
    nw4r::lyt::Pane* pParent = pChild->GetParent();
    pParent->RemoveChild(pChild);
    pParent->AppendChild(pChild);
}

/**
 * @brief Fills the specified pane with a Mii icon
 * @details This function defaults to a white material color.
 *
 * @param pScreen Screen rendering surface
 * @param pPane Target pane
 * @param pIcon Mii icon
 */
void RPSysLayout::drawKokeshiIcon(RPGrpScreen* pScreen, nw4r::lyt::Pane* pPane,
                                  RPSysKokeshiIcon* pIcon) {
    RP_ASSERT(pScreen != NULL);
    RP_ASSERT(pPane != NULL);
    RP_ASSERT(pIcon != NULL);

    GXColor white = {255, 255, 255, 255};
    drawKokeshiIcon(pScreen, pPane, pIcon, white);
}

/**
 * @brief Fills the specified pane with a Mii icon
 *
 * @param pScreen Screen rendering surface
 * @param pPane Target pane
 * @param pIcon Mii icon
 * @param color Material color
 */
void RPSysLayout::drawKokeshiIcon(RPGrpScreen* pScreen, nw4r::lyt::Pane* pPane,
                                  RPSysKokeshiIcon* pIcon, GXColor color) {
    RP_ASSERT(pScreen != NULL);
    RP_ASSERT(pPane != NULL);
    RP_ASSERT(pIcon != NULL);

    const nw4r::math::MTX34& globalMtx = pPane->GetGlobalMtx();
    nw4r::lyt::Size size = pPane->GetSize();

    nw4r::math::VEC3 tl(-(size.width * 0.5f), size.height * 0.5f, 0.0f);
    nw4r::math::VEC3 br(size.width * 0.5f, -(size.height * 0.5f), 0.0f);

    nw4r::math::VEC3 gtl;
    nw4r::math::VEC3Transform(&gtl, &globalMtx, &tl);

    nw4r::math::VEC3 gbr;
    nw4r::math::VEC3Transform(&gbr, &globalMtx, &br);

    pScreen->BeginDrawQuadTexture(false);
    pScreen->DrawQuadTexture(gtl.x, gtl.y, gbr.x, gbr.y, pIcon->GetResTIMG(),
                             color);
}

/**
 * @brief Starts playing all dynamic animations inwards
 *
 * @param frame Starting frame (-1 to play from the ending frame)
 */
void RPSysLayout::startDynAnmIn(s16 frame) {
    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        it->startAnmIn(frame); //
    })
}

/**
 * @brief Starts playing all dynamic animations outwards
 *
 * @param frame Starting frame (-1 to play from the ending frame)
 */
void RPSysLayout::startDynAnmOut(s16 frame) {
    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        it->startAnmOut(frame); //
    })
}

/**
 * @brief Flips the direction of all horizonal dynamic animations
 *
 * @param reverse Whether to reverse the horizontal direction
 */
void RPSysLayout::reverseDynAnmHDirection(bool reverse) {
    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        it->reverseDynAnmHDirection(reverse); //
    })
}

/**
 * @brief Tests whether all dynamic animations have finished animating
 * inwards
 */
bool RPSysLayout::isFinishedDynAnmIn() {
    bool finished = true;

    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        if (!it->isFinishedAnmIn()) {
            finished = false;
            break;
        }
    })

    return finished;
}

/**
 * @brief Tests whether all dynamic animations have finished animating
 * outwards
 */
bool RPSysLayout::isFinishedDynAnmOut() {
    bool finished = true;

    NW4R_UT_LIST_FOREACH (RPSysLytDynamicAnm, it, mDynamicAnmList, {
        if (!it->isFinishedAnmOut()) {
            finished = false;
            break;
        }
    })

    return finished;
}

/**
 * @brief Gets the color used to represent the specified player
 *
 * @param playerNo Player index
 */
const GXColor& RPSysLayout::getPlayerColor(int playerNo) {
    RP_ASSERT(playerNo >= 0 && playerNo < RP_MAX_PLAYERS);
    return cPlayerColors[playerNo];
}

/**
 * @brief Gets the color used to represent CPU players
 */
const GXColor& RPSysLayout::getCpuColor() {
    return cCpuColor;
}
