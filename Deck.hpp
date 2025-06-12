//---------------------------------------------------------------------------------------------------------------------
//
// The Deck class represents the draw pile of a Player
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef DECK_HPP
#define DECK_HPP
#include "Card.hpp"
#include <deque>
#include <memory>

class Deck
{
private:
  std::deque<std::shared_ptr<Card>> cards_;

public:
  //------------------------------------------------------------------------------------------------------------------
  // Default Constructor, Constructor with initialization list and default Destuctor.
  //
  Deck();
  Deck(std::deque<std::shared_ptr<Card>> &&c);
  ~Deck() = default;

  //------------------------------------------------------------------------------------------------------------------
  // The copy constructor is deleted explicitly.
  //
  Deck(const Deck &) = delete;
  Deck(Deck &&) = default;
  Deck &operator=(Deck &&) = default;

  //------------------------------------------------------------------------------------------------------------------
  // This function draws the top card from the deck, returns nullptr if the deck is empty.
  //
  // @return the drawn card if exists, otherwise nullptr
  //
  std::shared_ptr<Card> draw();

  //------------------------------------------------------------------------------------------------------------------
  // This function adds a card to the back of the deck.
  //
  // @param card - pointer to the card to be added
  //
  void addCardToBottom(std::shared_ptr<Card> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function controls whether deck is empty or not.
  //
  // @return true if the deck is empty, false otherwise
  //
  bool isEmpty() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function returns the number of cards in the deck.
  //
  // @return number of cards in the deck
  //
  int getDeckSize() const;
};

#endif
