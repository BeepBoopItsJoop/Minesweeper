#include "minesweeper.h"
#include "SDL_Handler.h"

#include <SDL2/SDL.h>
#include <iostream>
#include <vector>
#include <random> // for std::mt19937 and std::uniform_int_distribution
#include <chrono> // for std::chrono

Minesweeper::Minesweeper(size_t tileCountX, size_t tileCountY) : tilesX(tileCountX), tilesY(tileCountY) {
     mineBitBoard.resize(tileCountX * tileCountY);
     generateRandomMines();
     flagBitBoard.resize(tileCountX * tileCountY);
     flagHiddenBitBoard.resize(tileCountX * tileCountY);
     clickedBitBoard.resize(tileCountX * tileCountY);

     offsets = {
          -static_cast<int>(tileCountX), 
          -static_cast<int>(tileCountX) + 1,
          1, 
          static_cast<int>(tileCountX) + 1, 
          static_cast<int>(tileCountX), 
          static_cast<int>(tileCountX) - 1, 
          -1, 
          static_cast<int>(-tileCountX) - 1
     };
}

std::vector<tile> Minesweeper::calculateBoardState() {
     std::vector<tile> board{tilesX * tilesY, tile::unrevealed};

     for(size_t i = 0; i < board.size(); ++i) {
          // Skip if tile was cleared by floodFill already
          if(board[i] == tile::empty) {
               continue;
          }

          bool clicked = clickedBitBoard.at(i);

          if(clicked && mineBitBoard.at(i)) {
               board[i] = tile::mine;
          } else if(flagBitBoard.at(i)) {
               board[i] = tile::flagged;
          } else if(clicked) {
               floodFill(board, i);
          }
     }

     return board;
}

// Recursively clears empty neighbour tiles or tiles surrounded by mines.
void Minesweeper::floodFill(std::vector<tile>& board, size_t tileIndex) {
     if(
     // Bounds check
     tileIndex > tilesX * tilesY
     // Skip if it has been emptied by floodFill already
     || board[tileIndex] == tile::empty
     // Cannot clear flagged tiles
     || flagBitBoard.at(tileIndex) 
     // || board[tileIndex] == tile::flagged
     // Prevents automatically clearing previously flagged tiles
     || flagHiddenBitBoard.at(tileIndex)
     ) 
     {
          return;
     }

     size_t surroundingMineTiles = getSurroundingMines(tileIndex);
     clickedBitBoard.at(tileIndex) = true;
     if(surroundingMineTiles != 0) {
          switch (surroundingMineTiles) {
               case 1:
                    board[tileIndex] = tile::surroundingOne;
                    break;
               case 2:
                    board[tileIndex] = tile::surroundingTwo;
                    break;
               case 3:
                    board[tileIndex] = tile::surroundingThree;
                    break;
               case 4:
                    board[tileIndex] = tile::surroundingFour;
                    break;
               case 5:
                    board[tileIndex] = tile::surroundingFive;
                    break;
               case 6:
                    board[tileIndex] = tile::surroundingSix;
                    break;
               case 7:
                    board[tileIndex] = tile::surroundingSeven;
                    break;
               case 8:
                    board[tileIndex] = tile::surroundingEight;
                    break;
          }
          return;
     } else {
          board[tileIndex] = tile::empty;
     }

     for(size_t i = 0; i < 8; ++i) {
          int neighbourIndex = tileIndex + offsets[i];
          // Bounds check
          if(neighbourIndex < 0 || !areNeighbours(tileIndex, neighbourIndex)) {
               continue;
          }

          floodFill(board, neighbourIndex);
     }
}

bool Minesweeper::playerInputClick(size_t tile) {
     if(!checkValidInput(tile)) {
          return false;
     }

     if(flagBitBoard.at(tile)) {
          return false;
     }

     clickedBitBoard.at(tile) = true;
     flagHiddenBitBoard.at(tile) = false;

     if(mineBitBoard.at(tile)) {
          // TODO: end state
          // isOver = true;
     }
     return true;
}

bool Minesweeper::playerInputFlag(size_t tile) {
     if(!checkValidInput(tile)) {
          return false;
     }

     flagBitBoard.at(tile) = !flagBitBoard.at(tile);
     flagHiddenBitBoard.at(tile) = true;

     return true;
}

// Out of bounds or revealed tiles are skipped
bool Minesweeper::checkValidInput(size_t tile) const {
     if(tile > mineBitBoard.size() || clickedBitBoard.at(tile)) {
          return false;
     } else {
          return true;
     }
}

// Checks if two tiles are neighbours. Also checks board bounds
bool Minesweeper::areNeighbours(size_t index1, size_t index2) const {
     // Check outside board
     if(index1 >= tilesX * tilesY || index2 >= tilesX * tilesY) {
          return false; 
     }

     int row1 = index1 / tilesX;
     int col1 = index1 % tilesX;

     int row2 = index2 / tilesX;
     int col2 = index2 % tilesX;

     // Prevent wrapping since it's a 1D array
     if(absInt(row2 - row1) > 1 || absInt(col2 - col1) > 1) {
          return false;
     }

     int offset = index1 - index2;
     for(size_t i = 0; i < 8; ++i) {
          if(offset == offsets[i]) {
               return true;
          }
     }

     return false;
}

// Count of mines surrounding a tile
size_t Minesweeper::getSurroundingMines(size_t tileIndex) const {
     size_t surroundingMineTiles{};
     for(size_t j = 0; j < 8; ++j) {
          // Out of bounds
          if(tileIndex + offsets[j] < 0) {
               continue;
          }

          // Prevents wrapping
          size_t neighbourIndex = tileIndex + offsets[j];
          if(!areNeighbours(tileIndex, neighbourIndex)) {
               continue;
          }

          // Count surrounding mines using offsets
          if(mineBitBoard.at(neighbourIndex)) {
               surroundingMineTiles++;
          }
     }

     return surroundingMineTiles;
}

void Minesweeper::generateRandomMines() {
     // Random number generator seeded with current system time
     static std::mt19937 mt{static_cast<std::mt19937::result_type>(
          std::chrono::steady_clock::now().time_since_epoch().count()
     )};

     // Turn the random number into a uniform distribution of our board size.
	std::uniform_int_distribution<> tileDistribution{ 0, static_cast<int>(tilesX * tilesY - 1)}; 

	for (size_t i = 0; i < mineCount; ++i)
	{
          
          int randomTile = tileDistribution(mt); 

          // If the random number has already been generated, skip and try again
          if(mineBitBoard.at(randomTile)) {
               i--;
               continue;
          }
		
          mineBitBoard.at(randomTile) = true; 
     }
}
