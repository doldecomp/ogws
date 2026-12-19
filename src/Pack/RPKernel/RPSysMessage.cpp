#include <Pack/RPKernel.h>

/**
 * @brief Constructor
 *
 * @param pBinary Binary message resource
 * @param pHeap Heap to use for allocations
 */
RPSysMessage::RPSysMessage(const void* pBinary, EGG::Heap* /* pHeap */)
    : EGG::MsgRes(pBinary) {}

/**
 * @brief Destructor
 */
RPSysMessage::~RPSysMessage() {}

/**
 * @brief Gets the text of the specified message
 *
 * @param group Message group ID
 * @param idx Message index
 */
const wchar_t* RPSysMessage::GetMsg(u32 group, u32 idx) {
    return getMsg(group, idx);
}

/**
 * @brief Gets the extended entry of the specified message
 *
 * @param group Message group ID
 * @param idx Message index
 */
const RPSysMessage::MsgEntryEx* RPSysMessage::GetMsgEntryEx(u32 group,
                                                            u32 idx) {
    return static_cast<const MsgEntryEx*>(getMsgEntry(group, idx));
}

/**
 * @brief Gets the user-specific attributes of the specified message
 *
 * @param group Message group ID
 * @param idx Message index
 */
u32 RPSysMessage::GetAttribute(u32 group, u32 idx) {
    return GetMsgEntryEx(group, idx)->mAttribute;
}

/**
 * @brief Gets the scale of the specified message, measured as a percentage
 *
 * @param group Message group ID
 * @param idx Message index
 */
u16 RPSysMessage::GetScale(u32 group, u32 idx) {
    return GetMsgEntryEx(group, idx)->scale;
}

/**
 * @brief Gets the character spacing of the specified message
 *
 * @param group Message group ID
 * @param idx Message index
 */
u8 RPSysMessage::GetCharSpace(u32 group, u32 idx) {
    return GetMsgEntryEx(group, idx)->charSpace;
}
