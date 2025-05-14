#ifndef CARD_HPP
#define CARD_HPP
#include <string>

class Card
{
protected:
  const std::string card_ID_;
  const std::string card_name_;
  int mana_cost_;
  bool variable_mana_cost_;

public:
  Card(const std::string &card_ID, const std::string &card_name, int mane_cost);
  virtual ~Card();

  std::string getCardID() const;
  std::string getCardName() const;
  int getManaCost() const;
  bool hasVariablemanaCost() const;
  void printCardAtLine(int line) const;
  void printCard() const;

  virtual void getInfo() const = 0; //nneeded still todo?
  virtual bool isCreature() const = 0; //ret true if yes
  virtual std::string getTraitString() const = 0;
  virtual std::string getStatString() const = 0;

};

#endif
