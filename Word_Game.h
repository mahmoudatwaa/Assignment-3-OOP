#pragma once
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <unordered_set>
#include <random>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;
    void load_dictionary();
    bool is_valid_word(const std::string& word) const;
public:
    WordBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class WordRandomPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    WordRandomPlayer(const std::string& name)
        : bgf::Player<char>(name, '?', bgf::PlayerType::RANDOM) {
    }

    std::optional<bgf::Move<char>> choose_move() override {
        const bgf::Board<char>* board = this->get_board_ptr();

        if (!board) {
            return std::nullopt;
        }

        std::vector<bgf::Move<char>> moves;

        for (int i = 0; i < board->get_rows(); ++i) {
            for (int j = 0; j < board->get_columns(); ++j) {
                if (board->get_cell(i, j) == ' ') {
                    std::uniform_int_distribution<int> letter_dist(0, 25);
                    char letter = 'A' + letter_dist(rng);

                    moves.emplace_back(i, j, letter);
                }
            }
        }

        if (moves.empty()) {
            return std::nullopt;
        }

        std::uniform_int_distribution<int> move_dist(
            0, static_cast<int>(moves.size()) - 1
        );

        return moves[move_dist(rng)];
    }
};



class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};