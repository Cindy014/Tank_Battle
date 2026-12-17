#ifndef _ROCKET_H_
#define _ROCKET_H_

#include "GameObject.h"
#include "AttackType.h"
#include "Direction.h"

enum class Rocketdirection {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    UP_LEFT,
    UP_RIGHT,
    DOWN_LEFT,
    DOWN_RIGHT
};

class Rocket : public GameObject {
public:
    Rocket(Game* g,Position pos,Rocketdirection direction,GameObject* owner);
    virtual ~Rocket(){};
    void print() override;
    void update(size_t count) override;
    bool isActive() const{ return Active; }
    void deactivate() { Active = false; }
    GameObject* getOwner() const { return owner; }
    AttackType getAttackType()const{return AttackType::ROCKET;}
private:
    bool Active;
    int distance;
    Rocketdirection direction;
    GameObject* owner;
};

#endif