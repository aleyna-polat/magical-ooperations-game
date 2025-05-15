//---------------------------------------------------------------------------------------------------------------------
//
// The Hand class represents the Cards currently held by a Player.
//
//---------------------------------------------------------------------------------------------------------------------

#ifndef HAND_HPP
#define HAND_HPP
#include "Card.hpp"
#include <string>
#include <vector>

class Hand
{
private:
  std::vector<Card *> cards_;

public:
  // Default constructor and destructor
  Hand();
  ~Hand();

  // The copy constructor is deleted explicitly.
  Hand(const Hand &) = delete;

  //------------------------------------------------------------------------------------------------------------------
  // This function adds a card to the player's hand
  //
  // @param card - pointer to the card to add
  //
  void addCard(Card *card);

  //------------------------------------------------------------------------------------------------------------------
  // This function removes a card from the players hand
  //
  // @param card - pointer to the card to remove
  // @return true if the card is found and removed, false otherwise
  //
  bool removeCard(Card *card);

  //------------------------------------------------------------------------------------------------------------------
  // This function searches for a card in the hand by its ID
  //
  // @param cardId - ID of the card to find
  // @return pointer to the card if found, nullptr otherwise
  //
  Card *getCard(const std::string &cardId) const;

  //------------------------------------------------------------------------------------------------------------------
  // This function prints all cards in the player's hand
  //
  void printHand() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function checks if the hand is empty
  //
  // @return true if the hand is empty, false otherwise
  //
  bool isEmpty() const;

  int getHandCardCount() const;

  std::vector<Card *> removeHandCards();
};

#endif // HAND_HPP
