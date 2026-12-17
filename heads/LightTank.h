#ifndef _LIGHTTANK_H_
#define _LIGHTTANK_H_

#include "EnemyTank.h"

class LightTank : public EnemyTank {
public:
    LightTank(Game* g, int x, int y);
    virtual ~LightTank(){};
    void update(size_t count) override;
    void print() override;
    int calculateDamage(AttackType attackType) override;
private:
    void decideMove() override;
    float speed;
};
#endif