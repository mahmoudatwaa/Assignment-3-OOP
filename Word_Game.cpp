#include "Word_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <iostream>

// ==================== WordBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary();
}
bool WordBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK  || sym < 'A' || sym > 'Z') {
    return false;
    }
   
    

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


void WordBoard::load_dictionary() {

    std::ifstream file("dic.txt");
    std::string word;

    if (!file.is_open()) {
        std::cout << "Error: Cannot open dic.txt\n";
        return;
    }

    while (file >> word) {
        dictionary.insert(word);
    }

    file.close();
}
bool WordBoard::is_valid_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}
bool WordBoard::is_win(const bgf::Player<char>& player) const {

    std::string word;

    if (n_moves < 3)
        return false;

    for (int i = 0; i < 3; ++i) {

       
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK) {
            word = std::string(1, board[i][0]) + board[i][1] + board[i][2];

            if (is_valid_word(word))
                return true;
        }

        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK) {
            word = std::string(1, board[0][i]) + board[1][i] + board[2][i];

            if (is_valid_word(word))
                return true;
        }
    }

   
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK) {
        word = std::string(1, board[0][0]) + board[1][1] + board[2][2];

        if (is_valid_word(word))
            return true;
    }

    
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK) {
        word = std::string(1, board[0][2]) + board[1][1] + board[2][0];

        if (is_valid_word(word))
            return true;
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard       >(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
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



// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}



std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type;

        while (true) {
            type = prompt_player_type(label);

            if (type == bgf::PlayerType::AI) {
                std::cout << "AI is not available in this game. Please choose again.\n";
                continue;
            }

            break;
        }

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<WordRandomPlayer>(name);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, '?', bgf::PlayerType::HUMAN
            );
        }
    }

    return players;
}



std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << ", enter a letter (A-Z): ";

    while (!(std::cin >> letter) ||
           (letter < 'A' || letter > 'Z') &&
           (letter < 'a' || letter > 'z')) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid letter. Enter A-Z: ";
    }

    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 'a' + 'A';
    }

    std::cout << "Enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 || y < 0 || y > 2) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid coordinates. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, letter);
}
