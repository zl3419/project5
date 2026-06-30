#include "Entity.h"

#ifndef SCENE_H
#define SCENE_H

struct GameState
{
    Entity *hinako;
    Entity *door;
    Entity *badguy;
    Entity *key;
    Entity *carrot;
    Entity *chest;
    Entity *teacher;
    Entity *book;
    Map *map;
    Music bgm;
    Sound jumpSound;
    Sound deathSound;
    Sound winSound;
    Sound loseSound;
    Sound hurt;

    SceneID nextSceneID;
};

class Scene 
{
protected:
    GameState mGameState;
    Vector2 mOrigin;
    const char *mBGColourHexCode = "#000000";
    
public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;
    virtual void processEnter() = 0;

    
    GameState   getState()           const { return mGameState; }
    Vector2     getOrigin()          const { return mOrigin;    }
    const char* getBGColourHexCode() const { return mBGColourHexCode; }
    virtual    int         getSceneNumber() {return -1;}
    virtual bool        getSheHasKey() const {return false;}
    virtual bool getSheHasAxe() const {return false;}
    virtual bool getDoorHasBeenOpened() const {return false;}
    virtual bool getTeacherIsDefeated() const {return false;}

    virtual void setTimeOfAtk() {;}
};

#endif