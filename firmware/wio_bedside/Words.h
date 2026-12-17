#pragma once
// Built-in font. Override with -DBEDSIDE_WORDS_HEADER=\"LocalWords.h\".
#ifdef BEDSIDE_WORDS_HEADER
#include BEDSIDE_WORDS_HEADER
#else
namespace Words {
constexpr char alone[] = "NOBODY";
constexpr char connected[] = "CONNECTED";
constexpr char filtered[] = "FILTERED";
constexpr char count[] = "Watching: %u";
constexpr char privacy[] = "PRIVATE";
constexpr char withheld[] = "Picture withheld";
constexpr char stopped[] = "Stop sent";
}
#endif
