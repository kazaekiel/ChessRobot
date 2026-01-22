#pragma once
#include <iostream>
#include <sstream>

// Interdire DEBUG + HARD_DEBUG en même temps
#if defined(DEBUG) && defined(HARD_DEBUG)
  #error "Define either DEBUG or HARD_DEBUG (not both)."
#endif

#if defined(HARD_DEBUG)
  #define DEBUG_PRINT(...) \
    do { \
      std::ostringstream oss; \
      oss << __VA_ARGS__; \
      std::cout << __FILE__ << ":" << __LINE__ << " " << oss.str() << '\n'; } while (0)

#elif defined(DEBUG)
  #define DEBUG_PRINT(...) \
    do { \
      std::ostringstream oss; \
      oss << __VA_ARGS__; \
      std::cout << oss.str() << '\n'; } while (0) 

#else
  #define DEBUG_PRINT(msg) do {} while (0)
#endif
