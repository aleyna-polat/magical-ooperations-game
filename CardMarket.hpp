//---------------------------------------------------------------------------------------------------------------------
//
// header of the card makret class this class makes a card object from user request and returns a shared ptr to it
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
//---------------------------------------------------------------------------------------------------------------------

#ifndef CARDMARKET_HPP
#define CARDMARKET_HPP

#include "Card.hpp"
#include <memory>
#include <string>

class CardMarket
{
public:
  /// @brief creates a new card based on the id string we provide
  ///        returns fitting shared ptr of subclass target graveyard or general
  /// @param cardId string with card id of card youd like to have made
  /// @return returns shared ptr to card if no match nullptr
  static std::shared_ptr<Card> makeCard(const std::string &cardId);
};

#endif
