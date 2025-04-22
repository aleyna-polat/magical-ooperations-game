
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

A Card can be a creature, these can be places on the board and later used in battle.
A Creature costs Mana (Base class)
A Creature has Health and Attack
Creatures have Traits
Health, Attack, Traits have a current and a base version
When a creature enters a player's hand (e.g. through drawing a card, or through a spell) or the board (e.g. through a `creature` command, or through a spell), its current health is set to its base health.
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