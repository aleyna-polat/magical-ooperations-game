//---------------------------------------------------------------------------------------------------------------------
//
// The Player class represents a Player in the Game, the class holds all relevant data: Health, Mana, Draw pile,
// Graveyard, Hand.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "Creature.hpp"
#include "Deck.hpp"
#include "Graveyard.hpp"
#include "Hand.hpp"
#include "Spell.hpp"
#include <memory>
#include <vector>

class Game;
class Player
{
private:
  int player_id_;
  int health_;
  int current_mana_;
  int mana_pool_size_;

  Deck deck_;
  Hand hand_;
  Graveyard graveyard_;

  bool redraw_disabled_;

  std::vector<std::shared_ptr<Creature>> field_zone_;
  std::vector<std::shared_ptr<Creature>> battle_zone_;
  std::vector<std::shared_ptr<Card>> onboard_cards_;

public:
  static constexpr int ZONE_SIZE_ = 7;
  ///------------------------------------------------------------------------------------------------------------------
  /// Constructor with initialization list
  ///
  /// @param init_health - starting health
  /// @param init_mana - starting mana
  /// @param starting_deck - deck configuration
  ///
  Player(int player_id_, int init_health, int init_mana, Deck &&starting_deck);

  ///------------------------------------------------------------------------------------------------------------------
  /// The copy constructor is deleted explicitly.
  ///
  Player(const Player &) = delete;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function draws a card from the deck into the player's hand, if the player can't
  /// then that means their deck is empty and they lose the game.
  ///
  /// @return true if the player can draw a card, if not return false
  ///
  bool drawCard();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function plays a creature card to the field zone.
  ///
  /// @param card - pointer to the creature card
  /// @param slot - index of field zone that the creature card will be placed
  ///
  void playCreature(std::shared_ptr<Card> card, int slot, const Game &game);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function plays a spell card and destroys it after.
  ///
  /// @param card - pointer to the spell card
  ///
  void playSpell(std::shared_ptr<Card> card);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function reduces the player's health.
  ///
  /// @param amount - amount of health to be reduced from the player's health
  ///
  void takeDamage(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function increases the player's health.
  ///
  /// @param amount - amount of health to be increased from the player's health
  ///
  void heal(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function restores current mana to maximum size.
  ///
  void refillMana();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function reduces current mana by a specified amount.
  ///
  /// @param - amount of mana to be reduced from the player's mana
  ///
  void reduceMana(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function increases current mana by a specified amount.
  ///
  /// @param - amount of mana to be increased from the player's mana
  ///
  void increaseMana(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function increases current mana pool by a specified amount and sets current_mana_ to new value
  ///
  /// @param - amount of manapool to be increased
  ///
  void increaseManaPool(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function checks the player can redraw their hand or not.
  ///
  /// @return true if player can redraw
  ///
  bool canRedraw() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function that sets the redraw flag.
  ///
  void setRedraw(bool flag);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function adds the dead creature to the graveyard.
  ///
  /// @param creature - creature card to be added to the graveyard
  ///
  void addToGraveyard(std::shared_ptr<Creature> creature);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function places a creature to the specific field zone slot.
  ///
  /// @param creature - pointer to the creature to be placed
  /// @param fieldSlot - index of field zone that creature will be placed
  ///
  void placeCreatureToField(std::shared_ptr<Creature> creature, int field_slot);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function moves a creature from field zone to battle zone.
  ///
  /// @param fieldZone - index of creature to be moved from in field zone
  /// @param battleSlot - index of slot that creature will be moved in battle zone
  ///
  void moveCreatureToBattle(int field_slot, int battle_slot, Game &game);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function moves creature from battle zone back to field zone.
  ///
  void returnCreaturesToField();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function replaces all cards in the hand except one. Puts old cards back into the deck and draws new ones.
  ///
  /// @return true if redraw was successful, false if deck is empty or hand too small
  ///
  bool executeRedraw();

  ///------------------------------------------------------------------------------------------------------------------
  /// Handles traits that trigger at the end of the player's turn, such as Regenerate and Poisoned.
  ///
  /// @param game - reference to the current game
  ///
  void handleEndOfTurnTraits(Game &game);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function returns the creature in the given field zone slot.
  ///
  /// @param slot - index of the field slot
  /// @return pointer to the creature or nullptr
  ///
  std::shared_ptr<Creature> getFieldCreature(int slot);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function returns the creature in the given battle zone slot.
  ///
  /// @param slot - index of the battle slot
  /// @return pointer to the creature or nullptr
  ///
  std::shared_ptr<Creature> getBattleCreature(int slot);

  ///------------------------------------------------------------------------------------------------------------------
  /// Removes the creature from the specified field zone slot.
  ///
  /// @param slot - index of the field slot
  ///
  void removeFieldCreature(int slot);

  ///------------------------------------------------------------------------------------------------------------------
  /// Removes the creature from the specified battle zone slot.
  ///
  /// @param slot - index of the battle slot
  ///
  void removeBattleCreature(int slot);

  ///------------------------------------------------------------------------------------------------------------------
  /// Getters

  /// @return health_
  int getHealth() const;

  /// @return current_mana_
  int getMana() const;

  /// @return deck_
  const Deck &getDeck() const;

  /// @return hand_
  const Hand &getHand() const;

  /// @return hand_ non-const
  Hand &getHandNonConst();

  /// @return graveyard_
  const Graveyard &getGraveyard() const;

  /// @return graveyard_ non-const
  Graveyard &getGraveyardNonConst();

  /// @return player_id_
  int getPlayerID() const;

  /// @return field_zone_
  std::vector<std::shared_ptr<Creature>> &getFieldZone();

  /// @return battle_zone_
  std::vector<std::shared_ptr<Creature>> &getBattleZone();

  /// @return mana_pool_size_
  int getManaPoolSize() const;

  /// @return onboard_cards_
  std::vector<std::shared_ptr<Card>> &getCardsOnBoard();
};

#endif
