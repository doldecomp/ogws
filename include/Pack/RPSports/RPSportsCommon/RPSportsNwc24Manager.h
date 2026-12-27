#ifndef RP_SPORTS_NWC24_MANAGER_H
#define RP_SPORTS_NWC24_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysNwc24Manager.h>

class RPSportsNwc24Manager : public RPSysNwc24Manager {
public:
    explicit RPSportsNwc24Manager(EGG::Heap* pHeap);
    virtual ~RPSportsNwc24Manager();

    void commitMail(const wchar_t* pAltName, const wchar_t* pMsg, RPTime16 date,
                    const RPSysAvatar* pAvatar, int category, int argc, ...);

    bool isFirstPlay(s32 player) const;
    void setFirstPlay(s32 player);

private:
    void commitMailV(const wchar_t* pAltName, const wchar_t* pMsg, RPTime16 date,
                     const RPSysAvatar* pAvatar, int category, int argc,
                     std::va_list argv) DECOMP_DONT_INLINE;
};

#endif
