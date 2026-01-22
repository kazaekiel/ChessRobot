#pragma once
#include "Board.h"
#include "PgnParser.hpp"
namespace chess {

class Game {

    public:
    Game(Board& b);
    ~Game();

    

    //METHODES
    void startGame();
    void ProcessComment(const m8db::PgnComment &comment, const std::string indent);
    void ProcessNag(const m8db::PgnNag &nag, const std::string indent);
    void ProcessVariation(const m8db::PgnVariation *variation, const std::string &tagName, const std::string &indent);
    void ProcessGame(const m8db::PgnGame &game, const std::string &indent);
    void ProcessMove(const m8db::PgnMove &move, const std::string indent);
    void ProcessTags(const m8db::PgnTags &tags, const std::string indent);

    private:
    //ATTRIBUTS
    Board& chessBoard;

};

}//end of namespace chess