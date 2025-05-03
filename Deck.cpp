#include "Deck.hpp"

Deck::Deck()
{
}

Deck::Deck(const std::deque<Card *> &c)
{
  for (Card *card : c)
  {
    cards_.push_back(card);
  }
}

Deck::~Deck()
{
  for (Card *card : cards_)
  {
    delete card;
  }
  cards_.clear();
}

Card *Deck::draw()
{
  if (cards_.empty())
  {
    return nullptr;
  }

  Card *firstCard = cards_.front();
  cards_.pop_front();
  return firstCard;
}

void Deck::addCardToBottom(Card *card)
{
  cards_.push_back(card);
}

bool Deck::isEmpty() const
{
  return cards_.empty();
}