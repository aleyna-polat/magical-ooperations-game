#include "Deck.hpp"

Deck::Deck()
{
}

Deck::Deck(std::deque<std::shared_ptr<Card>> &&c)
  : cards_(std::move(c))
{
}

std::shared_ptr<Card> Deck::draw()
{
  if (cards_.empty())
  {
    return nullptr;
  }

  std::shared_ptr<Card> firstCard = std::move(cards_.front());
  cards_.pop_front();
  return firstCard;
}

void Deck::addCardToBottom(std::shared_ptr<Card> card)
{
  if (card)
  {
    cards_.push_back(std::move(card));
  }
}

bool Deck::isEmpty() const
{
  return cards_.empty();
}

int Deck::getDeckSize() const
{
  return cards_.size();
}
