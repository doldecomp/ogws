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
        T* pData;   // at 0x0
        Node* pNext; // at 0x4
        Node* pPrev; // at 0x8

        Node() {
            pData = new T;
            pNext = NULL;
            pPrev = NULL;
        }
    };

public:
    RPTnsLinkedList(s32 capacity) {
        mpPoolBegin = new Node[capacity];
        mpPoolLast = mpPoolBegin + (capacity - 1);
        Clear();
    }

    void Clear() {
        mHead.pNext = NULL;
        mHead.pPrev = NULL;
        mFreeHead.pPrev = NULL;
        mFreeHead.pNext = mpPoolBegin;

        Node* pNode = mpPoolBegin;
        do {
            pNode->pNext = pNode + 1;
            pNode++;
        } while (pNode < mpPoolLast);

        pNode->pNext = NULL;
        mpCurr = NULL;
        mpNextIter = NULL;
    }

    BOOL PushFront(T item) {
        Node* pNode = mFreeHead.pNext;
        if (pNode != NULL) {
            mFreeHead.pNext = pNode->pNext;
        }
        if (pNode == NULL) {
            return FALSE;
        }

        *pNode->pData = item;
        pNode->pNext = mHead.pNext;
        pNode->pPrev = &mHead;
        if (mHead.pNext != NULL) {
            mHead.pNext->pPrev = pNode;
        }
        mHead.pNext = pNode;
        return TRUE;
    }

    BOOL Remove(T item) {
        for (Node* pNode = mHead.pNext; pNode != NULL; pNode = pNode->pNext) {
            if (*pNode->pData == item) {
                if (pNode->pNext != NULL) {
                    pNode->pNext->pPrev = pNode->pPrev;
                }
                if (pNode->pPrev != NULL) {
                    pNode->pPrev->pNext = pNode->pNext;
                }
                if (pNode == mpNextIter) {
                    mpNextIter = mpNextIter->pNext;
                }
                pNode->pNext = mFreeHead.pNext;
                mFreeHead.pNext = pNode;
                return TRUE;
            }
        }
        return FALSE;
    }

    void ResetIter() {
        mpCurr = NULL;
        mpNextIter = mHead.pNext;
    }

    T Next() {
        Node* pNode = mpNextIter;
        if (pNode == NULL) {
            return NULL;
        }
        mpCurr = pNode;
        mpNextIter = pNode->pNext;
        return *pNode->pData;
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
    void ClearActiveList();
    void Activate(s32 id);
    void Deactivate(s32 id);
    BOOL IsActive(s32 id);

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
