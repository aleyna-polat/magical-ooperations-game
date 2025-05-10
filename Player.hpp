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
#include <vector>

class Player
{
private:
  int health_;
  int currentMana_;
  int manaPoolSize_;
  Deck deck_;
  Hand hand_;
  Graveyard graveyard_;
  bool redrawDisabled_;
  std::vector<Creature *> fieldZone_;
  std::vector<Creature *> battleZone_;

public:
  Player(int init_health, int init_mana, Deck &startingDeck);
  Player(const Player &) = delete;

  void drawCard();
  void playCreature(Card *card, int slot);
  void playSpell(Card *card);

  void takeDamage(int amount);
  void heal(int amount);
  void canRedraw();
  void toggleRedraw();
  void addToGraveyard(Creature *creature);
};

#endif
