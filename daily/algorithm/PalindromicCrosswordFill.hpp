#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicCrosswordFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicCrosswordFill.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct PalindromeCrossword {
    Bits filled;
    int forced;
};
inline std::optional<PalindromeCrossword> palindromic_crossword_fill(const Bits &g) {
    auto [h, w] = detail::shape(g);
    int n = h * w;
    std::vector<int> par(n, -1);
    auto root = [&](int v) {
        int r = v;
        while (par[r] >= 0)
            r = par[r];
        while (v != r) {
            int u = par[v];
            par[v] = r;
            v = u;
        }
        return r;
    };
    auto join = [&](int a, int b) {
        a = root(a);
        b = root(b);
        if (a == b)
            return;
        if (par[a] > par[b])
            std::swap(a, b);
        par[a] += par[b];
        par[b] = a;
    };
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            char c = g[i][j];
            if (c != '.' && c != '#' && (c < 'A' || c > 'Z'))
                throw std::invalid_argument("invalid crossword cell");
        }
    for (bool flip : {false, true}) {
        int outer = flip ? w : h, inner = flip ? h : w;
        auto id = [&](int i, int j) { return flip ? j * w + i : i * w + j; };
        for (int i = 0; i < outer; ++i)
            for (int j = 0; j < inner;) {
                int k = j;
                while (k < inner && g[id(i, k) / w][id(i, k) % w] != '#')
                    ++k;
                for (int a = j, b = k - 1; a < b; ++a, --b)
                    join(id(i, a), id(i, b));
                j = k + 1;
            }
    }
    std::vector<char> val(n, 0);
    for (int i = 0; i < n; ++i) {
        char c = g[i / w][i % w];
        if (c >= 'A' && c <= 'Z') {
            int r = root(i);
            if (val[r] && val[r] != c)
                return std::nullopt;
            val[r] = c;
        }
    }
    PalindromeCrossword out{g, 0};
    for (int i = 0; i < n; ++i)
        if (g[i / w][i % w] == '.' && val[root(i)]) {
            out.filled[i / w][i % w] = val[root(i)];
            ++out.forced;
        }
    return out;
}
} // namespace eez::daily::board
