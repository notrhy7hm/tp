#pragma once
#include <array>
#include <string>

class ChessBoard {
    std::array<std::string, 64> squares_;

public:
    ChessBoard() {
        for (int i = 0; i < 64; ++i) {
            squares_[i] = std::string(1, 'a' + i % 8) + std::to_string(i / 8 + 1);
        }
    }

    class Iterator {
        const ChessBoard& board_;
        int index_;
    
    public:
        Iterator(const ChessBoard& board, int index) 
            : board_(board), index_(index) {}
        
        const std::string& operator*() const {
            return board_.squares_[index_];
        }

        Iterator& operator++() {
            ++index_;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return &board_ != &other.board_ || index_ != other.index_;
        }
    };

    Iterator begin() const {
        return Iterator(*this, 0);
    }

    Iterator end() const {
        return Iterator(*this, 64);
    }
};