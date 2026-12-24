#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SudokuNineCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SudokuNineCompletion.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
enum class SudokuVerdict { none, unique, multiple, search_limit };
struct SudokuNineResult {
    SudokuVerdict verdict;
    Bits example;
    std::size_t visited;
};
inline SudokuNineResult sudoku_nine_completion(Bits grid, std::size_t limit = 1000000) {
    auto [h, w] = detail::shape(grid);
    if (h != 9 || w != 9)
        throw std::invalid_argument("expected 9x9");
    std::array<int, 9> row{}, col{}, box{};
    bool conflict = false;
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c) {
            char x = grid[r][c];
            if (x == '.')
                continue;
            if (x < '1' || x > '9')
                throw std::invalid_argument("digit or . required");
            int k = (r / 3) * 3 + c / 3, b = 1 << (x - '1');
            conflict |= (row[r] | col[c] | box[k]) & b ? true : false;
            row[r] |= b;
            col[c] |= b;
            box[k] |= b;
        }
    if (conflict)
        return {SudokuVerdict::none, {}, 0};
    SudokuNineResult out{SudokuVerdict::none, {}, 0};
    int found = 0;
    bool stopped = false;
    auto visit = [&](auto &&self) -> void {
        if (found == 2 || stopped)
            return;
        if (out.visited >= limit) {
            stopped = true;
            return;
        }
        ++out.visited;
        int best = 10, r = -1, c = -1, choice = 0;
        for (int i = 0; i < 9; ++i)
            for (int j = 0; j < 9; ++j)
                if (grid[i][j] == '.') {
                    int m = 511 & ~(row[i] | col[j] | box[(i / 3) * 3 + j / 3]);
                    int n = std::popcount(unsigned(m));
                    if (n < best) {
                        best = n;
                        r = i;
                        c = j;
                        choice = m;
                    }
                }
        if (r < 0) {
            if (++found == 1)
                out.example = grid;
            return;
        }
        int k = (r / 3) * 3 + c / 3;
        for (int m = choice; m; m &= m - 1) {
            int b = m & -m;
            grid[r][c] = char('1' + std::countr_zero(unsigned(b)));
            row[r] ^= b;
            col[c] ^= b;
            box[k] ^= b;
            self(self);
            row[r] ^= b;
            col[c] ^= b;
            box[k] ^= b;
            grid[r][c] = '.';
        }
    };
    visit(visit);
    out.verdict = found == 2 ? SudokuVerdict::multiple
                  : stopped  ? SudokuVerdict::search_limit
                  : found    ? SudokuVerdict::unique
                             : SudokuVerdict::none;
    return out;
}
} // namespace eez::daily::board
