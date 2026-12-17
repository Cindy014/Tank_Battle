#ifndef _HEAVYTANK_H_
#define _HEAVYTANK_H_

#include "EnemyTank.h"

class HeavyTank : public EnemyTank {
public:
    HeavyTank(Game* g, int x, int y);
    void update(size_t count) override;
    void print() override;
    void decideMove() override;
    int calculateDamage(AttackType attackType) override;
private:
    float speed;
};
#endif