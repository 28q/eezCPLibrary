#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrosswordWordPlacements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CrosswordWordPlacements.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct CrosswordPlacement {
    Cell start;
    int dr, dc;
};
// A word fills an entire maximal unblocked horizontal/vertical slot in either reading direction.
inline std::vector<CrosswordPlacement> crossword_word_placements(const Bits &p, const std::string &word) {
    auto [h, w] = detail::shape(p);
    if (word.empty())
        throw std::invalid_argument("empty word");
    for (char c : word)
        if (c == '.' || c == '#')
            throw std::invalid_argument("reserved word character");
    std::vector<CrosswordPlacement> out;
    auto slot = [&](int r, int c, int dr, int dc, int len) {
        if (static_cast<std::size_t>(len) != word.size())
            return;
        for (int rev : {0, 1}) {
            int y = r + (rev ? (len - 1) * dr : 0), x = c + (rev ? (len - 1) * dc : 0);
            int a = rev ? -dr : dr, b = rev ? -dc : dc;
            bool ok = true;
            for (int k = 0; k < len; ++k) {
                char v = p[y + k * a][x + k * b];
                if (v != '.' && v != word[k]) {
                    ok = false;
                    break;
                }
            }
            if (ok)
                out.push_back({{y, x}, a, b});
        }
    };
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w;) {
            if (p[i][j] == '#') {
                ++j;
                continue;
            }
            int l = j;
            while (j < w && p[i][j] != '#')
                ++j;
            slot(i, l, 0, 1, j - l);
        }
    for (int j = 0; j < w; ++j)
        for (int i = 0; i < h;) {
            if (p[i][j] == '#') {
                ++i;
                continue;
            }
            int l = i;
            while (i < h && p[i][j] != '#')
                ++i;
            slot(l, j, 1, 0, i - l);
        }
    return out;
}
} // namespace eez::daily::board
