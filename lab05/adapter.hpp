#pragma once
#include <string>

class MoveProvider {
public:
    virtual ~MoveProvider() = default;
    virtual std::string getMove() const = 0;
};

class ExternalChessEngine {
public:
    std::string bestMove() const {
        return "e2e4";
    }
};

class EngineAdapter : public MoveProvider {
    ExternalChessEngine engine_;

public:
    std::string getMove() const override {
        std::string move = engine_.bestMove();

        return move.substr(0, 2) + "-" + move.substr(2, 2);
    }
};