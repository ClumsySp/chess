#ifndef CHESS_GAMESTATE_H
#define CHESS_GAMESTATE_H

#include <array>
#include <string>

class GameState {
public:
    GameState();
    std::array<std::array<std::string, 8>, 8> board{};
};


#endif
