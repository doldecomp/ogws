#ifndef RP_GOL_CONFIG_H
#define RP_GOL_CONFIG_H
#include <Pack/types_pack.h>

class RPGolConfig {
public:
    u8 pad[0x94];
    int mode;
    u8 pad98[0x1C];
    int mUnkB4;

    bool IsFirstMode(int value) const {
        bool result = true;
        if (value != 4 && value != 7) {
            result = false;
        }
        return result;
    }

    bool IsSecondMode(int value) const {
        bool result = false;
        if (value == 3 || mode == 6) {
            result = true;
        }
        return result;
    }
};

extern RPGolConfig* lbl_804BF8C4;
#endif
