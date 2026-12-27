#ifndef RP_SPORTS_BUILD_TIME_VIEWER_H
#define RP_SPORTS_BUILD_TIME_VIEWER_H
#include <Pack/types_pack.h>

class RPSportsPadCommand;

class RPSportsBuildTimeViewer {
    RPSportsPadCommand* mpCommand;

public:
    RPSportsBuildTimeViewer();
    virtual ~RPSportsBuildTimeViewer();
    bool IsVisible() const;
    void Update();
};

#endif
