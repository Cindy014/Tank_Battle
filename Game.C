#include "Game.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <string>
#include <iostream>

namespace {
constexpr int TARGET_ENEMIES = 20;
constexpr int BOMBER_WARNING_DURATION = 30; // 可调整：每次 update 计数
constexpr int BOMBER_RESPAWN_DELAY = 10;
constexpr int FRAME_DELAY_MS = 80;
}

Game::Game() : count(0), running(false) { std::srand(static_cast<unsigned>(std::time(nullptr))); }

Game::~Game() {
    for (GameObject* object : objects) delete object;
    objects.clear();
}

bool Game::init() {
    if (!map.loadMap("maps/level1.txt")) return false;
    if (!gui.hasEnoughSpace(MAP_START_ROW + map.getHeight() + 1,map.getWidth())) {

        gui.end();

        std::cerr << "Terminal too small. Need at least "
                << MAP_START_ROW + map.getHeight() + 1
                << " rows x "
                << map.getWidth()
                << " columns.\n";

        return false;
    }
    if (map.getWidth() < 8 || map.getHeight() < 8) return false;
    Position start = randomEmptyPosition();

    if (start.x < 0 || start.y < 0) {
        return false;
    }

    playerTank = new PlayerTank(this, start.x, start.y);
    objects.push_back(playerTank);
    tanks.push_back(playerTank);
    for (int i = 0; i < TARGET_ENEMIES; ++i) spawnEnemyTank();
    running = true;
    return true;
}

void Game::run() {
    while (running) {
        update();
        std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_DELAY_MS));
    }
}

void Game::paintAt(std::size_t col, std::size_t row, char ch,short colorPair) {
    gui.paintat(row + MAP_START_ROW, col, ch,colorPair);
}

void Game::printMsg(std::size_t col, std::size_t row, const char* message) {
    gui.printMsg(static_cast<int>(col), static_cast<int>(row), message);
}

int Game::getWidth() const { return map.getWidth(); }
int Game::getHeight() const { return map.getHeight(); }

Position Game::getPlayerTankPosition() const {
    return playerTank ? playerTank->getPosition() : Position(0, 0);
}

bool Game::isPositionValid(Position p) const {
    if (!map.isWalkable(p)) return false;
    for (Tank* tank : tanks) {
        if (tank && tank->isAlive() && tank->getPosition().x == p.x && tank->getPosition().y == p.y)
            return false;
    }
    return true;
}

bool Game::isDestructible(Position p) const { return map.isDestructible(p); }
void Game::destroyObstacle(Position p) { map.destroyObstacle(p); }

Bullet* Game::addBullet(Position pos, Direction dir, GameObject* owner) {
    Bullet* bullet = new Bullet(this, pos, dir, owner);
    objects.push_back(bullet); bullets.push_back(bullet); return bullet;
}
Mine* Game::addMine(Position pos, GameObject* owner) {
    Mine* mine = new Mine(this, pos, owner);

    objects.push_back(mine);
    mines.push_back(mine);

    return mine;
}
Rocket* Game::addRocket(Position pos, Rocketdirection dir, GameObject* owner) {
    Rocket* rocket = new Rocket(this, pos, dir, owner);
    objects.push_back(rocket); rockets.push_back(rocket); return rocket;
}
MedicalPack* Game::addMedicalPack(Position pos) {
    MedicalPack* pack = new MedicalPack(this, pos);
    objects.push_back(pack); medicalpacks.push_back(pack); return pack;
}
Bomber* Game::addBomber(Position pos, int horizontalDirection) {
    if (bomber && bomber->isActive()) return bomber;
    bomber = new Bomber(this, pos, horizontalDirection);
    objects.push_back(bomber);
    return bomber;
}

Position Game::randomEmptyPosition(bool edgeOnly) {
    // 先随机尝试。
    for (int attempt = 0; attempt < 500; ++attempt) {
        int x = 1 + std::rand() % (map.getWidth() - 2);
        int y = 1 + std::rand() % (map.getHeight() - 2);

        if (edgeOnly &&
            x != 1 && x != map.getWidth() - 2 &&
            y != 1 && y != map.getHeight() - 2) {
            continue;
        }

        Position candidate(x, y);

        if (isPositionValid(candidate)) {
            return candidate;
        }
    }

    // 随机尝试失败后，完整扫描地图。
    for (int y = 1; y < map.getHeight() - 1; ++y) {
        for (int x = 1; x < map.getWidth() - 1; ++x) {

            if (edgeOnly &&
                x != 1 && x != map.getWidth() - 2 &&
                y != 1 && y != map.getHeight() - 2) {
                continue;
            }

            Position candidate(x, y);

            if (isPositionValid(candidate)) {
                return candidate;
            }
        }
    }

    // 找不到合法位置时返回无效坐标。
    return Position(-1, -1);
}

void Game::spawnEnemyTank() {
    Position p = randomEmptyPosition(true);
    if (p.x < 0 || p.y < 0) {
        return;
    }
    EnemyTank* enemy = nullptr;
    switch (std::rand() % 3) {
        case 0: enemy = new LightTank(this, p.x, p.y); break;
        case 1: enemy = new NormalTank(this, p.x, p.y); break;
        default: enemy = new HeavyTank(this, p.x, p.y); break;
    }
    objects.push_back(enemy); tanks.push_back(enemy); enemyTanks.push_back(enemy);
}

void Game::spawnMedicalPack() {
    if (std::rand() % 1000 != 0 || medicalpacks.size() >= 3) {
        return;
    }

    Position p = randomEmptyPosition();

    if (p.x >= 0 && p.y >= 0) {
        addMedicalPack(p);
    }
}

void Game::recordDefeatedTanks() {
    for (EnemyTank* enemy : enemyTanks) {
        if (!enemy || enemy->isAlive()) continue;
        // A defeated tank is removed from this tracking vector immediately after scoring.
        if (dynamic_cast<LightTank*>(enemy)) { levelScore += 10; ++lightKills; ++levelLightKills; ++levelKills[currentLevel - 1][0]; }
        else if (dynamic_cast<NormalTank*>(enemy)) { levelScore += 20; ++normalKills; ++levelNormalKills; ++levelKills[currentLevel - 1][1]; }
        else if (dynamic_cast<HeavyTank*>(enemy)) { levelScore += 50; ++heavyKills; ++levelHeavyKills; ++levelKills[currentLevel - 1][2]; }
        enemy->setPosition(Position(-1000, -1000));
    }
}

void Game::cleanupObjects() {
    auto dead = [](GameObject* o) {
        if (auto* b = dynamic_cast<Bullet*>(o)) return !b->isActive();
        if (auto* r = dynamic_cast<Rocket*>(o)) return !r->isActive();
        if (auto* m = dynamic_cast<Mine*>(o)) return !m->isActive();
        if (auto* p = dynamic_cast<MedicalPack*>(o)) return p->isUsed();
        if (auto* e = dynamic_cast<EnemyTank*>(o)) return !e->isAlive() && e->getPosition().x == -1000;
        if (auto* b = dynamic_cast<Bomber*>(o)) return !b->isActive();
        return false;
    };
    for (auto it = objects.begin(); it != objects.end();) {
        GameObject* o = *it;
        if (!dead(o)) { ++it; continue; }
        tanks.erase(std::remove(tanks.begin(), tanks.end(), dynamic_cast<Tank*>(o)), tanks.end());
        enemyTanks.erase(std::remove(enemyTanks.begin(), enemyTanks.end(), dynamic_cast<EnemyTank*>(o)), enemyTanks.end());
        bullets.erase(std::remove(bullets.begin(), bullets.end(), dynamic_cast<Bullet*>(o)), bullets.end());
        rockets.erase(std::remove(rockets.begin(), rockets.end(), dynamic_cast<Rocket*>(o)), rockets.end());
        mines.erase(std::remove(mines.begin(), mines.end(), dynamic_cast<Mine*>(o)), mines.end());
        medicalpacks.erase(std::remove(medicalpacks.begin(), medicalpacks.end(), dynamic_cast<MedicalPack*>(o)), medicalpacks.end());
        if (o == bomber) bomber = nullptr;
        if (o == playerTank) playerTank = nullptr;
        delete o;
        it = objects.erase(it);
    }
}

void Game::updateBomberSchedule() {
    if (bomber && bomber->isActive()) return;
    if (bomberCooldown > 0) { --bomberCooldown; return; }
    if (!bomberWarning) { bomberWarning = true; bomberWarningTicks = BOMBER_WARNING_DURATION; }
    else if (--bomberWarningTicks <= 0) {
        int dir = (std::rand() % 2) ? 1 : -1;
        int x = dir > 0 ? 0 : map.getWidth() - 1;
        addBomber(Position(x, std::max(2, map.getHeight() / 3)), dir);
        bomberWarning = false;
        bomberCooldown = BOMBER_RESPAWN_DELAY;
    }
}

void Game::drawStatus() {
    int light = 0, normal = 0, heavy = 0;
    for (EnemyTank* e : enemyTanks) {
        if (dynamic_cast<LightTank*>(e)) ++light;
        else if (dynamic_cast<NormalTank*>(e)) ++normal;
        else if (dynamic_cast<HeavyTank*>(e)) ++heavy;
    }
    std::string line = "HP: " + std::to_string(playerTank ? playerTank->getHealth() : 0) +
        "  SCORE: " + std::to_string(levelScore) + "  LEVEL: " + std::to_string(currentLevel);
    printMsg(0, 0, line.c_str());
    line = "ENEMIES  Light: " + std::to_string(light) + "  Normal: " + std::to_string(normal) + "  Heavy: " + std::to_string(heavy);
    printMsg(1, 0, line.c_str());
    printMsg(MAP_START_ROW + map.getHeight(), 0,"SPACE: fire   A: mine   D: rocket   Q: quit");
    if (bomberWarning) printMsg(2, 0, "!!! BOMBER INCOMING !!!");
}

void Game::drawMapAndObjects() {
    map.draw(gui,MAP_START_ROW);
    for (GameObject* object : objects) object->print();
    drawStatus();
    gui.redraw();
}

void Game::drawSummary(bool finalVictory) {//神秘结算画面
    gui.clear();
    const char* title = finalVictory ? " VICTORY: ALL THREE LEVELS CLEARED! " : "      TANKS HAVE LEFT THE CHAT      ";
    printMsg(2, 4, "========================================");
    printMsg(4, 5, title);
    printMsg(6, 5, "       _______________");
    printMsg(7, 5, "      /  O         O  \\");
    printMsg(8, 5, "     |   ____V____    |");
    printMsg(9, 5, "     |  /  TANK   \\  |");
    printMsg(10, 5, "     \\_____________/");
    printMsg(12, 5, "LEVEL SCORES:");
    for (int i = 0; i < currentLevel && i < 3; ++i) {
        std::string s = "LEVEL " + std::to_string(i + 1) + ": " + std::to_string(levelScores[i]);
        printMsg(13 + i, 7, s.c_str());
    }
    std::string total = "TOTAL SCORE: " + std::to_string(levelScores[0] + levelScores[1] + levelScores[2]);
    printMsg(17, 5, total.c_str());
    std::string kills = "KILLS  Light:" + std::to_string(lightKills) + " Normal:" + std::to_string(normalKills) + " Heavy:" + std::to_string(heavyKills);
    printMsg(18, 5, kills.c_str());
    if (playerTank) {
        std::string hp = "REMAINING HP: " + std::to_string(playerTank->getHealth());
        printMsg(19, 5, hp.c_str());
    }
    printMsg(20, 5, "Press any key to exit.");
    gui.redraw();
    waitForExit();
}

void Game::waitForExit() {
    while (gui.get() == ERR) std::this_thread::sleep_for(std::chrono::milliseconds(30));
    running = false;
}

void Game::clearLevelObjects() {
    for (GameObject* o : objects) {
        if (o != playerTank) delete o;
    }
    objects.clear(); tanks.clear(); enemyTanks.clear(); bullets.clear(); rockets.clear(); mines.clear(); medicalpacks.clear();
    if (playerTank) { objects.push_back(playerTank); tanks.push_back(playerTank); }
    bomber = nullptr;
}

void Game::update() {
    if (!running) return;
    gui.clear();
    int key = gui.get();
    if (key == 'q' || key == 'Q') {
        levelScores[currentLevel - 1] = levelScore;
        running = false;
        drawSummary(false);
        return;
    }
    if (playerTank && playerTank->isAlive() && key != ERR) playerTank->handleInput(key);

    ++count;
    std::vector<GameObject*> snapshot = objects;
    for (GameObject* object : snapshot) {
        if (object) object->update(count);
    }
    collisionManager.checkCollisions(*this);
    recordDefeatedTanks();
    cleanupObjects();
    while (static_cast<int>(enemyTanks.size()) < TARGET_ENEMIES) {
        std::size_t previousSize = enemyTanks.size();

        spawnEnemyTank();

        if (enemyTanks.size() == previousSize) {
            break;
        }
    }

    spawnMedicalPack();
    updateBomberSchedule();

    if (!playerTank || !playerTank->isAlive()) {
        levelScores[currentLevel - 1] = levelScore;
        running = false;
        drawSummary(false);
        return;
    }
    if (levelScore > 1000) {
        levelScores[currentLevel - 1] = levelScore;
        if (currentLevel == 3) {
            running = false;
            drawSummary(true);
            return;
        }
        const int nextLevel = currentLevel + 1;

        const std::string nextMap ="maps/level" + std::to_string(nextLevel) + ".txt";

        if (!map.loadMap(nextMap)) {
            running = false;
            drawSummary(false);
            return;
        }
        currentLevel = nextLevel;
        levelScore = 0;

        levelLightKills = 0;
        levelNormalKills = 0;
        levelHeavyKills = 0;

        clearLevelObjects();

// 新地图可能有不同的障碍物布局，重新寻找玩家出生点。
        Position newPlayerStart = randomEmptyPosition();

        if (newPlayerStart.x < 0 || newPlayerStart.y < 0) {
            running = false;
            drawSummary(false);
            return;
        }

        playerTank->setPosition(newPlayerStart);

        for (int i = 0; i < TARGET_ENEMIES; ++i) {
            spawnEnemyTank();
        }
    }
    drawMapAndObjects();
}
