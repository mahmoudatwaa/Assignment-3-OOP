#include "FourByFour_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== FourByFourBoard ====================

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!move.has_origin()) return false;

    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();

    if (!in_bounds(fx, fy) || !in_bounds(x, y))
        return false;

    if (board[fx][fy] != sym) return false;
    if (board[x][y] != BLANK) return false;

    if (!((x == fx && (y == fy + 1 || y == fy - 1)) ||
          (y == fy && (x == fx + 1 || x == fx - 1))))
        return false;

    board[fx][fy] = BLANK;
    board[x][y] = sym;
    ++n_moves;

    return true;
}
bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {

    char s = player.get_symbol();

    // Check rows
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns - 2; ++j) {
            if (board[i][j] == s &&
                board[i][j + 1] == s &&
                board[i][j + 2] == s) {
                return true;
            }
        }
    }

    // Check columns
    for (int i = 0; i < rows - 2; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == s &&
                board[i + 1][j] == s &&
                board[i + 2][j] == s) {
                return true;
            }
        }
    }

    // Check diagonal (top-left to bottom-right)
    for (int i = 0; i < rows - 2; ++i) {
        for (int j = 0; j < columns - 2; ++j) {
            if (board[i][j] == s &&
                board[i + 1][j + 1] == s &&
                board[i + 2][j + 2] == s) {
                return true;
            }
        }
    }

    // Check diagonal (top-right to bottom-left)
    for (int i = 0; i < rows - 2; ++i) {
        for (int j = 2; j < columns; ++j) {
            if (board[i][j] == s &&
                board[i + 1][j - 1] == s &&
                board[i + 2][j - 2] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return get_valid_moves(player.get_symbol()).empty();
}


std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            if (board[i][j] == symbol) {

                if (in_bounds(i - 1, j) && board[i - 1][j] == BLANK)
                    moves.emplace_back(i - 1, j, symbol, std::make_pair(i, j));

                if (in_bounds(i + 1, j) && board[i + 1][j] == BLANK)
                    moves.emplace_back(i + 1, j, symbol, std::make_pair(i, j));

                if (in_bounds(i, j - 1) && board[i][j - 1] == BLANK)
                    moves.emplace_back(i, j - 1, symbol, std::make_pair(i, j));

                if (in_bounds(i, j + 1) && board[i][j + 1] == BLANK)
                    moves.emplace_back(i, j + 1, symbol, std::make_pair(i, j));
            }
        }
    }

    return moves;
}



// ==================== FourByFourConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type;

do {
    type = prompt_player_type(label);       
    if (type == bgf::PlayerType::AI) { 
        std ::cout << "AI player is not supported in this game. Please choose another type.\n";  
    }
} while (type == bgf::PlayerType::AI);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int fx, fy, x, y;

    std::cout << "\n" << player.get_name() << " ("
        << player.get_symbol()
        << "), enter FROM x y and TO x y: ";

    while (!(std::cin >> fx >> fy >> x >> y) ||
        fx < 0 || fx > 3 || fy < 0 || fy > 3 ||
        x < 0 || x > 3 || y < 0 || y > 3) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(
        x, y, player.get_symbol(), std::make_pair(fx, fy)
    );
}