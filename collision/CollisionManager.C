#include"CollisionManager.h"
#include"Game.h"
#include"EnemyTank.h"
#include"Bullet.h"
#include"Rocket.h"
#include"Mine.h"
#include"PlayerTank.h"
#include"Medicalpack.h"

void CollisionManager::checkBulletTankCollision(Game& game) {
    for(auto& bullet:game.getBullets()){
        if(!bullet->isActive()){
            continue;
        }
        Position bulletPos=bullet->getPosition();
        for(auto& tank:game.getTanks()){
            if(!tank->isAlive()){
                continue;
            }
            if(tank==bullet->getOwner()){
                continue;
            }
            Position tankPos=tank->getPosition();
            if(bulletPos.x==tankPos.x && bulletPos.y==tankPos.y){
                int damage=tank->calculateDamage(bullet->getAttackType());
                tank->takeDamage(damage);
                bullet->deactivate();
                break;
            }
        }
    }
}

void CollisionManager::checkRocketTankCollision(Game& game) {
    for(auto& rocket:game.getRockets()){
        if(!rocket->isActive()){
            continue;
        }
        Position rocketPos=rocket->getPosition();
        for(auto& tank:game.getTanks()){
            if(!tank->isAlive()){
                continue;
            }
            if(tank==rocket->getOwner()){
                continue;
            }
            Position tankPos=tank->getPosition();
            if(rocketPos.x==tankPos.x && rocketPos.y==tankPos.y){
                int damage=tank->calculateDamage(rocket->getAttackType());
                tank->takeDamage(damage);
                rocket->deactivate();
                break;
            }
        }
    }
}

void CollisionManager::checkMineTankCollision(Game& game) {
    for (Mine* mine : game.getMines()) {
        if (!mine || !mine->isActive()) continue;

        for (Tank* tank : game.getTanks()) {
            if (!tank || !tank->isAlive()) continue;

            // 不伤害地雷的放置者。
            if (tank == mine->getOwner()) continue;

            if (mine->isInrange(tank->getPosition())) {
                int damage = tank->calculateDamage(mine->getAttackType());

                tank->takeDamage(damage);
                mine->deactivate();

                break;
            }
        }
    }
}

void CollisionManager::checkMedicalpackCollision(Game& game) {
    for(auto& medicalpack:game.getMedicalPacks()){
        if(medicalpack->isUsed()){
            continue;
        }
        Position tank=game.getPlayerTankPosition();
        if(medicalpack->isInrange(tank)){
            medicalpack->markUsed();
            game.getPlayerTank()->heal();
        }
    }
}

void CollisionManager::checkCollisions(Game& game) {
    checkBulletTankCollision(game);
    checkRocketTankCollision(game);
    checkMineTankCollision(game);
    checkMedicalpackCollision(game);
    checkBulletMapCollision(game);
    checkRocketMapCollision(game);
}
void CollisionManager::checkBulletMapCollision(Game& game) {
    for (Bullet* bullet : game.getBullets()) {
        if (!bullet || !bullet->isActive()) continue;

        Position p = bullet->getPosition();

        if (game.isDestructible(p)) {
            game.destroyObstacle(p);
            bullet->deactivate();
        }
        else if (!game.isPositionValid(p)) {
            bullet->deactivate();
        }
    }
}

void CollisionManager::checkRocketMapCollision(Game& game) {
    for (Rocket* rocket : game.getRockets()) {
        if (!rocket || !rocket->isActive()) continue;

        Position p = rocket->getPosition();

        if (game.isDestructible(p)) {
            game.destroyObstacle(p);
            rocket->deactivate();
        }
        else if (!game.isPositionValid(p)) {
            rocket->deactivate();
        }
    }
}
