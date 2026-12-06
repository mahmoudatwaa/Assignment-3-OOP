#include "Numerical_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {
}

//====================NumericalBoard====================
NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
    used.fill(false);   
}
bool NumericalBoard::update_board(const bgf::Move<int>& move) {

    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 1 || sym > 9 || used[sym] || n_moves % 2 == sym % 2) {
        return false;
    }

    board[x][y] = sym;
    used[sym] = true;  
    ++n_moves;
    return true;
}
bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    int num = board[x][y];
    board[x][y] = BLANK;
    used[num] = false;
    --n_moves;
    return true;
}
 bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] + board[i][1] + board[i][2] == 15)&& (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK) ||
            (board[0][i] + board[1][i] + board[2][i] == 15)&& (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK))
                   {
            return true;
        }
    }

    return (board[0][0] + board[1][1] + board[2][2] == 15)&& (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK) ||
        (board[0][2] + board[1][1] + board[2][0] == 15)&& (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK);
 }
 bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
   

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for(int num = 1; num <= 9; ++num) {
                if (board[i][j] == BLANK && !used[num] && n_moves % 2 != num % 2) {
                    moves.emplace_back(i, j, num);
                }
            }
          
        }
    }
    return moves;
}


//=====================Numerical ConsoleUI=====================
std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, number;
    std::cout << "\n" << player.get_name() << " (" << (player.get_symbol() == 1 ? "ODD Numbers" : "EVEN Numbers") 
    << "), enter x and y (0 to 2) and a number (1 to 9): ";

    while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 and a number between 1 and 9 : ";
    }

    return bgf::Move<int>(x, y, number);
}