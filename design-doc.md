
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


### Classes
- **`Card`** (Abstract Base Class):
    - **Purpose**: Base class that represents all cards. 
    - **Key Members**:
        - Variables: 
	        - `const std::string cardId`, 
	        - `const std::string cardName` 
	        - `int manaCost` (maybe different for variable mana cost)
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
	        - `attack(Creature* target)`, 
		    - `attackPlayer(Player* target)`
		    - `takeDamage(int amount)`
			- `addTrait(Trait trait)`
			- `removeTrait(Trait trait)`
			- `hasTrait(Trait trait)`
			- `resetTo baseHP/Attack/Traits()`
			- `heal(int amount)`
- **`Spell`** (Inherits from `Card`):
    - **Purpose**: Represents a spell card with an effect. 
    - **Key Members**:
        - Variables: 
	        - `SpellType type` (General, Target, Graveyard)
	        - `Effect effectFunction` (or similar mechanism)
        - Methods: 
	        - `cast(Game* game, Player* caster, ...)`
- **`Deck`**:
	- **Purpose**: Represents the draw pile of a Player
	- **Key Members**:
	    - Variables: 
		    -`std::vector<Card*> cards`
	    - Methods: 
			- `shuffle()`
			- `draw()`
			- `isEmpty()`
- **`Board`**:
	- **Purpose**: Represents the game board, containing the Field Zones and Battle Zones for both players. Manages card placement and movement between zones.
	- **Key Members**:
	    - Variables: 
		    - `std::vector<Creature*> player1FieldZone`
		    - `std::vector<Creature*> player2FieldZone`
		    - `std::vector<Creature*> player1BattleZone`
		    - `std::vector<Creature*> player2BattleZone` 
	    - Methods: 
		    - `placeCreature(Player* player, Creature* creature, int fieldSlot)`
		    - `moveCreatureToBattle(Player* player, int fieldSlot, int battleSlot)`
		    - `getCreatureAt(Player* player, ZoneType zone, int slot)`
		    - `clearBattleZones()`
		    - `removeTemporaryCreatures()`
		    - `returnCreaturesToField()`
- **`Hand`**:
	- **Purpose**: Represents the Cards currently held by a Player.
	- **Key Members**:
	    - Variables: 
		    - `std::vector<Card*> cards`
	    - Methods: 
			- `addCard(Card* card)` 
			- `removeCard(Card* card)`
			- `getCard(std::string cardId)`
			- `getCards()`
			- `printHand()`
- **`Graveyard`**:
	- **Purpose**: Represents the dead Creatures of a Player
	- **Key Members**:
	    - Variables: 
		    - `std::vector<Creature*> cards`
		- Methods: 
			- `addCard(Creature* card)`
			- `getCard(std::string cardId)`
			- `removeCard(Creature* card)`
			- `getCards()`
			- `printGraveyard()`
- **`Player`**:
	- **Purpose**: Represents a Player in the Game, the class holds all relevant data. Like Health, Mana, Draw pile, Graveyard, Hand...
	- **Key Members**:
	    - Variables: 
		    - `int health`
		    - `int currentMana`
		    - `int manaPoolSize`
		    - `Deck deck`
		    - `Hand hand`
		    - `Graveyard graveyard`
		    - `bool redrawDisabled`
	    - Methods: 
		    - `drawCard()`
		    - `playCreature(Card* card, int slot)`
		    - `playSpell(Card* card, ...)`
		    - `takeDamage(int amount)`
		    - `addMana(int amount)`
		    - `heal(int amount)`
		    - `canRedraw()`
		    - `disableRedraw()`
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
		    - `int initialHealth`,
		    - `int maxRounds`, 
		    - `int deckSize`, 
		    - `int initialMana`
	    - Methods: 
		    - `loadGameConfig(const std::string& filePath)`
		    - `loadDeck(const std::string& deckString)`
- **`MessageConfig`**:
- **`InputParser`**:

### Enums
```cpp
enum class ZoneType {
    FIELD,
    BATTLE
};
```
