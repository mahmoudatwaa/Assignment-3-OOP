#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>

// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}
bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= MAX_MOVES) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK ) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
int FiveByFiveBoard::count_sequences(char symbol) const {
    int count = 0;
    for( int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
               
                if (j <= columns - 3 && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                    ++count;
                }
            
                if (i <= rows - 3 && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                    ++count;
                }

                if (i <= rows - 3 && j <= columns - 3 && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                    ++count;
                }
                
                if (i <= rows - 3 && j >= 2 && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) {
                    ++count;
                }
            }
        }
    }
    return count;
}
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    if (n_moves < MAX_MOVES) {
        return false;
    }
    int player_sequences = count_sequences(s);
    int opponent_sequences = count_sequences((s == 'X') ? 'O' : 'X');
    return player_sequences > opponent_sequences;   

}
bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    if (n_moves < MAX_MOVES) {
        return false;
    }
     int player_sequences = count_sequences(s);
    int opponent_sequences = count_sequences((s == 'X') ? 'O' : 'X');
    return player_sequences  ==  opponent_sequences;   

}
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    if (n_moves < MAX_MOVES) {
    return false;   }
     int player_sequences = count_sequences(s);
    int opponent_sequences = count_sequences((s == 'X') ? 'O' : 'X');
    return player_sequences  <  opponent_sequences;   

    
}
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;


         if (n_moves >= MAX_MOVES) { return moves; }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


// ==================== FiveByFiveConsoleUI ====================

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveConsoleUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type;

        while (true) {
            type = prompt_player_type(label);

            if (type == bgf::PlayerType::AI) {
                std::cout << "Smart AI is not available in this game. Please choose again.\n";
                continue;
            }

            break;
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}



std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}