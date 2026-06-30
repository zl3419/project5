#include "Scene.h"
#include "Effects.h"

class DungeonL3 : public Scene {
private:
    unsigned int mLevelData[16 * 8] = {
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,3,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,0,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0,0,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0,0,
        4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,0,
        4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0,0,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0,0,
        4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0,0
    };
    float mfarmRatio;
    bool mDoorHasBeenFound;
    bool mSheHasKey;
    bool mDoorHasBeenOpened;
    bool mSheHasAxe;
    int mTimeOfThisScene;
    int mTimeSheFoundDoor;
    int mTimeSheFoundAxe;
    int mTimeDoorOpens;
    int mTimeSheFoundCarrot;
    int mNumOfCarrotsStored;
    int mTimeShePutAllCarrots;
    int mTimeOfAtk;
    int mTimeTeacherAppears;
    int mTeacherHP;
    int mTimeAtkWillMiss;
    int mTimeBookAppears;

public:

    DungeonL3();
    DungeonL3(Vector2 origin, const char *bgHexCode);
    ~DungeonL3();
    
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;

    void processEnter() override {;}
    bool resolveLines();
    bool getSheHasKey() const override {return mSheHasKey;}
    bool getSheHasAxe() const override {return mSheHasAxe;}
    int getSceneNumber() override {return 3;}
    bool getDoorHasBeenOpened() const override {return mDoorHasBeenOpened;}
    bool getTeacherIsDefeated() const override {return mTeacherHP <= 0;}

    void setTimeOfAtk() {mTimeOfAtk = mTimeOfThisScene;}
};