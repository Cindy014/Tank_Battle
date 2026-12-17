#ifndef GAME_H
#define GAME_H

#include <cstddef>
#include <string>
#include <vector>
#include "Gui.h"
#include "GameObject.h"
#include "Tank.h"
#include "PlayerTank.h"
#include "EnemyTank.h"
#include "LightTank.h"
#include "NormalTank.h"
#include "HeavyTank.h"
#include "Mine.h"
#include "Rocket.h"
#include "Bullet.h"
#include "Medicalpack.h"
#include "CollisionManager.h"
#include "Position.h"
#include "Map.h"
#include "Bomber.h"

class Game {
private:
    Gui gui;
    Map map;
    CollisionManager collisionManager;
    std::size_t count = 0;
    bool running = false;
    bool finished = false;
    int currentLevel = 1;
    int levelScore = 0;
    int levelScores[3] = {0, 0, 0};
    int lightKills = 0, normalKills = 0, heavyKills = 0;
    int levelLightKills = 0, levelNormalKills = 0, levelHeavyKills = 0;
    int levelKills[3][3] = {};
    int bomberWarningTicks = 0;
    int bomberCooldown = 0;
    bool bomberWarning = false;
    PlayerTank* playerTank = nullptr;
    Bomber* bomber = nullptr;
    std::vector<GameObject*> objects; // 唯一拥有对象的容器
    std::vector<Tank*> tanks;          // 以下分类容器只保存非拥有指针
    std::vector<EnemyTank*> enemyTanks;
    std::vector<Bullet*> bullets;
    std::vector<Rocket*> rockets;
    std::vector<Mine*> mines;
    std::vector<MedicalPack*> medicalpacks;
    static constexpr int MAP_START_ROW = 3;

    void spawnEnemyTank();
    void spawnMedicalPack();
    void updateBomberSchedule();
    void recordDefeatedTanks();
    void cleanupObjects();
    void drawMapAndObjects();
    void drawSummary(bool finalVictory);
    void waitForExit();
    Position randomEmptyPosition(bool edgeOnly = false);
    void clearLevelObjects();

public:
    Game();
    ~Game();
    bool init();
    void run();
    void paintAt(std::size_t col, std::size_t row, char ch,short colorPair=0);
    void printAt(std::size_t col, std::size_t row, char ch) { paintAt(col, row, ch); }//依旧兼容
    void printMsg(std::size_t col, std::size_t row, const char* message);
    void update();
    bool isRunning() const { return running; }
    void drawStatus();
    bool isPositionValid(Position position) const;
    bool isDestructible(Position position) const;
    void destroyObstacle(Position position);
    int getWidth() const;
    int getwidth() { return getWidth(); } // 兼容旧调用 我服了 不在同一天写的东西就会左右脑互搏
    int getHeight() const;
    Position getPlayerTankPosition() const;
    PlayerTank* getPlayerTank() const { return playerTank; }

    Bullet* addBullet(Position pos, Direction dir, GameObject* owner);
    Mine* addMine(Position pos, GameObject* owner = nullptr);
    Rocket* addRocket(Position pos, Rocketdirection dir, GameObject* owner);
    MedicalPack* addMedicalPack(Position pos);
    Bomber* addBomber(Position pos, int horizontalDirection);

    const std::vector<Tank*>& getTanks() const { return tanks; }
    const std::vector<Bullet*>& getBullets() const { return bullets; }
    const std::vector<Rocket*>& getRockets() const { return rockets; }
    const std::vector<Mine*>& getMines() const { return mines; }
    const std::vector<MedicalPack*>& getMedicalPacks() const { return medicalpacks; }
};

#endif
