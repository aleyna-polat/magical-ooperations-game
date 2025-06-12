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
  //------------------------------------------------------------------------------------------------------------------
  // Constructor and Destructor are set to default. The copy constructor is deleted explicitly.
  //
  Hand();
  ~Hand() = default;
  Hand(const Hand &) = delete;

  //------------------------------------------------------------------------------------------------------------------
  // This function adds a card to the player's hand.
  //
  // @param card - pointer to the card to add
  //
  void addCard(std::shared_ptr<Card> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function removes a card from the player's hand.
  //
  // @param card - pointer to the card to remove
  // @return true if the card is found and removed, false otherwise
  //
  std::shared_ptr<Card> removeCard(std::shared_ptr<Card> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function searches for a card in the hand by its ID.
  //
  // @param cardId - ID of the card to find
  // @return pointer to the card if found, nullptr otherwise
  //
  std::shared_ptr<Card> getCard(const std::string &cardId) const;

  //------------------------------------------------------------------------------------------------------------------
  // This function prints all cards in the player's hand.
  //
  void printHand() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function checks if the hand is empty.
  //
  // @return true if the hand is empty, false otherwise
  //
  bool isEmpty() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function calculates number of cards in the hand.
  //
  // @return number of cards in the hand
  //
  int getHandCardCount() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function removes all cards from the player's hand and returns them.
  //
  // @return a vector containing all cards that were in the player's hand
  //
  std::vector<std::shared_ptr<Card>> removeHandCards();
};

#endif // HAND_HPP
