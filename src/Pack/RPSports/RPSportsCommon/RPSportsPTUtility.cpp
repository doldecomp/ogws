#include <Pack/RPSports/RPSportsCommon/RPSportsPTUtility.h>

int RPSportsPTUtility::FindIndex(int id) {
    if (id == -1) {
        return 9;
    }
    for (int i = 0; i < 9; ++i) {
        if (id == GetId(i)) {
            return i;
        }
    }
    return 9;
}

int RPSportsPTUtility::GetId(int index) {
    if (index == 9) {
        return -1;
    }
    const int ids[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    return ids[index];
}
