#include "game.hpp"
#include <iostream>

int main() {
    Archer archer(1, "Archer", 0, 0, 90);
    Unit enemy(2, "Enemy", 5, 5, 80);
    Fort fort(3, "Fort", 2, 2);
    MobileHouse house(4, "Mobile House", 1, 1, true);

    Moveable& mover = archer;
    mover.move(3, 4);
    std::cout << archer.getName() << ": (" << archer.getX() << ", "
            << archer.getY() << ")\n";
    Attacker& attacker = archer;
    attacker.attack(enemy);
    std::cout << "Enemy HP after archer attack: " << enemy.getHp() << '\n';
    fort.build();
    Attacker& cannon = fort;
    cannon.attack(enemy);
    std::cout << "Enemy HP after fort attack: " << enemy.getHp() << '\n';
    cannon.attack(enemy);
    std::cout << "Enemy HP: " << enemy.getHp() << ", alive: "
            << std::boolalpha << enemy.isAlive() << '\n';
    house.move(7, 8);
    std::cout << house.getName() << ": (" << house.getX()
            << ", " << house.getY() << ")\n";
}