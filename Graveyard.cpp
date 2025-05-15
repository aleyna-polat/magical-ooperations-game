#include "Graveyard.hpp"
#include <vector>

Graveyard::Graveyard()
{
}

Graveyard::~Graveyard()
{
  for (Creature *card : cards_)
  {
    delete card;
  }
  cards_.clear();
}

void Graveyard::addCard(Creature *card)
{
  cards_.push_back(card);
}

Creature *Graveyard::getCard(const std::string &cardID) const
{
  for (Creature *card : cards_)
  {
    if (card->getCardID() == cardID)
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

void Graveyard::printGraveyard() const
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

const std::vector<Creature *> &Graveyard::getCreaturesInGraveyard() const
{
  return cards_;
}
