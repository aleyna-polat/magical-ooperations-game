#include "Hand.hpp"
#include "Card.hpp"
#include <vector>

Hand::Hand()
{
}

Hand::~Hand()
{
  for (Card *card : cards_)
  {
    delete card;
  }
  cards_.clear();
}

void Hand::addCard(Card *card)
{
  cards_.push_back(card);
}

bool Hand::removeCard(Card *card)
{
  for (auto i = cards_.begin(); i != cards_.end(); i++)
  {
    if (*i == card)
    {
      cards_.erase(i);
      return true;
    }
  }
  return false;
}

Card *Hand::getCard(const std::string &cardID) const
{
  for (Card *card : cards_)
  {
    if (card->getCardID() == cardID)
    {
      return card;
    }
  }
  return nullptr;
}

void Hand::printHand() const
{
  for (Card *card : cards_)
  {
    card->printCard();
  }
}
bool Hand::isEmpty() const
{
  return cards_.empty();
}

int Hand::getHandCardCount() const
{
  return cards_.size();
}

std::vector<Card *> Hand::removeHandCards()
{
  std::vector<Card *> removed_hand_card = cards_;
  cards_.clear();
  return removed_hand_card;
}
