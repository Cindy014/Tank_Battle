#ifndef _MINE_H_
#define _MINE_H_

#include "GameObject.h"
#include "AttackType.h"
#include <iostream>

class Mine : public GameObject {
public:
    Mine(Game* g, Position pos, GameObject* owner = nullptr)
        : GameObject(g, pos.x, pos.y),
          exploded(false),
          owner(owner) {}

    virtual ~Mine() = default;

    void update(size_t count) override;
    void print() override;

    bool isInrange(Position targetPos);

    bool isActive() const {
        return !exploded;
    }

    void deactivate() {
        exploded = true;
    }

    AttackType getAttackType() const {
        return AttackType::MINE;
    }

    GameObject* getOwner() const {
        return owner;
    }

private:
    bool exploded;
    GameObject* owner;
};
#endif