#pragma once

#include <SDL2/SDL.h>
#include "minesweeper.h"

#include <unordered_map>
#include <string_view>
#include <string_view> // pair

struct Color{
    int r;
    int g;
    int b;
    int a;
};

class SDL_Handler {
public:
     SDL_Handler();
     ~SDL_Handler();

     void Run(Minesweeper* gameInstance);


private:
     Minesweeper* game;

     SDL_Event event;

     SDL_Window* window;
     SDL_Renderer* renderer;
     
     SDL_Texture* spritesheet;
     
     // Starting pixel positions for every sprite in spritesheet
     static constexpr int len{64/4};
     static constexpr SDL_Rect spriteMine = { 0 * len, 0 * len, len, len};
     static constexpr SDL_Rect spriteMineExploded = { 1 * len, 0 * len, len, len};
     static constexpr SDL_Rect spriteFlag = { 2 * len, 0 * len, len, len};
     static constexpr SDL_Rect spriteExplosion = { 3 * len, 0 * len, len, len};

     static constexpr SDL_Rect spriteSurroundingOne = { 0 * len, 1 * len, len, len};
     static constexpr SDL_Rect spriteSurroundingTwo = { 1 * len, 1 * len, len, len};
     static constexpr SDL_Rect spriteSurroundingThree = { 2 * len, 1 * len, len, len};
     static constexpr SDL_Rect spriteSurroundingFour = { 3 * len, 1 * len, len, len};

     static constexpr SDL_Rect spriteSurroundingFive = { 0 * len, 2 * len, len, len};
     static constexpr SDL_Rect spriteSurroundingSix = { 1 * len, 2 * len, len, len};
     static constexpr SDL_Rect spriteSurroundingSeven = { 2 * len, 2 * len, len, len};
     static constexpr SDL_Rect spriteSurroundingEight = { 3 * len, 2 * len, len, len};

     static constexpr SDL_Rect spriteEmpty = { 0 * len, 3 * len, len, len};
     static constexpr SDL_Rect spriteUnrevealed = { 2 * len, 3 * len, len, len};

     // static constexpr SDL_Rect spriteBoardBorder = { 3 * len, 3 * len, len, len};
     static constexpr SDL_Rect spriteBoardBorderTop = { 3 * len, 3 * len, len, len/5 };
     static constexpr SDL_Rect spriteBoardBorderBot = { 3 * len, 4 * len - len/5, len, len/5 };
     static constexpr SDL_Rect spriteBoardBorderLeft = { 3 * len, 3 * len + len/5, len/5, len - 2*(len/5) };

     // Given a mouse click coordinate, Calculates index of clicked tile. Returns -1 if outside of board
     int getTile(int x, int y);
     bool isInsideBoard(int x, int y);

     // Maintans invariant every resize event
     void updateWindowSize();
     int windowWidth{1280};
     int windowHeight{720};

     int boardSize{720 - 15 * 2};

     int offsetX = ((1280 - 720) / 2);
     int offsetY = ((720 - 720) / 2);

     int const borderOffset = 15;

     Color boardColor = {53, 33, 28, 0};
};

