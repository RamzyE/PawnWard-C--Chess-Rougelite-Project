
#ifndef Perk_hpp
#define Perk_hpp
#include "Piece.hpp"
#include <string>
#include <utility>
#include <vector>
 
class Player; // Forward declared because Player.hpp includes this file
 
// Each perk overrides only the hooks it needs.
class Perk {
public:
    virtual ~Perk() = default;
    virtual std::string getName() const = 0;
 
    // Runs once, when the player gets the perk
    virtual void onAcquire(Player &) {}
    // Extra moves on top of the piece's normal ones
    virtual bool allowsMove(const Piece &, int, int) const { return false; }
    // {row, col} offsets around a captured square that also get erased
    virtual std::vector<std::pair<int, int>> splashOffsets(const Piece &) const { return {}; }
    // Runs once for every enemy piece the player defeats
    virtual void onEnemyDefeated(const Piece &, Player &) const {}
};
 
class HeartPerk : public Perk {
public:
    std::string getName() const override { return "Heart"; }
    void onAcquire(Player &player) override;
};
 
class PawnPerk : public Perk {
public:
    std::string getName() const override { return "Pawn"; }
    bool allowsMove(const Piece &piece, int newRow, int newCol) const override;
};
 
class RookPerk : public Perk {
public:
    std::string getName() const override { return "Rook"; }
    std::vector<std::pair<int, int>> splashOffsets(const Piece &attacker) const override;
};
 
class KnightPerk : public Perk {
public:
    std::string getName() const override { return "Knight"; }
    std::vector<std::pair<int, int>> splashOffsets(const Piece &attacker) const override;
};
 
class BountyPerk : public Perk {
public:
    std::string getName() const override { return "Bounty"; }
    void onEnemyDefeated(const Piece &victim, Player &player) const override;
};
 
class RegenPerk : public Perk {
public:
    std::string getName() const override { return "Regen"; }
    void onEnemyDefeated(const Piece &victim, Player &player) const override;
};
 
#endif
 