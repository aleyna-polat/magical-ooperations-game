#include "Card.hpp"

Card::Card(const std::string &cardID, const std::string &cardName, int manaCost)
    : cardID_(cardID), cardName_(cardName), manaCost_(manaCost)
{
}

Card::~Card()
{
}

std::string Card::getCardID() const
{
  return cardName_;
}

std::string Card::getCardName() const
{
  return cardName_;
}

int Card::getManaCost() const
{
  return manaCost_;
}
