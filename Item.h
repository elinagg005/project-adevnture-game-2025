#pragma once
#include <string>
#include <iostream>
using namespace std;

class Item {
private:
    string name;
    string description;
    int weight;  //add weight property to each item in the player inventory

public:
 
    Item(string itemName, string itemDescription, int itemWeight) { //constructor 
        name = itemName;
        description = itemDescription;
        weight = itemWeight;
    }


    string getName() const { //getter for the name of the item
        return name;  
    }
    string getDescription() const {  //getter for the description of the item
        return description;
    }
    int getWeight() const { //getter for the weight of the item
        return weight; 
    }
};
