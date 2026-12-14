#include "FourInARow.h"

// ==================== FourBoard ====================

FourBoard::FourBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourBoard::lowest_empty_row(int col) const {
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == BLANK) {
            return i;
        }
    }
    return -1;
}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || x != lowest_empty_row(y)) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

int FourBoard::count_in_direction(int x, int y, int dx, int dy, char s) const {
    int count = 0;
    while (in_bounds(x, y) && board[x][y] == s) {
        ++count;
        x += dx;
        y += dy;
    }
    return count;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (count_in_direction(i, j, 0, 1, s) >= 4 ||
                count_in_direction(i, j, 1, 0, s) >= 4 ||
                count_in_direction(i, j, 1, 1, s) >= 4 ||
                count_in_direction(i, j, 1, -1, s) >= 4) {
                return true;
            }
        }
    }
    return false;
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int j = 0; j < columns; ++j) {
        int row = lowest_empty_row(j);
        if (row != -1) {
            moves.emplace_back(row, j, symbol);
        }
    }
    return moves;
}

// ==================== FourConsoleUI ====================

FourConsoleUI::FourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not supported in this game. Choose again.\n";
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, type);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const bgf::Board<char>* b = player.get_board_ptr();
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";

    while (true) {
        if (std::cin >> col && col >= 0 && col < 7) {
            for (int row = 5; row >= 0; --row) {
                if (b->get_cell(row, col) == ' ') {
                    return bgf::Move<char>(row, col, player.get_symbol());
                }
            }
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid or full column. Enter column (0 to 6): ";
    }
}