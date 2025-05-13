#ifndef CARD_HPP
#define CARD_HPP
#include <string>

class Card
{
protected:
  const std::string card_ID_;
  const std::string card_name_;
  int mana_cost_;

public:
  Card(const std::string &card_ID, const std::string &card_name, int mane_cost);
  virtual ~Card();

  std::string getCardID() const;
  std::string getCardName() const;
  int getManaCost() const;

  virtual void printCard() const = 0;
  virtual void getInfo() const = 0;
};

#endif
