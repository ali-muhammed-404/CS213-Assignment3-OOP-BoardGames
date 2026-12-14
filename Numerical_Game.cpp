#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <sstream>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, EMPTY) {
    used_numbers.clear();
}

bool NumericalBoard::is_odd_num(int val) {
    return val == 1 || val == 3 || val == 5 || val == 7 || val == 9;
}

bool NumericalBoard::is_even_num(int val) {
    return val == 2 || val == 4 || val == 6 || val == 8;
}

bool NumericalBoard::line_sums_to_15(int a, int b, int c) const {
    return (a != EMPTY && b != EMPTY && c != EMPTY) && (a + b + c == TARGET_SUM);
}

bool NumericalBoard::has_winning_line() const {
    for (int r = 0; r < rows; ++r) {
        if (line_sums_to_15(board[r][0], board[r][1], board[r][2])) return true;
    }
    for (int c = 0; c < columns; ++c) {
        if (line_sums_to_15(board[0][c], board[1][c], board[2][c])) return true;
    }
    if (line_sums_to_15(board[0][0], board[1][1], board[2][2])) return true;
    if (line_sums_to_15(board[0][2], board[1][1], board[2][0])) return true;
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(r, c)) return false;
    if (board[r][c] != EMPTY) return false;
    if (num < 1 || num > 9) return false;
    if (used_numbers.count(num)) return false;

    bool odd_turn = (n_moves % 2 == 0);
    if (odd_turn && !is_odd_num(num)) return false;
    if (!odd_turn && !is_even_num(num)) return false;

    board[r][c] = num;
    used_numbers.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (!in_bounds(r, c) || board[r][c] == EMPTY) return false;

    used_numbers.erase(board[r][c]);
    board[r][c] = EMPTY;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    return has_winning_line();
}

bool NumericalBoard::is_lose(const bgf::Player<int>&) const {
    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    if (has_winning_line()) return false;
    return n_moves == rows * columns;
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int) const {
    std::vector<bgf::Move<int>> moves;
    if (has_winning_line()) return moves;

    auto avail = get_available_numbers();
    for (int num : avail) {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == EMPTY) {
                    moves.emplace_back(r, c, num);
                }
            }
        }
    }
    return moves;
}

std::vector<std::vector<int>> NumericalBoard::get_display_matrix() const {
    return board;
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<int> NumericalBoard::get_available_numbers() const {
    bool odd_turn = (n_moves % 2 == 0);
    std::vector<int> pool = odd_turn
        ? std::vector<int>{1, 3, 5, 7, 9}
        : std::vector<int>{2, 4, 6, 8};

    std::vector<int> avail;
    for (int n : pool) {
        if (!used_numbers.count(n)) {
            avail.push_back(n);
        }
    }
    return avail;
}

NumericalConsoleUI::NumericalConsoleUI(int width) : bgf::ConsoleUI<int>(width) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    std::string labels[2] = {"Player 1 (Odd: 1,3,5,7,9)", "Player 2 (Even: 2,4,6,8)"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType ptype = prompt_player_type(labels[i]);
        if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, i + 1);
        } else {
            players[i] = std::make_shared<bgf::Player<int>>(name, i + 1, bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int r = 0, c = 0, num = 0;
    std::ostringstream oss;
    oss << player.get_name() << " - Enter row (0-2), col (0-2), and unused number: ";
    display_message(oss.str());
    if (!(std::cin >> r >> c >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(r, c, num);
}
