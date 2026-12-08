#pragma once
#include <iostream>
#include <memory>
#include <utility>

class ChessStrategy {
public:
    virtual ~ChessStrategy() = default;
    virtual void makeMove() = 0;
};

class AggressiveStrategy : public ChessStrategy {
public:
    void makeMove() override {
        std::cout << "Making an aggressive move\n";
    }
};

class DefensiveStrategy : public ChessStrategy {
public:
    void makeMove() override {
        std::cout << "Making a defensive move\n";
    }
};

class PositionalStrategy : public ChessStrategy {
public:
    void makeMove() override {
        std::cout << "Making a positional move\n";
    }
};

class ChessBot {
    std::unique_ptr<ChessStrategy> strategy_;

public:
    explicit ChessBot(std::unique_ptr<ChessStrategy> strategy)
        : strategy_(std::move(strategy)) {}

    void setStrategy(std::unique_ptr<ChessStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    void makeMove() {
        strategy_->makeMove();
    }
};