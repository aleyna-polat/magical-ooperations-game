
#ifndef CARDMARKET_HPP
#define CARDMARKET_HPP

#include "Card.hpp"
#include <memory>
#include <string>

class CardMarket
{
public:
  static std::shared_ptr<Card> makeCard(const std::string &cardId);
};

#endif
