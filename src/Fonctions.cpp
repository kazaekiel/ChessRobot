#include "Fonctions.h"

using namespace std;
namespace chess {
//convertir une case au format d2 en indice du tableau contenant le chessboard    
uint8_t squareFromString(const std::string& str){
    uint8_t file = static_cast<uint8_t>(str[0] - 'a');
    uint8_t rank = static_cast<uint8_t>(str[1] - '1');
    
    return file + rank*8;
}

pair<string, string> parseMoveFromString(string move, Algebric_Notation notation){
    std::pair<std::string, std::string> out;
    string delimiter;
    if(notation==Algebric_Notation::LAN)
    {
    delimiter = "-"; 
    out.first = move.substr(0, move.find(delimiter));
    out.second = move.substr(move.find(delimiter)+delimiter.length(), move.size());

    }else {
        cout << "TODO: Standard Algebric Notation" << endl;
        return out;
    }

    return out;
}

}//end of namespace chess