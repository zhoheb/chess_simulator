#ifndef PIECES_HPP
#define PIECES_HPP

#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <utility>

enum class Color { WHITE, BLACK };

class Piece;
using PiecePtr = std::shared_ptr<Piece>;
using Board = std::vector<std::vector<PiecePtr>>;

class InvalidMoveException : public std::runtime_error {
public:
    explicit InvalidMoveException(const std::string& message) 
        : std::runtime_error(message) {}
};

class Piece {
protected:
    int row;    // 0 - 7
    int col;    // 0 - 7
    Color color;
    char symbol;

public:
    Piece(int r, int c, Color col, char sym) : row(r), col(c), color(col), symbol(sym) {}
    virtual ~Piece() = default;

    // Getters
    int getRow() const { return row; }
    int getCol() const { return col; }
    Color getColor() const { return color; }
    char getSymbol() const { return symbol; }

    // Setters
    void setPosition(int r, int c) { row = r; col = c; }

    // Pure virtual function for move validation
    virtual bool isValidMove(int toRow, int toCol, const Board& board) const = 0;

    // Helper function to check if move is within board bounds
    bool isInBounds(int r, int c) const {
        return r >= 0 && r < 8 && c >= 0 && c < 8;
    }

    // Clone method for making safe copies
    virtual PiecePtr clone() const = 0;

protected:
    // Helper method to check if a path is clear
    bool isPathClear(int toRow, int toCol, const Board& board) const {
        int rowStep = (toRow > row) ? 1 : (toRow < row) ? -1 : 0;
        int colStep = (toCol > col) ? 1 : (toCol < col) ? -1 : 0;

        int currentRow = row + rowStep;
        int currentCol = col + colStep;

        while (currentRow != toRow || currentCol != toCol) {
            if (board[currentRow][currentCol]) {
                return false;
            }
            currentRow += rowStep;
            currentCol += colStep;
        }
        return true;
    }
};

class Pawn : public Piece {
public:
    Pawn(int r, int c, Color col) : Piece(r, c, col, col == Color::WHITE ? 'P' : 'p') {}

    bool isValidMove(int toRow, int toCol, const Board& board) const override {
        if (!isInBounds(toRow, toCol)) return false;

        int direction = (color == Color::WHITE) ? -1 : 1;
        int startRow = (color == Color::WHITE) ? 6 : 1;

        // Basic one square forward move
        if (toCol == col && toRow == row + direction && !board[toRow][toCol]) {
            return true;
        }

        // Initial two square move
        if (row == startRow && toCol == col && toRow == row + 2 * direction &&
            !board[row + direction][col] && !board[toRow][toCol]) {
            return true;
        }

        // Capture moves
        if (toRow == row + direction && (toCol == col - 1 || toCol == col + 1)) {
            if (board[toRow][toCol] && board[toRow][toCol]->getColor() != color) {
                return true;
            }
        }

        return false;
    }

    PiecePtr clone() const override {
        return std::make_shared<Pawn>(*this);
    }
};

class Rook : public Piece {
public:
    Rook(int r, int c, Color col) : Piece(r, c, col, col == Color::WHITE ? 'R' : 'r') {}

    bool isValidMove(int toRow, int toCol, const Board& board) const override {
        if (!isInBounds(toRow, toCol)) return false;
        if (toRow != row && toCol != col) return false;

        if (!isPathClear(toRow, toCol, board)) return false;

        return !board[toRow][toCol] || board[toRow][toCol]->getColor() != color;
    }

    PiecePtr clone() const override {
        return std::make_shared<Rook>(*this);
    }
};

class Knight : public Piece {
public:
    Knight(int r, int c, Color col) : Piece(r, c, col, col == Color::WHITE ? 'N' : 'n') {}

    bool isValidMove(int toRow, int toCol, const Board& board) const override {
        if (!isInBounds(toRow, toCol)) return false;

        int rowDiff = std::abs(toRow - row);
        int colDiff = std::abs(toCol - col);

        if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)) {
            return !board[toRow][toCol] || board[toRow][toCol]->getColor() != color;
        }
        return false;
    }

    PiecePtr clone() const override {
        return std::make_shared<Knight>(*this);
    }
};

class Bishop : public Piece {
public:
    Bishop(int r, int c, Color col) : Piece(r, c, col, col == Color::WHITE ? 'B' : 'b') {}

    bool isValidMove(int toRow, int toCol, const Board& board) const override {
        if (!isInBounds(toRow, toCol)) return false;
        if (std::abs(toRow - row) != std::abs(toCol - col)) return false;

        if (!isPathClear(toRow, toCol, board)) return false;

        return !board[toRow][toCol] || board[toRow][toCol]->getColor() != color;
    }

    PiecePtr clone() const override {
        return std::make_shared<Bishop>(*this);
    }
};

class Queen : public Piece {
public:
    Queen(int r, int c, Color col) : Piece(r, c, col, col == Color::WHITE ? 'Q' : 'q') {}

    bool isValidMove(int toRow, int toCol, const Board& board) const override {
        if (!isInBounds(toRow, toCol)) return false;

        bool isValidDirection = 
            (toRow == row || toCol == col) ||  // Rook-like movement
            (std::abs(toRow - row) == std::abs(toCol - col));  // Bishop-like movement

        if (!isValidDirection) return false;
        if (!isPathClear(toRow, toCol, board)) return false;

        return !board[toRow][toCol] || board[toRow][toCol]->getColor() != color;
    }

    PiecePtr clone() const override {
        return std::make_shared<Queen>(*this);
    }
};

class King : public Piece {
public:
    King(int r, int c, Color col) : Piece(r, c, col, col == Color::WHITE ? 'K' : 'k') {}

    bool isValidMove(int toRow, int toCol, const Board& board) const override {
        if (!isInBounds(toRow, toCol)) return false;

        int rowDiff = std::abs(toRow - row);
        int colDiff = std::abs(toCol - col);

        if (rowDiff <= 1 && colDiff <= 1) {
            return !board[toRow][toCol] || board[toRow][toCol]->getColor() != color;
        }
        return false;
    }

    PiecePtr clone() const override {
        return std::make_shared<King>(*this);
    }
};

#endif // PIECES_HPP