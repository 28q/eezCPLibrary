#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GravityFourHistory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GravityFourHistory.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
enum class FourVerdict { possible, impossible, state_limit };
struct FourHistory {
    FourVerdict verdict;
    std::vector<int> columns;
};
inline FourHistory gravity_four_history(const Bits &g, std::size_t cap = 2000000) {
    auto [h, w] = detail::shape(g);
    if (h > 6 || w > 7)
        throw std::invalid_argument("standard board up to 6 by 7");
    std::vector<std::string> cols(w);
    int total = 0;
    for (int j = 0; j < w; ++j) {
        bool gap = false;
        for (int i = h; i--;) {
            char c = g[i][j];
            if (c != '.' && c != 'o' && c != 'x')
                throw std::invalid_argument("bad piece");
            if (c == '.')
                gap = true;
            else {
                if (gap)
                    return {FourVerdict::impossible, {}};
                cols[j] += c;
                ++total;
            }
        }
    }
    std::vector<int> mult(w), heights(w);
    int size = 1;
    for (int j = 0; j < w; ++j) {
        mult[j] = size;
        size *= static_cast<int>(cols[j].size() + 1);
    }
    if (static_cast<std::size_t>(size) > cap)
        return {FourVerdict::state_limit, {}};
    std::vector<signed char> par(size, -1);
    par[0] = -2;
    for (int s = 0; s < size; ++s) {
        if (par[s] == -1)
            continue;
        int depth = 0;
        for (int j = 0; j < w; ++j) {
            heights[j] = s / mult[j] % (cols[j].size() + 1);
            depth += heights[j];
        }
        if (s == size - 1)
            break;
        char need = depth % 2 ? 'x' : 'o';
        for (int j = 0; j < w; ++j) {
            int a = heights[j];
            if (a == int(cols[j].size()) || cols[j][a] != need)
                continue;
            bool win = false;
            for (auto [du, dv] : std::array<Cell, 4>{{{1, 0}, {0, 1}, {1, 1}, {1, -1}}}) {
                int count = 1;
                for (int sign : {-1, 1})
                    for (int u = a + sign * du, v = j + sign * dv;
                         v >= 0 && v < w && u >= 0 && u < heights[v] && cols[v][u] == need;
                         u += sign * du, v += sign * dv)
                        ++count;
                win |= count >= 4;
            }
            if (!win || depth + 1 == total)
                par[s + mult[j]] = static_cast<signed char>(j);
        }
    }
    if (par[size - 1] == -1)
        return {FourVerdict::impossible, {}};
    FourHistory out{FourVerdict::possible, {}};
    for (int s = size - 1; s;) {
        int j = par[s];
        out.columns.push_back(j);
        s -= mult[j];
    }
    std::reverse(out.columns.begin(), out.columns.end());
    return out;
}
} // namespace eez::daily::board
