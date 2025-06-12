//---------------------------------------------------------------------------------------------------------------------
//
// The Card class is an abstract base class for all cards in the game. It defines common properties like ID, name, and
// mana cost.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef CARD_HPP
#define CARD_HPP
#include <string>

class Card
{
protected:
  const std::string card_ID_;
  const std::string card_name_;
  int mana_cost_;

public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Constructor with the given ID, name and mana cost.
  ///
  /// @param card_ID Unique ID of the card
  /// @param card_name Name of the card
  /// @param mana_cost Mana cost to play the card
  ///
  Card(const std::string &card_ID, const std::string &card_name, int mana_cost);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Virtual destructor for Card.
  ///
  virtual ~Card();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for card_ID_
  ///
  /// @return The card ID as a string
  ///
  std::string getCardID() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for card_name_
  ///
  /// @return The card name as a string
  ///
  std::string getCardName() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Getter for mana_cost_
  ///
  /// @return The mana cost as an integer
  ///
  int getManaCost() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Prints a specific line of the card's visual representation.
  ///
  /// @param line Line index (0-3) to print
  ///
  void printCardAtLine(int line) const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Prints the full card (all lines).
  ///
  void printCard() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief A virtual method to indicate the card is a creature or not.
  /// @return true if the card is a creature
  ///
  virtual bool isCreature() const = 0;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief A virtual method that returns the trait string of the card.
  /// @return A string represents card traits
  ///
  virtual std::string getTraitString() const = 0;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief A virtual method that returns the stat string of the card.
  /// @return A string represents card stats
  ///
  virtual std::string getStatString() const = 0;
};

#endif
