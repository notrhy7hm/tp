#pragma once
#include <string>
#include <iostream>

class Character {
    friend class CharacterBuilder;

    std::string name_ = "Unknown";
    std::string weapon_ = "None";
    int hp_ = 100;
    int armor_ = 0;

public:
    void show() const {
        std::cout << "Character: " << name_ << "\n"
                  << "Weapon: " << weapon_ << "\n"
                  << "HP: " << hp_ << "\n"
                  << "Armor: " << armor_ << "\n";
    }
};

class CharacterBuilder {
    Character character_;
public:
    CharacterBuilder& setName(const std::string& name) {
        character_.name_ = name;
        return *this;
    }

    CharacterBuilder& setWeapon(const std::string& weapon) {
        character_.weapon_ = weapon;
        return *this;
    }

    CharacterBuilder& setHP(int hp) {
        character_.hp_ = hp;
        return *this;
    }

    CharacterBuilder& setArmor(int armor) {
        character_.armor_ = armor;
        return *this;
    }

    Character build() {
        return character_;
    }
};