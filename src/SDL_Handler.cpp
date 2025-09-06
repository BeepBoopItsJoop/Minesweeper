#include "SDL_Handler.h"

#include <SDL2/SDL.h>
#include <SDL_image.h>

#include <iostream>
#include <iomanip> // for setw, left, right
#include <vector>

#include "minesweeper.h"

SDL_Handler::SDL_Handler() {
     if (SDL_Init(SDL_INIT_VIDEO) < 0) {
          throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
     }

     window = SDL_CreateWindow("Chess", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_RESIZABLE | SDL_WINDOW_SHOWN);
     if (!window) {
          throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
     }

     renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
     if (!renderer) {
          throw std::runtime_error(std::string("SDL_CreateRenderer failed: ") + SDL_GetError());
     }

     if (IMG_Init(IMG_INIT_PNG) < 0) {
          throw std::runtime_error(std::string("IMG_Init failed: ") + SDL_GetError());
     }

     SDL_Surface* buffer = IMG_Load("assets/minesweeper.png");
     if (!buffer) {
          throw std::runtime_error(std::string("IMG_Load failed: ") + SDL_GetError());
     }
     spritesheet = SDL_CreateTextureFromSurface(renderer, buffer);
     SDL_FreeSurface(buffer);
     buffer = nullptr;

     if (!spritesheet) {
          throw std::runtime_error{std::string{"SDL_CreateTextureFromSurface failed: "} + SDL_GetError()};
     }

     // SDL_SetWindowMinimumSize(window, 400, 400);

     updateWindowSize();
     SDL_RenderClear(renderer);
}

SDL_Handler::~SDL_Handler() {
     SDL_DestroyTexture(spritesheet);

     SDL_DestroyRenderer(renderer);
     SDL_DestroyWindow(window);
     window = NULL;
     renderer = NULL;

     IMG_Quit();
     SDL_Quit();
}

void SDL_Handler::Run(Minesweeper* gameInstance) {
     game = gameInstance;
     while (!game->getIsOver()) {
          SDL_RenderClear(renderer);
          SDL_SetRenderDrawColor(renderer, boardColor.r, boardColor.g, boardColor.b, boardColor.a);

          // Draw Border
          SDL_Rect borderTopRect{offsetX-borderOffset, offsetY-borderOffset, boardSize+(borderOffset*2), borderOffset};
          SDL_Rect borderBotRect{offsetX-borderOffset, offsetY+boardSize, boardSize+(borderOffset*2), borderOffset};

          SDL_Rect borderLeftRect{offsetX-borderOffset, offsetY, borderOffset, boardSize};
          SDL_Rect borderRightRect{offsetX, offsetY, boardSize, 700};

          SDL_RenderCopy(renderer, spritesheet, &spriteBoardBorderTop, &borderTopRect);
          SDL_RenderCopy(renderer, spritesheet, &spriteBoardBorderBot, &borderBotRect);
          SDL_RenderCopy(renderer, spritesheet, &spriteBoardBorderLeft, &borderLeftRect);

          // Tiles
          std::vector<tile> stateArr = game->calculateBoardState();
          // game->debugBoardState();
          int tileSize = boardSize / game->getTilesX();
          for (int i = 0; i < game->getTilesY(); i++) {
               for (int j = 0; j < game->getTilesX(); j++) {
                    SDL_Rect tileRectCurr = {
                        offsetX + j * tileSize,
                        offsetY + i * tileSize,
                        tileSize,
                        tileSize};

                    const SDL_Rect* tileRectCurrSprite;
                    switch (stateArr[i * game->getTilesX() + j]) {
                         case tile::unrevealed:
                              tileRectCurrSprite = &spriteUnrevealed;
                              break;
                         case tile::empty:
                              continue;
                         case tile::flagged:
                              SDL_RenderCopy(renderer, spritesheet, &spriteUnrevealed, &tileRectCurr);
                              tileRectCurrSprite = &spriteFlag;
                              break;
                         case tile::mine:
                              tileRectCurrSprite = &spriteMine;
                              break;
                         case tile::surroundingOne:
                              tileRectCurrSprite = &spriteSurroundingOne;
                              break;
                         case tile::surroundingTwo:
                              tileRectCurrSprite = &spriteSurroundingTwo;
                              break;
                         case tile::surroundingThree:
                              tileRectCurrSprite = &spriteSurroundingThree;
                              break;
                         case tile::surroundingFour:
                              tileRectCurrSprite = &spriteSurroundingFour;
                              break;
                         case tile::surroundingFive:
                              tileRectCurrSprite = &spriteSurroundingFive;
                              break;
                         case tile::surroundingSix:
                              tileRectCurrSprite = &spriteSurroundingSix;
                              break;
                         case tile::surroundingSeven:
                              tileRectCurrSprite = &spriteSurroundingSeven;
                              break;
                         case tile::surroundingEight:
                              tileRectCurrSprite = &spriteSurroundingEight;
                              break;
                    }

                    SDL_RenderCopy(renderer, spritesheet, tileRectCurrSprite, &tileRectCurr);
               }
          }

          while (SDL_PollEvent(&event) != 0) {
               switch (event.type) {
                    case SDL_QUIT:
                         return;
                    case SDL_KEYDOWN:
                         if (event.key.keysym.sym == SDLK_q) {
                              return;
                         }
                         break;
                    case SDL_MOUSEBUTTONDOWN: {
                         int tileIndex = getTile(event.button.x, event.button.y);
                         if (tileIndex < 0 || tileIndex > (game->getTilesX() * game->getTilesY() - 1)) {
                              break;
                         }
                         // std::cout << std::left << std::setw(10) << "X pos"
                         //           << std::setw(10) << "Y pos"
                         //           << std::setw(15) << "Clicked tile" << '\n';

                         // std::cout << std::left << std::setw(10) << event.button.x
                         //           << std::setw(10) << event.button.y
                         //           << std::setw(15) << tileIndex << std::endl;

                         if(event.button.button == SDL_BUTTON_LEFT) {
                              game->playerInputClick(static_cast<size_t>(tileIndex));
                         } else if(event.button.button == SDL_BUTTON_RIGHT) {
                              game->playerInputFlag(static_cast<size_t>(tileIndex));
                         }

                         break;
                    }
                    case SDL_WINDOWEVENT:
                         if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
                              updateWindowSize();
                              // std::cout << windowWidth << ", " << windowHeight << std::endl;
                              // std::cout << offsetX * 2 + boardSize << " is equal to " << windowWidth << std::endl;
                         }
                         break;
               }
          }

          SDL_RenderPresent(renderer);
     }
}

void SDL_Handler::updateWindowSize() {
     SDL_GetWindowSize(window, &windowWidth, &windowHeight);
     boardSize = (windowWidth < windowHeight) ? windowWidth : windowHeight;
     boardSize -= borderOffset * 2;
     offsetX = ((windowWidth - boardSize) / 2);
     offsetY = ((windowHeight - boardSize) / 2);
}

int SDL_Handler::getTile(int x, int y) {
     if(!isInsideBoard(x, y)) {
          return -1;
     }

     int tileSize = boardSize / game->getTilesX();
     x -= offsetX;
     y -= offsetY;

     int col = x / tileSize;
     int row = y / tileSize;

     return row * game->getTilesX() + col;
}

bool SDL_Handler::isInsideBoard(int x, int y) {
     return (x > offsetX && x < offsetX + boardSize
          && y > offsetY && y < offsetY + boardSize);
}
