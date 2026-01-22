#include "Board.h"
#include "Debug.h"
#include "Fonctions.h"
#include <array>
#include <iostream>
#include <regex>
#include <cstdlib>
#include <cmath>

using namespace std;

namespace chess
{

    Board::Board()
        : board{{EPieceCode::epc_wrook, EPieceCode::epc_wknight, EPieceCode::epc_wbishop, EPieceCode::epc_wqueen, EPieceCode::epc_wking, EPieceCode::epc_wbishop, EPieceCode::epc_wknight, EPieceCode::epc_wrook,
                 EPieceCode::epc_wpawn, EPieceCode::epc_wpawn, EPieceCode::epc_wpawn, EPieceCode::epc_wpawn, EPieceCode::epc_wpawn, EPieceCode::epc_wpawn, EPieceCode::epc_wpawn, EPieceCode::epc_wpawn,
                 EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty,
                 EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty,
                 EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty,
                 EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty, EPieceCode::epc_empty,
                 EPieceCode::epc_bpawn, EPieceCode::epc_bpawn, EPieceCode::epc_bpawn, EPieceCode::epc_bpawn, EPieceCode::epc_bpawn, EPieceCode::epc_bpawn, EPieceCode::epc_bpawn, EPieceCode::epc_bpawn,
                 EPieceCode::epc_brook, EPieceCode::epc_bknight, EPieceCode::epc_bbishop, EPieceCode::epc_bqueen, EPieceCode::epc_bking, EPieceCode::epc_bbishop, EPieceCode::epc_bknight, EPieceCode::epc_brook}}
    {
    }

    Board::~Board() {}
    void Board::makeMove(CMove &move)
    {
        cout << "Making move from " << move.getFrom() << " to " << move.getTo() << endl;
        // mis à jour du board
        MoveFlags flag = static_cast<MoveFlags>(move.getFlags());
        uint8_t from = move.getFrom();
        uint8_t to = move.getTo();

        EPieceCode pieceToMove = board[from];        

        //gestion des coups spéciaux (ep capture, King or Queen castle, promotion)
        switch (flag)
        {
        case MoveFlags::EpCapture :
            std::cout << "En passant capture -> non géré (todo)" << std::endl;
            //todo: supprimer la pièce capturée du board 
            break;
        
        case MoveFlags::KingCastle :
        case MoveFlags::QueenCastle :
            switch (pieceToMove)
            {
                case EPieceCode::epc_wking:
                    board[5] = board[7];
                    board[6] = board[4];
                    board[4] = EPieceCode::epc_empty;
                    board[7] = EPieceCode::epc_empty;
                    break;

                case EPieceCode::epc_bking:
                    board[61] = board[63];
                    board[62] = board[60];
                    board[60] = EPieceCode::epc_empty;
                    board[63] = EPieceCode::epc_empty;
                    break;

                default:
                    break;
            }
            break;
        
        default:
            board[to] = board[from];
            board[from] = EPieceCode::epc_empty;
        }
        
        //updateBoard(move);



        cout << "TODO: maj le FAN" << endl;
        displayBoard(true);
    }

    std::array<unsigned int, 3> Board::encodingLANmove(std::string &move)
    {
        unsigned int from, to, flags;

        const std::regex lanRegex(
            R"(^([NBRQK])?([a-h][1-8])([\-x])([a-h][1-8])([NBRQ])?$)");
        std::smatch match;
        if (!std::regex_match(move, match, lanRegex))
        {
            std::cout << "Invalid LAN move\n";
            // TODO : try catch ?
            return {0, 0, 0};
        }

        // Groupes
        // match[1] : pièce (optionnel)
        // match[2] : from (ex: d2)
        // match[3] : '-' ou 'x'
        // match[4] : to (ex: d4)
        // match[5] : promotion (optionnel)

        bool isPawn = match[1].str().empty();
        bool isCapture = match[3] == "x";
        bool isPromotion = match[5].matched;

        std::string fromStr = match[2];
        std::string toStr = match[4];

        from = squareFromString(fromStr);
        to = squareFromString(toStr);

        if ((to - from == 16) or (to - from == -16))
        {
            flags = static_cast<unsigned int>(MoveFlags::DoublePawnPush);
        }
        else if (isCapture and !isPromotion)
        {
            flags = static_cast<unsigned int>(MoveFlags::Captures);
        }
        else if (isCapture and isPromotion)
        {
            flags = getFlagsPromoCaptureCode(*(match[5].str().c_str()));
        }
        else if (!isCapture and isPromotion)
        {
            flags = getFlagsPromotionCode(*(match[5].str().c_str()));
        }
        else
        {
            flags = static_cast<unsigned int>(MoveFlags::QuieteMove);
        }

        // Gestion des flags

        return {from, to, flags};
    }

    unsigned int Board::getFlagsPromotionCode(char promotedTo)
    {
        unsigned int code = 0;
        switch (promotedTo)
        {
        case 'N':
            code = static_cast<unsigned int>(MoveFlags::KnightPromotion);
            break;
        case 'B':
            code = static_cast<unsigned int>(MoveFlags::BishopPromotion);
            break;
        case 'R':
            code = static_cast<unsigned int>(MoveFlags::RookPromotion);
            break;
        case 'Q':
            code = static_cast<unsigned int>(MoveFlags::QueenPromotion);
            break;
        default:
            cout << "Warning: no promotion found." << endl;
            break;
        }
        return code;
    }

    unsigned int Board::getFlagsPromoCaptureCode(char promotedTo)
    {
        unsigned int code = 0;
        switch (promotedTo)
        {
        case 'N':
            code = static_cast<unsigned int>(MoveFlags::KnightPromoCapture);
            break;
        case 'B':
            code = static_cast<unsigned int>(MoveFlags::BishopPromoCapture);
            break;
        case 'R':
            code = static_cast<unsigned int>(MoveFlags::RookPromoCapture);
            break;
        case 'Q':
            code = static_cast<unsigned int>(MoveFlags::QueenePromoCapture);
            break;
        default:
            cout << "Warning: no promotion found." << endl;
            break;
        }
        return code;
    }

    bool Board::isApawnAtIndex(uint8_t index){
        return (
            (board[index] == EPieceCode::epc_wpawn)
                ||
            (board[index] == EPieceCode::epc_bpawn)
        );
    }

    bool Board::isAkingAtIndex(uint8_t index)
    {
        return (
            (board[index] == EPieceCode::epc_wking)
                ||
            (board[index] == EPieceCode::epc_bking)
        );
    }

    EPieceCode Board::getValueFromIndex(uint8_t index)
    {
        return board[index];
    }

    void Board::updateBoard(CMove &move)
    {
        EPieceCode piece = board[move.getFrom()];
        if ((piece == EPieceCode::epc_bking or piece == EPieceCode::epc_wking) and (std::abs(static_cast<int>(move.getFrom()) - static_cast<int>(move.getTo())) == 2))
        {
            switch (piece)
            {
            case EPieceCode::epc_wking:
                board[5] = board[7];
                board[6] = board[4];
                board[4] = EPieceCode::epc_empty;
                board[7] = EPieceCode::epc_empty;
                break;

            case EPieceCode::epc_bking:
                board[61] = board[63];
                board[62] = board[60];
                board[60] = EPieceCode::epc_empty;
                board[63] = EPieceCode::epc_empty;
                break;

            default:
                break;
            }
        }
        else
        {
            board[move.getTo()] = board[move.getFrom()];
            board[move.getFrom()] = EPieceCode::epc_empty;
        }
    }

    void Board::displayBoard(bool withSymbol)
    {
        if (withSymbol)
        {
            // for (int i = board.size() - 1; i >= 0; i--)
            // {
            //     cout << getSymbol(board[i]) << " ";
            //     if (i % 8 == 0){
            //         cout << (i/8)+1;
            //         cout << "\n";
            //     }

            // }

            for (auto &rank : {7, 6, 5, 4, 3, 2, 1, 0})
            {
                for (auto &file : {0, 1, 2, 3, 4, 5, 6, 7})
                {
                    cout << getSymbol(board[rank * 8 + file]) << " ";
                }
                cout << (rank + 1) << "\n";
            }
        }
        else
        {
            for (auto &rank : {7, 6, 5, 4, 3, 2, 1, 0})
            {
                for (auto &file : {0, 1, 2, 3, 4, 5, 6, 7})
                {
                    cout << static_cast<int>(board[rank * 8 + file]) << " ";
                }
                cout << (rank + 1) << "\n";
            }
        }
        cout << "a b c d e f g h" << endl;
    }

    std::string Board::getSymbol(EPieceCode pc)
    {
        std::string symbol = "null";
        switch (pc)
        {
        case EPieceCode::epc_empty:
            symbol = symbols::EMPTY;
            break;
        case EPieceCode::epc_wpawn:
            symbol = symbols::WHITE_PAWN;
            break;
        case EPieceCode::epc_wrook:
            symbol = symbols::WHITE_ROOK;
            break;
        case EPieceCode::epc_wknight:
            symbol = symbols::WHITE_KNIGHT;
            break;
        case EPieceCode::epc_wbishop:
            symbol = symbols::WHITE_BISHOP;
            break;
        case EPieceCode::epc_wking:
            symbol = symbols::WHITE_KING;
            break;
        case EPieceCode::epc_wqueen:
            symbol = symbols::WHITE_QUEEN;
            break;
        case EPieceCode::epc_bpawn:
            symbol = symbols::BLACK_PAWN;
            break;
        case EPieceCode::epc_brook:
            symbol = symbols::BLACK_ROOK;
            break;
        case EPieceCode::epc_bknight:
            symbol = symbols::BLACK_KNIGHT;
            break;
        case EPieceCode::epc_bbishop:
            symbol = symbols::BLACK_BISHOP;
            break;
        case EPieceCode::epc_bking:
            symbol = symbols::BLACK_KING;
            break;
        case EPieceCode::epc_bqueen:
            symbol = symbols::BLACK_QUEEN;
            break;

        default:
            break;
        }
        return symbol;
    }

} // end of namespace chess