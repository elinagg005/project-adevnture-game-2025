#pragma once
#include "Item.h"
#include "Enemy.h"
#include <vector>
#include <string>
#include <iostream>

using namespace std;

class Room {
private:
    //private variables for the room class
    string name;
    string description;
    vector<Item*> items; //create list of items
    Enemy* enemy; //enemy variable using a pointer
    vector<pair<string, Room*>> neighbors; //create a vevtor for each room for the neighbors ~ used gpt

public:
    Room(string n, string d) { //constructor to hold the parameter values of each private variable
        name = n;
        description = d;
        enemy = nullptr; //set enemy to nullptr since default is empty
    }

    void addItem(string itemName, Item* item) { //add item function to add to the room
        items.push_back(item); //add item to the room by default
    }

    void addEnemy(Enemy* newEnemy) { //add enemy function to add to the room
        enemy = newEnemy; //add enemy to the room
    }

    void removeEnemy() { //remove enemy function after player defeats the enemy so they can move to the next room
        enemy = nullptr; //removes enemy from the room by setting it to an empty value(null)
    }

    void removeItem(Item* item) { //remove item functionm that points to the address of the item when found to remove
        items.erase(remove(items.begin(), items.end(), item), items.end()); //remove item from the room ~ used gpt
    }

    void addNeighbor(string direction, Room* room) { //add neighbor function to create neighboring rooms for each part of the maze
        neighbors.push_back(make_pair(direction, room)); //connect rooms ~ used gpt
    }

    //function to get a neighboring room based on the given direction
    Room* getNeighbor(string direction) {
        for (auto& neighbor : neighbors) { //loop through each neighbor in the neighbors map
            if (neighbor.first == direction) { //check if the direction matches the current neighbor's key
                return neighbor.second; //return the corresponding room in the specified direction
            }
        }
        return nullptr; //return nullptr if no valid neighboring room is found in the given direction
    }

    //function to get the name of the room
    string getName() const {
        return name; //return the name of the room
    }

    //function to get the description of the room
    string getDescription() const {
        return description; //return the room's description
    }

    //function to retrieve the list of items present in the room
    vector<Item*> getItems() {
        return items; //return the vector containing pointers to the items in the room
    }

    //function to get the enemy present in the room (if any)
    Enemy* getEnemy() {
        return enemy; //return the enemy pointer if an enemy is present in the room
    }
};