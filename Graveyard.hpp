//---------------------------------------------------------------------------------------------------------------------
//
// The Graveyard class represents the dead creatures of a Player
//
//---------------------------------------------------------------------------------------------------------------------

#ifndef GRAVEYARD_HPP
#define GRAVEYARD_HPP
#include "Creature.hpp"
#include <memory>
#include <string>
#include <vector>

class Graveyard
{
private:
  std::vector<std::unique_ptr<Creature>> cards_;

public:
  // Default constructor and destructor
  Graveyard();
  ~Graveyard() = default;

  // The copy constructor is deleted explicitly.
  Graveyard(const Graveyard &g) = delete;

  //------------------------------------------------------------------------------------------------------------------
  // This function adds a creature card to the graveyard.
  //
  // @param card - pointer to the creature to be added
  //
  void addCard(std::unique_ptr<Creature> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function searches for a creature in the graveyard by its ID
  //
  // @param cardId - ID of the creature to find
  // @return pointer to the found creature, nullptr if not found
  //
  Creature *getCard(const std::string &cardID) const;

  //------------------------------------------------------------------------------------------------------------------
  // This function removes a creature from the graveyard
  //
  // @param card - pointer to the creature to be removed
  // @return true if the card is found and removed, false otherwise
  //
  bool removeCard(std::unique_ptr<Creature> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function prints all creature cards in the graveyard
  //
  void printGraveyard() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function checks if the graveyard is empty
  //
  // @return true if the graveyard is empty, false otherwise
  //
  bool isEmpty() const;

  //------------------------------------------------------------------------------------------------------------------
  // This fumction returns a vector with all the Creatures currently in the Graveyard
  //
  // @return vector with all the Creatures in the Graveyard
  int getGraveyardSize() const;
  const std::vector<std::unique_ptr<Creature>> &getCreaturesInGraveyard() const;
  
  //see spell revive
  std::unique_ptr<Creature> takeTopCreature();
};

#endif
