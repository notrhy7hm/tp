#pragma once
#include <iostream>
#include <string>

class PieceRenderer {
public:
    virtual ~PieceRenderer() = default;

    virtual void render(const std::string& name, 
        const std::string& symbol) const = 0;
};

class TextRenderer : public PieceRenderer {
public:
    void render(const std::string& name, 
        const std::string&) const override {
        std::cout << name << '\n';
    }
};

class UnicodeRenderer : public PieceRenderer {
public:
    void render(const std::string&, 
        const std::string& symbol) const override {
        std::cout << symbol << '\n';
    }
};

class ChessPiece {
protected:
    const PieceRenderer& renderer_;

public:
    explicit ChessPiece(const PieceRenderer& renderer) : renderer_(renderer) {}

    virtual ~ChessPiece() = default;
    virtual void draw() const = 0;
};

class Pawn : public ChessPiece {
public:
    using ChessPiece::ChessPiece;

    void draw() const override {
        renderer_.render("Pawn", "♙");
    }
};

class Knight : public ChessPiece {
public:
    using ChessPiece::ChessPiece;

    void draw() const override {
        renderer_.render("Knight", "♘");
    }
};

class Bishop : public ChessPiece {
public:
    using ChessPiece::ChessPiece;

    void draw() const override {
        renderer_.render("Bishop", "♗");
    }
};

class Rook : public ChessPiece {
public:
    using ChessPiece::ChessPiece;

    void draw() const override {
        renderer_.render("Rook", "♖");
    }
};

class Queen : public ChessPiece {
public:
    using ChessPiece::ChessPiece;

    void draw() const override {
        renderer_.render("Queen", "♕");
    }
};

class King : public ChessPiece {
public:
    using ChessPiece::ChessPiece;

    void draw() const override {
        renderer_.render("King", "♔");
    }
};
