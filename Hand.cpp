#include "Hand.hpp"
#include "Card.hpp"
#include <vector>

Hand::Hand()
{
}

void Hand::addCard(std::unique_ptr<Card> card)
{
  cards_.push_back(std::move(card));
}

bool Hand::removeCard(Card *card)
{
  for (auto i = cards_.begin(); i != cards_.end(); i++)
  {
    if (i->get() == card)
    {
      cards_.erase(i);
      return true;
    }
  }
  return false;
}

Card *Hand::getCard(const std::string &cardID) const
{
  for (const auto &card : cards_)
  {
    if (card->getCardID() == cardID)
    {
      return card.get();
    }
  }
  return nullptr;
}

void Hand::printHand() const
{
  for (const auto &card : cards_)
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

std::vector<std::unique_ptr<Card>> Hand::removeHandCards()
{
  std::vector<std::unique_ptr<Card>> removed_hand_card = std::move(cards_);
  cards_.clear();
  return removed_hand_card;
}
