#include "BattleshipGame.h"
int main() {
    BattleshipGame game;
    std::string command;

    while (getline(std::cin, command)) {
        std::stringstream ss(command);
        std::string cmd, arg1, arg2, arg3;
        ss >> cmd >> arg1 >> arg2 >> arg3;

            if (cmd == "ping")
                std::cout << game.ping() << '\n';
            else if (cmd == "create")
                std::cout << game.create(arg1) << '\n';
            else if (cmd == "set" && arg1 == "width")
                std::cout << game.setWidth(stoi(arg2)) << '\n';
            else if (cmd == "get" && arg1 == "width")
                std::cout << game.getWidth() << '\n';
            else if (cmd == "set" && arg1 == "height")
                std::cout << game.setHeight(stoi(arg2)) << '\n';
            else if (cmd == "get" && arg1 == "height")
                std::cout << game.getHeight() << '\n';
            else if (cmd == "set" && arg1 == "count")
                std::cout << game.setCount(stoi(arg2), stoi(arg3)) << '\n';
            else if (cmd == "get" && arg1 == "count")
                std::cout << game.getCount(stoi(arg2)) << '\n';
            else if (cmd == "set" && arg1 == "strategy")
                std::cout << game.setStrategy(arg2) << '\n';
            else if (cmd == "set" && arg1 == "result")
                std::cout << game.setResult(arg2) << '\n';
            else if (cmd == "start")
                std::cout << game.startGame() << '\n';
            else if (cmd == "stop")
                std::cout << game.stopGame() << '\n';
            else if (cmd == "shot") {
                if (arg1.empty())
                    std::cout << game.nextShot() << '\n';
                else
                    std::cout << game.shot(stoi(arg1), stoi(arg2)) << '\n';
            } else if (cmd == "finished")
                std::cout << game.finished() << '\n';
            else if (cmd == "win")
                std::cout << game.win() << '\n';
            else if (cmd == "lose")
                std::cout << game.lose() << '\n';
            else if (cmd == "dump")
                std::cout << game.dump(arg1) << '\n';
            else if (cmd == "load")
                std::cout << game.load(arg1) << '\n';
            else if (cmd == "grid")
                game.printGrid();
            else if (cmd == "exit")
                break;
            else
                std::cout << "unknown command" << '\n';
    }
    return 0;
}
