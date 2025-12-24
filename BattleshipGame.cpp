#include "BattleshipGame.h"

    BattleshipGame::BattleshipGame() {
        role = UNDEFINED;
        strategy = CUSTOM;
        width = 0;
        height = 0;
        currentX = -1;
        currentY = 0;
        otherShipTotal = 0;
        gameStarted = false;
        gameFinished = false;
        targeting = false;
        missedShot = false;
    }
    void BattleshipGame::initializeGrid() {
        grid = std::vector<std::vector<char>>(height, std::vector<char>(width, '.'));
        otherGrid = std::vector<std::vector<char>>(height, std::vector<char>(width, '.'));
    }

    bool BattleshipGame::isValidCoordinate(int x, int y) {
        return x >= 0 && y >= 0 && x < width && y < height;
    }

    bool BattleshipGame::canPlaceShips() {
        int totalShipCells = 0;
        for (const auto& [type, count] : shipCounts) {
            totalShipCells += type * count;
        }
        return totalShipCells <= width * height;
    }
    std::string BattleshipGame::ping() { return "pong"; }

    std::string BattleshipGame::create(std::string roleType) {
        if (roleType == "master")
            role = Role::MASTER;
        else if (roleType == "slave")
            role = Role::SLAVE;
        else
            return "failed";
        return "ok";
    }

    std::string BattleshipGame::setWidth(int w) {
        if (gameStarted || w <= 0) return "failed";
        width = w;
        initializeGrid();
        return "ok";
    }

    std::string BattleshipGame::getWidth() { return std::to_string(width); }

    std::string BattleshipGame::setHeight(int h) {
        if (gameStarted || h <= 0) return "failed";
        height = h;
        initializeGrid();
        return "ok";
    }

    std::string BattleshipGame::getHeight() { return std::to_string(height); }

    std::string BattleshipGame::setCount(int type, int count) {
        if (gameStarted || type < 1 || type > 4 || count <= 0) return "failed";
        shipCounts[type] = count;
        updOtherShipTotal();
        return "ok";
    }

    void BattleshipGame::updOtherShipTotal() {
        otherShipTotal = 0;
        for (const auto& [_, count] : shipCounts) {
            otherShipTotal += count;
        }
    }

    std::string BattleshipGame::getCount(int type) { return std::to_string(shipCounts[type]); }

    std::string BattleshipGame::setStrategy(std::string strat) {
        if (strat == "ordered") {
            strategy = Strategy::ORDERED;
            return "ok";
        } else if (strat == "custom") {
            strategy = Strategy::CUSTOM;
            currentX = -1;
            return "ok";
        }
        return "failed";
    }


std::string BattleshipGame::setResult(std::string result) {
    if (strategy == CUSTOM) {
        return handleCustomStrategy(result);
    } else if (strategy == ORDERED) {
        return handleOrderedStrategy(result);
    }
    return "failed";  
}

std::string BattleshipGame::handleCustomStrategy(const std::string& result) {
    if (result == "miss") {
        return handleMiss();
    } else if (result == "hit") {
        return handleHit();
    } else if (result == "kill") {
        return handleKill();
    }
    return "failed";  
}

std::string BattleshipGame::handleOrderedStrategy(const std::string& result) {
    if (result == "miss") {
        return handleOrderedMiss();
    } else if (result == "hit") {
        return handleOrderedHit();
    } else if (result == "kill") {
        return handleOrderedKill();
    }
    return "failed"; 
}

std::string BattleshipGame::handleMiss() {
    otherGrid[currentY][currentX] = 'M';
    missedShot = true;
    return "ok";
}

std::string BattleshipGame::handleHit() {
    otherGrid[currentY][currentX] = 'H';
    if (!targeting) {
        targetCoord = std::make_pair(currentY, currentX);
    }
    targeting = true;
    missedShot = false;
    hitCoords.push_back(std::make_pair(currentY, currentX));
    return "ok";
}

std::string BattleshipGame::handleKill() {
    otherGrid[currentY][currentX] = 'H';
    otherShipTotal--;
    targeting = false;
    missedShot = false;
    triedDirections.clear();

    hitCoords.push_back(std::make_pair(currentY, currentX));
    for (const auto& coord : hitCoords) {
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                int nx = coord.second + dx;
                int ny = coord.first + dy;
                if (isValidCoordinate(nx, ny) && otherGrid[ny][nx] == '.') {
                    otherGrid[ny][nx] = 'M';
                }
            }
        }
    }
    hitCoords.clear();
    return "ok";
}

std::string BattleshipGame::handleOrderedMiss() {
    if (currentX == 0) {
        otherGrid[currentY - 1][width - 1] = 'M';
    } else {
        otherGrid[currentY][currentX - 1] = 'M';
    }
    missedShot = true;
    return "ok";
}

std::string BattleshipGame::handleOrderedHit() {
    if (currentX == 0) {
        otherGrid[currentY - 1][width - 1] = 'H';
        if (!targeting) {
            targetCoord = std::make_pair(currentY - 1, width - 1);
        }
    } else {
        otherGrid[currentY][currentX - 1] = 'H';
        if (!targeting) {
            targetCoord = std::make_pair(currentY, currentX - 1);
        }
    }
    targeting = true;
    missedShot = false;
    hitCoords.push_back(std::make_pair(currentY, currentX - 1));
    return "ok";
}

std::string BattleshipGame::handleOrderedKill() {
    if (currentX == 0) {
        otherGrid[currentY - 1][width - 1] = 'H';
    } else {
        otherGrid[currentY][currentX - 1] = 'H';
    }
    otherShipTotal--;
    targeting = false;
    missedShot = false;
    triedDirections.clear();
    return "ok";
}

std::string BattleshipGame::startGame() {
    if (!isGameValid()) {
        return "failed";
    }

    if (role == SLAVE) {
        return placeShipsForSlave();
    } else {
        return placeShipsForMaster();
    }
}

bool BattleshipGame::isGameValid() {
    return !(width == 0 || height == 0 || shipCounts.empty() || !canPlaceShips() ||
             none_of(shipCounts.begin(), shipCounts.end(),
                     [](auto& pair) { return pair.second > 0; }));
}

std::string BattleshipGame::placeShipsForSlave() {
    for (const auto& [type, count] : shipCounts) {
        for (int c = 0; c < count; ++c) {
            Ship ship;
            ship.size = type;
            bool placed = false;

            for (int i = 0; i < height && !placed; ++i) {
                for (int j = 0; j < width && !placed; ++j) {
                    if (isValidCoordinate(j, i) && j + type <= width) {
                        ship.coordinates.clear();
                        bool validPlacement = checkShipPlacement(j, i, type);

                        if (validPlacement) {
                            placeShip(j, i, type, ship);
                            placed = true;
                        }
                    }
                }
            }

            if (!placed) {
                return "failed";  
            }
        }
    }
    return "ok";
}

std::string BattleshipGame::placeShipsForMaster() {
    for (const auto& ship : ships) {
        for (const auto& coord : ship.coordinates) {
            if (!isValidCoordinate(coord.first, coord.second)) {
                return "failed";  
            }
            grid[coord.second][coord.first] = 'S';
        }
    }
    gameStarted = true;
    return "ok";
}

bool BattleshipGame::checkShipPlacement(int j, int i, int type) {
    for (int k = 0; k < type; ++k) {
        for (int di = -1; di <= 1; ++di) {
            for (int dj = -1; dj <= 1; ++dj) {
                int ni = i + di, nj = j + k + dj;
                if (isValidCoordinate(nj, ni) && grid[ni][nj] != '.') {
                    return false;  
                }
            }
        }
    }
    return true;
}

void BattleshipGame::placeShip(int j, int i, int type, Ship& ship) {
    for (int k = 0; k < type; ++k) {
        ship.coordinates.emplace_back(j + k, i);
    }

    for (const auto& coord : ship.coordinates) {
        grid[coord.second][coord.first] = 'S';
    }
    ships.push_back(ship);
}

    std::string BattleshipGame::stopGame() {
        if (gameStarted) {
            gameStarted = false;
            gameFinished = false;
            return "ok";
        }
        return "failed";
    }

    std::string BattleshipGame::shot(int x, int y) {
        if (!gameStarted || gameFinished) return "failed";
        if (!isValidCoordinate(x, y)) return "miss";

        if (grid[y][x] == 'S') {
            grid[y][x] = 'X';
            for (auto& ship : ships) {
                for (auto& coord : ship.coordinates) {
                    if (coord.first == x && coord.second == y) {
                        ship.coordinates.erase(
                                remove(ship.coordinates.begin(), ship.coordinates.end(), coord),
                                ship.coordinates.end());
                        if (ship.coordinates.empty()) {
                            return "kill";
                            shipCounts[ship.size]--;
                        }
                        return "hit";
                    }
                }
            }
        }
        return "miss";
    }


    std::string BattleshipGame::nextShot() {
        if (strategy == ORDERED) {
            if (currentX == -1) {
                std::string result = std::to_string(currentX + 1) + " " + std::to_string(currentY);
                currentX++;
                currentX++;
                if (currentX >= width) {
                    currentX = 0;
                    currentY++;
                }
                return result;
            } else {
                std::string result = std::to_string(currentX) + " " + std::to_string(currentY);
                currentX++;
                if (currentX >= width) {
                    currentX = 0;
                    currentY++;
                }
                return result;

            }

        }

        if (!targeting) {
            std::vector<std::pair<int, int>> emptyCells;
            for (int i = 0; i < height; ++i) {
                for (int j = 0; j < width; ++j) {
                    if (otherGrid[i][j] == '.') {
                        emptyCells.emplace_back(j, i);
                    }
                }
            }
            if (!emptyCells.empty()) {
                auto [x, y] = emptyCells[rand() % emptyCells.size()];
                currentX = x;
                currentY = y;
                return std::to_string(x) + " " + std::to_string(y);
            }
        }

        if (triedDirections.empty()) {
            triedDirections.push_back(Direction::UP);
            currentY = targetCoord.first;
            currentX = targetCoord.second;
        } else if (missedShot) {
            triedDirections.push_back(
                    static_cast<Direction>(triedDirections.back() + 1));
            currentY = targetCoord.first;
            currentX = targetCoord.second;
        }

        while (true) {
            bool validMoveFound = false;

            switch (triedDirections.back()) {
                case UP:
                    if (isValidCoordinate(targetCoord.second, targetCoord.first - 1)) {
                        currentY--;
                        validMoveFound = true;
                    }
                    break;
                case DOWN:
                    if (isValidCoordinate(targetCoord.second, targetCoord.first + 1)) {
                        currentY++;
                        validMoveFound = true;
                    }
                    break;
                case LEFT:
                    if (isValidCoordinate(targetCoord.second - 1, targetCoord.first)) {
                        currentX--;
                        validMoveFound = true;
                    }
                    break;
                case RIGHT:
                    if (isValidCoordinate(targetCoord.second + 1, targetCoord.first)) {
                        currentX++;
                        validMoveFound = true;
                    }
                    break;
                default:
                    break;
            }

            if (validMoveFound) {
                return std::to_string(currentX) + " " + std::to_string(currentY);
            }

            triedDirections.push_back(static_cast<Direction>((triedDirections.back() + 1) % 4));

            if (triedDirections.size() > 4) {
                return "No valid move found";
            }
        }

    }

    std::string BattleshipGame::finished() {
        bool allShipsDestroyed =
                all_of(ships.begin(), ships.end(),
                       [](const Ship& ship) { return ship.coordinates.empty(); }) ||
                otherShipTotal == 0;
        if (allShipsDestroyed) {
            gameFinished = true;
            return "yes";
        }
        return "no";
    }

    std::string BattleshipGame::win() {
        finished();
        if (!gameFinished) return "no";

        return all_of(ships.begin(), ships.end(),
                      [](const Ship& ship) { return ship.coordinates.empty(); })
               ? "yes"
               : "no";
    }

    std::string BattleshipGame::lose() {
        finished();
        if (!gameFinished) return "no";
        if (otherShipTotal == 0) return "yes";
        return "no";
    }

    std::string BattleshipGame::dump(const std::string& path) {
        if (gameStarted) return "failed";
        std::ofstream file(path);
        if (!file.is_open()) return "failed";
        file << width << " " << height << '\n';
        for (const auto& ship : ships) {
            file << ship.size << " ";
            if (ship.coordinates.front().first == ship.coordinates.back().first) {
                file << "v ";
            } else {
                file << "h ";
            }
            file << ship.coordinates.front().first << " "
                 << ship.coordinates.front().second << '\n';
        }
        file.close();
        return "ok";
    }

    std::string BattleshipGame::load(const std::string& path) {
        if (gameStarted) return "failed";
        std::ifstream file(path);
        if (!file.is_open()) return "failed";
        file >> width >> height;
        initializeGrid();
        ships.clear();
        shipCounts.clear();
        int size, x, y;
        char orientation;
        while (file >> size >> orientation >> x >> y) {
            shipCounts[size]++;
            Ship ship;
            ship.size = size;
            for (int i = 0; i < size; ++i) {
                if (orientation == 'v') {
                    ship.coordinates.emplace_back(x, y + i);
                } else if (orientation == 'h') {
                    ship.coordinates.emplace_back(x + i, y);
                }
            }
            ships.push_back(ship);
        }
        updOtherShipTotal();
        file.close();
        return "ok";
    }

    void BattleshipGame::printGrid() {
        std::cout << "My grid:" << '\n';
        for (const auto& row : grid) {
            for (const auto& cell : row) {
                std::cout << cell << " ";
            }
            std::cout << '\n';
        }

        std::cout << "Other grid:" << '\n';
        for (const auto& row : otherGrid) {
            for (const auto& cell : row) {
                std::cout << cell << " ";
            }
            std::cout << '\n';
        }

        for (const auto& ship : ships) {
            std::cout << "Ship size: " << ship.size << " Coordinates: ";
            for (const auto& coord : ship.coordinates) {
                std::cout << "(" << coord.first << ", " << coord.second << ") ";
            }
            std::cout << '\n';
        }
    }