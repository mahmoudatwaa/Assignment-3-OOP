#include"Diamond_Game.h"

DiamondBoard::DiamondBoard() 
            : bgf::Board<char>(7, 7, BLANK) {
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !is_valid_cell(x, y)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}


bool DiamondBoard::is_valid_cell(int i, int j) const {
    if (i < 0 || i >= 7 || j < 0 || j >= 7) {
        return false;
    }
    return (std::abs(j-3) <= 3 - std::abs(i-3));
}

int DiamondBoard::count_line(int r, int c, int dr, int dc, char s) const {
    int count = 0;

    while (true) {
     
        if ( !is_valid_cell(r, c) ) break;
        if (board[r][c] != s) break;

        ++count;
        r += dr;
        c += dc;
    }
    return count;
}


bool DiamondBoard::is_win(const bgf::Player<char>& player) const {

    char s = player.get_symbol();

    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    std::vector<Line> threes;
    std::vector<Line> fours;

   for (int r = 0; r < 7; ++r) {
    for (int c = 0; c < 7; ++c) {
        for (int d = 0; d < 4; ++d) {
            int dr = dirs[d][0];
            int dc = dirs[d][1];
            int len = count_line(r, c, dr, dc, s);
            if (len == 3) {
                threes.push_back({ r, c, dr, dc, len });
            }
            if (len == 4) {
                fours.push_back({ r, c, dr, dc, len });
            }
        }
    }
}
    for (const Line& t : threes) {
        for (const Line& f : fours) {
            if (t.dr == f.dr && t.dc == f.dc) continue; // Same direction, skip
                int shared = 0;

               for (int i = 0; i < t.len ; ++i ){
                    for (int j = 0; j < f.len ; ++j ){

                        int r1 = t.r + t.dr * i;
                        int c1 = t.c + t.dc * i;
                        int r2 = f.r + f.dr * j;
                        int c2 = f.c + f.dc * j;
                        if (r1 == r2 && c1 == c2) {
                            ++shared;
                        }
                }
            }
            if (shared == 1) {
                return true; // Found a valid win condition
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}



std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (board[i][j] == BLANK && is_valid_cell(i, j)) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}



// ==================== DiamondConsoleUI ====================
DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type ;
        
        while (true) {
            type = prompt_player_type(label);
            if (type == bgf::PlayerType::AI) {
                std::cout << "AI is not supported in Diamond Game. Please choose again.\n";
                continue;
            }
            break;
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}
std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
            if (matrix.empty() || matrix[0].empty()) return;

            int rows = static_cast<int>(matrix.size());
            int cols = static_cast<int>(matrix[0].size());

            std::cout << "\n  ";
            for (int j = 0; j < cols; ++j)
                std::cout << std::setw(3 + 2) << j;
            std::cout << "\n   " << std::string((3 + 2) * cols, '-') << "\n";

            for (int i = 0; i < rows; ++i) {
                std::cout << std::setw(2) << i << " |";
                for (int j = 0; j < cols; ++j){
                    
                    if (std::abs(j-3) <= 3 - std::abs(i-3)) {
                        std::cout << std::setw(3) << matrix[i][j] << " |";
                    } 
                    else {
                        std::cout << std::setw(3) << '#' << " |";
                    }
                }
            
                std::cout << "\n   " << std::string((3 + 2) * cols, '-') << "\n";
            }
            std::cout << std::endl;
        }