#pragma once
#include <string>
#include <iostream>

using namespace std;

class Enemy {
private:
    string name; //enemy's name
    string description; //description of the enemy
    int health;  //enemy's health

public:
    // Constructor to initialize an enemy
    Enemy(string n, string d, int h) {
        name = n;
        description = d;
        health = h;
    }

    string getName() const {  //getter for name of enenmy
        return name; 
    }

    string getDescription() const {  //getter for description for enemy
        return description; 
    }

    int getHealth() const { //getter for enemy health
        return health; 
    }

    void takeDamage(int damage) { //function for the damage of the enemy
        health -= damage;  //decrease the enemy's health by the damage value
        if (health < 0) //check if health is less than zero
            health = 0; //set health equal to zero
    }

    bool isDefeated() const {    //check if the enemy is defeated
        return health == 0; //returns the health of the enemy as zero
    }
};