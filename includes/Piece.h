#pragma once
#include <cstdint>
#include <string>
namespace chess {


enum EPieceType : uint8_t
{
   ept_pnil   = 0, // empty
   ept_wpawn  = 1,
   ept_bpawn  = 2,
   ept_knight = 3,
   ept_bishop = 4,
   ept_rook   = 5,
   ept_queen  = 6,
   ept_king   = 7,
};

enum class EPieceCode : uint8_t
{
   epc_empty   = ept_pnil,
   epc_wpawn   = ept_wpawn,
   epc_woff    = ept_bpawn, // may be used as off the board blocker in mailbox
   epc_wknight = ept_knight,
   epc_wbishop = ept_bishop,
   epc_wrook   = ept_rook,
   epc_wqueen  = ept_queen,
   epc_wking   = ept_king,

   epc_blacky  = 8, // color code, may used as off the board blocker in mailbox
   epc_boff    = ept_wpawn  + epc_blacky, // may be used as off the board blocker in mailbox
   epc_bpawn   = ept_bpawn  + epc_blacky,
   epc_bknight = ept_knight + epc_blacky,
   epc_bbishop = ept_bishop + epc_blacky,
   epc_brook   = ept_rook   + epc_blacky,
   epc_bqueen  = ept_queen  + epc_blacky,
   epc_bking   = ept_king   + epc_blacky,
};


namespace symbols {

// Blancs
inline constexpr std::string_view WHITE_PAWN   = u8"\u2659"; // ♙
inline constexpr std::string_view WHITE_KNIGHT = u8"\u2658"; // ♘
inline constexpr std::string_view WHITE_BISHOP = u8"\u2657"; // ♗
inline constexpr std::string_view WHITE_ROOK   = u8"\u2656"; // ♖
inline constexpr std::string_view WHITE_QUEEN  = u8"\u2655"; // ♕
inline constexpr std::string_view WHITE_KING   = u8"\u2654"; // ♔

// Noirs
inline constexpr std::string_view BLACK_PAWN   = u8"\u265F"; // ♟
inline constexpr std::string_view BLACK_KNIGHT = u8"\u265E"; // ♞
inline constexpr std::string_view BLACK_BISHOP = u8"\u265D"; // ♝
inline constexpr std::string_view BLACK_ROOK   = u8"\u265C"; // ♜
inline constexpr std::string_view BLACK_QUEEN  = u8"\u265B"; // ♛
inline constexpr std::string_view BLACK_KING   = u8"\u265A"; // ♚

// Vide
inline constexpr std::string_view EMPTY = ".";

} // namespace symbols

}//end of namespace chess
