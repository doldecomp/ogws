#ifndef RP_SPORTS_TNS_MODEL_MGR_H
#define RP_SPORTS_TNS_MODEL_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTnsModelBase.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Pool-allocated doubly-linked list used by Tennis managers
 */
template <typename T> class RPTnsLinkedList {
public:
    struct Node {
        T* mpData;   // at 0x0
        Node* mpNext; // at 0x4
        Node* mpPrev; // at 0x8

        Node() {
            mpData = new T;
            mpNext = NULL;
            mpPrev = NULL;
        }
    };

public:
    RPTnsLinkedList(s32 capacity) {
        mpPoolBegin = new Node[capacity];
        mpPoolLast = mpPoolBegin + (capacity - 1);
        clear();
    }

    void clear() {
        mHead.mpNext = NULL;
        mHead.mpPrev = NULL;
        mFreeHead.mpPrev = NULL;
        mFreeHead.mpNext = mpPoolBegin;

        Node* pNode = mpPoolBegin;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < mpPoolLast);

        pNode->mpNext = NULL;
        mpCurr = NULL;
        mpNextIter = NULL;
    }

    BOOL pushFront(T item) {
        Node* pNode = mFreeHead.mpNext;
        if (pNode != NULL) {
            mFreeHead.mpNext = pNode->mpNext;
        }
        if (pNode == NULL) {
            return FALSE;
        }

        *pNode->mpData = item;
        pNode->mpNext = mHead.mpNext;
        pNode->mpPrev = &mHead;
        if (mHead.mpNext != NULL) {
            mHead.mpNext->mpPrev = pNode;
        }
        mHead.mpNext = pNode;
        return TRUE;
    }

    BOOL remove(T item) {
        for (Node* pNode = mHead.mpNext; pNode != NULL; pNode = pNode->mpNext) {
            if (*pNode->mpData == item) {
                if (pNode->mpNext != NULL) {
                    pNode->mpNext->mpPrev = pNode->mpPrev;
                }
                if (pNode->mpPrev != NULL) {
                    pNode->mpPrev->mpNext = pNode->mpNext;
                }
                if (pNode == mpNextIter) {
                    mpNextIter = mpNextIter->mpNext;
                }
                pNode->mpNext = mFreeHead.mpNext;
                mFreeHead.mpNext = pNode;
                return TRUE;
            }
        }
        return FALSE;
    }

    void resetIter() {
        mpCurr = NULL;
        mpNextIter = mHead.mpNext;
    }

    T next() {
        Node* pNode = mpNextIter;
        if (pNode == NULL) {
            return NULL;
        }
        mpCurr = pNode;
        mpNextIter = pNode->mpNext;
        return *pNode->mpData;
    }

private:
    Node* mpPoolBegin; // at 0x0
    Node* mpPoolLast;  // at 0x4
    Node mHead;        // at 0x8
    Node mFreeHead;    // at 0x14
    Node* mpCurr;      // at 0x20
    Node* mpNextIter;  // at 0x24
};

/**
 * @brief Manager for Tennis 3D court models & training props
 */
class RPTnsModelMgr : public RP_DEBUG_STUB_2 {
public:
    enum {
        MODEL_MAX = 9,
    };

public:
    RPTnsModelMgr();
    virtual ~RPTnsModelMgr() {} // at 0x8

    void Create();
    void Reset();
    void clearActiveList();
    void activate(s32 id);
    void deactivate(s32 id);
    BOOL isActive(s32 id);

    void PreCalculate();
    void SubCalculate();
    void PostCalculate();
    void CalcView();
    void UpdateModels();
    void VF_0x2C();
    void VF_0x30();
    void VF_0x28();
    void VF_0x34(s32 a, s32 b);
    void VF_0x38(s32 a, s32 b, s32 c, s32 d, f32 e);

private:
    RPTnsModelBase* mpModels[MODEL_MAX]; // at 0x4
    RPTnsModelBase* mpProp0;             // at 0x28
    RPTnsModelBase* mpProp1;             // at 0x2C
    RPTnsModelBase* mpProp2;             // at 0x30
    RPTnsModelBase* mpProp3;             // at 0x34
    RPTnsModelBase* mpProp4;             // at 0x38
    RPTnsModelBase* mpProp5;             // at 0x3C
    RPTnsModelBase* mpProp6;             // at 0x40
    RPTnsModelBase* mpProp7;             // at 0x44
    RPTnsModelBase* mpProp8;             // at 0x48
    RPTnsLinkedList<RPTnsModelBase*>* mpActiveList; // at 0x4C
};

//! @}

#endif
