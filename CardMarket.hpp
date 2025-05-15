
#ifndef CARDMARKET_HPP
#define CARDMARKET_HPP

#include "Card.hpp"
#include <memory> //uniq ptr
#include <string>

class CardMarket
{
public:
  static std::unique_ptr<Card> makeCard(const std::string& cardId); //anything else ? todo??
};


#endif

