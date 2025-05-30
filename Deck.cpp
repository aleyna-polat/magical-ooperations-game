#include "Deck.hpp"

Deck::Deck()
{
}

Deck::Deck(std::deque<std::unique_ptr<Card>> &&c)
  : cards_(std::move(c))
{
}

std::unique_ptr<Card> Deck::draw()
{
  if (cards_.empty())
  {
    return nullptr;
  }

  std::unique_ptr<Card> firstCard = std::move(cards_.front());
  cards_.pop_front();
  return firstCard;
}

void Deck::addCardToBottom(std::unique_ptr<Card> card)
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
