#include "Graveyard.hpp"

Graveyard::Graveyard()
{
}

Graveyard::~Graveyard()
{
  for (Creature *card : cards_)
  {
    delete card;
  }
  cards.clear();
}

void Graveyard::addCard(Creature *card)
{
  cards_.push_back(card);
}

Card *Graveyard::getCard(const std::string cardId) const
{
  for (Creature *card : cards_)
  {
    if (card->getCardID() == cardId)
    {
      return card;
    }
  }
  return nullptr;
}

bool Graveyard::removeCard(Creature *card)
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

void printGraveyard() const
{
  for (Creature *card : cards_)
  {
    card->printCard();
  }
}

bool Graveyard::isEmpty() const
{
  return cards_.empty();
}
