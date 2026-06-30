#include "Lose.h"

Lose::Lose()                                      : Scene { {0.0f}, nullptr   } {}
Lose::Lose(Vector2 origin, const char *bgHexCode) : Scene { origin, bgHexCode } {}

Lose::~Lose() { shutdown(); }

void Lose::initialise()
{
   mGameState.nextSceneID =   NO_SCENE;
   mGameState.loseSound = LoadSound("assets/elise.mp3");
   mBgTexture = LoadTexture("assets/lose.png");

   PlaySound(mGameState.loseSound);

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
      {mOrigin.x, mOrigin.y - 0.0f},
      {250.0f * sizeRatio, 250.0f},
      hinakoTextures,
      ATLAS,
      hinakoSpritesheetDimensions,
      hinakoAnimationAtlas,
      PLAYER
   );

}

void Lose::update(float deltaTime)
{
   UpdateMusicStream(mGameState.bgm);

   mGameState.hinako->update(
      deltaTime,      // delta time / fixed timestep
      nullptr,        // player
      mGameState.map, // map
      nullptr,        // collidable entities
      0               // col. entity count
   );

}

void Lose::render()
{
   ClearBackground(ColorFromHex(mBGColourHexCode));

   DrawTexturePro(
      mBgTexture,
      {
         0,
         0,
         (float)mBgTexture.width,
         (float)mBgTexture.height
      },
      {0, 0, 1000, 600},
      {0, 0},
      0,
      WHITE
   );
   DrawText("YOU LOST THE GAME", 200, 150, 70, GREEN);
   DrawText("Game Programmed by Eric Lin", 200, 500, 20, GREEN);
}

void Lose::shutdown()
{
   delete mGameState.hinako;
   delete mGameState.map;
   UnloadSound(mGameState.loseSound);
   UnloadTexture(mBgTexture);
}