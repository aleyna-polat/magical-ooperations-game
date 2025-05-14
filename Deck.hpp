//---------------------------------------------------------------------------------------------------------------------
//
// The Deck class represents the draw pile of a Player
//
//---------------------------------------------------------------------------------------------------------------------

#ifndef DECK_HPP
#define DECK_HPP
#include "Card.hpp"
#include <deque>

class Deck
{
private:
  std::deque<Card *> cards_;

public:
  // Default Constructor, Constructor with initialization list and Destuctor
  Deck();
  Deck(const std::deque<Card *> &c);
  ~Deck();

  // The copy constructor is deleted explicitly.
  Deck(const Deck &) = delete;

  //------------------------------------------------------------------------------------------------------------------
  // This function draws the top card from the deck, returns nullptr if the deck is empty
  //
  // @return the drawn card if exists, otherwise nullptr
  //
  Card *draw();

  //------------------------------------------------------------------------------------------------------------------
  // This function adds a card to the back of the deck
  //
  // @param card - pointer to the card to be added
  //
  void addCardToBottom(Card *card);

  //------------------------------------------------------------------------------------------------------------------
  // This function controls whether deck is empty or not.
  //
  // @return true if the deck is empty, false otherwise
  //
  bool isEmpty() const;
};

#endif