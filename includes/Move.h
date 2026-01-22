#pragma once
#include <cstdint>
namespace chess {


enum class MoveFlags : uint8_t{
    QuieteMove=0,
    DoublePawnPush=1,
    KingCastle=2,
    QueenCastle=3,
    Captures=4,
    EpCapture=5,
    KnightPromotion=8,
    BishopPromotion=9,
    RookPromotion=10,
    QueenPromotion=11,
    KnightPromoCapture=12,
    BishopPromoCapture=13,
    RookPromoCapture=14,
    QueenePromoCapture=15
};

class CMove {

    public:
   CMove(unsigned int from, unsigned int to, unsigned int flags);
   void operator=(CMove a);

   unsigned int getTo() const;
   unsigned int getFrom() const;
   unsigned int getFlags() const;

   void setTo(unsigned int to);
   void setFrom(unsigned int from); 
   

   //bool isCapture() const;
   

   //unsigned int getButterflyIndex() const;
   bool operator==(CMove a) const;
   bool operator!=(CMove a) const;

   unsigned short asShort() const;

   protected:
   unsigned int m_Move; // or short or template type
};


}//end of namespace chess