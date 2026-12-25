
#include "Perk.hpp"
#include "Player.hpp"
#include <algorithm>
 
void HeartPerk::onAcquire(Player &player) {
    player.setMaxPlayerHealth(player.getMaxPlayerHealth() + 1);
    player.setPlayerHealth(player.getCurrentPlayerHealth() + 1);
}
 
bool PawnPerk::allowsMove(const Piece &piece, int newRow, int newCol) const {
    if (piece.getPieceType() != Piece::PieceTypes::PAWN) {
        return false;
    }
 
    int rows = std::abs(newRow - piece.getRow());
    int cols = std::abs(newCol - piece.getCol());
 
    // Exactly 2 squares in a straight or diagonal line
    return std::max(rows, cols) == 2 && (rows == 0 || cols == 0 || rows == cols);
}
 
std::vector<std::pair<int, int>> RookPerk::splashOffsets(const Piece &attacker) const {
    if (attacker.getPieceType() != Piece::PieceTypes::ROOK) {
        return {};
    }
    return {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
}
 
std::vector<std::pair<int, int>> KnightPerk::splashOffsets(const Piece &attacker) const {
    if (attacker.getPieceType() != Piece::PieceTypes::KNIGHT) {
        return {};
    }
    return {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
}
 
void BountyPerk::onEnemyDefeated(const Piece &, Player &player) const {
    player.setPlayerGold(2); // setPlayerGold adds to the total
}
 
void RegenPerk::onEnemyDefeated(const Piece &victim, Player &player) const {
    if (victim.getPieceType() == Piece::PieceTypes::KING &&
        player.getCurrentPlayerHealth() < player.getMaxPlayerHealth()) {
        player.setPlayerHealth(player.getCurrentPlayerHealth() + 1);
    }
}
 