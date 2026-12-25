#include "Game.hpp"
#include "Bishop.hpp"
#include "King.hpp"
#include "Knight.hpp"
#include "Pawn.hpp"
#include "Rook.hpp"
#include <memory>
void Game::gameStart() {
  std::srand(std::time(nullptr));
  gameMenu();
  worldOne();
  worldTwo();
  worldThree();
}

bool Game::gameMenu() {

  while (true) {
    displayTitle();
    displayMainMenu();

    switch (getMenuChoice(1, 2)) {
    case 1:
      std::cout << "\nBeginning Game!\n";
      return true;

    case 2:
      extrasMenu();
      break;
    }
  }
}

void Game::displayMainMenu() const {
  std::cout << R"(Type the Number Next to the Option to Select that Option...

[1] Play
[2] Extras

================================================================
)";
}

void Game::displayTitle() const {
  std::cout << R"(================================================================
  ____  ____                   __        __            _  ____  
 / / / |  _ \ __ ___      ___ _\ \      / /_ _ _ __ __| | \ \ \ 
/ / /  | |_) / _` \ \ /\ / / '_ \ \ /\ / / _` | '__/ _` |  \ \ \
\ \ \  |  __/ (_| |\ V  V /| | | \ V  V / (_| | | | (_| |  / / /
 \_\_\ |_|   \__,_| \_/\_/ |_| |_|\_/\_/ \__,_|_|  \__,_| /_/_/

)";
}

void Game::displayManual() const {
  std::cout << R"(

Welcome To PawnWard's Manual!

The Main Goal of the Game is to get to the End of the 3rd
World without Losing all your Health. Each World has 5
Rounds with different Board Layouts and Enemy Pieces for
you to battle. Let's first go over the Player.

The Player Consists of 4 Vital Attributes:

1) Health
   - Your Health Essentially Represents Your Lives.
   - When You Lose a Round, You Lose a Heart.
   - Lose All Your Hearts, and it's Game Over.
   - You Can Regain Health Either in the Shop or
     by Obtaining a Perk that Gives You More Health.
   - Remaining Hearts are shown as: ♥
   - Lost Hearts are Greyed Out

2) Gold
   - Gold is Your Currency.
   - It Allows You to Purchase Pieces and Perks
     in the Shop.
   - Winning a Round Rewards You with 10 Gold.
   - Maintaining a Win Streak Rewards an Extra
     5 Gold per Round.
   - You Can Also Find Loot Such as Pots During
     a Round for Additional Gold.
   - Losing a Round (without dying) Rewards
     5 Gold and Breaks Your Win Streak.

3) Pieces
   - Your Pieces are Your Army and Your Way
     of Taking Actions.
   - You May Move One Piece per Turn.
   - To Move a Piece, Select the Number
     Corresponding to it in Your Inventory,
     then Enter the Destination Row and Column.
   - Capturing an Enemy Piece Destroys It.
   - Your Goal Each Round is to Eliminate All
     Enemy Pieces or Capture the Enemy King.
   - Losing Your King or All of Your Pieces
     Results in Losing the Round.
   - There are Six Unique Chess Pieces:
       * Pawn
       * Rook
       * Knight
       * Bishop
       * Queen
       * King
   - Every Piece Behaves Like Standard Chess
     Except the Pawn.
   - For Gameplay Purposes, the Pawn Moves
     Like a King.
   - New Pieces Can Be Obtained Between Rounds
     by Choosing One of Three Offered Pieces.

4) Perks
   - Perks are Powerful Upgrades.
   - They Can Provide a Wide Variety of
     Passive Bonuses and Special Effects.

)";
}

void Game::displayCredits() const {
  std::cout << R"(

================================================================
                         Credits
================================================================

Project Creator:
Ramzy Elshabasy

GitHub:
https://github.com/RamzyE/PawnWard-C--Chess-Rougelite-Project

================================================================

)";
}

void Game::displayExtrasMenu() const {
  std::cout << R"(

================================================================
                        Extras Menu
================================================================

[1] Manual
[2] Credits / GitHub
[3] Back

================================================================

)";
}

void Game::extrasMenu() {
  while (true) {
    displayExtrasMenu();

    switch (getMenuChoice(1, 3)) {
    case 1:
      displayManual();
      break;

    case 2:
      displayCredits();
      break;

    case 3:
      return;
    }
  }
}

int Game::getMenuChoice(int min, int max) const {
  int choice;

  while (true) {
    std::cout << "Input: ";

    if (!(std::cin >> choice)) {
      if (std::cin.eof())
        std::exit(0); // Input was closed, so stop instead of looping forever

      std::cout << "Invalid input. Please enter a number.\n";

      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }

    if (choice >= min && choice <= max)
      return choice;

    std::cout << "Please enter a number between "
              << min << " and " << max << ".\n";
  }
}

const int BOARD_SIZE = 6;

// DEMO of World 1. The free piece and perk after a win stand in for the shop.
void Game::worldOne() {
  const auto WHITE = Piece::PieceColors::WHITE;

  // Owns the player's pieces and perks until the world is over
  std::vector<std::unique_ptr<Piece>> pieces;
  std::vector<std::unique_ptr<Perk>> perks;
  Player player(3, 3, 0, std::vector<Piece *>(8, nullptr), {});

  auto addPiece = [&](std::unique_ptr<Piece> piece) {
    player.addPlayerPiece(piece.get(), pieces.size());
    pieces.push_back(std::move(piece));
  };
  addPiece(std::make_unique<King>(Piece::PieceTypes::KING, WHITE, 0, 0, true));
  addPiece(std::make_unique<Pawn>(Piece::PieceTypes::PAWN, WHITE, 0, 0, true));
  addPiece(std::make_unique<Pawn>(Piece::PieceTypes::PAWN, WHITE, 0, 0, true));

  std::vector<std::unique_ptr<Perk>> pool;
  pool.push_back(std::make_unique<PawnPerk>());
  pool.push_back(std::make_unique<RookPerk>());
  pool.push_back(std::make_unique<KnightPerk>());
  pool.push_back(std::make_unique<HeartPerk>());
  pool.push_back(std::make_unique<BountyPerk>());
  pool.push_back(std::make_unique<RegenPerk>());

  int streak = 0;
  for (int round = 1; round <= 5; ++round) {
    const RoundResult result = playRound(round, player);
    if (result == RoundResult::QUIT)
      return;

    if (result == RoundResult::LOSS) {
      streak = 0;
      player.setPlayerHealth(player.getCurrentPlayerHealth() - 1);
      if (player.getCurrentPlayerHealth() <= 0) {
        std::cout << "\n";
        player.displayPlayerStats();
        std::cout << "Game Over!\n";
        return;
      }
      player.setPlayerGold(5);
      std::cout << "\nRound lost. You lose a heart and get 5 gold.\n";
      continue;
    }

    player.setPlayerGold(streak++ > 0 ? 15 : 10);
    std::cout << "\nRound won!\n";
    if (round == 5)
      break;

    if (pieces.size() < 7) {
      std::cout << "Pick a new piece: [1] Rook  [2] Knight  [3] Bishop\n";
      switch (getMenuChoice(1, 3)) {
      case 1:
        addPiece(std::make_unique<Rook>(Piece::PieceTypes::ROOK, WHITE, 0, 0, true));
        break;
      case 2:
        addPiece(std::make_unique<Knight>(Piece::PieceTypes::KNIGHT, WHITE, 0, 0, true));
        break;
      case 3:
        addPiece(std::make_unique<Bishop>(Piece::PieceTypes::BISHOP, WHITE, 0, 0, true));
        break;
      }
    }

    std::cout << "Pick a perk:\n";
    for (std::size_t i = 0; i < pool.size(); ++i)
      std::cout << "[" << i + 1 << "] " << pool[i]->getName() << "\n";
    const int pick = getMenuChoice(1, pool.size()) - 1;
    player.addPlayerPerk(pool[pick].get());
    perks.push_back(std::move(pool[pick]));
    pool.erase(pool.begin() + pick);
  }
  std::cout << "\nDemo over. Worlds 2 and 3 are not built yet.\n";
}

Game::RoundResult Game::playRound(int round, Player &player) {
  const auto BLACK = Piece::PieceColors::BLACK;
  Board board(BOARD_SIZE);
  std::vector<std::unique_ptr<Piece>> enemies;

  // Your King goes in the middle of the bottom row, everything else around it
  const int columns[] = {3, 2, 4, 1, 5, 0, 3, 2};
  const std::vector<Piece *> army = player.getPlayerPieces();
  for (std::size_t i = 0; i < army.size(); ++i) {
    if (army[i]) {
      army[i]->respawnPiece();
      board.placePiece(i == 0 ? BOARD_SIZE - 1 : BOARD_SIZE - 2, columns[i], army[i]);
    }
  }

  auto spawn = [&](std::unique_ptr<Piece> piece) {
    while (!board.placePiece(std::rand() % 2, std::rand() % BOARD_SIZE, piece.get())) {
    }
    enemies.push_back(std::move(piece));
  };

  // World 1: 1-4 units, 75% Pawn and 25% Rook. Round 5 adds the boss King.
  const int units = round == 5 ? 2 : 1 + std::rand() % std::min(round, 4);
  for (int i = 0; i < units; ++i) {
    if (std::rand() % 4 == 0)
      spawn(std::make_unique<Rook>(Piece::PieceTypes::ROOK, BLACK, 0, 0, true));
    else
      spawn(std::make_unique<Pawn>(Piece::PieceTypes::PAWN, BLACK, 0, 0, true));
  }
  if (round == 5)
    spawn(std::make_unique<King>(Piece::PieceTypes::KING, BLACK, 0, 0, true));

  Enemy enemy(40);
  int turns = 0; // One turn = your move plus the enemy's reply
  auto finish = [&](RoundResult result) {
    std::cout << "\nRound " << round << " lasted " << turns << (turns == 1 ? " turn.\n" : " turns.\n");
    return result;
  };
  while (true) {
    std::cout << "\n=== World 1, Round " << round << " | Turn " << turns + 1 << " ===\n";
    player.displayPlayerStats();
    board.displayBoard();

    std::cout << "Your pieces (0 quits):\n";
    for (std::size_t i = 0; i < army.size(); ++i) {
      if (army[i] && army[i]->getStatus())
        std::cout << "[" << i + 1 << "] " << army[i]->getPiece() << " at row "
                  << army[i]->getRow() << ", col " << army[i]->getCol() << "\n";
    }

    const int choice = getMenuChoice(0, army.size());
    if (choice == 0)
      return RoundResult::QUIT;
    Piece *piece = army[choice - 1];
    if (!piece || !piece->getStatus()) {
      std::cout << "You don't have that piece on the board.\n";
      continue;
    }

    std::cout << "Row. ";
    const int row = getMenuChoice(0, BOARD_SIZE - 1);
    std::cout << "Column. ";
    const int col = getMenuChoice(0, BOARD_SIZE - 1);

    std::vector<Piece *> defeated;
    if (!board.movePiece(row, col, piece, player.getPlayerPerks(), &defeated)) {
      std::cout << "That piece can't move there.\n";
      continue;
    }

    ++turns; // Only legal moves count

    bool kingTaken = false;
    for (Piece *victim : defeated) {
      std::cout << "You defeated " << victim->getPiece() << "!\n";
      kingTaken = kingTaken || victim->getPieceType() == Piece::PieceTypes::KING;
      for (Perk *perk : player.getPlayerPerks())
        perk->onEnemyDefeated(*victim, player);
    }
    if (kingTaken || board.getPieces(BLACK).empty()) {
      board.displayBoard();
      return finish(RoundResult::WIN);
    }

    enemy.takeTurn(board, player.getPlayerPerks());
    if (!army[0]->getStatus()) {
      board.displayBoard();
      return finish(RoundResult::LOSS);
    }
  }
}

void Game::worldTwo() {
}
void Game::worldThree() {
}

void Game::selectPiece() {
}
void Game::selectPerk() {
}
void Game::shop() {
}