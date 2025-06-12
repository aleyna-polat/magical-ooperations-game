//---------------------------------------------------------------------------------------------------------------------
//
// The Creature class inherits from Card class and represents creature type cards in the game.It extends the Card
// class by adding stats like attack, health, traits.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef CREATURE_HPP
#define CREATURE_HPP

#include "Card.hpp"
#include <set>
#include <string>
class Creature : public Card
{
private:
  const int base_attack_;
  int current_attack_;
  const int base_health_;
  int current_health_;
  const std::set<std::string> base_traits_;
  std::set<std::string> current_traits_;
  int round_played_ = -1;

public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Constructor of a Creature with given stats and traits.
  ///
  /// @param card_ID Unique card ID
  /// @param card_name Display name of the card
  /// @param mana_cost Mana cost to play the card
  /// @param base_attack Base attack value
  /// @param base_health Base health value
  /// @param base_traits Set of traits the creature starts with
  ///
  Creature(const std::string &card_ID, const std::string &card_name, int mana_cost, int base_attack, int base_health,
           const std::set<std::string> &base_traits);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Default destructor.
  ///
  virtual ~Creature() override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for current_attack_ value
  /// @return Current attack value as an integer type
  ///
  int getCurrentAttack() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for current_health_ value
  /// @return Current health value as an integer type
  ///
  int getCurrentHealth() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for base_health_ value
  /// @return Base health value as an integer type
  ///
  int getBaseHealth() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Resets current health to base health.
  ///
  void setHealthToBase();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for base_attack_ value
  /// @return Base attack value as an integer type
  ///
  int getBaseAttack() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for base_traits_ member
  /// @return Base traits as a reference to a set of strings
  ///
  const std::set<std::string> &getBaseTraits() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for current_traits_ member
  /// @return Current traits as a reference to a set of strings
  ///
  const std::set<std::string> &getCurrentTraits() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Checks if the creature has a given trait.
  /// @param trait Trait code as a one letter string
  /// @return true if trait is present
  ///
  bool hasTrait(const std::string &trait);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Adds a trait to the creature.
  /// @param trait Trait code as a one letter string
  ///
  void addTrait(const std::string &trait);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Removes a trait from the creature.
  /// @param trait Trait code as a one letter string
  /// @return true if trait was removed
  ///
  bool removeTrait(const std::string &trait);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Applies damage to the creature by decreasing current_health_.
  /// @param damage_tagen Amount of damage as integer type
  ///
  void takeDamage(int damage_tagen);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Heals the creature by increasing current_health_.
  /// @param amount Amount of heal as integer type
  ///
  void heal(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Applies damage to target creature to be attacked.
  /// @param target A referance to the creature to attack
  ///
  void attack(Creature &target);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Prints the card line by line for visual layout.
  /// @param line Line index (0–3)
  ///
  void printCardAtLine(int line) const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Indicates that this card is a creature.
  /// @return Always true
  bool isCreature() const override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Returns the creature's stats as a string (e.g., A05___H04).
  /// @return Stat as a string
  ///
  std::string getStatString() const override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Returns the creature's traits as a string (e.g., "FLTV ").
  /// @return Traits as a string
  ///
  std::string getTraitString() const override;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Resets attack, health, and traits to their base values.
  ///
  void resetToBase();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Prints a visual line of the creature (used for board display).
  /// @param line Line index to print
  ///
  void printCreatureAtLine(int line) const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Sets the round_played_ member of this creature to given value.
  /// @param round The round number of this creature played
  ///
  void setRoundPlayed(int round);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for round_played_ member
  /// @return The round number of this creature was played
  ///
  int getRoundPlayed() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Increases the current_attack_ by a given amount.
  /// @param amount Amount of attack as integer type
  ///
  void increaseAttack(int amount);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Sets the current_health_ to a specific value.
  /// @param value New health value
  ///
  void setCurrentHealth(int value);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Sets the current_attack_ to a specific value.
  /// @param value New attack value
  ///
  void setCurrentAttack(int value);
};

#endif // !CREATURE_HPP
