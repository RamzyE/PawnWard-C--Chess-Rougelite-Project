
#ifndef Board_hpp
#define Board_hpp
#include "Perk.hpp"
#include "Piece.hpp"
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()
#include <iostream>
#include <string>
#include <vector>

class Board {

  public:
  Board(int size);
  void setBoardSize(const int &size);
  int getBoardSize() const;
  void displayBoard() const;
  bool placePiece(const int &row, const int &col, Piece *piece);
  // Pass the player's perks for player moves. Leave empty for enemy moves.
  // Every piece defeated by the move is added to "defeated".
  bool movePiece(const int &newRow, const int &newCol, Piece *piece,
                 const std::vector<Perk *> &perks = {},
                 std::vector<Piece *> *defeated = nullptr);
  bool canMove(const int &newRow, const int &newCol, Piece *piece,
               const std::vector<Perk *> &perks = {});
  bool isThreatened(Piece *piece, const std::vector<Perk *> &attackerPerks = {});
  std::vector<Piece *> getPieces(Piece::PieceColors color) const;
  Piece *getPieceAt(const int &row, const int &col) const;

  // Tries a move, runs check(), then puts everything back (used by the AI)
  template <typename Check>
  auto tryMove(const int &newRow, const int &newCol, Piece *piece, Check check) {
    const int oldRow = piece->getRow();
    const int oldCol = piece->getCol();
    Piece *target = chessBoard[newRow][newCol];

    chessBoard[oldRow][oldCol] = nullptr;
    chessBoard[newRow][newCol] = piece;
    piece->setPosition(newRow, newCol);

    auto result = check();

    chessBoard[oldRow][oldCol] = piece;
    chessBoard[newRow][newCol] = target;
    piece->setPosition(oldRow, oldCol);
    return result;
  }

  private:
  bool isInBounds(const int &newRow, const int &newCol);
  bool isPathClear(const int &newRow, const int &newCol, Piece *piece);
  bool isCaptureLegal(const int &newRow, const int &newCol, Piece *piece);
  std::vector<std::vector<Piece *>> chessBoard; // The Board Itself
  int boardSize;
};
#endif