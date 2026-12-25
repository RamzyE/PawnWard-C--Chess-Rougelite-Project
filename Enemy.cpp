#include "Enemy.hpp"
#include <algorithm>
#include <functional>
#include <queue>
#include <tuple>

Enemy::Enemy(int mistakeChance, Piece::PieceColors color) : mistakeChance(mistakeChance), color(color) {}

int Enemy::pieceValue(const Piece &piece) {
  switch (piece.getPieceType()) {
  case Piece::PieceTypes::PAWN:
    return 2; // Moves like a King here, so worth more than a chess pawn
  case Piece::PieceTypes::KNIGHT:
  case Piece::PieceTypes::BISHOP:
    return 3;
  case Piece::PieceTypes::ROOK:
    return 5;
  case Piece::PieceTypes::QUEEN:
    return 9;
  case Piece::PieceTypes::KING:
    return 100;
  }
  return 0;
}

int Enemy::pathCost(Board &board, Piece *piece, const Piece &king,
                    const std::vector<Perk *> &playerPerks, bool avoidDanger) const {
  const int size = board.getBoardSize();
  const int unreachable = 20;

  // Guess of the moves left. It must never be too high, or A* can miss the best path.
  auto heuristic = [&](int row, int col) {
    const int dr = std::abs(row - king.getRow());
    const int dc = std::abs(col - king.getCol());
    if (dr == 0 && dc == 0)
      return 0;
    switch (piece->getPieceType()) {
    case Piece::PieceTypes::PAWN:
    case Piece::PieceTypes::KING:
      return std::max(dr, dc);
    case Piece::PieceTypes::KNIGHT:
      return std::max({(dr + 1) / 2, (dc + 1) / 2, (dr + dc + 2) / 3});
    default:
      return 1;
    }
  };

  using Node = std::tuple<int, int, int, int>; // estimate, cost so far, row, col
  std::priority_queue<Node, std::vector<Node>, std::greater<Node>> open;
  std::vector<int> best(size * size, unreachable);

  best[piece->getRow() * size + piece->getCol()] = 0;
  open.push({heuristic(piece->getRow(), piece->getCol()), 0, piece->getRow(), piece->getCol()});

  while (!open.empty()) {
    const auto [estimate, cost, row, col] = open.top();
    open.pop();
    if (row == king.getRow() && col == king.getCol())
      return cost;
    if (cost > best[row * size + col])
      continue; // Already found a cheaper way here

    // Stand the piece on this square and see where it can go next
    board.tryMove(row, col, piece, [&] {
      for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
          if (!board.canMove(r, c, piece))
            continue;

          int next = cost + 1;
          // Squares you can attack cost extra, so it flanks around them
          if (avoidDanger && (r != king.getRow() || c != king.getCol()) &&
              board.tryMove(r, c, piece, [&] { return board.isThreatened(piece, playerPerks); }))
            next += 2;

          if (next < best[r * size + c]) {
            best[r * size + c] = next;
            open.push({next + heuristic(r, c), next, r, c});
          }
        }
      }
      return 0;
    });
  }
  return unreachable;
}

std::vector<Enemy::Move> Enemy::getMoves(Board &board) const {
  std::vector<Move> moves;
  for (Piece *piece : board.getPieces(color)) {
    for (int r = 0; r < board.getBoardSize(); ++r) {
      for (int c = 0; c < board.getBoardSize(); ++c) {
        if (board.canMove(r, c, piece))
          moves.push_back({piece, r, c});
      }
    }
  }
  return moves;
}

int Enemy::scoreMove(Board &board, const Move &move, const std::vector<Perk *> &playerPerks) const {
  const auto playerColor = color == Piece::PieceColors::BLACK ? Piece::PieceColors::WHITE : Piece::PieceColors::BLACK;

  // Taking the player's King wins the round, so nothing beats it
  const Piece *target = board.getPieceAt(move.row, move.col);
  if (target && target->getPieceType() == Piece::PieceTypes::KING)
    return 1000000;

  int score = target ? 100 * pieceValue(*target) : 0;

  // What is the most valuable piece the player could take after this move?
  // After 3 quiet turns the fear of losing a piece fades, down to nothing.
  // The King never gets bolder.
  const int fear = std::max(0, 90 - 15 * std::max(0, quietTurns - 3));

  // Follow the A* route to the player's King (the enemy King stays back)
  if (move.piece->getPieceType() != Piece::PieceTypes::KING) {
    for (const Piece *king : board.getPieces(playerColor)) {
      if (king->getPieceType() != Piece::PieceTypes::KING)
        continue;
      const int before = pathCost(board, move.piece, *king, playerPerks, fear > 0);
      const int after = board.tryMove(move.row, move.col, move.piece, [&] {
        return pathCost(board, move.piece, *king, playerPerks, fear > 0);
      });
      score += 20 * (before - after);
    }
  }

  score -= board.tryMove(move.row, move.col, move.piece, [&] {
    int worst = 0;
    for (Piece *own : board.getPieces(color)) {
      if (board.isThreatened(own, playerPerks))
        worst = std::max(worst, (own->getPieceType() == Piece::PieceTypes::KING ? 90 : fear) * pieceValue(*own));
    }
    return worst;
  });

  return score;
}

bool Enemy::takeTurn(Board &board, const std::vector<Perk *> &playerPerks) {
  const std::size_t count = board.getPieces(Piece::PieceColors::WHITE).size() +
                            board.getPieces(Piece::PieceColors::BLACK).size();
  quietTurns = count == lastCount ? quietTurns + 1 : 0;
  lastCount = count;

  const std::vector<Move> moves = getMoves(board);
  if (moves.empty())
    return false;

  std::vector<Move> best;
  if (std::rand() % 100 < mistakeChance) {
    best = moves;
  } else {
    int bestScore = 0;
    for (const Move &move : moves) {
      const int score = scoreMove(board, move, playerPerks);
      if (best.empty() || score > bestScore) {
        best.clear();
        bestScore = score;
      }
      if (score == bestScore)
        best.push_back(move);
    }
  }

  const Move &choice = best[std::rand() % best.size()]; // Random tie-break
  return board.movePiece(choice.row, choice.col, choice.piece);
}
