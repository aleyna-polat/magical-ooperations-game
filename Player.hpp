//---------------------------------------------------------------------------------------------------------------------
//
// The Player class represents a Player in the Game, the class holds all relevant data. Like Health, Mana, Draw pile,
// Graveyard, Hand...
//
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
  // Constructor with initialization list
  //
  // @param init_health - starting health
  // @param init_mana - starting mana
  // @param starting_deck - deck configuration
  //
  Player(int player_id_, int init_health, int init_mana, Deck &&starting_deck);

  // The copy constructor is deleted explicitly.
  Player(const Player &) = delete;

  //------------------------------------------------------------------------------------------------------------------
  // This function draws a card from the deck into the player's hand if the player cant
  // then that means their deck is empty and they loose the game
  // @return true if the player can draw a card. if not return false
  //
  bool drawCard();

  //------------------------------------------------------------------------------------------------------------------
  // This function plays a creature card to the field zone
  //
  // @param card - pointer to the creature card
  // @param slot - index of field zone that the creature card will be placed
  //
  void playCreature(std::shared_ptr<Card> card, int slot, const Game &game);

  //------------------------------------------------------------------------------------------------------------------
  // This function plays a spell card and destroys it after
  //
  // @param card - pointer to the spell card
  //
  void playSpell(std::shared_ptr<Card> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function reduces the player's health
  //
  // @param amount - amount of health to be reduced from the player's health
  //
  void takeDamage(int amount);

  //------------------------------------------------------------------------------------------------------------------
  // This function increases the player's health
  //
  // @param amount - amount of health to be increased from the player's health
  //
  void heal(int amount);

  //------------------------------------------------------------------------------------------------------------------
  // This function restores current mana to maximum size
  //
  void refillMana();

  //------------------------------------------------------------------------------------------------------------------
  // This function reduces current mana by a specified amount
  //
  // @param - amount of mana to be reduced from the player's mana
  //
  void reduceMana(int amount);

  //------------------------------------------------------------------------------------------------------------------
  // This function increases current mana by a specified amount
  //
  // @param - amount of mana to be increased from the player's mana
  //
  void increaseMana(int amount);

  //------------------------------------------------------------------------------------------------------------------
  // This function increases current mana pool by a specified amount and reffills pool as per desc
  //
  // @param - amount of manapool to be increased
  //
  void increaseManaPool(int amount);

  //------------------------------------------------------------------------------------------------------------------
  // This function checks the player can redraw their hand or not
  //
  // @return true if player can redraw
  //
  bool canRedraw() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function that sets the redraw flag
  //
  void setRedraw(bool flag);

  //------------------------------------------------------------------------------------------------------------------
  // This function adds the dead creature to the graveyard
  //
  // @param creature - creature card to be added to the graveyard
  //
  void addToGraveyard(std::shared_ptr<Creature> creature);

  //------------------------------------------------------------------------------------------------------------------
  // This function places a creature to the specific field zone slot
  //
  // @param creature - pointer to the creature to be placed
  // @param fieldSlot - index of field zone that creature will be placed
  //
  void placeCreatureToField(std::shared_ptr<Creature> creature, int field_slot);

  //------------------------------------------------------------------------------------------------------------------
  // This function moves a creature from field zone to battle zone
  //
  // @param fieldZone - index of creature to be moved from in field zone
  // @param battleSlot - index of slot that creature will be moved in battle zone
  //
  void moveCreatureToBattle(int field_slot, int battle_slot, Game &game);

  //------------------------------------------------------------------------------------------------------------------
  // This function moves creature from battle zone back to field zone
  //
  void returnCreaturesToField();

  bool executeRedraw();

  void handleEndOfTurnTraits(Game &game);

  std::shared_ptr<Creature> getFieldCreature(int slot);
  std::shared_ptr<Creature> getBattleCreature(int slot);

  void removeFieldCreature(int slot);
  void removeBattleCreature(int slot);

  //------------------------------------------------------------------------------------------------------------------
  // Getters
  //
  int getHealth() const;
  int getMana() const;

  const Deck &getDeck() const;
  const Hand &getHand() const;
  Hand &getHandNonConst(); // todo this is a quick but ugly fix

  const Graveyard &getGraveyard() const;
  Graveyard &getGraveyardNonConst();
  int getPlayerID() const;

  std::vector<std::shared_ptr<Creature>> &getFieldZone();
  std::vector<std::shared_ptr<Creature>> &getBattleZone();

  int getManaPoolSize() const;

  std::vector<std::shared_ptr<Card>> &getCardsOnBoard();
};

#endif
