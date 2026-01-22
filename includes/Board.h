#pragma once

#include <array>
#include "Piece.h"
#include "Move.h"

namespace chess {
class Board {
public :
    Board();
    ~Board();
    void makeMove(CMove& move);
    void displayBoard(bool withSymbol); 
    void updateBoard(CMove& move);
    std::array<unsigned int, 3> encodingLANmove(std::string& move);
    unsigned int getFlagsPromotionCode(char promotedTo);
    unsigned int getFlagsPromoCaptureCode(char promotedTo);
    
    //todo: peut être pas opti
    bool isApawnAtIndex(uint8_t index);
    bool isAkingAtIndex(uint8_t index);
    
    EPieceCode getValueFromIndex(uint8_t index);
    private: 
    std::array<EPieceCode, 64> board;
    std::string getSymbol(EPieceCode pc);
};

}//end of namespace chess
