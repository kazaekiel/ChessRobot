#include "Game.h"
#include "Fonctions.h"
#include "Debug.h"
#include "Move.h"
#include <iostream>
#include <fstream>

// #include <string>

using namespace std;
namespace chess
{

    Game::Game(Board &b) : chessBoard(b)
    {
    }
    Game::~Game() {}

    void Game::startGame()
    {
        DEBUG_PRINT("Game started!");
        std::cout << "White to move first." << std::endl;
        std::cout << "Enter your move in the LAN format: " << std::endl;
        std::cout << "<LAN move descriptor piece moves> ::= <Piece symbol><from square>['-'|'x']<to square>" << std::endl
                  << "<LAN move descriptor pawn moves>  ::= <from square>['-'|'x']<to square>[<promoted to>]" << std::endl
                  << "<Piece symbol> ::= 'N' | 'B' | 'R' | 'Q' | 'K'" << std::endl;

        /*
            std::string move;
            //std::cin >> move;
            move = "d2-d5";
            std::cout << move << " played." << std::endl;

            //Parsing move
            //std::pair<std::string, std::string> parsedMove = parseMoveFromString(move, Algebric_Notation::LAN);
            auto [fromSquare, toSquare, flags] =  chessBoard.encodingLANmove(move);

            //Appliquer le move
            // uint8_t fromSquare = squareFromString(parsedMove.first);
            // uint8_t toSquare = squareFromString(parsedMove.second);

            CMove compact16bitsMove = CMove(fromSquare, toSquare, flags);

            //Todo: demander à un rule manager si le coup est valable
            //si oui, appliquer (makeMove)
            //si non, demander à rejouer le coup n fois
            //lever une exception, si au dela de n
            chessBoard.makeMove(compact16bitsMove);
        */

        // test PgnParser
        /*
            // We try to open the pgn file
          std::ifstream in("games/glambertz_vs_kazekiel_2025.12.21.pgn");

          m8db::PgnParser parser(&in);

          while(!parser.eof())
          {
            m8db::PgnGame game = parser.ParseSingleGame();

            // We display both players name.
            std::cout <<game.tags()["White"] << " - " <<game.tags()["Black"] <<std::endl;

            // We display all move in the format "from - to"
            for (auto item : game)
            {
              m8db::PgnMove* move = dynamic_cast<m8db::PgnMove*>(item);
              if (move)
              {
                std::cout <<static_cast<char>('a' + (move->from() % 8)) <<(move->from() / 8) + 1 <<" - " <<static_cast<char>('a' + (move->to() % 8)) <<(move->to() / 8) + 1 <<std::endl;
              }
            }

            std::cout <<std::endl;
          }

          in.close();
        */

        // test2
        std::string indent = "";

        //std::ifstream in("games/glambertz_vs_kazekiel_2025.12.21.pgn", std::ios::in);
        std::ifstream in("games/IzzetEnes35_vs_kazekiel_2025.12.21.pgn", std::ios::in);
        if (!in.is_open())
        {
            std::cerr << "Cannot open PGN file\n";
            return;
        }
        std::string line;
        std::getline(in, line);
        std::cerr << "FIRST LINE: " << line << "\n";
        in.clear();
        in.seekg(0);
        m8db::PgnParser parser(&in);

        std::cout << indent << "<games>" << std::endl;

        while (!parser.eof())
        {
            m8db::PgnGame game = parser.ParseSingleGame();

            for (auto &item : game)
            {
                m8db::PgnMove *move = dynamic_cast<m8db::PgnMove *>(item);
                if (move)
                {
                    uint8_t fromSquare = move->from();
                    uint8_t toSquare = move->to();
                    size_t promotion_type = static_cast<size_t>(move->promotion_piece_type());

                    std::cout << static_cast<char>('a' + (move->from() % 8)) << (move->from() / 8) + 1 << " - " << static_cast<char>('a' + (move->to() % 8)) << (move->to() / 8) + 1 << std::endl;

                    // Todo 3
                    // init flag to quiet moves:
                    MoveFlags flag = MoveFlags::QuieteMove;

                    // si double pawn push
                    if ( (chessBoard.isApawnAtIndex(fromSquare)) && (std::abs(fromSquare - toSquare) == 2))
                    {
                        DEBUG_PRINT("Flags : double paw push");
                        flag = MoveFlags::DoublePawnPush;
                    }
                    // sinon si une capture
                    else if (chessBoard.getValueFromIndex(toSquare) != EPieceCode::epc_empty)
                    {
                        flag = MoveFlags::Captures;
                        // promo?
                        if (promotion_type != static_cast<size_t>(m8db::PieceType::NONE))
                        {
                            // oui
                            DEBUG_PRINT("Flags : promotion + capture");
                            switch (promotion_type)
                            {
                            case static_cast<size_t>(m8db::PieceType::QUEEN):
                                flag = MoveFlags::QueenPromotion;
                                break;
                            case static_cast<size_t>(m8db::PieceType::ROOK):
                                flag = MoveFlags::RookPromotion;
                                break;
                            case static_cast<size_t>(m8db::PieceType::BISHOP):
                                flag = MoveFlags::BishopPromotion;
                                break;
                            case static_cast<size_t>(m8db::PieceType::KNIGHT):
                                flag = MoveFlags::KnightPromotion;
                                break;
                            default:
                                std::cout << "Warning: no promotion found." << std::endl;
                                break;
                            }
                        }
                        else
                        {
                            // non 
                            DEBUG_PRINT("Flags : capture");
                            
                        }
                    }
                    //sinon si promotion seulement
                    else if (promotion_type != static_cast<size_t>(m8db::PieceType::NONE))
                    {
                        DEBUG_PRINT("Flags : promotion + capture");
                        switch (promotion_type)
                        {
                        case static_cast<size_t>(m8db::PieceType::QUEEN):
                            flag = MoveFlags::QueenPromotion;
                            break;
                        case static_cast<size_t>(m8db::PieceType::ROOK):
                            flag = MoveFlags::RookPromotion;
                            break;
                        case static_cast<size_t>(m8db::PieceType::BISHOP):
                            flag = MoveFlags::BishopPromotion;
                            break;
                        case static_cast<size_t>(m8db::PieceType::KNIGHT):
                            flag = MoveFlags::KnightPromotion;
                            break;
                        default:
                            std::cout << "Warning: no promotion found." << std::endl;
                            break;
                            DEBUG_PRINT("Flags : capture");
                            flag = MoveFlags::Captures;
                        }
                    }
                    //sinon si kingCastle :
                    else if( ( chessBoard.isAkingAtIndex(fromSquare) ) && (std::abs(fromSquare - toSquare) == 2) ){
                        if(toSquare > fromSquare){
                            flag = MoveFlags::KingCastle;
                            DEBUG_PRINT("Flags : king castle");
                        }
                        else{
                            flag = MoveFlags::QueenCastle;
                            DEBUG_PRINT("Flags : queen castle");
                        }
                    }
                    else{
                        DEBUG_PRINT("Flags : quiet move");
                    }

                        CMove compact16bitsMove = CMove(move->from(), move->to(), static_cast<uint8_t>(flag));

                    // Todo: demander à un rule manager si le coup est valable
                    // si oui, appliquer (makeMove)
                    // si non, demander à rejouer le coup n fois
                    // lever une exception, si au dela de n
                    chessBoard.makeMove(compact16bitsMove);
                }
            }

            // ProcessGame(game, indent + "  ");
        }

        std::cout << indent << "</games>" << std::endl;
    }

    void Game::ProcessTags(const m8db::PgnTags &tags, const std::string indent)
    {
        std::cout << indent << "<tags>" << std::endl;

        for (auto tag : tags)
        {
            std::cout << indent << "  " << "<tag name=\"" << tag.first << "\" value=\"" << tag.second << "\" />" << std::endl;
        }

        std::cout << indent << "</tags>" << std::endl;
    }

    void Game::ProcessMove(const m8db::PgnMove &move, const std::string indent)
    {
        //   std::cout <<indent <<"<move from=\"" <<static_cast<unsigned>(move.from()) <<"\" to=\"" <<static_cast<unsigned>(move.to()) <<"\"";
        std::cout << indent << "<move from=\"" << static_cast<unsigned>(move.from()) << "\" to=\"" << static_cast<unsigned>(move.to()) << "\"";

        if (move.promotion_piece_type() != m8db::PieceType::NONE)
        {
            std::cout << " promote_to=\"";
            switch (move.promotion_piece_type())
            {
            case m8db::PieceType::QUEEN:
                std::cout << 'Q';
                break;

            case m8db::PieceType::ROOK:
                std::cout << 'R';
                break;

            case m8db::PieceType::KNIGHT:
                std::cout << 'K';
                break;

            case m8db::PieceType::BISHOP:
                std::cout << 'B';
                break;

            case m8db::PieceType::PAWN:
            case m8db::PieceType::KING:
            case m8db::PieceType::NONE:
                break;
            }
            std::cout << "\"";
        }

        std::cout << " />" << std::endl;

        CMove compact16bitsMove = CMove(move.from(), move.to(), 0);
        chessBoard.makeMove(compact16bitsMove);
    }

    void Game::ProcessComment(const m8db::PgnComment &comment, const std::string indent)
    {
        std::cout << indent << "<comment>" << comment.comment() << "</comment>" << std::endl;
    }

    void Game::ProcessNag(const m8db::PgnNag &nag, const std::string indent)
    {
        std::cout << indent << "<nag value=\"" << static_cast<unsigned int>(nag.nag()) << "\" />" << std::endl;
    }

    void Game::ProcessVariation(const m8db::PgnVariation *variation, const std::string &tagName, const std::string &indent)
    {
        std::cout << indent << "<" << tagName << ">" << std::endl;

        for (auto item : *variation)
        {
            m8db::PgnMove *move = dynamic_cast<m8db::PgnMove *>(item);
            if (move)
            {
                ProcessMove(*move, indent + "  "); // output the move
            }
            else
            {
                m8db::PgnComment *comment = dynamic_cast<m8db::PgnComment *>(item);
                if (comment)
                {
                    ProcessComment(*comment, indent + "  "); // output the comment
                }
                else
                {
                    m8db::PgnNag *nag = dynamic_cast<m8db::PgnNag *>(item);
                    if (nag)
                    {
                        ProcessNag(*nag, indent);
                    }
                    else
                    {
                        m8db::PgnVariation *subVariation = dynamic_cast<m8db::PgnVariation *>(item);
                        if (subVariation)
                        {
                            ProcessVariation(subVariation, "variation", indent + "  "); // Recursive call
                        }
                        else
                        {
                            // This block should never be reached.
                        }
                    }
                }
            }
        }

        std::cout << indent << "</" << tagName << ">" << std::endl;
    }

    void Game::ProcessGame(const m8db::PgnGame &game, const std::string &indent)
    {
        std::cout << indent << "<game>" << std::endl;
        ProcessTags(game.tags(), indent + "  ");
        ProcessVariation(static_cast<const m8db::PgnVariation *>(&game), "movetext", indent + "  ");
        std::cout << indent << "</game>" << std::endl;
    }

} // end of namespace chess