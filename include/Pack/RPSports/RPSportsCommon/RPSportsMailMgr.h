#ifndef RP_SPORTS_MAIL_MGR_H
#define RP_SPORTS_MAIL_MGR_H
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <egg/core.h>

class RPSysMessage;
class RPSportsNwc24Manager;
class RPSportsPlayer;
class RPSysKokeshiIcon;

struct FitnessResult {
    int age, previousAge;
    u16 firstDate, date;
    u32 count;
    RPSysKokeshiIcon* icon;
};

class RPSportsMailMgr : public IRPSysHostIOSocket {
public:
    static void CreateInstance();
    static void DestroyInstance();
    static RPSportsMailMgr* GetInstance() { return spInstance; }

    virtual ~RPSportsMailMgr();
    void Configure(RPSysMessage* message, EGG::Heap* heap);
    void Begin();
    void End();
    void RecordFitness(FitnessResult* result);
    void RecordGame(RPSportsPlayer* player, int sport, int mode, int event, bool preview);
    void FormatDateTime(wchar_t* out, int capacity, u16 date, u32 time);

    struct Entry {
        u16 first, second;
        int category, value, index;
    };
    struct List {
        int count, current;
        Entry items[64];

        void Append(int category, int value, int index) {
            items[count].first = 0;
            items[count].second = 0;
            items[count].category = category;
            items[count].value = value;
            items[count].index = index;
            ++count;
        }
    };

private:
    RPSportsMailMgr() : manager(NULL) {}
    static RPSportsMailMgr* spInstance;
    RPSportsNwc24Manager* manager;
    RPSysMessage* message;
    bool active;
    List list;
};
#endif
