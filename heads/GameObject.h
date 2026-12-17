#ifndef _GAMEOBJECT_H_
#define _GAMEOBJECT_H_

#include<iostream>
#include "Position.h"

class Game;

class GameObject {
public:
    GameObject(Game* g, int x, int y) : pos{ x, y }, game(g), lifeTime(0){};
    virtual ~GameObject(){};
    virtual void update(size_t count)=0;
    virtual void print()=0;
    Position getPosition();
    size_t getLifeTime() const { return lifeTime; }
protected:
    Position pos;
    Game* game;
    size_t lifeTime;
};

#endif