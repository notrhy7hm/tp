#include "singleton.hpp"
#include "factory_method.hpp"
#include "abstract_factory.hpp"
#include "builder.hpp"

int main() {
    std::cout << "SINGLETON\n";

    GameSettings& settings = GameSettings::getInstance();
    settings.setVolume(50);

    std::cout << GameSettings::getInstance().getVolume() << '\n';

    std::cout << "\nFACTORY METHOD\n";

    ArcherFactory archerFactory;
    KnightFactory knightFactory;

    auto archer = archerFactory.createUnit();
    auto knight = knightFactory.createUnit();

    archer->attack();
    knight->attack();


    std::cout << "\nABSTRACT FACTORY\n";

    HumanFactory humanFactory;
    OrcFactory orcFactory;

    auto human = humanFactory.createWarrior();
    auto humanCastle = humanFactory.createCastle();

    auto orc = orcFactory.createWarrior();
    auto orcCastle = orcFactory.createCastle();

    human->attack();
    humanCastle->defend();

    orc->attack();
    orcCastle->defend();


    std::cout << "\nBUILDER\n";

    Character character = CharacterBuilder()
        .setName("Knight")
        .setWeapon("Sword")
        .setHP(150)
        .setArmor(50)
        .build();

    character.show();

    return 0;
}