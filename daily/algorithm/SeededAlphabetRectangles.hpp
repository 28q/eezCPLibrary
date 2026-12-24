#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededAlphabetRectangles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeededAlphabetRectangles.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
inline Bits seeded_alphabet_rectangles(Bits g) {
    auto [h, w] = detail::shape(g);
    bool seen[26] = {};
    int first = -1;
    for (int i = 0; i < h; ++i) {
        int last = -1;
        for (int j = 0; j < w; ++j)
            if (g[i][j] != '?') {
                char c = g[i][j];
                if (c < 'A' || c > 'Z' || seen[c - 'A'])
                    throw std::invalid_argument("distinct A-Z seeds required");
                seen[c - 'A'] = true;
                last = j;
            }
        if (last < 0)
            continue;
        if (first < 0)
            first = i;
        char value = '?';
        for (char &c : g[i]) {
            if (c != '?')
                value = c;
            else if (value != '?')
                c = value;
        }
        for (int j = w; j--;) {
            if (g[i][j] != '?')
                value = g[i][j];
            else
                g[i][j] = value;
        }
    }
    if (first < 0)
        throw std::invalid_argument("at least one seed");
    for (int i = 0; i < first; ++i)
        g[i] = g[first];
    for (int i = first + 1; i < h; ++i)
        if (g[i][0] == '?')
            g[i] = g[i - 1];
    return g;
}
} // namespace eez::daily::board
