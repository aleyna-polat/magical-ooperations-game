#ifndef CARD_HPP
#define CARD_HPP
#include <string>

class Card
{
protected:
  const std::string cardID_;
  const std::string cardName_;
  int manaCost_;

public:
  Card(const std::string &cardId, const std::string &cardName, int manaCost);
  virtual ~Card();

  std::string getCardID() const;
  std::string getCardName() const;
  int getManaCost() const;

  virtual void printCard() const = 0;
  virtual void getInfo() const = 0;
};

#endif
