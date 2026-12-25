#ifndef Game_hpp
#define Game_hpp
#include "Board.hpp"
#include "Enemy.hpp"
#include "Perk.hpp"
#include "Piece.hpp"
#include "Player.hpp"
#include <limits>

class Game {
  public:
  void gameStart(); // This is all the main needs to call to start the game completely.

  private:
  enum class RoundResult { WIN,
                           LOSS,
                           QUIT };
  RoundResult playRound(int round, Player &player);

  bool gameMenu();
  void displayMainMenu() const;
  void displayTitle() const;
  void displayManual() const;
  void displayCredits() const;
  void displayExtrasMenu() const;
  void extrasMenu();
  int getMenuChoice(int min, int max) const;

  void worldOne();
  void worldTwo();
  void worldThree();

  void selectPiece();
  void selectPerk();
  void shop();
};
#endif