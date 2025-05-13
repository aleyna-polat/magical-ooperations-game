#include "Player.hpp"

Player::Player(int init_health, int init_mana, Deck &starting_deck)
  : health_(init_health)
  , currentMana_(init_mana)
  , manaPoolSize_(init_mana)
  , deck_(starting_deck)
  , redrawDisabled_(false)
  , fieldZone_(ZONE_SIZE, nullptr)
  , battleZone_(ZONE_SIZE, nullptr)
{
}

void Player::drawCard()
{
  if (deck_.isEmpty() == false)
  {
    Card *card = deck_.draw();
    if (card != nullptr)
    {
      hand_.addCard(card);
    }
  }
}
void Player::playCreature(Card *card, int slot)
{
  if (card == nullptr || slot < 0 || slot >= ZONE_SIZE || card->getManaCost() > currentMana_)
    return;

  Creature *creature = dynamic_cast<Creature *>(card);
  if (creature == nullptr)
    return;

  if (fieldZone_[slot] != nullptr)
    return;

  hand_.removeCard(card);
  fieldZone_[slot] = creature;
  reduceMana(card->getManaCost());
}

void Player::playSpell(Card *card)
{
  if (card == nullptr || card->getManaCost() > currentMana_)
    return;
  Spell *spell = dynamic_cast<Spell *>(card);
  if (spell == nullptr)
    return;

  hand_.removeCard(card);
  reduceMana(card->getManaCost());
  delete card;
}

void Player::takeDamage(int amount)
{
  health_ -= amount;
  if (health_ < 0)
    health_ = 0;
}

void Player::heal(int amount)
{
  health_ += amount;
}

void Player::refillMana()
{
  currentMana_ = manaPoolSize_;
}

void Player::reduceMana(int amount)
{
  currentMana_ -= amount;
  if (currentMana_ < 0)
    currentMana_ = 0;
}

bool Player::canRedraw() const
{
  return !redrawDisabled_;
}

void Player::toggleRedraw()
{
  redrawDisabled_ = !redrawDisabled_;
}

void Player::addToGraveyard(Creature *creature)
{
  graveyard_.addCard(creature);
}

void Player::placeCreatureToField(Creature *creature, int fieldSlot)
{
  if (fieldSlot < 0 || fieldSlot >= ZONE_SIZE || fieldZone_[fieldSlot] != nullptr)
    return;

  fieldZone_[fieldSlot] = creature;
}

void Player::moveCreatureToBattle(int fieldSlot, int battleSlot)
{
  if (fieldSlot < 0 || battleSlot < 0 || fieldSlot >= ZONE_SIZE || battleSlot >= ZONE_SIZE)
    return;
  if (fieldZone_[fieldSlot] == nullptr || battleZone_[battleSlot] != nullptr)
    return;

  battleZone_[battleSlot] = fieldZone_[fieldSlot];
  fieldZone_[fieldSlot] = nullptr;
}

void Player::returnCreaturesToField()
{
  for (int i = 0; i < ZONE_SIZE; ++i)
  {
    if (battleZone_[i] != nullptr)
    {
      for (int j = 0; j < ZONE_SIZE; ++j)
      {
        if (fieldZone_[j] == nullptr)
        {
          fieldZone_[j] = battleZone_[i];
          battleZone_[i] = nullptr;
          break;
        }
      }
    }
  }
}

bool Player::executeRedraw()
{
  // TODO redraw
  return true;
}

int Player::getHealth() const
{
  return health_;
}
int Player::getMana() const
{
  return currentMana_;
}

Deck &Player::getDeck()
{
  return deck_;
}
Hand &Player::getHand()
{
  return hand_;
}
Graveyard &Player::getGraveyard()
{
  return graveyard_;
}

std::vector<Creature *> &Player::getFieldZone()
{
  return fieldZone_;
}
std::vector<Creature *> &Player::getBattleZone()
{
  return battleZone_;
}
