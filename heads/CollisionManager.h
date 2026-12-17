#ifndef _COLLISIONMANAGER_H_
#define _COLLISIONMANAGER_H_

class Game;

class CollisionManager {
public:
    void checkCollisions(Game& game);
private:
    void checkBulletTankCollision(Game& game);
    void checkRocketTankCollision(Game& game);
    void checkMineTankCollision(Game& game);
    void checkMedicalpackCollision(Game& game);
    void checkBulletMapCollision(Game& game);
    void checkRocketMapCollision(Game& game);
};
#endif