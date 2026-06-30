#include "DungeonL2.h"

DungeonL2::DungeonL2()                                      : Scene { {0.0f}, nullptr   } {}
DungeonL2::DungeonL2(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

DungeonL2::~DungeonL2() { shutdown(); }

void DungeonL2::initialise()
{
   mGameState.nextSceneID = NO_SCENE;

   mGameState.bgm = LoadMusicStream("assets/Evening.mp3");
   SetMusicVolume(mGameState.bgm, 0.33f);
   PlayMusicStream(mGameState.bgm);

   mFarm = LoadTexture("assets/farm.png");
   mMountain = LoadTexture("assets/mountain.png");
   mSheHasKey = false;
   mDoorHasBeenFound = false;
   mDoorHasBeenOpened = false;
   mSheHasAxe = false;
   mTimeOfThisScene = 0;
   mTimeSheFoundCarrot = -1;
   mTimeSheFoundAxe = -999;
   mTimeOfAtk = -40;
   mNumOfCarrotsStored = 0;
   mTimeShePutAllCarrots = -1;
   mBoxSound = LoadSound("assets/box.mp3");
   mOpenSound = LoadSound("assets/openBox.mp3");
   std::map<Animation, std::vector<int>> hinakoAnimationAtlas = 
   {
      {IDLE_DOWN,  { 0,   1 }},
      {WALK_DOWN,  { 2,   3 }},
      {IDLE_UP,    { 4,   5 }},
      {WALK_UP,    { 6,   7 }},
      {IDLE_LEFT,  { 8,   9 }},
      {WALK_LEFT,  { 10, 11 }},
      {IDLE_RIGHT, { 12, 13 }},
      {WALK_RIGHT, { 14, 15 }},

      {ATK_D, {8, 9}},
      {ATK_U, {10, 11}},
      {ATK_L, {12, 13}},
      {ATK_R, {14, 15}}
   };
   std::map<Animation, std::vector<int>> doorAnimationAtlas = 
   {
      {OPEN,  {1, 3, 2, 0}},
      {CLOSE, {0, 2, 3, 1}}
   };
   std::map<Animation, std::vector<int>> chestAnimationAtlas = 
   {
      {CHEST_OPEN,  {3, 4}},
      {CHEST_IDLE, {0, 1}}
   };
   
   std::map<Animation, std::string> hinakoTextures = 
   {
      {IDLE_DOWN,  "assets/girl.png"},
      {WALK_DOWN,  "assets/girl.png"},
      {IDLE_UP,    "assets/girl.png"},
      {WALK_UP,    "assets/girl.png"},
      {IDLE_LEFT,  "assets/girl.png"},
      {WALK_LEFT,  "assets/girl.png"},
      {IDLE_RIGHT, "assets/girl.png"},
      {WALK_RIGHT, "assets/girl.png"},

      {ATK_D, "assets/axegirl.png"},
      {ATK_U, "assets/axegirl.png"},
      {ATK_L, "assets/axegirl.png"},
      {ATK_R, "assets/axegirl.png"},
   };
   std::map<Animation, std::string> doorTextures = 
   {
      {OPEN,   "assets/door.png"},
      {CLOSE,  "assets/door.png"},
   };
   std::map<Animation, std::string> chestTextures = 
   {
      {CHEST_OPEN,   "assets/Chest.png"},
      {CHEST_IDLE,  "assets/Chest.png"},
   };
   std::map<Animation, Vector2> hinakoSpritesheetDimensions = 
   { 
      {IDLE_DOWN,  {4, 4}},
      {WALK_DOWN,  {4, 4}},
      {IDLE_UP,    {4, 4}},
      {WALK_UP,    {4, 4}},
      {IDLE_LEFT,  {4, 4}},
      {WALK_LEFT,  {4, 4}},
      {IDLE_RIGHT, {4, 4}},
      {WALK_RIGHT, {4, 4}},

      {ATK_U, {12, 2}},
      {ATK_D, {12, 2}},
      {ATK_L, {12, 2}},
      {ATK_R, {12, 2}},
   };
   std::map<Animation, Vector2> doorSpritesheetDimensions = 
   { 
      {OPEN,   {4, 1}},
      {CLOSE,  {4, 1}},
   };
   std::map<Animation, Vector2> chestSpritesheetDimensions = 
   { 
      {CHEST_OPEN,   {2,5}},
      {CHEST_IDLE,  {2,5}},
   };
   mGameState.door = new Entity{
      {-999, -999}, 
      {100, 100},
      doorTextures,
      ATLAS,
      doorSpritesheetDimensions,
      doorAnimationAtlas,
      DOOR
   };
   mGameState.chest = new Entity{
      {-999, -999}, //500, 836
      {100, 100},
      chestTextures,
      ATLAS,
      chestSpritesheetDimensions,
      chestAnimationAtlas,
      CHEST
   };
   mGameState.carrot = new Entity{
      {400, 700},
      {40, 40},
      "assets/carrot.png",
      CARROT
   };
   float sizeRatio  = 48.0f / 64.0f;
   mGameState.hinako = new Entity(
      {729, 229},
      {150.0f * sizeRatio, 150.0f},
      hinakoTextures,
      ATLAS,
      hinakoSpritesheetDimensions,
      hinakoAnimationAtlas,
      PLAYER
   );
   mGameState.key = new Entity(
      {-9999, -9999},
      {30, 30},
      "assets/key.png",
      KEY
   );
   mGameState.hinako->setColliderDimensions({
      mGameState.hinako->getScale().x / 1.5f,
      mGameState.hinako->getScale().y / 1.5f
   });
   mGameState.hinako->setFrameSpeed(Entity::DEFAULT_FRAME_SPEED / 4);
}

void DungeonL2::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);
   mTimeOfThisScene++;

   float herX = mGameState.hinako->getPosition().x;
   float herY = mGameState.hinako->getPosition().y;
   float keyX = mGameState.key->getPosition().x;
   float keyY = mGameState.key->getPosition().y;
   float carrotX = mGameState.carrot->getPosition().x;
   float carrotY = mGameState.carrot->getPosition().y;
   float barnX = 230;
   float barnY = 225;
   float chestX = mGameState.chest->getPosition().x;
   float chestY = mGameState.chest->getPosition().y;
   float doorX = mGameState.door->getPosition().x;
   float doorY = mGameState.door->getPosition().y;

   //scene
   if (fabs(herX - keyX) < 30 && fabs(herY - keyY) < 30) {
      mSheHasKey = true;
   }
   if (fabs(barnX - carrotX) < 20 && fabs(barnY - carrotY) < 4) {mNumOfCarrotsStored++;}
   if (mTimeShePutAllCarrots == -1 && mNumOfCarrotsStored == 3) {mTimeShePutAllCarrots = mTimeOfThisScene;}
   if (herY >= 740 && fabs(herX - doorX) < 50 && mSheHasKey && !mDoorHasBeenOpened) {
      mDoorHasBeenOpened = true;
      mTimeDoorOpens = mTimeOfThisScene;
   }
   if (mGameState.chest->getAnimation() == CHEST_OPEN) {
      mSheHasAxe = true;
      if (mTimeSheFoundAxe < 0) {
         mTimeSheFoundAxe = mTimeOfThisScene;
         PlaySound(mOpenSound);
      }
   }
   if (herY >= 800) {
      mGameState.nextSceneID = L3;
   }

   //hinako
   if (!(mDoorHasBeenOpened && mTimeOfThisScene > mTimeDoorOpens + 100)) {
      if (herX < 90)       {mGameState.hinako->setX(90);    return;}
      if (herX > 909)    {mGameState.hinako->setX(909); return;}
      if (herY < 228)       {mGameState.hinako->setY(228);    return;}
      if (herY > 780) {mGameState.hinako->setY(780);    return;}
   }
   mGameState.hinako->resetSpeech();
   if (mTimeOfThisScene < 200) {
      mGameState.hinako->speak("I am hungry...");
   }
   else if (mTimeOfThisScene < 400) {
      mGameState.hinako->speak("I need to find carrots...");
   }
   if (mTimeSheFoundCarrot > 0 && mTimeOfThisScene < mTimeSheFoundCarrot + 200) {
      mGameState.hinako->speak("Now, I will put it in the barn");
   }
   if (mTimeShePutAllCarrots > 0 && mTimeOfThisScene < mTimeShePutAllCarrots + 200) {
      mGameState.hinako->speak("Where is the chest?");
   }
   if (!mSheHasKey && fabs(herX - doorX) < 50 && doorY - herY < 70) {
      mGameState.hinako->speak("The door is locked...");
   }
   if (mTimeOfThisScene < mTimeSheFoundAxe + 100)
      mGameState.hinako->speak("I found the axe...");
   else if (mTimeOfThisScene < mTimeSheFoundAxe + 200)
      mGameState.hinako->speak("Press K to attak...");
   if (mTimeOfThisScene > mTimeSheFoundAxe + 600 && mTimeOfThisScene < mTimeSheFoundAxe + 800)
      mGameState.hinako->speak("I want to leave here...");
   if (mDoorHasBeenOpened && mTimeOfThisScene > mTimeDoorOpens + 100) {
      if (herX < 480 ) {
         mGameState.hinako->moveRight();
      } else if (herX > 520) {
         mGameState.hinako->moveLeft();
      } else if (herY < 800) {
         mGameState.hinako->moveDown();
      }
   }
   if (mTimeOfThisScene < mTimeOfAtk + 30) {
      mGameState.hinako->updateAtk(deltaTime);
   } else {
      mGameState.hinako->update(
         deltaTime,      // delta time / fixed timestep
         nullptr,        // player
         nullptr,       // map
         nullptr,
         0                 
      );      
   }



   //door
   //printf("%d %d\n", mTimeOfThisScene, mTimeSheFoundAxe);
   if (mTimeSheFoundAxe > 0 && mTimeOfThisScene> mTimeSheFoundAxe + 600 )
      mGameState.door->setPosition({500, 842});
   if (mDoorHasBeenOpened && mTimeOfThisScene < mTimeDoorOpens + 100) {
      mGameState.door->update(deltaTime, nullptr, nullptr, nullptr, 0);
      if (!IsSoundPlaying(mOpenSound)) PlaySound(mOpenSound);
   }

   //carrot
   if (fabs(barnX - carrotX) < 20 && fabs(barnY - carrotY) < 4) {
      PlaySound(mBoxSound);

      if(mNumOfCarrotsStored == 1) {
         mGameState.carrot->setPosition({800, 280});
      } else if (mNumOfCarrotsStored == 2) {
         mGameState.carrot->setPosition({892, 625});
         
      } else {
         mGameState.carrot->setPosition({-999, -999});
      }
   } else if (fabs(herX - carrotX) < 20 && fabs(herY - carrotY) < 10) {
      mTimeSheFoundCarrot = mTimeOfThisScene;
      mGameState.carrot->setPosition({herX  + 10, herY});
   }

   //chest
   if (carrotX < 0 && chestX < 0) {
      mGameState.chest->setPosition({830, 500});
   }
   if (fabs(herX - chestX) < 20 && fabs(herY - chestY) < 20) {
      mGameState.chest->setAnimation(CHEST_OPEN);
   }
   mGameState.chest->update(deltaTime, nullptr, nullptr, nullptr, 0);

   //key
   if (!mSheHasKey && fabs(herX - doorX) < 50 && doorY - herY < 70) {
      mGameState.key->setPosition({726, 251});
   }
   if (mSheHasKey) {
      mGameState.key->setPosition({-9999, -9999});
   }
}
void DungeonL2::render()
{

   float herX = mGameState.hinako->getPosition().x;
   float herY = mGameState.hinako->getPosition().y;

   ClearBackground(BLACK);
   DrawTexturePro(
      mMountain,
      {0, 0, (float)mMountain.height * 5 / 3, (float)mMountain.height},
      {-500, -300, 4000, 2000},
      {0,0},
      0,
      WHITE
   );
   DrawTexturePro(
      mFarm,
      {
         0,
         0,
         (float)mFarm.width,
         (float)mFarm.height
      },
      {0, 0, 1000, (float)mFarm.height / (float)mFarm.width * 1000},
      {0, 0},
      0,
      WHITE
   );

   mGameState.door->render();
   mGameState.key->render();
   mGameState.chest->render();
   mGameState.hinako->render();
   mGameState.carrot->render();
}

void DungeonL2::shutdown()
{
   delete mGameState.hinako;
   delete mGameState.door;
   UnloadMusicStream(mGameState.bgm);
   UnloadTexture(mFarm);
   UnloadTexture(mMountain);
   UnloadSound(mBoxSound);
   UnloadSound(mOpenSound);
}
bool DungeonL2::resolveLines()
{
   for (int i = 0; i < 4; i++);
   return false;
}