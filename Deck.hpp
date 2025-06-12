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
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Default constructor for Deck.
  ///
  Deck();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief The constructor initializes the members with the parameters' values.
  /// @param c A deque of shared pointers to cards to initialize the deck
  ///
  Deck(std::deque<std::shared_ptr<Card>> &&c);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief Default destructor for Deck.
  ///
  ~Deck() = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief The copy constructor is deleted explicitly to prevent copying
  ///
  Deck(const Deck &) = delete;

  //------------------------------------------------------------------------------------------------------------------
  /// @brief Move constructor for Deck.
  //
  Deck(Deck &&) = default;

  //------------------------------------------------------------------------------------------------------------------
  /// @brief Move assignment operator for Deck.
  //
  Deck &operator=(Deck &&) = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function draws the top card from the deck, returns nullptr if the deck is empty.
  ///
  /// @return the drawn card if exists, otherwise nullptr
  ///
  std::shared_ptr<Card> draw();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function adds a card to the back of the deck.
  ///
  /// @param card - pointer to the card to be added
  ///
  void addCardToBottom(std::shared_ptr<Card> card);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function controls whether deck is empty or not.
  ///
  /// @return true if the deck is empty, false otherwise
  ///
  bool isEmpty() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function returns the number of cards in the deck.
  ///
  /// @return number of cards in the deck
  ///
  int getDeckSize() const;
};

#endif
