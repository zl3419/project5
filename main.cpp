#include "CS3113/Effects.h"
#include "CS3113/ShaderProgram.h"
#include "CS3113/Start.h"
#include "CS3113/DungeonL1.h"
#include "CS3113/DungeonL2.h"
#include "CS3113/DungeonL3.h"
#include "CS3113/Win.h"
#include "CS3113/Lose.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
            
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Camera2D gCamera = { 0 };

Effects *gEffects = nullptr;

ShaderProgram gShader;
Vector2 gLightPosition = { 0.0f, 0.0f };
int gCharging;

int gLives;
int gTimer;
bool gKeyIsInBag;
bool gAxeIsInBag;
Sound gJumpSound;
Sound gDeathSound;
Sound gWalk;
Sound gAtkSound;
// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
    gCamera.target = gCurrentScene->getState().hinako->getPosition();
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ESCAPE THE SCHOOL");
    InitAudioDevice();

    gCharging = 0;
    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");
    gLives = 3;
    gTimer = 0;
    gJumpSound = LoadSound("assets/jump.mp3");
    gDeathSound = LoadSound("assets/death.mp3");
    gWalk = LoadSound("assets/walk_short.mp3");
    gAtkSound  = LoadSound("assets/atk.wav");
    SetSoundVolume(gWalk, 0.15f);
    gKeyIsInBag = false;
    gAxeIsInBag = false;

    gLevels[START] = new Start(ORIGIN, "#011627");
    gLevels[L1] = new DungeonL1(ORIGIN, "#011627");
    gLevels[L2] = new DungeonL2(ORIGIN, "#011627");
    gLevels[L3] = new DungeonL3(ORIGIN, "#011627");
    gLevels[ENDWIN] = new Win(ORIGIN, "#011627");
    gLevels[ENDLOSE] = new Lose(ORIGIN, "#011627");

    gEffects = new Effects(ORIGIN, (float) SCREEN_WIDTH * 1.5f, (float) SCREEN_HEIGHT * 1.5f);
    gEffects->start(FADEIN);
    switchToScene(gLevels[START]);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    gEffects->setEffectSpeed(0.3f);

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
    if (IsKeyPressed(KEY_ONE)) switchToScene(gLevels[L1]);
    if (IsKeyPressed(KEY_TWO)) switchToScene(gLevels[L2]);
    if (IsKeyPressed(KEY_THREE)) switchToScene(gLevels[L3]);
    if (IsKeyPressed(KEY_FOUR)) switchToScene(gLevels[ENDWIN]);
    if (IsKeyPressed(KEY_FIVE)) switchToScene(gLevels[ENDLOSE]);


    if (IsKeyPressed(KEY_ENTER)){
        gCurrentScene->processEnter();
    }
    int sceneNum = gCurrentScene->getSceneNumber();
    if (IsKeyPressed(KEY_K) && (sceneNum == 2 || sceneNum == 3)) {
        if (gCurrentScene->getSheHasAxe()) {
            gCurrentScene->setTimeOfAtk();
            gCurrentScene->getState().hinako->atk();
            if (!IsSoundPlaying(gAtkSound)) PlaySound(gAtkSound);
        }
    }
    if (sceneNum == 0 || sceneNum == 4 || sceneNum == 5) return;
    gCurrentScene->getState().hinako->resetMovement();
    if      (IsKeyDown(KEY_A)) {gCurrentScene->getState().hinako->moveLeft();  }
    else if (IsKeyDown(KEY_D)) {gCurrentScene->getState().hinako->moveRight();  }
    else if (IsKeyDown(KEY_S)) {gCurrentScene->getState().hinako->moveDown();  }
    else if (IsKeyDown(KEY_W)) {gCurrentScene->getState().hinako->moveUp();  }

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_D) || IsKeyDown(KEY_W) || IsKeyDown(KEY_S)) {
        if (gCurrentScene->getSceneNumber() == 1 || gCurrentScene->getSceneNumber() == 2 || gCurrentScene->getSceneNumber() == 3) {
            if (!IsSoundPlaying(gWalk)) PlaySound(gWalk);
        }
    }

}

void update() 
{
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);

        Vector2 cameraTarget = { gCurrentScene->getState().hinako->getPosition().x, gCurrentScene->getState().hinako->getPosition().y };
        panCamera(&gCamera, &cameraTarget);
        gEffects->update(FIXED_TIMESTEP, &cameraTarget);
        int sceneNumber = gCurrentScene->getSceneNumber();
        if (sceneNumber == 4 || sceneNumber == 5) {
            gCharging = 0;
            cameraTarget = {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
        } else if (sceneNumber == 1){
            if (gCurrentScene->getSheHasKey()) {
                gKeyIsInBag = true;
            }
            if (gCurrentScene->getDoorHasBeenOpened()) {
                gKeyIsInBag = false;
            }
        } else if (sceneNumber == 2){
            ;   
        } else if (sceneNumber == 3) {
            if (gCurrentScene->getTeacherIsDefeated()){
                gCharging = 1;
            }
        }

        //if (gCurrentScene->getState().hinako->getPosition().x > gCurrentScene->getState().map->getLeftBoundary()  + (GetScreenWidth() / 2) &&
        //    gCurrentScene->getState().hinako->getPosition().x < gCurrentScene->getState().map->getRightBoundary() - (GetScreenWidth() / 2))
        gLightPosition = gCurrentScene->getState().hinako->getPosition();
        if (gCurrentScene->getState().hinako->isCollidingEnemy()) {
            gLives--;
            PlaySound(gDeathSound);
            switchToScene(gLevels[L1]);
        }    
        if (gLives <= 0) {
            gLives = 3;
            switchToScene(gLevels[ENDLOSE]);
        }
        deltaTime -= FIXED_TIMESTEP;
    }
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);
    gShader.begin();

    gCurrentScene->render();
    gShader.setVector2("lightPosition", gLightPosition);

    if (gCharging == 1)
        gShader.setInt("charging", 1);
    else 
        gShader.setInt("charging", 0);
    gShader.end();
    gEffects->render();
    EndMode2D();

    //display lives
    //std::string livesText = "LIVES: " + std::to_string(gLives);
    //DrawText(livesText.c_str(), 20, 20, 40, GREEN);

    //gCurrentScene->getState().hinako->displayCollider();

    //display x, y
    //float herX = gCurrentScene->getState().hinako->getPosition().x;
    //DrawText(("x" + std::to_string(herX)).c_str(), 800, 20, 40, GREEN);
    //float herY = gCurrentScene->getState().hinako->getPosition().y;
    //DrawText(("y" + std::to_string(herY)).c_str(), 800, 60, 40, GREEN);

    if (gKeyIsInBag) {
        DrawRectangle(
            15,   // x
            95,    // y
            200,   // width
            100,   // height
            WHITE
        );
        Texture keyTexture = LoadTexture("assets/key.png");
        DrawTexturePro(
            keyTexture,
            {0, 0, (float)keyTexture.width, (float)keyTexture.height},
            {20, 100, 50, 50},
            {0, 0},
            0,
            WHITE
        );
        std::string keyText = "Key (can be used to open\n a door)";
        DrawText(keyText.c_str(), 20, 150, 15, BLACK);
    }

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    delete gEffects;
    gEffects = nullptr;

    gShader.unload();
    UnloadSound(gJumpSound);
    UnloadSound(gDeathSound);
    UnloadSound(gWalk);
    UnloadSound(gAtkSound);
    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }

        render();
    }

    shutdown();

    return 0;
}