
- What is the overall class structure? How do the objects interact with each other?
- How are the players, board and cards represented?
- How is the round structured?
- How are the messages stored internally?
- How are the card decks stored internally?
- How are the hand cards stored internally?
- How are commands read in and handled?
### What is the overall class structure? How do the objects interact with each other?
There is a central `Game` class that manages the game.
The `Game` class stores the 2 `Player` classes and the `Board` class.
The `Game` class also stores a `Config` class that handles the config file and the `MessageConfig` class that handles the configuration for the messages.
Through an `InputParser` class the `Game` class modifies the `Board` and `Player` states.
Each `Player` handles their own `Deck`, `Hand`, and `Graveyard`.
The `Board` class handles the placement of creatures.
The abstract `Card` class lets `Creature` and `Spell` inherit from.
### How are players, board, and cards represented?
The `Player` class handles player Health and Mana as values. And has a `Deck`, `Graveyard`, and `Hand` class. 
The `Board` class has collections of vectors, they represent the 7 slots and 4 fields of the playing field. These slots hold pointers to a `Creature`.
### How is the round structured?
At the start of the round it should be checked if the number of rounds has not exceeded the `maxRounds` variable that has been loaded from the config file. If the number of rounds is odd then the defender and attacker should be switched. After that the `Deck` is checked if it is empty `isEmpty()`. Then every `Player` draws a `Card`.
The first Phase is the **Setup Phase**. Here the `Player` can use commands to get information and alter the `Board` state. First the Attacker until they are `done`, and the the Defender. 
There are also `Traits` that get handled during this Phase. Like:

Regenerate. Whenever its owner ends their turn in a round where the round counter is odd, if this creature is on the board and has less current health than base health, its current health is set to its base health.
or
Poisoned. If this creature is on the board, it loses 1 current health at the end of its owner's turn.

After the Defender has ended their turn with `done` the next phase, **Battle Phase** starts.
During the Battle Phase the attackers slots are evaluated in ascending order, if the slot is empty nothing happens. If there is a `Creature` on the slot the fight is resolved.
After all slots are evaluated the temporary `Creatures` are removed from the `Board`, `removeTemporaryCreatures()`. Then all the `Creatures` return to their respective field zones. Then all `Creatures` with the undying trait in the `Graveyard` are returned to the `Board`. 
## How are the messages stored internally?
During the initialization the messages are loaded from the `messages_config.txt` file. Then the `MessageConfig` class parses the file. 
The messages are stored in a `std::map<std::string, std::string>`. This seems like a good idea since in the config file, the messages already have a key assigned to them. Maybe a method like `getMessage(key)` would be good to retrieve the text associated to a key. 
## How are the card decks stored internally?
First of all, each `Player` has a `Deck` object.
This object has either a `std::vector<Card*>` or even a `std::deque<Card*>` since we only really need to access the first of last `Card` of the `Deck`. 
`Cards` are loaded into the `Deck` from the `game_config.txt` file. The order here is important, the first id is the top `Card` of the `Deck`. 
It would probably be best to use smart pointers to keep track of the lifetime of the `Card` pointers.
## How are the hand cards stored internally?
When a `Player` draws a `Card` from the `Deck` the pointer to that `Card` gets removed from `Deck` and added to `Hand`. If a `Card` is played, it gets removed from the `Hand` and either destroyed if it is a `Spell`, or added to the `Graveyard` if it is a `Creature`.
## How are commands read in and handled?
The command is read though `std::cin`. An input class like `InputHandler`, or something like in A1 with `Command` and `CommandLine` parses it (trims white-spaces, converts it to lower, or uppercase so comparisons can be made, etc). 
It splits the command into the name and parameters (using `std::istreamstream` and `std::readLine`, or similar).
Then the command is validated against the known commands and their parameters. 
- does the command name exist?
- does it have the right number of parameters?
- do the parameters have the right data type?
- is the range of the parameters valid?
- is the command allowed with the current board-state (enough mana, creature in that slot, etc)
If these conditions are not met the corresponding error message should be printed, and the User should be prompted again. 
Lastly, if everything is in order, the Command should be executed. 
## Resolving a fight
`Creatures` in the Field zone are never part of a fight.
1. print `<I_FIGHT>`
2. determine the order of attack 
	1. the **First Strike** trait determines if a `Creature` can attack without retaliation. 
		1. If one `Creature` has **First Strike** it attacks first. Then the associated traits are resolved like **Brutal**, **Lifesteal**, and **Venomous**. If the receiving `Creature`'s life is <= 0, then it wont counter-attack, and the board gets cleaned up
		2. If both or no `Creature` has **First Strike** then the battle happens as normal.
3. execute attacks
	1. print `<D_ATTACK_1>` 
	2. the attackers `Creature` attacks first and reduces the defending `Creature`'s health by its `currentAttack` 
	3. the attacking `Creature`'s traits get applied
		1. **Brutal** (check wehter the defending `Creature`'s life is below 0, if yes, deal the abs of the `Creature`'s life as damage to the other defending player)
		   print `<I_BRUTAL>`
		2. **Lifesteal** (increase the attacking `Creature`'s `currentHealth` by 2)
		   print `<I_LIFESTEAL>`
		3. **Venomous** (apply the **Poisoned** trait to the defending creature)
		   print `<I_VENOMOUS>`
	4. print `<D_ATTACK_2>`
	5. repeat step 2 and 3, but with the roles reversed. (The defending creature still attacks, even if it was killed in the first attack)
	6. check both `Creature`s and move the ones with 0 or less health to the `Graveyard`
	7. check if one of the `Player`s is at 0 or less health. 
		1. if one is, the other wins
		2. if both are, the game ends in a tie.
## Classes
- **`Card`** (Abstract Base Class):
    - **Purpose**: Base class that represents all cards. 
    - **Key Members**:
        - Variables: 
	        - `const std::string cardId_`
	        - `const std::string cardName_` 
	        - `int manaCost_` (maybe different for variable mana cost)
        - Methods: 
	        - `getCardId()`
	        - `getCardName()`
	        - `getManaCost()`
	        - `printCard()`
	        - `getInfo()`
*A Card can be a creature, these can be places on the board and later used in battle.*
*A Creature costs Mana (Base class)*
*A Creature has Health and Attack*
*Creatures have Traits*
*Health, Attack, Traits have a current and a base version*
*When a creature enters a player's hand (e.g. through drawing a card, or through a spell) or the board (e.g. through a `creature` command, or through a spell), its current health is set* to its base health.
- **`Creature`** (Inherits from `Card`):
    - **Purpose**: Represents a creature card. With health, attack, and Traits.
    - **Key Members**:
        - Variables: 
			- `const int baseAttack`
			- `int currentAttack`
			- `const int baseHealth`
			- `int currentHealth`
			- `const std::set<Trait> baseTraits`
			- `std::set<Trait> currentTraits`
        - Methods: 
	        - `attack(Creature* target)`
		    - `takeDamage(int amount)`
		    - `heal(int amount)`
			- `addTrait(Trait trait)`
			- `hasTrait(Trait trait)`
- **`Spell`** (Inherits from `Card`):
    - **Purpose**: Represents a spell card with an effect. 
    - **Key Members**:
        - Variables: 
	        - `SpellType type` (General, Target, Graveyard)
        - Methods: 
	        - `cast(Game* game, Player* caster, ...)`
- **`Deck`**:
	- **Purpose**: Represents the draw pile of a Player
	- **Key Members**:
	    - Variables: 
		    -`std::deque<Card*> cards_`
	    - Methods: 
			- `draw()`
			- `addCardToBottom(Card*)`
			- `isEmpty()`
- **`Board`**:
	- **Purpose**: Represents the game board, containing the Field Zones and Battle Zones for both players. Manages card placement and movement between zones.
	- **Key Members**:
	    - Variables: 
					//field and battle zone moved to player 
	    - Methods: 
					//i think these methods should also be moved to player
		    - `placeCreature(Player* player, Creature* creature, int fieldSlot)`
		    - `moveCreatureToBattle(Player* player, int fieldSlot, int battleSlot)`
		    - `getCreatureAt(Player* player, ZoneType zone, int slot)`
		    - `clearBattleZones()`
		    - `returnCreaturesToField()`
- **`Hand`**:
	- **Purpose**: Represents the Cards currently held by a Player.
	- **Key Members**:
	    - Variables: 
		    - `std::vector<Card*> cards_`
	    - Methods: 
			- `addCard(Card* card)` 
			- `removeCard(Card* card)`
			- `getCard(std::string cardId)`
			- `printHand()`
			- `isEmpty()`
- **`Graveyard`**:
	- **Purpose**: Represents the dead Creatures of a Player
	- **Key Members**:
	    - Variables: 
		    - `std::vector<Creature*> cards_`
		- Methods: 
			- `addCard(Creature* card)`
			- `getCard(std::string cardId)`
			- `removeCard(Creature* card)`
			- `printGraveyard()`
			- `isEmpty()`
- **`Player`**:
	- **Purpose**: Represents a Player in the Game, the class holds all relevant data. Like Health, Mana, Draw pile, Graveyard, Hand...
	- **Key Members**:
	    - Variables: 
		    - `int health_`
		    - `int currentMana_`
		    - `int manaPoolSize_`
		    - `Deck deck_`
		    - `Hand hand_`
		    - `Graveyard graveyard_`
		    - `bool redrawDisabled_`
				- `std::vector<Creature*> fieldZone_`
		    - `std::vector<Creature*> battleZone_`
	    - Methods: 
		    - `drawCard()`
		    - `playCreature(Card* card, int slot)`
		    - `playSpell(Card* card, ...)`
		    - `takeDamage(int amount)`
		    - `heal(int amount)`
		    - `canRedraw()`
		    - `toggleRedraw()`
		    - `addToGraveyard(Creature* creature)`
- **`Game`**:
	- **Purpose**: Manages the overall game flow, including rounds, turns, players, and the game state. It coordinates interactions between different game components.
	- **Key Members**:
	    - Variables: 
		    - `Player player1`
		    - `Player player2`
		    - `Board board`
		    - `int currentRound`
		    - `Player* attacker`
		    - `Player* defender`
		    - `bool isGameOver`
		    - `Config gameConfig`
		    - `MessageConfig messageConfig`
	    - Methods: 
		    - `runGame()`
		    - `startGame()`
		    - `nextRound()`
		    - `switchRoles()`
		    - `handleTurn(Player* currentPlayer)`
		    - `startBattlePhase()`
		    - `checkGameOver()`
		    - `printBoard()`
		    - `loadConfigs()`
- **`Config`**:
	- **Purpose**: Handles parsing the game configuration file (`GAME`) and loading card definitions.
	- **Key Members**:
	    - Variables: 
		    - `int initialHealth`
		    - `int maxRounds`
		    - `int deckSize`
		    - `int initialMana`
	    - Methods: 
		    - `loadGameConfig(const std::string& filePath)`
		    - `loadDeck(const std::string& deckString)`
- **`MessageConfig`**:
	- **Purpose:** Loads the messages and keys from the config file and stores them in a map for further use.
	- **Key Members:**
		- Variables
			- `std::map<std::string KEY, std::string MESSAGE> messages`
		- Methods:
			- `loadMessageConfig(const std::string& filepath)`
			- `getMessageFromKey(std::string&)`
- **`CommandLine`**:
	- **Purpose:** Makes the user input usable (tokenizes it) and makes a command object for later use (repurposed - a1)
	- **Key Members:**
		- Variables
			- 
		- Methods
			- `Command readCommand()`
			- `void removeLeadingWhitespace(std::string &s)`			
			- `void removeTrailingWhitespaces(std::string &s)`
			- `void removeWhitespacesAtEnds(std::string &s)`
			- `void stringToVector(const std::string &s, std::vector<std::string> &out, char delimiter)`
- **`Command`**:
	- **Purpose:** Command Objects are used to work with user input suhc as accessing parameters for the specified command
	- **Key Members:**
		- Variables
			- `std::string type`
			- `std::string parameters`
		- Methods
			- `Command(std::vector<std::string>& tokens)`	
			- `Command(CommandType type)`
			- `CommandType getType`
			- `bool isQuit()`
			- `std::vector<std::string>& getParameters()`
			- `void setType(CommandType t)`

## Enums
```cpp
enum class ZoneType {
    FIELD,
    BATTLE
};

enum PlayerRole {
  ATTACKER
  DEFENDER
};

enum CardType {
  CREATURE
  SPELL
};

enum SpellType {
  GENERAL
  TARGET
  GRAVEYARD
};

enum Trait {
  BRUTAL
  CHALLENGER
  FIRST_STRIKE
  HASTE
  LIFESTEAL
  POISONED
  REGENERATE
  TEMPORARY
  UNDYING
  VENOMOUS
};

enum ZoneType {
  FIELD
  BATTLE
};

enum MessagePrefix {
  INFO
  ERROR
  NONE
};

enum CommandType {
  QUIT_EOF
  HELP
  GRAVEYARD
  BOARD
  HAND
  INFO
  REDRAW
  STATUS
  DONE
  BATTLE
  CREATURE
  SPELL 
};

```
