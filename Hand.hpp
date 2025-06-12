//---------------------------------------------------------------------------------------------------------------------
//
// The Hand class represents the Cards currently held by a Player.
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef HAND_HPP
#define HAND_HPP
#include "Card.hpp"
#include <memory>
#include <string>
#include <vector>

class Hand
{
private:
  std::vector<std::shared_ptr<Card>> cards_;

public:
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief  Default constructor for Hand.
  ///
  Hand();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief  Default destructor for Hand.
  ///
  ~Hand() = default;

  //------------------------------------------------------------------------------------------------------------------
  /// @brief The copy constructor is deleted explicitly.
  /// @param h Reference to the Hand class
  ///
  Hand(const Hand &h) = delete;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function adds a card to the player's hand.
  ///
  /// @param card - pointer to the card to add
  ///
  void addCard(std::shared_ptr<Card> card);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function removes a card from the player's hand.
  ///
  /// @param card - pointer to the card to remove
  /// @return true if the card is found and removed, false otherwise
  ///
  std::shared_ptr<Card> removeCard(std::shared_ptr<Card> card);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function searches for a card in the hand by its ID.
  ///
  /// @param cardId - ID of the card to find
  /// @return pointer to the card if found, nullptr otherwise
  ///
  std::shared_ptr<Card> getCard(const std::string &cardId) const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function prints all cards in the player's hand.
  ///
  void printHand() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function checks if the hand is empty.
  ///
  /// @return true if the hand is empty, false otherwise
  ///
  bool isEmpty() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function calculates number of cards in the hand.
  ///
  /// @return number of cards in the hand
  ///
  int getHandCardCount() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function removes all cards from the player's hand and returns them.
  ///
  /// @return a vector containing all cards that were in the player's hand
  ///
  std::vector<std::shared_ptr<Card>> removeHandCards();
};

#endif /// HAND_HPP
