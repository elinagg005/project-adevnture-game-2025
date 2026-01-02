#include "Room.h" 
#include "Player.h"
#include "Item.h"
#include "Enemy.h"
#include <iostream>
using namespace std;

int main() {
    // Create items for the player to collect
    Item* snakePotion = new Item("Snake Potion", "A potion that makes you immune to snake venom.", 2); // Add snake potion for snake room
    Item* trollSword = new Item("Troll Sword", "A rusty sword, useful against trolls.", 5); // Add troll sword to fight troll
    Item* diamond = new Item("Diamond", "A sparkling diamond, your ticket out of the maze.", 3); // Add diamond to collect to get out of the maze and win the game
    Item* scorpionAntidote = new Item("Scorpion Potion", "A potion that neutralizes scorpion venom.", 2); // Add scorpion potion to protect from venom
    Item* scorpionRepellent = new Item("Scorpion Spray", "A spray that repels scorpions temporarily.", 1); // Add spray to keep scorpions away from player
    Item* torch = new Item("Torch", "A torch to light up the dark Mummy Room and avoid traps.", 1); // Add torch for the mummy room to see the room
    Item* curseRemover = new Item("Mummy's Curse Remover", "A potion that prevents the mummy's curse from damaging you.", 2); // Add mummy potion to keep away from mummy curse

    // Create rooms for the maze
    Room snakeRoom("Level 1", "Room with snakes. This room has many potions."); // Room 1 description of the snake room
    Room trollRoom("Level 2", "Room with a nasty, deadly troll. There is a sword in the corner of the room"); // Room 2 description of troll room
    Room scorpionRoom("Level 3", "Room with venomous scorpions. You can see a scorpion potion and spray"); // Room 3 description of scorpion room
    Room mummyRoom("Level 4", "Room with dangerous mummies that will attack you. You see a torch in the side of the room and next to it, is a mummy curse repellent"); // Room 4 description of mummy room
    Room finalBossRoom("Final Room", "A room with the final boss. Defeat the Boss to collect the diamond. Use your fists to fight. There is no items in the room."); // Room 5 description of final boss

    // Add items for each room for the player to collect
    snakeRoom.addItem("Snake Potion", snakePotion); // Add snake potion to snake room
    trollRoom.addItem("Troll Sword", trollSword); // Add troll sword to troll room
    scorpionRoom.addItem("Scorpion Potion", scorpionAntidote); // Add scorpion potion to scorpion room
    scorpionRoom.addItem("Scorpion Spray", scorpionRepellent); // Add scorpion spray to scorpion room
    mummyRoom.addItem("Torch", torch); // Add torch to mummy room
    mummyRoom.addItem("Mummy's Curse Remover", curseRemover); // Add mummy's curse remover to mummy room
    finalBossRoom.addItem("Diamond", diamond); // Add diamond to the final room

    // Create enemies for each room
    Enemy* troll = new Enemy("Troll", "A nasty troll with a big club.", 30); // Create an enemy object(troll) with description and health level
    Enemy* boss = new Enemy("Boss", "The final boss with a massive sword.", 50); // Create an enemy object(boss) with description and health level
    Enemy* scorpion = new Enemy("Scorpion", "A venomous scorpion", 10); // Create an enemy object(scorpion) with description and health level
    Enemy* mummy = new Enemy("Mummy", "An ancient mummy that curses you with its touch.", 20); // Create an enemy object(mummy) with description and health level

    // Add enemies to rooms
    trollRoom.addEnemy(troll);
    finalBossRoom.addEnemy(boss);
    scorpionRoom.addEnemy(scorpion);
    mummyRoom.addEnemy(mummy);

    // Connect rooms to each other (use compass directions with & to help point to which room address)
    snakeRoom.addNeighbor("north", &trollRoom);
    trollRoom.addNeighbor("south", &scorpionRoom);
    scorpionRoom.addNeighbor("north", &mummyRoom);
    mummyRoom.addNeighbor("south", &finalBossRoom);

    // Create player for game
    Player player("Hero");
    player.setStartingRoom(&snakeRoom); // Set player right away to starting room, which in this case is snake room

    // Game variables
    string action;
    string direction;
    player.displayCurrentRoom(); // Call display current room function for game

    while (true) { // Menu options for game loop
        cout << "\nWhat would you like to do? (move <direction>, fight, collect, quit): " << endl; // Print statement for menu
        cin >> action; // Input for option

        if (action == "quit") { // Check user input if user inputted "quit"
            cout << "Thanks for playing!" << endl; // Print statement
            break; // Break out of if statement to quit
        }
        else if (action == "move") { // Check user input if user inputted "move"
            cin >> direction; // Input for option
            player.move(direction); // Call move function for player to move a certain direction
        }
        else if (action == "fight") { // Check user input if user inputted "fight"
            Enemy* enemy = player.getCurrentRoom()->getEnemy(); // Retrieve the current enemy in the player's room using pointers
            if (enemy != nullptr) { // Check if there is an enemy in the room
                // Logic for the scorpion and mummy rooms
                if (enemy->getName() == "Scorpion") {
                    // Retrieve the player's items for rooms with a scorpion or mummy enemy
                    Item* antidote = player.getItem("Scorpion Potion");
                    Item* repellent = player.getItem("Scorpion Spray");
                    if (antidote != nullptr) {
                        cout << "\nYou use the Scorpion Antidote, protecting yourself from venom!" << endl;
                    }
                    else if (repellent != nullptr) { // Check if the player had the repellent to protect against venom
                        cout << "\nYou use the Scorpion Repellent! The scorpions are temporarily kept at bay." << endl;
                    }
                }
                else if (enemy->getName() == "Mummy") { // Check if the enemy is a mummy
                    // Items to help the player against the mummy and to get through the room
                    Item* curseItem = player.getItem("Mummy's Curse Remover");
                    Item* torchItem = player.getItem("Torch");
                    if (curseItem != nullptr) { // Check if the player had the curse remover to stop the curse damage
                        cout << "\nYou use the Mummy's Curse Remover to stop the curse from hurting you!" << endl;
                    }
                    else if (torchItem != nullptr) { // If the curse remover is not available, checks if the player has a torch
                        cout << "\nYou use the torch to light the room and avoid traps!" << endl;
                    }
                }
                player.fight(enemy); // Starts fight with enemy
            }
            else {
                cout << "No enemy here to fight!" << endl;
            }
        }
        else if (action == "collect") { // If the player chooses to collect an item
            bool itemCollected = false;
            vector<Item*> roomItems = player.getCurrentRoom()->getItems(); // Retrieve the list of items in the current room

            for (auto& item : roomItems) { //iterate through each item in the roomItems vector(items in current room)
                if (item != nullptr) { //check if the items exist
                    if (item->getName() == "Diamond") { //check if the item is the diamond, and if so then player can collect
                        player.collectItem(item); //player collects diamond
                        itemCollected = true; //sets the itemCollected to true, which means that item has been collected
                    }
                    else { //if the item is not the diamond, collect it and print statement
                        player.collectItem(item); //player collects item based off of room
                        cout << "You collect the " << item->getName() << "!" << endl; //output message to player that item is collected
                        itemCollected = true; //sets that an item has been collected
                    }
                }
            }

            if (!itemCollected) { //check if no item was collected
                cout << "\nThere is no item to collect here!" << endl;
            }
        }
        else { //if action input is invalid, print error message
            cout << "Invalid action! Please enter 'move <direction>', 'fight', 'collect', or 'quit'." << endl;
        }
    }

    // Cleanup ~ used gpt
    delete snakePotion;
    delete trollSword;
    delete diamond;
    delete scorpionAntidote;
    delete scorpionRepellent;
    delete torch;
    delete curseRemover;
    delete troll;
    delete boss;
    delete scorpion;
    delete mummy;

    return 0;
}