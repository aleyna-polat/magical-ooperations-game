#include "Graveyard.hpp"
#include <vector>

Graveyard::Graveyard()
{
}

void Graveyard::addCard(std::unique_ptr<Creature> card)
{
  cards_.push_back(std::move(card));
}

Creature *Graveyard::getCard(const std::string &cardID) const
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

bool Graveyard::removeCard(std::unique_ptr<Creature> card)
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
  for (const auto &card : cards_)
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
  std::vector<Creature *> ptr;
  for (const auto &creature : cards_)
  {
    ptr.push_back(creature.get());
  }
  return ptr;
}
