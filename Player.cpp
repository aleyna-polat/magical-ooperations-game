#include "Player.hpp"
#include "Game.hpp"
#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

Player::Player(int player_id, int init_health, int init_mana, Deck &&starting_deck)
  : player_id_(player_id)
  , health_(init_health)
  , current_mana_(init_mana)
  , mana_pool_size_(init_mana)
  , deck_(std::move(starting_deck))
  , redraw_disabled_(false)
  , field_zone_(ZONE_SIZE_, nullptr)
  , battle_zone_(ZONE_SIZE_, nullptr)
{
}

bool Player::drawCard()
{
  if (deck_.isEmpty())
  {
    return false;
  }
  std::shared_ptr<Card> card = deck_.draw();
  if (card != nullptr)
  {
    hand_.addCard(std::move(card));
    return true;
  }
  return false;
}

void Player::playCreature(std::shared_ptr<Card> card, int slot, const Game &game)
{
  std::shared_ptr<Card> owned = hand_.removeCard(card);
  auto creature = std::dynamic_pointer_cast<Creature>(owned);

  creature->setRoundPlayed(game.getCurrentRound());

  field_zone_[slot] = creature;
  onboard_cards_.push_back(std::move(owned));
  reduceMana(creature->getManaCost());
  /*
  std::shared_ptr<Creature> creature = dynamic_cast<std::shared_ptr<Creature> >(card);
  creature->setRoundPlayed(game.getCurrentRound());
  hand_.removeCard(card);
  field_zone_[slot] = creature;
  reduceMana(card->getManaCost());*/
}

void Player::playSpell(std::shared_ptr<Card> card)
{
  if (card == nullptr || card->getManaCost() > current_mana_)
  {
    return;
  }
  auto spell = std::dynamic_pointer_cast<Spell>(card);
  if (spell == nullptr)
  {
    return;
  }

  hand_.removeCard(card);
  reduceMana(card->getManaCost());
}

void Player::takeDamage(int amount)
{
  health_ -= amount;
  if (health_ < 0)
  {
    health_ = 0;
  }
}

void Player::heal(int amount)
{
  health_ += amount;
}

void Player::refillMana()
{
  current_mana_ = mana_pool_size_;
}

void Player::reduceMana(int amount)
{
  current_mana_ -= amount;
  if (current_mana_ < 0)
  {
    current_mana_ = 0;
  }
}

void Player::increaseMana(int amount)
{
  current_mana_ += amount;
}

void Player::increaseManaPool(int amount) // note left incmana because we will probably need it down the line
{
  mana_pool_size_ += amount;
  current_mana_ = mana_pool_size_;
}

bool Player::canRedraw() const
{
  return !redraw_disabled_;
}

void Player::setRedraw(bool flag)
{
  redraw_disabled_ = flag;
}

void Player::addToGraveyard(std::shared_ptr<Creature> creature)
{
  graveyard_.addCard(std::move(creature));
}

void Player::placeCreatureToField(std::shared_ptr<Creature> creature, int field_slot)
{
  if (field_slot < 0 || field_slot >= ZONE_SIZE_ || field_zone_[field_slot] != nullptr)
  {
    return;
  }
  field_zone_[field_slot] = creature;
}

void Player::moveCreatureToBattle(int field_slot, int battle_slot, Game &game)
{
  if (field_slot < 0 || battle_slot < 0 || field_slot >= ZONE_SIZE_ || battle_slot >= ZONE_SIZE_)
  {
    return;
  }
  if (field_zone_[field_slot] == nullptr || battle_zone_[battle_slot] != nullptr)
  {
    return;
  }

  std::shared_ptr<Creature> creature = field_zone_[field_slot];

  if (!creature)
  {
    return;
  }

  if (creature->getRoundPlayed() == game.getRoundNumber() && !creature->hasTrait("H"))
  {
    game.printMessage("E_CREATURE_CANNOT_BATTLE");
    return;
  }
  if (creature->getRoundPlayed() == game.getRoundNumber() && creature->hasTrait("H"))
  {
    game.printMessage("I_HASTE");
  }

  battle_zone_[battle_slot] = field_zone_[field_slot];
  field_zone_[field_slot] = nullptr;

  if (creature->hasTrait("C"))
  {
    std::shared_ptr<Player> opponent = nullptr;
    if (this == game.getPlayer1().get())
    {
      opponent = game.getPlayer2();
    }
    else
    {
      opponent = game.getPlayer1();
    }

    std::shared_ptr<Creature> opponentField = opponent->getFieldCreature(battle_slot);
    std::shared_ptr<Creature> opponentBattle = opponent->getBattleCreature(battle_slot);

    if (opponentField != nullptr && opponentBattle == nullptr)
    {

      opponent->moveCreatureToBattle(battle_slot, battle_slot, game);

      game.printMessage("I_CHALLENGER");
    }
  }
}

void Player::returnCreaturesToField()
{
  for (int i = 0; i < ZONE_SIZE_; ++i)
  {
    if (battle_zone_[i] != nullptr)
    {
      bool moved = false;
      for (int j = 0; j < ZONE_SIZE_; ++j)
      {
        if (field_zone_[j] == nullptr)
        {
          field_zone_[j] = battle_zone_[i];
          battle_zone_[i] = nullptr;
          moved = true;
          break;
        }
      }
      if (!moved)
      {
        graveyard_.addCard(battle_zone_[i]);
        battle_zone_[i] = nullptr;
      }
    }
  }
}

bool Player::executeRedraw()
{
  const size_t current_hand_size = hand_.getHandCardCount(); // shold be over 2
  if (current_hand_size < 2)
  {
    std::cout << "error hand size wasnt checked before redraw";
    return false;
  }

  std::vector<std::shared_ptr<Card>> removed_hand_cards = hand_.removeHandCards();
  for (auto &card : removed_hand_cards)
  {
    deck_.addCardToBottom(std::move(card));
  }

  const size_t new_hand_size = current_hand_size - 1;

  for (size_t i = 0; i < new_hand_size; ++i)
  {
    if (!drawCard())
    {
      // deck is empty and the player loses //TODO
      return false;
    }
  }

  return true;
}

void Player::handleEndOfTurnTraits(Game &game)
{
  auto handleCreatureTraits = [&](std::shared_ptr<Creature> current_creature,
                                  std::vector<std::shared_ptr<Creature>> &current_zone, int current_slot)
  {
    // handle Regenerate
    bool current_round_odd = (game.getRoundNumber() % 2) != 0;
    if (current_round_odd && current_creature->hasTrait("R") &&
        current_creature->getCurrentHealth() < current_creature->getBaseHealth())
    {
      current_creature->setHealthToBase();
      game.printMessage("I_REGENERATE");
    }

    // handle Poisoned
    if (current_creature->hasTrait("P"))
    {
      current_creature->takeDamage(1);
      game.printMessage("I_POISONED");
      if (current_creature->getCurrentHealth() <= 0)
      {
        game.getRidOfDeadCreatures();
      }
    }
    (void)current_zone;
    (void)current_slot;
  };

  for (int i = 0; i < ZONE_SIZE_; ++i)
  {
    if (battle_zone_[i])
    {
      handleCreatureTraits(battle_zone_[i], battle_zone_, i);
    }
  }
  for (int i = 0; i < ZONE_SIZE_; ++i)
  {
    if (field_zone_[i])
    {
      handleCreatureTraits(field_zone_[i], field_zone_, i);
    }
  }
}

std::shared_ptr<Creature> Player::getFieldCreature(int slot)
{
  if (slot >= 0 && slot < ZONE_SIZE_)
  {
    return field_zone_[slot];
  }
  return nullptr;
}

std::shared_ptr<Creature> Player::getBattleCreature(int slot)
{
  if (slot >= 0 && slot < ZONE_SIZE_)
  {
    return battle_zone_[slot];
  }
  return nullptr;
}

void Player::removeFieldCreature(int slot)
{
  if (slot >= 0 && slot < ZONE_SIZE_)
  {
    field_zone_[slot] = nullptr;
  }
}

void Player::removeBattleCreature(int slot)
{
  if (slot >= 0 && slot < ZONE_SIZE_)
  {
    battle_zone_[slot] = nullptr;
  }
}

int Player::getHealth() const
{
  return health_;
}
int Player::getMana() const
{
  return current_mana_;
}

const Deck &Player::getDeck() const
{
  return deck_;
}
const Hand &Player::getHand() const
{
  return hand_;
}
Hand &Player::getHandNonConst()
{
  return hand_;
}
const Graveyard &Player::getGraveyard() const
{
  return graveyard_;
}

Graveyard &Player::getGraveyardNonConst()
{
  return graveyard_;
}

std::vector<std::shared_ptr<Creature>> &Player::getFieldZone()
{
  return field_zone_;
}
std::vector<std::shared_ptr<Creature>> &Player::getBattleZone()
{
  return battle_zone_;
}

int Player::getManaPoolSize() const
{
  return mana_pool_size_;
}

int Player::getPlayerID() const
{
  return player_id_;
}

std::vector<std::shared_ptr<Card>> &Player::getCardsOnBoard()
{
  return onboard_cards_;
}
