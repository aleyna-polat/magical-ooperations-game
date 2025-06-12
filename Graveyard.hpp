//---------------------------------------------------------------------------------------------------------------------
//
// The Graveyard class represents the dead creatures of a Player
//
// Tutor: Michael Guttmann
//
// Authors: Aleyna, Bernhard, Thomas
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
  std::vector<std::shared_ptr<Creature>> cards_;

public:
  //------------------------------------------------------------------------------------------------------------------
  // Constructor and Destructor are set to default. The copy constructor is deleted explicitly.
  //
  Graveyard();
  ~Graveyard() = default;
  Graveyard(const Graveyard &g) = delete;

  //------------------------------------------------------------------------------------------------------------------
  // This function adds a creature card to the graveyard.
  //
  // @param card - pointer to the creature to be added
  //
  void addCard(std::shared_ptr<Creature> card);

  //------------------------------------------------------------------------------------------------------------------
  // This function searches for a creature in the graveyard by its ID.
  //
  // @param cardId - ID of the creature to find
  // @return pointer to the found creature, nullptr if not found
  //
  std::shared_ptr<Creature> getCard(const std::string &cardID);

  //------------------------------------------------------------------------------------------------------------------
  // This function removes a creature from the graveyard.
  //
  // @param card - pointer to the creature to be removed
  // @return true if the card is found and removed, false otherwise
  //
  bool removeCard(Creature *card);

  //------------------------------------------------------------------------------------------------------------------
  // This function prints all creature cards in the graveyard.
  //
  void printGraveyard() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function checks if the graveyard is empty.
  //
  // @return true if the graveyard is empty, false otherwise
  //
  bool isEmpty() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function returns a vector with all the Creatures currently in the Graveyard.
  //
  // @return vector with all the Creatures in the Graveyard
  //
  int getGraveyardSize() const;

  //------------------------------------------------------------------------------------------------------------------
  // This function returns all creature cards in the graveyard.
  //
  // @return reference to the list of creature cards
  //
  const std::vector<std::shared_ptr<Creature>> &getCreaturesInGraveyard() const;
};

#endif
