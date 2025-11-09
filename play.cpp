#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <memory>
#include <stdexcept>
#include <sstream>
#include "pieces.hpp"

using namespace std;

class ChessBoard {
private:
    Board board;
    bool isWhiteTurn;
    
    static bool isValidCoordinate(int row, int col) {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    struct Move {
        int fromRow, fromCol, toRow, toCol;
        
        static Move parseMove(const string& from, const string& to) {
            if (from.length() != 2 || to.length() != 2) {
                throw InvalidMoveException("Invalid move format");
            }

            Move move;
            move.fromCol = from[0] - 'a';
            move.fromRow = 8 - (from[1] - '0');
            move.toCol = to[0] - 'a';
            move.toRow = 8 - (to[1] - '0');

            if (!isValidCoordinate(move.fromRow, move.fromCol) || 
                !isValidCoordinate(move.toRow, move.toCol)) {
                throw InvalidMoveException("Move coordinates out of bounds");
            }

            return move;
        }
    };

    void initializeBoard() {
        // Initialize empty board
        board = vector<vector<shared_ptr<Piece>>>(8, vector<shared_ptr<Piece>>(8));

        // Set up white pieces
        board[7][0] = make_shared<Rook>(7, 0, Color::WHITE);
        board[7][1] = make_shared<Knight>(7, 1, Color::WHITE);
        board[7][2] = make_shared<Bishop>(7, 2, Color::WHITE);
        board[7][3] = make_shared<Queen>(7, 3, Color::WHITE);
        board[7][4] = make_shared<King>(7, 4, Color::WHITE);
        board[7][5] = make_shared<Bishop>(7, 5, Color::WHITE);
        board[7][6] = make_shared<Knight>(7, 6, Color::WHITE);
        board[7][7] = make_shared<Rook>(7, 7, Color::WHITE);
        
        for (int i = 0; i < 8; i++) {
            board[6][i] = make_shared<Pawn>(6, i, Color::WHITE);
        }

        // Set up black pieces
        board[0][0] = make_shared<Rook>(0, 0, Color::BLACK);
        board[0][1] = make_shared<Knight>(0, 1, Color::BLACK);
        board[0][2] = make_shared<Bishop>(0, 2, Color::BLACK);
        board[0][3] = make_shared<Queen>(0, 3, Color::BLACK);
        board[0][4] = make_shared<King>(0, 4, Color::BLACK);
        board[0][5] = make_shared<Bishop>(0, 5, Color::BLACK);
        board[0][6] = make_shared<Knight>(0, 6, Color::BLACK);
        board[0][7] = make_shared<Rook>(0, 7, Color::BLACK);
        
        for (int i = 0; i < 8; i++) {
            board[1][i] = make_shared<Pawn>(1, i, Color::BLACK);
        }
    }

    Board cloneBoard() const {
        Board newBoard(8, vector<shared_ptr<Piece>>(8));
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j]) {
                    newBoard[i][j] = board[i][j]->clone();
                }
            }
        }
        return newBoard;
    }

public:
    ChessBoard() : isWhiteTurn(true) {
        initializeBoard();
    }

    void displayBoard() const {
        cout << "\n  a b c d e f g h\n";
        for (int i = 0; i < 8; i++) {
            cout << 8 - i << " ";
            for (int j = 0; j < 8; j++) {
                if (!board[i][j]) {
                    cout << ". ";
                } else {
                    cout << board[i][j]->getSymbol() << " ";
                }
            }
            cout << 8 - i << endl;
        }
        cout << "  a b c d e f g h\n\n";
    }

    bool makeMove(const string& from, const string& to) {
        try {
            Move move = Move::parseMove(from, to);

            // Check if there is a piece at the starting position
            if (!board[move.fromRow][move.fromCol]) {
                return false;
            }

            auto piece = board[move.fromRow][move.fromCol];

            // Check if it's the correct player's turn
            if ((isWhiteTurn && piece->getColor() != Color::WHITE) ||
                (!isWhiteTurn && piece->getColor() != Color::BLACK)) {
                return false;
            }

            // Check if the move is valid for the piece
            if (!piece->isValidMove(move.toRow, move.toCol, board)) {
                return false;
            }

            // Check if this move would put or leave the king in check
            if (!canMoveToPreventCheck(move.fromRow, move.fromCol, move.toRow, move.toCol, piece->getColor())) {
                return false;
            }

            // Make the move
            board[move.toRow][move.toCol] = piece;
            board[move.fromRow][move.fromCol].reset();
            piece->setPosition(move.toRow, move.toCol);

            // Switch turns
            isWhiteTurn = !isWhiteTurn;
            return true;
        } catch (const InvalidMoveException& e) {
            return false;
        }
    }

    bool isWhitesMove() const {
        return isWhiteTurn;
    }

    bool isInCheck(Color color) const {
        // Find the king's position
        int kingRow = -1, kingCol = -1;
        for (int i = 0; i < 8 && kingRow == -1; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j] && board[i][j]->getSymbol() == (color == Color::WHITE ? 'K' : 'k')) {
                    kingRow = i;
                    kingCol = j;
                    break;
                }
            }
        }

        if (kingRow == -1) return false;

        // Check if any opponent's piece can capture the king
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j] && board[i][j]->getColor() != color) {
                    if (board[i][j]->isValidMove(kingRow, kingCol, board)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool isCheckmate(Color color) const {
        if (!isInCheck(color)) return false;

        // Try all possible moves for all pieces of the given color
        for (int fromRow = 0; fromRow < 8; fromRow++) {
            for (int fromCol = 0; fromCol < 8; fromCol++) {
                if (board[fromRow][fromCol] && board[fromRow][fromCol]->getColor() == color) {
                    for (int toRow = 0; toRow < 8; toRow++) {
                        for (int toCol = 0; toCol < 8; toCol++) {
                            if (canMoveToPreventCheck(fromRow, fromCol, toRow, toCol, color)) {
                                return false;
                            }
                        }
                    }
                }
            }
        }
        return true;
    }

    bool isStalemate(Color color) const {
        if (isInCheck(color)) return false;

        // Check if there are any legal moves
        for (int fromRow = 0; fromRow < 8; fromRow++) {
            for (int fromCol = 0; fromCol < 8; fromCol++) {
                if (board[fromRow][fromCol] && board[fromRow][fromCol]->getColor() == color) {
                    for (int toRow = 0; toRow < 8; toRow++) {
                        for (int toCol = 0; toCol < 8; toCol++) {
                            if (canMoveToPreventCheck(fromRow, fromCol, toRow, toCol, color)) {
                                return false;
                            }
                        }
                    }
                }
            }
        }
        return true;
    }

private:
    bool canMoveToPreventCheck(int fromRow, int fromCol, int toRow, int toCol, Color color) const {
        // Create a copy of the board to test the move
        Board tempBoard = cloneBoard();
        
        // Make the move on the temporary board
        auto piece = tempBoard[fromRow][fromCol];
        if (!piece || !piece->isValidMove(toRow, toCol, tempBoard)) {
            return false;
        }

        tempBoard[toRow][toCol] = piece;
        tempBoard[fromRow][fromCol].reset();
        piece->setPosition(toRow, toCol);

        // Check if the king would be in check after the move
        bool kingInCheck = false;
        int kingRow = -1, kingCol = -1;

        // Find the king's position on the temporary board
        for (int i = 0; i < 8 && kingRow == -1; i++) {
            for (int j = 0; j < 8; j++) {
                if (tempBoard[i][j] && tempBoard[i][j]->getSymbol() == (color == Color::WHITE ? 'K' : 'k')) {
                    kingRow = i;
                    kingCol = j;
                    break;
                }
            }
        }

        // Check if any opponent's piece can capture the king
        for (int i = 0; i < 8 && !kingInCheck; i++) {
            for (int j = 0; j < 8; j++) {
                if (tempBoard[i][j] && tempBoard[i][j]->getColor() != color) {
                    if (tempBoard[i][j]->isValidMove(kingRow, kingCol, tempBoard)) {
                        kingInCheck = true;
                        break;
                    }
                }
            }
        }

        return !kingInCheck;
    }
};

int main() {
    ChessBoard board;
    string from, to;

    cout << "Welcome to Command Line Chess!\n";
    cout << "Enter moves in the format 'e2 e4' (from to)\n";
    cout << "Type 'quit' to exit\n\n";

    while (true) {
        board.displayBoard();
        Color currentPlayer = board.isWhitesMove() ? Color::WHITE : Color::BLACK;
        
        // Check for checkmate or stalemate
        if (board.isCheckmate(currentPlayer)) {
            cout << (currentPlayer == Color::WHITE ? "Black" : "White") << " wins by checkmate!\n";
            break;
        } else if (board.isStalemate(currentPlayer)) {
            cout << "Game drawn by stalemate!\n";
            break;
        }
        
        // Display check status
        if (board.isInCheck(currentPlayer)) {
            cout << "Check!\n";
        }
        
        cout << (board.isWhitesMove() ? "White" : "Black") << "'s turn. Enter move: ";
        
        cin >> from;
        if (from == "quit") break;
        
        cin >> to;
        if (to == "quit") break;

        if (!board.makeMove(from, to)) {
            cout << "Invalid move! Try again.\n";
        }
    }

    return 0;
}