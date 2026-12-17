#ifndef _MAP_H_
#define _MAP_H_

#include <iostream>
#include <vector>
#include <string>
#include "Position.h"
#include "Gui.h"

using namespace std;

enum class Terra {
    EMPTY,
    INDESTUCTIBLE,
    DESTRUCTIBLE
};

class Map {
    int width=0;
    int height=0;
    vector< vector<Terra> > terrainMap;
public:
    Map()=default;
    bool loadMap(const string& filename);
    int getWidth() const;
    int getHeight() const;
    Terra getTerrain(Position pos) const;
    bool isWalkable(Position pos) const;
    bool isDestructible(Position pos) const;
    bool destroyObstacle(Position pos);
    void draw(Gui& gui,int startRow) const;
};

#endif