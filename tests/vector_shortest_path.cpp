#include "../fast/optimization/VectorShortestPath.hpp"
#include <cassert>
#include <climits>
#include <functional>
#include <queue>
#include <random>
#include <tuple>

using namespace eez::fast::vector_shortest_path;
using I = long long;

// Independent shortest paths on a box. For steps in [-2,2]^2 the
// Steinitz ordering stays within 8 of the straight line to the target.
static I brute(int x, int y, const std::vector<Move>& moves) {
    constexpr int l = 8;
    int w = x+2*l+1, h = y+2*l+1;
    std::vector<I> d(w*h, LLONG_MAX);
    using Entry = std::tuple<I,int,int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> q;
    d[l*w+l] = 0;
    q.emplace(0,l,l);
    while (!q.empty()) {
        auto [c,i,j] = q.top();
        q.pop();
        if (d[j*w+i] != c) continue;
        if (i == x+l && j == y+l) return c;
        for (const auto& e : moves) {
            int a = i + int(e.delta[0]), b = j + int(e.delta[1]);
            if (a < 0 || a >= w || b < 0 || b >= h) continue;
            if (d[b*w+a] > c+e.cost) {
                d[b*w+a] = c+e.cost;
                q.emplace(c+e.cost,a,b);
            }
        }
    }
    return -1;
}

static void check(Result r, Wide expected) {
    if (expected < 0) assert(r.status == Status::unreachable);
    else assert(r.status == Status::optimal && r.cost == expected);
}

int main() {
    check(solve({}, {}, {}), 0);
    check(solve({5}, {7}, {}), -1);
    check(solve({0}, {7}, {{{4},1}, {{6},2}}), -1);
    check(solve({0}, {1}, {{{0},0}, {{1},7}, {{1},2}}), 2);
    check(solve({0}, {1}, {{{4},0}, {{-3},0}}), 0);
    check(solve({LLONG_MIN}, {LLONG_MAX}, {{{1},LLONG_MAX}}),
          ((Wide(1)<<64)-1)*LLONG_MAX);
    check(solve({0}, {LLONG_MIN}, {{{LLONG_MIN},7}}), 7);
    auto over = solve({LLONG_MIN,LLONG_MIN}, {LLONG_MAX,LLONG_MAX},
                      {{{1,0},LLONG_MAX}, {{0,1},LLONG_MAX}});
    assert(over.status == Status::overflow);
    for (int i = 0; i < 3; ++i) {
        bool caught = false;
        try {
            if (i == 0) solve({1}, {1}, {{{1},-1}});
            if (i == 1) solve({1}, {1,2}, {});
            if (i == 2) solve({1}, {1}, {{{1,2},1}});
        } catch (const std::invalid_argument&) { caught = true; }
        assert(caught);
    }
    constexpr I n = 1000000000000000000LL;
    auto r = solve({0}, {n+1}, {{{3},2}, {{-1},1}, {{1},4}});
    check(r, 2*((n+2)/3)+1);
    assert(r.method == Method::residue);

    // A cheapest residue representative can overshoot, even with positive steps.
    check(solve({0}, {11}, {{{3},0}, {{10},1}, {{1},20}}), 21);
    r = solve({0,0}, {n,n}, {{{1,1},1}, {{1,0},2}, {{0,1},2}});
    check(r, n);
    assert(r.method == Method::elimination);
    r = solve({0,0}, {n,1}, {{{1,0},4}, {{2,1},2}, {{3,1},7}, {{1,1},5}});
    check(r, Wide(n-2)*4+2);
    assert(r.method == Method::enumeration);
    r = solve({0,0}, {7,6}, {{{1,0},5}, {{0,1},5}, {{1,1},1}, {{2,1},2}});
    check(r, 7);
    assert(r.method == Method::grid);
    std::vector<Move> signed_moves{{{1,-1},1}, {{0,1},1}, {{-1,0},0}, {{1,1},5}};
    r = solve({0,0}, {n,0}, signed_moves);
    check(r, Wide(n)*2);
    assert(r.method == Method::doubling);
    assert(solve({0,0}, {n,0}, signed_moves, {100,128}).status == Status::outside_budget);
    assert(solve({0,0}, {n,0}, signed_moves, {0,1u<<20}).status == Status::outside_budget);

    std::mt19937 rng(20261221);
    for (int t = 0; t < 2200; ++t) {
        int x = rng()%13, y = rng()%11, m = 1+rng()%8;
        bool line = t%3 == 0, positive = t%4 == 0;
        if (line) y = 0;
        std::vector<Move> moves;
        auto delta = [&]() { return positive ? int(rng()%3) : int(rng()%5)-2; };
        for (int i = 0; i < m; ++i)
            moves.push_back({{delta(),line ? 0 : delta()}, I(rng()%8)});
        I expected = brute(x,y,moves);
        check(solve({0,0}, {x,y}, moves), expected);
        for (auto& e : moves) { e.delta[0] *= -7; e.delta[1] *= 11; }
        check(solve({12,-1}, {12-7*x,11*y-1}, moves), expected);
    }
}
