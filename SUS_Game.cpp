#include "SUS_Game.h"
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::count_total_sus_lines() const {
    // every line is 3 cells: { {r1,c1}, {r2,c2}, {r3,c3} }
    const int lines[8][3][2] = {
        // 3 rows
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        // 3 columns
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        // 2 diagonals
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}
    };

    int total = 0;
    for (int i = 0; i < 8; ++i) {
        char a = board[lines[i][0][0]][lines[i][0][1]];
        char b = board[lines[i][1][0]][lines[i][1][1]];
        char c = board[lines[i][2][0]][lines[i][2][1]];

        if (a == 'S' && b == 'U' && c == 'S') {
            ++total;
        }
    }
    return total;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    int before = count_total_sus_lines();

    board[x][y] = sym;
    ++n_moves;

    int gained = count_total_sus_lines() - before;

    if (sym == 'S') s_score += gained;
    else u_score += gained;

    return true;
}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? s_score : u_score;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char mine = player.get_symbol();
    char other = (mine == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(mine) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    char mine = player.get_symbol();
    char other = (mine == 'S') ? 'U' : 'S';
    return n_moves == 9 && get_score(mine) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player) && !is_lose(player);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI(std::shared_ptr<SUSBoard> board)
    : bgf::ConsoleUI<char>(3), sus_board(board) {
}

void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    std::cout << "Score  S: " << sus_board->get_score('S')<< "   U: " << sus_board->get_score('U') << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not available. Choose 1 or 2.\n";
            type = prompt_player_type(label);
        }

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}