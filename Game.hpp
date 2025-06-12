//---------------------------------------------------------------------------------------------------------------------
//
// The Game class manages the overall game flow, including rounds, turns, players, and the game state. It coordinates
// interactions between different game components.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef GAME_HPP
#define GAME_HPP

#include "Config.hpp"
#include "Player.hpp"
#include <memory>

///------------------------------------------------------------------------------------------------------------------
/// The EmptyDeckBy enum is used to indicate which player's deck became empty first during the game.
///
/// - None:     No player's deck is empty.
/// - Attacker: The attacker's deck ran out of cards.
/// - Defender: The defender's deck ran out of cards.
///
enum class EmptyDeckBy
{
  None,
  Attacker,
  Defender
};

class Game
{
public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Constructor with initialization list.
  /// @param config Reference to the game configuration settings
  ///
  explicit Game(const Config &config);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function prints a message to the console according to the given message key.
  ///
  /// @param key - the identifier for the message to be printed
  ///
  void printMessage(const std::string &key) const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function sets the game_ending_ value depending on whether the game is over or not.
  ///
  /// @param flag - true if the game is over, false if the game is not over
  ///
  void setGameEnding(bool flag);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function sets the quit_req_by_user_ to true if the game should quit due to a user request.
  ///
  void setGameQuit();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function toggles the print_board_ setting. If it was off, it turns it on and prints the board. If it
  /// was on, it turns it off.
  ///
  void togglePrintBoard();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function prints the board to the screen.
  ///
  void printBoard();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function starts and runs the game loop. Deals starting cards, then runs rounds until the game ends.
  ///
  void runGame();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function starts a new round, handles mana gain, card draw, role assignment, runs battle phase.
  ///
  void nextRound();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function switches roles (attacker to defender, defender to attacker).
  ///
  void switchRoles();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function handles a player's turn by reading and executing commands until turn ends.
  ///
  /// @param currentPlayer - A pointer to the player currently running the tour
  ///
  void handleTurn(std::shared_ptr<Player> currentPlayer);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function starts the battle phase and resolves all battles and direct attacks.
  ///
  void startBattlePhase();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function determines if the game should end according to health, deck, number of rounds.
  ///
  /// @return true if game is over
  ///
  bool checkGameOver();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function prints field zone of the player
  ///
  /// @param player - a pointer to the player whose field zone is printed
  ///
  void printFieldZone(std::shared_ptr<Player> player);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function prints battle zone of the player
  ///
  /// @param player - a pointer to the player whose battle zone is printed
  ///
  void printBattleZone(std::shared_ptr<Player> player);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function resolves an attack from one creature to another, applying traits like Brutal, Lifesteal, or
  /// Venomous.
  ///
  /// @param attacker - attacking creature
  /// @param defender - defending creature
  ///
  void resolveAttack(std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function removes a dead creature from the battle zone and places it in the graveyard.
  ///
  /// @param player - the owner of the creature
  /// @param slot - the slot of the dead creature
  ///
  void deadCreature(std::shared_ptr<Player> player, int slot);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function removes all temporary creatures (with trait "T") from field and battle zones and sends them
  /// to the graveyard.
  ///
  /// @param player - the player whose temporary creatures are removed
  ///
  void removeTemporaryCreatures(std::shared_ptr<Player> player);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function revives all creatures with the Undying trait ("U") from the graveyard to the field.
  ///
  /// @param player - the player whose creatures are revived
  ///
  void reviveUndying(std::shared_ptr<Player> player);

  ///------------------------------------------------------------------------------------------------------------------
  /// Getters:

  /// @return current_round_
  int getCurrentRound() const;

  /// @return print_board_
  bool getPrintBoardActive() const;

  /// @return config_
  const Config &getConfig() const;

  /// @return player1_ const
  const std::shared_ptr<Player> getPlayer1() const;

  /// @return player2_ const
  const std::shared_ptr<Player> getPlayer2() const;

  /// @return attacker_ const
  const std::shared_ptr<Player> getAttacker() const;

  /// @return defender_ const
  const std::shared_ptr<Player> getDefender() const;

  /// @return player1_ non-const
  std::shared_ptr<Player> getPlayer1();

  /// @return player2_ non-const
  std::shared_ptr<Player> getPlayer2();

  /// @return attacker_ non-const
  std::shared_ptr<Player> getAttacker();

  /// @return defender_ non-const
  std::shared_ptr<Player> getDefender();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function removes all creatures with zero or less health from the field and battle zones.
  ///
  void getRidOfDeadCreatures();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function ends the game, finds the winner, displays the result and writes result to the game config
  /// file.
  ///
  void handleGameEnding();

private:
  std::shared_ptr<Player> player1_;
  std::shared_ptr<Player> player2_;
  std::shared_ptr<Player> attacker_;
  std::shared_ptr<Player> defender_;
  int current_round_;
  const Config &config_;
  bool game_ending_;
  bool print_board_;
  bool quit_req_by_user_;
  EmptyDeckBy empty_deck_by_;
};

#endif /// !GAME_HPP
