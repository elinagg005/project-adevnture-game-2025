#pragma once
#include <string>
#include <vector>
#include "Item.h"
#include "Room.h"
#include "Enemy.h"

using namespace std;

class Player {
private:
    string name; //player's name
    Room* currentRoom; //pointer to the current room the player is in
    vector<Item*> inventory; //vector to store the player's collected items
    int health; //player's health
    int damage; //player's damage dealt

public:
    // Constructor
    Player(string n) {
        name = n;
        currentRoom = nullptr; //set currentRoom to empty
        health = 100;
        damage = 20;
    }

    //set the player's starting room
    void setStartingRoom(Room* room) {
        currentRoom = room;
    }

    //get the player's current room
    Room* getCurrentRoom() const {
        return currentRoom;
    }

    //display the current room the player is in
    void displayCurrentRoom() const {
        if (currentRoom) {
            cout << "You are in " << currentRoom->getName() << ": " << currentRoom->getDescription() << endl; //displayed using pointers of functions in room class
        }
        else {
            cout << "The player is not in any room!" << endl;
        }
    }

    void collectItem(Item* item) { //add an item to the player's inventory
        if (item->getName() == "Diamond") {//checks if the diamond is an item
            //make sure the boss is defeated before collecting the diamond
            Enemy* boss = currentRoom->getEnemy();
            if (boss && !boss->isDefeated()) {
                cout << "You must defeat the boss before collecting the Diamond!" << endl;
                return; //stop function execution to prevent collection
            }

            //if boss is defeated, allow diamond collection and declare victory
            cout << "You collected the Diamond! Congratulations, you won the game! Type 'quit' to exit!" << endl;
        }

        inventory.push_back(item); //add item to inventory
        currentRoom->removeItem(item); //remove item from room
    }



    //function to get an item by its name from the player's inventory
    Item* getItem(string itemName) {
        for (auto& item : inventory) { //loop through each item in the inventory
            if (item->getName() == itemName) { //check if the current item's name matches the given item name
                return item; //return the found item
            }
        }
        return nullptr;  // Return nullptr if the item is not found in the inventory
    }

    //function to move the player to another room
    void move(string direction) {
        if (!currentRoom) { //check if player is not in a valid room
            cout << "You are not in a valid room!" << endl; //print error statement
            return;
        }

        //check the player has collected all items in the current room before moving
        if (!currentRoom->getItems().empty()) { //checks if items are empty
            cout << "You cannot move until you collect all items in this room!" << endl; 
            return;
        }

        Room* nextRoom = currentRoom->getNeighbor(direction); //get the next room
        if (nextRoom) { //check statement for the neighboring room
            //drop the last collected item before moving
            if (!inventory.empty()) {
                Item* lastItem = inventory.back();
                inventory.pop_back(); //remove from inventory
                currentRoom->addItem(lastItem->getName(), lastItem); //drop item into the room
                cout << "You dropped " << lastItem->getName() << " before moving to the next room!" << endl; //let's player know that the item is dropped
            }

            currentRoom = nextRoom; //move to the next room
            displayCurrentRoom(); //show the new room description
        }
        else {
            cout << "You can't move in that direction." << endl; // Invalid move
        }
    }

    //function to simulate a fight between the player and an enemy
    void fight(Enemy* enemy) {
        if (!enemy) { //check if the enemy doesn't exists
            cout << "No enemy here to fight!" << endl; //print statement that enemy is not in room
            return;
        }

        cout << "You fight the " << enemy->getName() << "!" << endl; //print statement to fight enemy
        cout << "Your health: " << health << " | Enemy health: " << enemy->getHealth() << endl; //displays enemy and player health

        enemy->takeDamage(damage); //deal damage to the enemy
        health -= 10; //player takes damage(fixed amount)

        cout << "You dealt " << damage << " damage to the " << enemy->getName() << "!" << endl; //displays how much damage is taken to the enemy
        cout << "Your health: " << health << " | Enemy health: " << enemy->getHealth() << endl; //displays health after damage

        if (enemy->isDefeated()) { //check if enemy is defeated
            cout << "You have defeated the " << enemy->getName() << "!" << endl; //let player know that enemy is defeated
            currentRoom->removeEnemy(); //remove enemy from room after defeat
        }
        else {
            cout << "The " << enemy->getName() << " is still alive! Fight the enemy again!" << endl; //let the player know that the enemy is still alive
        }
    }

};