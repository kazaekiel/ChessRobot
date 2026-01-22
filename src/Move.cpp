#include "Move.h"
namespace chess {
CMove::CMove(unsigned int from, unsigned int to, unsigned int flags) 
   : 
   //to -> bits 0 à 5
   //from -> bits 6 à 11
   //flags -> bits 11 à 15? 
   m_Move (((flags & 0xf)<<12) | ((from & 0x3f)<<6) | (to & 0x3f))
   {
      
   }
   void CMove::operator=(CMove a) {m_Move = a.m_Move;}

   unsigned int CMove::getTo() const {return m_Move & 0x3f;}
   unsigned int CMove::getFrom() const {return (m_Move >> 6) & 0x3f;}
   unsigned int CMove::getFlags() const {return (m_Move >> 12) & 0x0f;}

   void CMove::setTo(unsigned int to) {m_Move &= ~0x3f; m_Move |= to & 0x3f;}
   void CMove::setFrom(unsigned int from) {m_Move &= ~0xfc0; m_Move |= (from & 0x3f) << 6;}
   

   //bool isCapture() const {return (m_Move & CAPTURE_FLAG) != 0;}
   

   //unsigned int CMove::getButterflyIndex() const {return m_Move & 0x0fff;}
   bool CMove::operator==(CMove a) const {return (m_Move & 0xffff) == (a.m_Move & 0xffff);}
   bool CMove::operator!=(CMove a) const {return (m_Move & 0xffff) != (a.m_Move & 0xffff);}

   unsigned short CMove::asShort() const {return (unsigned short) m_Move;}

}//end of namespace chess