#pragma once

#include <bitset>
#include <vector>
#include <array>

enum class tile {
     unrevealed = 0,
     empty,
     flagged,
     mine,
     surroundingOne,
     surroundingTwo,
     surroundingThree,
     surroundingFour,
     surroundingFive,
     surroundingSix,
     surroundingSeven,
     surroundingEight,
};

inline int absInt(int x) { return x < 0 ? -x : x; }

class Minesweeper {
     // friend class SDL_Handler;

     public:
     Minesweeper(size_t tileCountX = 8, size_t tileCountY = 8);
     std::vector<tile> calculateBoardState() ;

std::vector<tile> debugBoardState() {
          std::vector<tile> board{tilesX * tilesY, tile::empty};
          return board;
     }


     // Input
     bool playerInputClick(size_t tile);
     bool playerInputFlag(size_t tile);

     // Accessors
     bool getIsOver() const { return isOver; }
     size_t getTilesX() const { return tilesX; }
     size_t getTilesY() const { return tilesY; }

     
     private:
     bool isOver{};
     std::vector<bool> mineBitBoard{};
     std::vector<bool> clickedBitBoard{};
     std::vector<bool> flagBitBoard{};
     // Tiles that are flagged cannot be revealed. When unflagged, this prevents them from being automatically cleared by floodFill() algorithm.
     std::vector<bool> flagHiddenBitBoard{};

     // Board config
     const size_t tilesX{};
     const size_t tilesY{};
     const size_t mineCount{10};
     void generateRandomMines();

     // Offsets used for determmining neighbour tile locations
     std::array<int, 8> offsets;

     // Main algorithm - clears neighbour empty tiles
     void floodFill(std::vector<tile>& board, size_t tileIndex);

     // Helper functions
     bool checkValidInput(size_t tileIndex) const;
     bool areNeighbours(size_t index1, size_t index2) const;
     size_t getSurroundingMines(size_t tileIndex) const;

};
