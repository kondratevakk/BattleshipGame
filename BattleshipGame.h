#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#pragma once


enum Role { MASTER, SLAVE, UNDEFINED };
enum Strategy { ORDERED, CUSTOM };
enum Direction { UP, DOWN, LEFT, RIGHT };

struct Ship {
    int size;
    std::vector<std::pair<int, int>> coordinates;
};

class BattleshipGame {
private:
    Role role = UNDEFINED;
    Strategy strategy = CUSTOM;

    int width = 0, height = 0;
    int currentX = -1, currentY = 0;

    std::map<int, int> shipCounts; 
    int otherShipTotal = 0;
    std::vector<Ship> ships;

    std::vector<std::vector<char>> grid;
    std::vector<std::vector<char>> otherGrid;

    bool gameStarted = false;
    bool gameFinished = false;

    bool targeting = false;
    bool missedShot = false;
    std::pair<int, int> targetCoord;
    std::vector<Direction> triedDirections;
    std::vector<std::pair<int, int>> hitCoords;

    void initializeGrid();
    bool isValidCoordinate(int x, int y);
    bool canPlaceShips();
    void updOtherShipTotal();

public:
    BattleshipGame();

    std::string ping();
    std::string create(std::string roleType);
    std::string setWidth(int w);
    std::string getWidth();
    std::string setHeight(int h);
    std::string getHeight();
    std::string setCount(int type, int count);
    std::string getCount(int type);
    std::string setStrategy(std::string strat);
    std::string setResult(std::string result);
    std::string startGame();
    std::string stopGame();
    std::string shot(int x, int y);
    std::string nextShot();
    std::string finished();
    std::string win();
    std::string lose();
    std::string dump(const std::string& path);
    std::string load(const std::string& path);
    void printGrid();
    std::string handleCustomStrategy(const std::string& result);
    std::string handleOrderedStrategy(const std::string& result);
    std::string handleMiss();
    std::string handleHit();
    std::string handleKill();
    std::string handleOrderedMiss();
    std::string handleOrderedHit();
    std::string handleOrderedKill();
    bool isGameValid();
    std::string placeShipsForSlave();
    std::string placeShipsForMaster();
    bool checkShipPlacement(int j, int i, int type);
    void placeShip(int j, int i, int type, Ship& ship);
};
