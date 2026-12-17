#ifndef _BULLET_H_
#define _BULLET_H_

#include "GameObject.h"
#include "AttackType.h"
#include "Direction.h"

class Bullet : public GameObject {
public:
    Bullet(Game* g,Position pos,Direction dir, GameObject* owner) : GameObject(g, pos.x, pos.y), direction(dir), Active(true), distance(0), owner(owner) {};
    virtual~Bullet(){};
    void print() override;
    void update(size_t count) override;
    bool isActive() const{ return Active; }
    void deactivate() { Active = false; }
    GameObject* getOwner() const { return owner; }
    AttackType getAttackType()const{return AttackType::BULLET;}
private:
    Direction direction;
    bool Active;
    int distance;
    GameObject* owner;
};

#endif