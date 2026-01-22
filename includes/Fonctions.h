#pragma once
#include <string>
#include <stdint.h>
#include <unordered_map>
#include <array>
#include <iostream>

namespace chess {


enum class Algebric_Notation {LAN, SAN};

//parser un coup au format     

//convertir une case au format d2 en indice du tableau contenant le chessboard    
uint8_t squareFromString(const std::string& str);

std::pair<std::string, std::string> parseMoveFromString(std::string move, Algebric_Notation notation);



}