#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VisibleABCBoard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/VisibleABCBoard.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
// N is 3,4,5. Put A,B,C once in each row and column with given first visible letters.
inline std::optional<Bits> visible_abc_board(const std::string &left, const std::string &top) {
    if (left.size() != top.size() || left.size() < 3 || left.size() > 5)
        throw std::invalid_argument("visible ABC board needs N=3..5");
    auto valid = [](char c) { return c >= 'A' && c <= 'C'; };
    for (char c : left)
        if (!valid(c))
            throw std::invalid_argument("invalid row clue");
    for (char c : top)
        if (!valid(c))
            throw std::invalid_argument("invalid column clue");
    int n = static_cast<int>(left.size());
    Bits board(n, std::string(n, '.'));
    std::vector<std::vector<std::string>> options(n);
    for (int a = 0; a < n; ++a)
        for (int b = 0; b < n; ++b)
            for (int c = 0; c < n; ++c) {
                if (a == b || a == c || b == c)
                    continue;
                std::string row(n, '.');
                row[a] = 'A';
                row[b] = 'B';
                row[c] = 'C';
                for (int i = 0; i < n; ++i)
                    if (row[std::min({a, b, c})] == left[i])
                        options[i].push_back(row);
            }
    auto dfs = [&](auto &&self, int i, std::array<int, 5> seen) -> bool {
        if (i == n)
            return true;
        for (auto const &row : options[i]) {
            auto s = seen;
            bool ok = true;
            for (int j = 0; j < n; ++j) {
                if (row[j] != '.') {
                    int b = 1 << (row[j] - 'A');
                    if ((s[j] & b) || (!s[j] && row[j] != top[j])) {
                        ok = false;
                        break;
                    }
                    s[j] |= b;
                }
                if (3 - std::popcount(static_cast<unsigned>(s[j])) > n - i - 1) {
                    ok = false;
                    break;
                }
            }
            if (!ok)
                continue;
            board[i] = row;
            if (self(self, i + 1, s))
                return true;
        }
        return false;
    };
    if (!dfs(dfs, 0, {}))
        return {};
    return board;
}
} // namespace eez::daily::board
