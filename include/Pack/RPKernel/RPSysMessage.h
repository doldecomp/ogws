#ifndef RP_KERNEL_MESSAGE_H
#define RP_KERNEL_MESSAGE_H
#include <Pack/types_pack.h>

#include <egg/util.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Message resource (BMG) wrapper
 */
class RPSysMessage : public EGG::MsgRes {
public:
    /**
     * @brief Message entry extension
     */
    struct MsgEntryEx : EGG::MsgRes::MessageInfoDataBlock::Entry {
        //! Text scale (measured as a percentage)
        u16 scale; // at 0x8
        //! Space between characters
        s8 charSpace; // at 0xA
    };

public:
    /**
     * @brief Constructor
     *
     * @param pBinary Binary message resource
     * @param pHeap Heap to use for allocations
     */
    RPSysMessage(const void* pBinary, EGG::Heap* pHeap = NULL);

    /**
     * @brief Destructor
     */
    virtual ~RPSysMessage(); // at 0x8

    /**
     * @brief Gets the text of the specified message
     *
     * @param group Message group ID
     * @param idx Message index
     */
    const wchar_t* GetMsg(u32 group, u32 idx);

    /**
     * @brief Gets the extended entry of the specified message
     *
     * @param group Message group ID
     * @param idx Message index
     */
    const MsgEntryEx* GetMsgEntryEx(u32 group, u32 idx);

    /**
     * @brief Gets the user-specific attributes of the specified message
     *
     * @param group Message group ID
     * @param idx Message index
     */
    u32 GetAttribute(u32 group, u32 idx);

    /**
     * @brief Gets the scale of the specified message, measured as a percentage
     *
     * @param group Message group ID
     * @param idx Message index
     */
    u16 GetScale(u32 group, u32 idx);

    /**
     * @brief Gets the character spacing of the specified message
     *
     * @param group Message group ID
     * @param idx Message index
     */
    u8 GetCharSpace(u32 group, u32 idx);
};

//! @}

#endif
