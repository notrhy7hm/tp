#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

class GameObject {
    int id_;
    std::string name_;
    int x_, y_;
protected:
    void setPosition (int x, int y) { x_ = x; y_ = y; }
public:
    GameObject(int id, std::string name, int x, int y)
        : id_(id), name_(std::move(name)), x_(x), y_(y) {}
    virtual ~GameObject() = default;
    int getId() const { return id_; }
    const std::string& getName() const { return name_; }
    int getX() const { return x_; }
    int getY() const { return y_; }
};

class Unit : public GameObject {
    float hp_;
public:
    Unit(int id, std::string name, int x, int y, float hp)
        : GameObject (id, std::move(name), x, y), hp_(hp) {
        if (!std::isfinite(hp) || hp < 0) 
            throw std::invalid_argument("Invalid hp");
    }
    bool isAlive() const { return hp_ > 0; }
    float getHp() const { return hp_; }
    void receiveDamage(float damage) {
        if (!std::isfinite(damage) || damage < 0)
            throw std::invalid_argument("Invalid damage");
        hp_ = std::max(0.0f, hp_ - damage);
    }
};

class Attacker {
public:
    virtual ~Attacker() = default;
    virtual void attack(Unit& unit) = 0;
};

class Moveable {
public:
    virtual ~Moveable() = default;
    virtual void move(int x, int y) = 0;
};

class Archer : public Unit, public Attacker, public Moveable {
public:
    using Unit::Unit;
    void attack(Unit& unit) override {
        if (isAlive() && unit.isAlive() && this != &unit)
            unit.receiveDamage(20.0f);
    }
    void move(int x, int y) override {
        if (isAlive()) setPosition(x, y);
    }
};

class Building : public GameObject {
    bool built_;
public:
    Building(int id, std::string name, int x, int y, bool built = false)
        : GameObject(id, std::move(name), x, y), built_(built) {}
    bool isBuilt() const { return built_; }
    void build() { built_ = true; }
};

class Fort : public Building, public Attacker {
public:
    using Building::Building;
    void attack(Unit& unit) override {
        if (isBuilt() && unit.isAlive()) unit.receiveDamage(50.0f);
    }
};

class MobileHouse : public Building, public Moveable {
public:
    using Building::Building;
    void move(int x, int y) override {
        if (isBuilt()) setPosition(x, y);
    }
};
