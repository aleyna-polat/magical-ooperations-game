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

const std::vector<std::unique_ptr<Creature>> &Graveyard::getCreaturesInGraveyard() const
{
  return cards_;
}

int Graveyard::getGraveyardSize() const
{
  return cards_.size();
}

std::unique_ptr<Creature> Graveyard::takeTopCreature()
{
  if (cards_.empty())
  {
    return nullptr;
  }
  //otherwise wed loose unique ptr
  //since we are using unique we need to move and not copy
  std::unique_ptr<Creature> top = std::move(cards_.back());
  //get rid of empty last element we jst made
  cards_.pop_back();

  return top;
}
