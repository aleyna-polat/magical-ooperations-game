#include "HelpCommand.hpp"
#include "Command.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include <iostream>
#include <string>
#include <vector>
HelpCommand::HelpCommand(const std::vector<std::string> &params)
  : Command(params)
{
}

bool HelpCommand::execute(Game &game, Player &player)
{
  (void)player;
  if (!params_.empty())
  {
    game.printMessage("E_INVALID_PARAM_COUNT");
    return false;
  }

  std::cout <<

      "=== Commands ============================================================================\n"
      "- help\n"
      "    Prints this help text.\n"
      "\n"
      "- quit\n"
      "    Terminates the game.\n"
      "\n"
      "- battle <FIELD_SLOT> <BATTLE_SLOT>\n"
      "    Moves a creature from a Field Zone slot into a Battle Zone slot.\n"
      "    <FIELD_SLOT>: Current slot of the creature (F1, ..., F7)\n"
      "    <BATTLE_SLOT>: Battle slot for the creature (B1, ..., B7)\n"
      "\n"
      "- board\n"
      "    Toggles the board printing.\n"
      "\n"
      "- creature <HAND_CARD_ID> <FIELD_SLOT>\n"
      "    Places a creature from your hand into a Field Zone slot.\n"
      "    <HAND_CARD_ID>: The ID of the creature card in your hand\n"
      "    <FIELD_SLOT>: The Field Zone slot to place the creature in\n"
      "\n"
      "- done\n"
      "    Ends your turn for this round.\n"
      "\n"
      "- graveyard\n"
      "    Prints all the cards in your graveyard.\n"
      "\n"
      "- hand\n"
      "    Prints your hand cards.\n"
      "\n"
      "- info <CARD_ID>\n"
      "    Prints card information.\n"
      "    <CARD_ID>: The ID of the card to be inspected\n"
      "\n"
      "- redraw\n"
      "    Discards all hand cards and draws the same amount minus one from your deck.\n"
      "\n"
      "- spell <HAND_CARD_ID> [<TARGET_SLOT>|<GRAVEYARD_CARD_ID>]\n"
      "    Casts a spell from your hand.\n"
      "    <HAND_CARD_ID>: The ID of the spell in your hand\n"
      "    <TARGET_SLOT>: The slot to target with a target spell\n"
      "    <GRAVEYARD_CARD_ID>: The ID of a card in the graveyard to cast a graveyard spell on\n"
      "\n"
      "- status\n"
      "    Prints general information about both players.\n"
      "\n"
      "=========================================================================================\n";

  return false;
}
