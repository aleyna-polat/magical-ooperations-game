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
  ///------------------------------------------------------------------------------------------------------------------
  /// @brief  Default constructor for Graveyard.
  ///
  Graveyard();

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief  Default destructor for Graveyard.
  ///
  ~Graveyard() = default;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief The copy constructor is deleted explicitly.
  /// @param g Reference to the Graveyard class
  ///
  Graveyard(const Graveyard &g) = delete;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function adds a creature card to the graveyard.
  ///
  /// @param card - pointer to the creature to be added
  ///
  void addCard(std::shared_ptr<Creature> card);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function searches for a creature in the graveyard by its ID.
  ///
  /// @param cardId - ID of the creature to find
  /// @return pointer to the found creature, nullptr if not found
  ///
  std::shared_ptr<Creature> getCard(const std::string &cardID);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function removes a creature from the graveyard.
  ///
  /// @param card - pointer to the creature to be removed
  /// @return true if the card is found and removed, false otherwise
  ///
  bool removeCard(Creature *card);

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function prints all creature cards in the graveyard.
  ///
  void printGraveyard() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function checks if the graveyard is empty.
  ///
  /// @return true if the graveyard is empty, false otherwise
  ///
  bool isEmpty() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function returns a vector with all the Creatures currently in the Graveyard.
  ///
  /// @return vector with all the Creatures in the Graveyard
  ///
  int getGraveyardSize() const;

  ///------------------------------------------------------------------------------------------------------------------
  /// @brief This function returns all creature cards in the graveyard.
  ///
  /// @return reference to the list of creature cards
  ///
  const std::vector<std::shared_ptr<Creature>> &getCreaturesInGraveyard() const;
};

#endif
