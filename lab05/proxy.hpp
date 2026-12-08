#pragma once
#include <iostream>
#include <string>
#include <unordered_map>

class ChessEngine {
public:
    virtual ~ChessEngine() = default;

    virtual std::string analyze(
        const std::string& position) = 0;
};

class RealChessEngine : public ChessEngine {
public:
    std::string analyze(const std::string& position) override {
        std::cout << "Analyzing position: " << position << '\n';
        return "Evaluation + 0.5";
    }
};

class EngineProxy : public ChessEngine {
    RealChessEngine engine_;
    std::unordered_map<std::string, std::string> cache_;

public:
    std::string analyze(const std::string& position) override {
        auto it = cache_.find(position);

        if (it != cache_.end()) {
            std::cout << "Using cached result\n";
            return it->second;
        }

        std::string result = engine_.analyze(position);
        cache_[position] = result;
    
        return result;
    }
}; 