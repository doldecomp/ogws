#ifndef RP_BSB_FIELDER_MANAGER_H
#define RP_BSB_FIELDER_MANAGER_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

class RPBsbField;
class RPBsbFielder;
class RPBsbTrainingBall;

class RPBsbFielderManager {
    friend class RPBsbJudgeSequence;
    friend class RPBsbSequenceVs;

public:
    RPBsbFielderManager();
    virtual ~RPBsbFielderManager();
    virtual void Update(f32 step);
    virtual void Draw();

    void Create(RPBsbField* field);
    void SetFielder(int team, int index, RPBsbFielder* fielder);
    void Reset();
    void ResetFielders();
    void SetTeamTransform();
    void SetBasePositions();
    void BeginFielding();
    void ReturnToBase();
    void ResetTransforms();
    void StopOthers(int position);
    bool FindActive(int* position) const;
    bool AnyThrowing() const;
    bool FindCatcher(int* position) const;
    bool AllReady() const;
    nw4r::math::VEC3 GetBallPosition() const;
    bool HasLanded() const;
    nw4r::math::VEC3 GetLandingPosition() const;
    nw4r::math::VEC3 GetProjectedPosition() const;
    bool IsInfield(int position) const;
    RPBsbFielder* GetFielder(int index) const;
    void SetBatterValue(int value);

private:
    enum { Count = 9 };
    void ProjectBall(f32 step) DECOMP_DONT_INLINE;
    void PredictLanding(f32 step) DECOMP_DONT_INLINE;
    void SelectNearest() DECOMP_DONT_INLINE;
    void RankByDistance(const nw4r::math::VEC3& target) DECOMP_DONT_INLINE;
    void RankInfield(const nw4r::math::VEC3& target) DECOMP_DONT_INLINE;
    void RankOutfield(const nw4r::math::VEC3& target) DECOMP_DONT_INLINE;
    RPBsbFielder* FindPosition(int position) const;
    void ApplyRanks() DECOMP_DONT_INLINE;

    int mState;
    int mTeam;
    int mNearest;
    f32 mTimer;
    RPBsbTrainingBall* mpBall;
    RPBsbTrainingBall* mpProjection;
    RPBsbTrainingBall* mpLanding;
    RPBsbFielder* mpFielders[Count];
    RPBsbField* mpField;
    void* mpUnk48;
    int mDistanceOrder[Count];
    int mInfieldOrder[Count];
    int mOutfieldOrder[Count];
    nw4r::math::VEC3 mLandingPosition;
    nw4r::math::VEC3 mProjectedPosition;
    nw4r::math::VEC3 mRotation;
};
#endif
