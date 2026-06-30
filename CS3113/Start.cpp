#include "Start.h"

Start::Start()                                      : Scene { {0.0f}, nullptr   } {}
Start::Start(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

Start::~Start() { shutdown(); }

void Start::initialise()
{
   mGameState.nextSceneID =   NO_SCENE;

   mGameState.bgm = LoadMusicStream("assets/Evening.mp3");
   SetMusicVolume(mGameState.bgm, 0.33f);
   PlayMusicStream(mGameState.bgm);

   /*
      ----------- MAP -----------
   */
   mGameState.map = new Map(
      16, 8,
      (unsigned int *) mLevelData,
      "assets/game/tileset.png",
      TILE_DIMENSION,
      4, 1,
      mOrigin
   );

   /*
      ----------- PROTAGONIST -----------
   */
   std::map<Animation, std::vector<int>> hinakoAnimationAtlas = 
   {
      {WALK_LEFT,  { 1, 2, 3, 4, 5, 6, 7, 8 }},
      {WALK_RIGHT, { 1, 2, 3, 4, 5, 6, 7, 8 }},
      {IDLE_LEFT,  { 1, 2, 3, 4, 5, 6 }      },
      {IDLE_RIGHT, { 1, 2, 3, 4, 5, 6 }      },
      {CHARGING,   { 1, 2, 3, 4, 5}          }
   };

   std::map<Animation, std::string> hinakoTextures = 
   {
      {WALK_LEFT,  "assets/game/Blue_witch/B_witch_run_left.png"  },
      {WALK_RIGHT, "assets/game/Blue_witch/B_witch_run_right.png" },
      {IDLE_LEFT,  "assets/game/Blue_witch/B_witch_idle_left.png" },
      {IDLE_RIGHT, "assets/game/Blue_witch/B_witch_idle_right.png"},
      {CHARGING,   "assets/game/Blue_witch/B_witch_charge.png"    },
   };

   std::map<Animation, Vector2> hinakoSpritesheetDimensions = 
   {
      {WALK_LEFT,  { 8, 1 }},
      {WALK_RIGHT, { 8, 1 }},
      {IDLE_LEFT,  { 6, 1 }},
      {IDLE_RIGHT, { 6, 1 }},
      {CHARGING,   { 5, 1 }}
   };

   float sizeRatio  = 48.0f / 64.0f;

   // Assets from @see https://sscary.itch.io/the-adventurer-female
   mGameState.hinako = new Entity(
      {mOrigin.x, mOrigin.y},
      {250.0f * sizeRatio, 250.0f},
      hinakoTextures,
      ATLAS,
      hinakoSpritesheetDimensions,
      hinakoAnimationAtlas,
      PLAYER
   );

   mGameState.hinako->setJumpingPower(550.0f);
   mGameState.hinako->setColliderDimensions({
      mGameState.hinako->getScale().x / 1.5f,
      mGameState.hinako->getScale().y / 1.5f
   });
   mGameState.hinako->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});
   mGameState.hinako->setFrameSpeed(Entity::DEFAULT_FRAME_SPEED / 2);

}

void Start::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);

   //mGameState.hinako->update(
   //   deltaTime,      // delta time / fixed timestep
   //   nullptr,        // player
   //   mGameState.map, // map
   //   nullptr,        // collidable entities
   //   0               // col. entity count
   //);
//
}

void Start::render()
{
   ClearBackground(ColorFromHex(mBGColourHexCode));
   Texture bg = LoadTexture("assets/school.png");
   DrawTexturePro(
      bg,
      {
         0,
         0,
         (float)bg.width,
         (float)bg.height
      },
      {0, 0, 1000, (float)bg.height / (float)bg.width * 1000},
      {0, 0},
      0,
      WHITE
   );
   DrawText("ESCAPE THE SCHOOL", 170, 150, 70, GREEN);
   DrawText("PRESS W/A/S/D TO MOVE", 200, 250, 40, GREEN);
   DrawText("PRESS ENTER TO START", 200, 330, 40, GREEN);

}

void Start::shutdown()
{
   delete mGameState.hinako;
   delete mGameState.map;

   UnloadMusicStream(mGameState.bgm);
}