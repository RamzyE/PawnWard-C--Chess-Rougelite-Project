#include "Board.hpp"

Board::Board(int size) : boardSize(size) {
  chessBoard.resize(boardSize, std::vector<Piece *>(boardSize, nullptr));
}

void Board::setBoardSize(const int &size) {
  boardSize = size;
}

int Board::getBoardSize() const {
  return boardSize;
}

bool Board::isInBounds(const int &newRow, const int &newCol) {
  return newRow >= 0 && newRow < boardSize && newCol >= 0 && newCol < boardSize;
}

bool Board::placePiece(const int &row, const int &col, Piece *piece) {
  if (!piece || !isInBounds(row, col)) {
    return false;
  }

  if (chessBoard[row][col] != nullptr) {
    return false;
  }

  chessBoard[row][col] = piece;
  piece->setPosition(row, col);
  return true;
}

bool Board::isPathClear(const int &newRow, const int &newCol, Piece *piece) {
  if (piece->getPieceType() == Piece::PieceTypes::KNIGHT) {
    return true;
  }

  int startRow = piece->getRow();
  int startCol = piece->getCol();

  int rowStep = (newRow > startRow) - (newRow < startRow);
  int colStep = (newCol > startCol) - (newCol < startCol);

  int r = startRow + rowStep;
  int c = startCol + colStep;

  while (r != newRow || c != newCol) {
    if (chessBoard[r][c] != nullptr)
      return false;
    r += rowStep;
    c += colStep;
  }

  return true;
}

bool Board::isCaptureLegal(const int &newRow, const int &newCol, Piece *piece) {
  Piece *target = chessBoard[newRow][newCol];
  if (!target) {
    return true;
  }

  return target->getPieceColor() != piece->getPieceColor();
}

bool Board::canMove(const int &newRow, const int &newCol, Piece *piece,
                    const std::vector<Perk *> &perks) {
  if (!piece || !isInBounds(newRow, newCol))
    return false;

  int oldRow = piece->getRow();
  int oldCol = piece->getCol();

  // Ensure the piece is actually on the board
  if (!isInBounds(oldRow, oldCol) || chessBoard[oldRow][oldCol] != piece)
    return false;

  if (newRow == oldRow && newCol == oldCol)
    return false;

  bool valid = piece->isValidMove(newRow, newCol);
  for (const Perk *perk : perks) {
    valid = valid || perk->allowsMove(*piece, newRow, newCol);
  }

  return valid && isPathClear(newRow, newCol, piece) && isCaptureLegal(newRow, newCol, piece);
}

bool Board::movePiece(const int &newRow, const int &newCol, Piece *piece,
                      const std::vector<Perk *> &perks, std::vector<Piece *> *defeated) {
  if (!canMove(newRow, newCol, piece, perks))
    return false;

  auto defeat = [&](int r, int c) {
    Piece *victim = chessBoard[r][c];
    victim->defeatPiece();
    chessBoard[r][c] = nullptr;
    if (defeated)
      defeated->push_back(victim);
  };

  const bool captured = chessBoard[newRow][newCol] != nullptr;
  if (captured)
    defeat(newRow, newCol);

  chessBoard[piece->getRow()][piece->getCol()] = nullptr;
  chessBoard[newRow][newCol] = piece;
  piece->setPosition(newRow, newCol);

  // Splash perks only trigger on a capture, and never hit your own pieces
  if (captured) {
    for (const Perk *perk : perks) {
      for (const auto &[dr, dc] : perk->splashOffsets(*piece)) {
        const int r = newRow + dr;
        const int c = newCol + dc;
        if (isInBounds(r, c) && chessBoard[r][c] &&
            chessBoard[r][c]->getPieceColor() != piece->getPieceColor()) {
          defeat(r, c);
        }
      }
    }
  }

  return true;
}

bool Board::isThreatened(Piece *piece, const std::vector<Perk *> &attackerPerks) {
  for (const auto &row : chessBoard) {
    for (Piece *other : row) {
      if (other && other->getPieceColor() != piece->getPieceColor() &&
          canMove(piece->getRow(), piece->getCol(), other, attackerPerks)) {
        return true;
      }
    }
  }
  return false;
}

std::vector<Piece *> Board::getPieces(Piece::PieceColors color) const {
  std::vector<Piece *> pieces;
  for (const auto &row : chessBoard) {
    for (Piece *piece : row) {
      if (piece && piece->getPieceColor() == color)
        pieces.push_back(piece);
    }
  }
  return pieces;
}

Piece *Board::getPieceAt(const int &row, const int &col) const {
  if (row < 0 || row >= boardSize || col < 0 || col >= boardSize)
    return nullptr;
  return chessBoard[row][col];
}

void Board::displayBoard() const {
  std::cout << "   ";
  for (int h = 0; h < boardSize; h++) { // The Horizontal Numbers
    std::cout << h << "  ";
  }

  std::cout << std::endl;

  for (int i = 0; i < boardSize; i++) { // Sets up the Board with the Pieces
    std::cout << i << " ";              // The Vertical Numbers
    for (int j = 0; j < boardSize; j++) {
      if (chessBoard[i][j]) {
        std::cout << "[" << chessBoard[i][j]->getPiece() << "]";
      } else {
        std::cout << "[ ]";
      }
    }
    std::cout << std::endl;
  }
}