#pragma once
#include <iostream>
#include <memory>

class Warrior {
public:
    virtual ~Warrior() = default;
    virtual void attack() = 0;
};

class Castle {
public:
    virtual ~Castle() = default;
    virtual void defend() = 0;
};

class HumanWarrior : public Warrior {
public:
    void attack() override {
        std::cout << "Human warrior attacks\n";
    }
};

class OrcWarrior : public Warrior {
public:
    void attack() override {
        std::cout << "Orc warrior attacks\n";
    }
};

class HumanCastle : public Castle {
public:
    void defend() override {
        std::cout << "Human castle defends\n";
    }
};

class OrcCastle : public Castle {
public:
    void defend() override {
        std::cout << "Orc castle defends\n";
    }
};

class FactionFactory {
public:
    virtual ~FactionFactory() = default;

    virtual std::unique_ptr<Warrior> createWarrior() = 0;
    virtual std::unique_ptr<Castle> createCastle() = 0;
};

class HumanFactory : public FactionFactory {
public:
    std::unique_ptr<Warrior> createWarrior() override {
        return std::make_unique<HumanWarrior>();
    }

    std::unique_ptr<Castle> createCastle() override {
        return std::make_unique<HumanCastle>();
    }
};

class OrcFactory : public FactionFactory {
public:
    std::unique_ptr<Warrior> createWarrior() override {
        return std::make_unique<OrcWarrior>();
    }

    std::unique_ptr<Castle> createCastle() override {
        return std::make_unique<OrcCastle>();
    }
};