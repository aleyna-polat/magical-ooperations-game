#include "Card.hpp"
#include <array>
#include <iostream>
#include <string>

Card::Card(const std::string &card_ID, const std::string &card_name, int mana_cost)
  : card_ID_(card_ID)
  , card_name_(card_name)
  , mana_cost_(mana_cost)
{
}

Card::~Card()
{
}

std::string Card::getCardID() const
{
  return card_ID_;
}

std::string Card::getCardName() const
{
  return card_name_;
}

int Card::getManaCost() const
{
  return mana_cost_;
}

bool Card::hasVariablemanaCost() const
{
  return variable_mana_cost_;
}

// makes a 2d array that then can be returned to print whatever is in the array line
// not the nicest and pretty ressource intensive
void Card::printCardAtLine(int line) const
{
  std::array<std::string, 4> array;
  std::string current_str = " _____M";
  if (mana_cost_ == -1)
  {
    current_str += "XX"; // for variable mnana no number prints
  }
  else
  {
    int cost = getManaCost();
    if (cost < 10)
      current_str += '0';
    current_str += std::to_string(cost);
  }
  array[0] = current_str;

  std::string id = getCardID();
  while (id.size() < 5) // id is a str not a numnber see assignment sheet
  {
    id.push_back(' ');
  }
  array[1] = "| " + id + " |";

  std::string line_three = getTraitString();
  array[2] = "| " + line_three + " |";

  std::string bottom_line = getStatString();
  array[3] = bottom_line;

  if (!isCreature() && line == 3)
  {
    std::cout << " ";
  }
  if (line >= 0 && line < 4)
  {
    std::cout << array[line];
  }
  if (!isCreature() && line == 3)
  {
    std::cout << " ";
  }
}

void Card::printCard() const
{
  for (int i = 0; i < 4; i++)
  {
    printCardAtLine(i);
  }
}
