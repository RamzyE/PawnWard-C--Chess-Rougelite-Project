#ifndef Enemy_hpp
#define Enemy_hpp
#include "Board.hpp"

class Enemy {
  public:
  // mistakeChance: percent of turns where the enemy just moves randomly
  explicit Enemy(int mistakeChance = 0, Piece::PieceColors color = Piece::PieceColors::BLACK);

  // Makes one move. Returns false if the enemy has no legal move.
  bool takeTurn(Board &board, const std::vector<Perk *> &playerPerks = {});

  private:
  struct Move {
    Piece *piece;
    int row, col;
  };

  std::vector<Move> getMoves(Board &board) const;
  int scoreMove(Board &board, const Move &move, const std::vector<Perk *> &playerPerks) const;
  // A*: cost for "piece" to get from its square to the King's square
  int pathCost(Board &board, Piece *piece, const Piece &king,
               const std::vector<Perk *> &playerPerks, bool avoidDanger) const;
  static int pieceValue(const Piece &piece);

  int mistakeChance;
  int quietTurns = 0; // Turns since any piece was captured
  std::size_t lastCount = 0;
  Piece::PieceColors color;
};
#endif
