#ifndef BOMBER_H
#define BOMBER_H

#include "GameObject.h"

class Bomber : public GameObject {
public:

    Bomber(Game* game, Position start, int horizontalDirection);
    void update(std::size_t count) override;
    void print() override;
    bool isActive() const { return active; }
    void deactivate() { active = false; }
private:
    int direction;
    int ammunition = 3;
    bool active = true;
    bool hasDroppedMine = false;
    std::size_t attackClock = 0;
};

#endif
