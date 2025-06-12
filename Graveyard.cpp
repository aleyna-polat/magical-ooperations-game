#include "Graveyard.hpp"
#include <vector>

Graveyard::Graveyard()
{
}

void Graveyard::addCard(std::shared_ptr<Creature> card)
{
  cards_.push_back(std::move(card));
}

std::shared_ptr<Creature> Graveyard::getCard(const std::string &cardID)
{
  for (auto it = cards_.rbegin(); it != cards_.rend(); ++it)
  {
    if ((*it)->getCardID() == cardID)
    {
      return *it;
    }
  }
  return nullptr;
}

bool Graveyard::removeCard(Creature *card)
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

const std::vector<std::shared_ptr<Creature>> &Graveyard::getCreaturesInGraveyard() const
{
  return cards_;
}

int Graveyard::getGraveyardSize() const
{
  return cards_.size();
}
