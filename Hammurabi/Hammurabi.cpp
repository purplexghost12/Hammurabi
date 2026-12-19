#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <cstring>

#include "Game.h"

namespace {

    void configureConsoleEncoding() {
#ifdef _WIN32
        const unsigned int codePage = (std::strlen("А") == 2) ? CP_UTF8 : 1251u;
        SetConsoleOutputCP(codePage);
        SetConsoleCP(codePage);
#endif
    }

} // namespace

int main() {
    configureConsoleEncoding();

    hammurabi::HammurabiGame game;
    game.run();

    return 0;
}
