#include "Card.hpp"

Card::Card(const std::string &card_ID, const std::string &card_name, int mana_cost)
    : card_ID_(card_ID), card_name_(card_name), mana_cost_(mana_cost)
{
}

Card::~Card()
{
}

std::string Card::getCardID() const
{
  return card_name_;
}

std::string Card::getCardName() const
{
  return card_name_;
}

int Card::getManaCost() const
{
  return mana_cost_;
}
