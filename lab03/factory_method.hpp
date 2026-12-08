#pragma once
#include <iostream>
#include <memory>

class Unit {
public:
    virtual ~Unit() = default;
    virtual void attack() = 0;
};

class Archer : public Unit {
public:
    void attack() override {
        std::cout << "Archer shoots an arrow\n";
    }
};

class Knight : public Unit {
public:
    void attack() override {
        std::cout << "Knight attacks with a sword\n";
    }
};

class UnitFactory {
public:
    virtual ~UnitFactory() = default;
    virtual std::unique_ptr<Unit> createUnit() = 0;
};

class KnightFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createUnit() override {
        return std::make_unique<Knight>();
    }
};

class ArcherFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createUnit() override {
        return std::make_unique<Archer>();
    }
};