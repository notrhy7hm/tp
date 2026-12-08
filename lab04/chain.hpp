#pragma once
#include <iostream>

struct Move {
    int x, y;
    bool correctTurn;
    bool kingSafe;
};

class MoveHandler {
    MoveHandler* next_ = nullptr;

public:
    virtual ~MoveHandler() = default;

    MoveHandler& setNext(MoveHandler* next) {
        next_ = next;
        return *next_;
    }

    virtual bool handle(const Move& move) {
        return next_ ? next_->handle(move) : true;
    }
};

class BoundsHandler : public MoveHandler {
public:
    bool handle(const Move& move) override {
        if (move.x < 0 || move.x >= 8 ||
            move.y < 0 || move.y >= 8) {
            std::cout << "Move out of bounds\n";
            return false;
        }
        return MoveHandler::handle(move);
    }
};

class TurnHandler : public MoveHandler {
public:
    bool handle(const Move& move) override {
        if (!move.correctTurn) {
            std::cout << "Not your turn\n";
            return false;
        }
        return MoveHandler::handle(move);
    }
};

class KingSafetyHandler : public MoveHandler {
public:
    bool handle(const Move& move) override {
        if (!move.kingSafe) {
            std::cout << "King is under attack\n";
            return false;
        }
        return MoveHandler::handle(move);
    }
};