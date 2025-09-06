#include "SDL_Handler.h"
#include "minesweeper.h"

int main(int argc, char* argv[]) {
     SDL_Handler handler{};
     Minesweeper game{};

     handler.Run(&game);
}
