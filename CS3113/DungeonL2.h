#include "Scene.h"


class DungeonL2 : public Scene {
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
    Texture2D mFarm;
    Texture2D mMountain;
    Sound mBoxSound;
    Sound mOpenSound;

public:

    DungeonL2();
    DungeonL2(Vector2 origin, const char *bgHexCode);
    ~DungeonL2();
    
    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;

    void processEnter() override {;}
    bool resolveLines();
    bool getSheHasKey() const override {return mSheHasKey;}
    bool getSheHasAxe() const override {return mSheHasAxe;}
    int getSceneNumber() override {return 2;}
    bool getDoorHasBeenOpened() const override {return mDoorHasBeenOpened;}

    void setTimeOfAtk() {mTimeOfAtk = mTimeOfThisScene;}
};