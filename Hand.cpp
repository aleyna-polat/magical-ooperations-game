#include "Hand.hpp"
#include "Card.hpp"
#include <iostream>
#include <vector>

Hand::Hand()
{
}

void Hand::addCard(std::shared_ptr<Card> card)
{
  cards_.push_back(std::move(card));
}

std::shared_ptr<Card> Hand::removeCard(std::shared_ptr<Card> card)
{
  for (auto i = cards_.begin(); i != cards_.end(); i++)
  {
    if (*i == card)
    {
      //i->release(); //temp rem later check for err
      std::shared_ptr<Card> owned = std::move(*i);
      cards_.erase(i);
      return owned; 
    }
  }
  return NULL;
}

std::shared_ptr<Card> Hand::getCard(const std::string &cardID) const
{
  for (const auto &card : cards_)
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
  if (cards_.empty())
  {
    return;
  }
  const int MAX_CARDS_PER_ROW = 7; // As per spec
  const std::string FOUR_SPACES = "    ";
  const std::string THREE_SPACES = "   ";
  size_t num_cards_total = cards_.size();

  for (size_t i = 0; i < num_cards_total; i += MAX_CARDS_PER_ROW)
  {

    for (int display_line_index = 0; display_line_index < 4; ++display_line_index)
    {
      std::cout << FOUR_SPACES;

      size_t cards_in_this_row_count = 0;
      for (size_t card_index_in_row = 0; card_index_in_row < MAX_CARDS_PER_ROW; ++card_index_in_row)
      {
        size_t actual_card_index = i + card_index_in_row;

        if (actual_card_index >= num_cards_total)
        {
          break;
        }

        if (cards_in_this_row_count > 0)
        {
          std::cout << THREE_SPACES;
        }

        cards_[actual_card_index]->printCardAtLine(display_line_index);
        cards_in_this_row_count++;
      }
      std::cout << std::endl;
    }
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

std::vector<std::shared_ptr<Card>> Hand::removeHandCards()
{
  std::vector<std::shared_ptr<Card>> removed_hand_card = std::move(cards_);
  cards_.clear();
  return removed_hand_card;
}
