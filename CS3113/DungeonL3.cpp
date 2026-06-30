#include "DungeonL3.h"

DungeonL3::DungeonL3()                                      : Scene { {0.0f}, nullptr   } {}
DungeonL3::DungeonL3(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

DungeonL3::~DungeonL3() { shutdown(); }
Texture office;

void DungeonL3::initialise()
{
   mGameState.nextSceneID = NO_SCENE;

   mGameState.bgm = LoadMusicStream("assets/Level Up.mp3");
   SetMusicVolume(mGameState.bgm, 0.33f);
   PlayMusicStream(mGameState.bgm);
   mGameState.hurt = LoadSound("assets/hurt.mp3");

   office = LoadTexture("assets/office.png");
   mSheHasKey = false;
   mDoorHasBeenFound = false;
   mDoorHasBeenOpened = false;
   mSheHasAxe = true;
   mTimeOfThisScene = 0;
   mTimeSheFoundCarrot = -1;
   mTimeSheFoundAxe = 1;
   mTimeOfAtk = -40;
   mNumOfCarrotsStored = 0;
   mTimeShePutAllCarrots = -1;
   mTimeTeacherAppears = 1;
   mTimeBookAppears = -1;
   mTeacherHP = 5;
   mTimeAtkWillMiss = -999;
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
      {496, 742},
      {150.0f * sizeRatio, 150.0f},
      hinakoTextures,
      ATLAS,
      hinakoSpritesheetDimensions,
      hinakoAnimationAtlas,
      PLAYER
   );
   mGameState.hinako->setSpeed(100);
   std::map<Animation, std::string> bookTextures = 
   {
      {EXPAND,  "assets/book.png"},
   };
   std::map<Animation, Vector2> bookSpritesheetDimensions = 
   { 
      {EXPAND,  {4, 4}},
   };
   std::map<Animation, std::vector<int>> bookAnimationAtlas = 
   {
      {EXPAND,  {0, 1, 2, 3, 2, 1}},
   };
   mGameState.book = new Entity(
      {-999, -999},
      {50, 50},
      bookTextures,
      ATLAS,
      bookSpritesheetDimensions,
      bookAnimationAtlas,
      BOOK
   );

   std::map<Animation, std::string> teacherTextures = 
   {
      {ANG,  "assets/teacher.png"},
      {ANN,  "assets/teacher.png"},
      {NEU,  "assets/teacher.png"},
      {SAD,  "assets/teacher.png"},
      {SMI,  "assets/teacher.png"},
   };
   std::map<Animation, Vector2> teacherSpritesheetDimensions = 
   { 
      {ANG,  {3, 4}},
      {ANN,  {3, 4}},
      {NEU,  {3, 4}},
      {SAD,  {3, 4}},
      {SMI,  {3, 4}},
   };
   std::map<Animation, std::vector<int>> teacherAnimationAtlas = 
   {
      {ANG,  {0}},
      {ANN,  {1, 2}},
      {NEU,  {3, 4, 5}},
      {SAD,  {6, 7}},
      {SMI,  {8, 9}},
   };
   mGameState.teacher = new Entity(
      {-9999, -9999},
      {130, 230},
      teacherTextures,
      ATLAS,
      teacherSpritesheetDimensions,
      teacherAnimationAtlas,
      TEACHER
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

void DungeonL3::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);
   mTimeOfThisScene++;

   float herX = mGameState.hinako->getPosition().x;
   float herY = mGameState.hinako->getPosition().y;
   float herMaxY = 1000;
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
   float teacherX = mGameState.teacher->getPosition().x;
   float teacherY = mGameState.teacher->getPosition().y;
   float bookX = mGameState.book->getPosition().x;
   float bookY = mGameState.book->getPosition().y;
   bool sheIsAtking = mGameState.hinako->getAnimation() == ATK_D ||
                        mGameState.hinako->getAnimation() == ATK_U ||
                        mGameState.hinako->getAnimation() == ATK_L ||
                        mGameState.hinako->getAnimation() == ATK_R;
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
      if (mTimeSheFoundAxe < 0) mTimeSheFoundAxe = mTimeOfThisScene;
   }
   if (herY < 400 && mTimeBookAppears < 0) {
      mTimeBookAppears = mTimeOfThisScene;
   }
   if (herY >= 800) {
      mGameState.nextSceneID = ENDWIN;
   }
   if (fabs(herX - bookX) < 30 && fabs(herY - bookY) < 30) {
      mGameState.nextSceneID = ENDLOSE;                    
   }
   if (mTeacherHP == 0) {
      mGameState.teacher->setPosition({-999, -999});
      mGameState.door -> setPosition({500, 800});
   }
   if (mTimeOfThisScene > mTimeAtkWillMiss + 50 && fabs(herY - teacherY) < 70 && fabs(herX - teacherX) < 50 && sheIsAtking) {
      mTeacherHP -= 1;
      mTimeAtkWillMiss = mTimeOfThisScene;
   }
   if (mTimeAtkWillMiss + 50 > mTimeOfThisScene){
      PlaySound(mGameState.hurt);
   }
   //teacher
   if (mTimeOfThisScene == mTimeTeacherAppears) {
      mGameState.teacher->setPosition({500, 195});
   }
   if (mTimeOfThisScene == mTimeAtkWillMiss) {
      mGameState.teacher->setX(teacherX +10);
      mGameState.teacher->setAnimation(ANG);
   } else if (mTimeOfThisScene == mTimeAtkWillMiss + 50) {
      mGameState.teacher->setX(teacherX -10);
      mGameState.teacher->setAnimation(NEU);
   }
   mGameState.teacher->update(deltaTime, nullptr, nullptr, nullptr, 0);

   //book
   if (mTeacherHP <= 0 || mTimeBookAppears < 0) {
      mGameState.book->setPosition({-999, 0});
   } else {
      if ((mTimeOfThisScene - mTimeBookAppears) == 0)
         mGameState.book->setPosition({teacherX, teacherY + 10});
      if (herX > bookX)
         mGameState.book->moveRight();
      else 
         mGameState.book->moveLeft();
      if (herY > bookY)
         mGameState.book->moveDown();
      else
         mGameState.book->moveUp();
      mGameState.book->update(deltaTime, nullptr, nullptr, nullptr, 0);
   }


   //hinako
   if (!(mDoorHasBeenOpened && mTimeOfThisScene > mTimeDoorOpens + 100)) {
      if (herX < 90)       {mGameState.hinako->setX(90);    return;}
      if (herX > 909)    {mGameState.hinako->setX(909); return;}
      if (herY < 228)       {mGameState.hinako->setY(228);    return;}
      if (herY > 742) {mGameState.hinako->setY(742);    return;}
   }
   mGameState.hinako->resetSpeech();
   if (mTimeOfThisScene < 200) {
      mGameState.hinako->speak("This is Teacher's office");
   } else if (mTimeOfThisScene < 400) {
      mGameState.hinako->speak("I must be dreaming...");
   }
   if (mTeacherHP <= 0 && !mSheHasKey && fabs(herX - doorX) < 50 && doorY - herY < 100) {
      mGameState.hinako->speak("The door is locked...");
   }
   if (mTimeOfThisScene < mTimeAtkWillMiss + 50) {
      mGameState.hinako->speak("Attak!");
   }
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

   mGameState.door->setPosition({500, 800});
   if (mDoorHasBeenOpened && mTimeOfThisScene < mTimeDoorOpens + 100) {
      mGameState.door->update(deltaTime, nullptr, nullptr, nullptr, 0);
   }

   //carrot
   if (fabs(barnX - carrotX) < 20 && fabs(barnY - carrotY) < 4) {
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
   if (mSheHasKey) {
      mGameState.key->setPosition({-9999, -9999});
   } else if (mTeacherHP <= 0){
      mGameState.key->setPosition({500, 600});
   }
}
void DungeonL3::render()
{

   float herX = mGameState.hinako->getPosition().x;
   float herY = mGameState.hinako->getPosition().y;

   ClearBackground(BLACK);
   DrawTexturePro(
      office,
      {
         0,
         0,
         (float)office.width,
         (float)office.height
      },
      {0, 0, 1000, (float)office.height / (float)office.width * 1000},
      {0, 0},
      0,
      WHITE
   );

   mGameState.door->render();
   mGameState.key->render();
   mGameState.chest->render();
   mGameState.teacher->render();
   mGameState.hinako->render();
   mGameState.book->render();

   if (mTeacherHP > 0 && mTimeOfThisScene > mTimeTeacherAppears + 200) {
      float teacherX = mGameState.teacher->getPosition().x;
      float teacherY = mGameState.teacher->getPosition().y;
      DrawText(("BOSS HP: " + std::to_string(mTeacherHP)).c_str(), 373, 381, 40, GREEN);

   }
}

void DungeonL3::shutdown()
{
   delete mGameState.hinako;
   delete mGameState.door;
   UnloadMusicStream(mGameState.bgm);
   UnloadSound(mGameState.hurt);
   UnloadTexture(office);
}
bool DungeonL3::resolveLines()
{
   for (int i = 0; i < 4; i++);
   return false;
}  