#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StickyMagnetGrid.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StickyMagnetGrid.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class StickyMagnetGrid {
    int h, w;
    std::vector<int> label, reach;
    int best = 0;
    int id(Cell p) const {
        if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w)
            throw std::out_of_range("cell");
        return p.r * w + p.c;
    }
    template <class F> void neighbors(int v, F f) const {
        for (int d = 0; d < 4; ++d) {
            int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
            if (r >= 0 && r < h && c >= 0 && c < w)
                f(r * w + c);
        }
    }

  public:
    explicit StickyMagnetGrid(const Bits &g) {
        auto s = detail::shape(g);
        h = s.h;
        w = s.w;
        label.assign(h * w, -1);
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) {
                if (g[i][j] == '#')
                    label[i * w + j] = -3;
                else if (g[i][j] != '.')
                    throw std::invalid_argument("terrain");
            }
        for (int u = 0; u < h * w; ++u)
            if (label[u] == -3)
                neighbors(u, [&](int v) {
                    if (label[v] == -1)
                        label[v] = -2;
                });
        std::vector<int> seen(h * w, -1), q;
        for (int u = 0; u < h * w; ++u) {
            if (label[u] == -2)
                best = std::max(best, 1);
            if (label[u] != -1)
                continue;
            int k = static_cast<int>(reach.size()), count = 0;
            q = {u};
            label[u] = k;
            for (std::size_t i = 0; i < q.size(); ++i) {
                ++count;
                neighbors(q[i], [&](int v) {
                    if (label[v] == -1) {
                        label[v] = k;
                        q.push_back(v);
                    } else if (label[v] == -2 && seen[v] != k) {
                        seen[v] = k;
                        ++count;
                    }
                });
            }
            reach.push_back(count);
            best = std::max(best, count);
        }
    }
    int reachable_count(Cell p) const {
        int l = label[id(p)];
        return l >= 0 ? reach[l] : (l == -2);
    }
    int maximum() const { return best; }
    bool reachable(Cell a, Cell b) const {
        int u = id(a), v = id(b);
        if (label[u] == -3 || label[v] == -3)
            return false;
        if (u == v)
            return true;
        if (label[u] < 0)
            return false;
        if (label[v] >= 0)
            return label[u] == label[v];
        bool ok = false;
        neighbors(v, [&](int x) { ok |= label[x] == label[u]; });
        return ok;
    }
};
} // namespace eez::daily::board
