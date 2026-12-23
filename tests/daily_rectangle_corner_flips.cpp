#include "../daily/algorithm/RectangleCornerFlips.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
using Grid = std::vector<std::string>;

std::vector<int> bfs(int h, int w, bool adjacent) {
    std::vector<int> toggles;
    std::vector<int> d(1 << (h*w), -1);
    for (int a = 0; a < h; ++a) for (int b = a+1; b < h; ++b)
        for (int c = 0; c < w; ++c) for (int e = c+1; e < w; ++e) {
            if (adjacent && (b-a != 1 || e-c != 1)) continue;
            toggles.push_back((1<<(a*w+c)) | (1<<(a*w+e)) | (1<<(b*w+c)) | (1<<(b*w+e)));
        }
    std::queue<int> q;
    d[0] = 0; q.push(0);
    while (!q.empty()) {
        const int v = q.front(); q.pop();
        for (int toggle : toggles) if (d[v^toggle] < 0) {
            d[v^toggle] = d[v]+1; q.push(v^toggle);
        }
    }
    return d;
}
void replay(Grid a, const Grid& b, const std::vector<RectangleCornerFlip>& ops, bool adjacent) {
    for (auto [t, bot, l, r] : ops) {
        assert(t < bot && bot < a.size() && l < r && r < a[t].size());
        if (adjacent) assert(bot-t == 1 && r-l == 1);
        for (auto row : {t,bot}) for (auto col : {l,r})
            a[row][col] = a[row][col] == '0' ? '1' : '0';
    }
    assert(a == b);
}
int main() {
    std::mt19937 rng(2026);
    std::size_t both = 0, yes = 0;
    for (int h = 0; h <= 4; ++h) for (int w = 0; w <= 4; ++w) {
        const auto da = bfs(h, w, false), ds = bfs(h, w, true);
        for (int target = 0; target < (1<<(h*w)); ++target) {
            Grid p(h,std::string(w,'0')), q=p;
            for (int i = 0; i < h; ++i) for (int j = 0; j < w; ++j) {
                bool x = rng() & 1U;
                p[i][j] = char('0' + x);
                q[i][j] = char('0' + (x ^ ((target >> (i*w+j)) & 1)));
            }
            const auto plan = rectangle_corner_flip_plan(p, q);
            const auto adj = adjacent_square_corner_flip_plan(p, q);
            const auto count = adjacent_square_corner_flip_count(p, q);
            assert(bool(plan) == (da[target] >= 0) && bool(adj) == (ds[target] >= 0));
            assert(rectangle_corner_flips_reachable(p, q) == bool(plan));
            assert(bool(plan) == bool(adj) && bool(adj) == bool(count));
            if (plan) {
                assert(plan->lower_bound <= std::size_t(da[target]));
                assert(std::size_t(da[target]) <= plan->moves.size());
                assert(plan->moves.size() <= std::size_t(2*da[target]));
                if (h <= 2 || w <= 2 || plan->certified_minimum())
                    assert(std::size_t(da[target]) == plan->moves.size());
                assert(std::size_t(ds[target]) == *count && *count == adj->size());
                replay(p, q, plan->moves, false); replay(p, q, *adj, true);
                ++yes;
            }
            ++both;
        }
    }
    const Grid z(4, "0000"), two{"1100","1100","0011","0011"};
    auto gap = rectangle_corner_flip_plan(z,two);
    assert(gap && gap->moves.size() == 3 && gap->lower_bound == 2 && !gap->certified_minimum());
    assert(adjacent_square_corner_flip_count(z,two) == 2);
    assert(!rectangle_corner_flip_plan(Grid{},Grid{""}));
    assert(!adjacent_square_corner_flip_count(Grid{"0"},Grid{"00"}));
    assert(!rectangle_corner_flip_plan(Grid{"000"},Grid{"110"}));
    std::vector<std::vector<bool>> b{{1,1},{1,1}};
    assert(rectangle_corner_flip_plan(Grid{"00","00"},b)->certified_minimum());
    for (int i = 0; i < 2; ++i) {
        bool threw = false;
        try {
            Grid bad = i ? Grid{"00","0x"} : Grid{"0","00"};
            (void)rectangle_corner_flip_plan(bad, bad);
        } catch(const std::invalid_argument&) { threw = true; }
        assert(threw);
    }
    // A thin grid with many disagreements: one rectangle hits four missing
    // cells, so we know the unrestricted optimum without an exponential oracle.
    constexpr std::size_t w = 200000;
    Grid p(2,std::string(w,'0')), q(2,std::string(w,'1'));
    const auto thin = rectangle_corner_flip_plan(p, q);
    assert(thin && thin->certified_minimum() && thin->moves.size() == w/2);
    replay(p, q, thin->moves, false);
    // Force the column-pivot branch rather than relying on a tie.
    Grid u(20000,std::string(3,'0')), v=u;
    for (std::size_t i=0;i<v.size();++i) { v[i][0]='1'; v[i][1+i%2]='1'; }
    const auto tall=rectangle_corner_flip_plan(u,v);
    assert(tall && tall->certified_minimum() && tall->moves.size() == v.size()/2);
    replay(u,v,tall->moves,false);
    std::cout << both << " BFS differences, " << yes << " reachable; both witnesses replayed\n";
}
