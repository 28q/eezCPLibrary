#include "../fast/optimization/VectorShortestPath.hpp"
#include <cassert>
#include <climits>
#include <functional>
#include <queue>
#include <map>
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

// Independent small-inventory oracle: introduce each available copy separately.
// It keeps signed intermediate positions (also beyond the destination).
static I coupon_oracle(const Point& from, const Point& to, const std::vector<Move>& moves,
                       const UsageLimits& limits) {
    using State = std::pair<Point,int>;
    std::map<State, I> dp{{{from, 0}, 0}};
    for (std::size_t i = 0; i < moves.size(); ++i) {
        const auto count = limits.per_move.empty() ? std::nullopt : limits.per_move[i];
        assert(count || limits.total);
        I n = count ? *count : *limits.total;
        if (limits.total) n = std::min(n, *limits.total);
        for (I rep = 0; rep < n; ++rep) {
            auto next = dp;
            for (const auto& [key, cost] : dp) {
                if (limits.total && key.second >= *limits.total) continue;
                auto pos = key.first;
                for (std::size_t j = 0; j < pos.size(); ++j) pos[j] += moves[i].delta[j];
                State dest{std::move(pos), key.second+1};
                auto [it, fresh] = next.emplace(dest, cost+moves[i].cost);
                if (!fresh) it->second = std::min(it->second, cost+moves[i].cost);
            }
            dp.swap(next);
        }
    }
    I best = LLONG_MAX;
    for (const auto& [key, cost] : dp) if (key.first == to) best = std::min(best, cost);
    return best == LLONG_MAX ? -1 : best;
}

static void bounded_tests() {
    const auto none = std::nullopt;
    const std::vector<Move> equal{{{1},1},{{1},10}};
    check(solve_bounded({0},{3},equal,{{1,none},none}), 21);
    check(solve_bounded({0},{3},equal,{{1,1},none}), -1);
    check(solve_bounded({0},{3},equal,{{0,3},3}), 30);
    check(solve_bounded({0},{0},equal,{{0,0},0}), 0);
    check(solve_bounded({0},{1},equal,{{none,none},0}), -1);
    check(solve_bounded({0},{3},equal,{}), 3);
    const std::vector<Move> axes{{{1,0},1},{{0,1},2},{{1,1},7}};
    check(solve_bounded({0,0},{1,1},axes,{{},1}),7);
    check(solve_bounded({0,0},{1,1},axes,{{},2}),3);
    // Only the signed detour (+3, -1) hits 2 within the two uses available.
    check(solve_bounded({0},{2},{{{3},0},{{-1},4},{{0},0}},{{1,1,none},2}),4);
    check(solve_bounded({0},{2},{{{3},0},{{-1},4}},{{1,1},1}),-1);
    // Two unbounded signed moves force the lifted model (no finite count box).
    auto lift = solve_bounded({0},{4},{{{3},8},{{-1},1},{{1},0}},{{none,none,1},none});
    check(lift,8);
    // Large multiplicities: the answer must neither expand copies nor overflow in 64 bits.
    check(solve_bounded({0},{LLONG_MAX},equal,{{LLONG_MAX-1,LLONG_MAX},none}),Wide(LLONG_MAX)+9);
    check(solve_bounded({0},{LLONG_MIN},{{{-1},1}},{{LLONG_MAX},none}),-1);
    check(solve_bounded({0},{LLONG_MIN},{{{LLONG_MIN},7}},{{1},1}),7);
    auto over = solve_bounded({0,0,0},{LLONG_MAX,LLONG_MAX,LLONG_MAX},
                              {{{1,0,0},LLONG_MAX},{{0,1,0},LLONG_MAX},{{0,0,1},LLONG_MAX}},
                              {{LLONG_MAX,LLONG_MAX,LLONG_MAX},none});
    assert(over.status == Status::overflow);
    const auto wide = solve_bounded({1},{2},equal,{{1,2},2},Options{0,0});
    assert(wide.status == Status::outside_budget);
    for (int t = 0; t < 4; ++t) {
        bool caught = false;
        try {
            if (t == 0) solve_bounded({0},{0},equal,{{1},0});
            if (t == 1) solve_bounded({0},{0},equal,{{0,-1},0});
            if (t == 2) solve_bounded({0},{0},equal,{{},-1});
            if (t == 3) solve_bounded({0},{0},{{{0},-1}},{{0},0});
        } catch (const std::invalid_argument&) { caught = true; }
        assert(caught);
    }
    std::vector<Move> supplies(80, {{1}, 1});
    UsageLimits stock; stock.per_move.assign(80,1);
    supplies.push_back({{5},8}); stock.per_move.emplace_back(none);
    auto grid = solve_bounded({0},{100},supplies,stock);
    assert(grid.method == Method::bounded_grid); check(grid,112);
    // Global cap is binding: 12 bundles and 40 singles exactly use 52 moves.
    stock.total = 52;
    grid = solve_bounded({0},{100},supplies,stock);
    assert(grid.method == Method::bounded_grid); check(grid,136);
    std::mt19937 rng(971223);
    for (int test = 0; test < 480; ++test) {
        const unsigned k = 1+rng()%3, m = 1+rng()%5;
        Point f(k), g(k);
        for (auto& x : f) x = int(rng()%5)-2;
        for (auto& x : g) x = int(rng()%9)-4;
        std::vector<Move> mv(m);
        UsageLimits l;
        if (test%3) l.total = rng()%6;
        for (auto& x : mv) {
            x.delta.resize(k); x.cost = rng()%5;
            for (auto& v : x.delta) v = int(rng()%7)-3;
            if (l.total && rng()%3 == 0) l.per_move.push_back(none);
            else l.per_move.emplace_back(rng()%4);
        }
        check(solve_bounded(f,g,mv,l),coupon_oracle(f,g,mv,l));
    }
    // More than 64 usable types forces the bounded-grid path. Compare each
    // whole inventory with explicit coupon insertion, including a global cap.
    for (int t = 0; t < 18; ++t) {
        UsageLimits l; l.total = 2+rng()%4;
        std::vector<Move> mv;
        for (int i = 0; i < 68; ++i) {
            const I x = rng()%3, y = rng()%3;
            mv.push_back({{x, x || y ? y : 1}, I(rng()%7)});
            l.per_move.emplace_back(1+rng()%2);
        }
        Point g{1+I(rng()%7),1+I(rng()%7)};
        auto result = solve_bounded({0,0},g,mv,l);
        assert(result.method == Method::bounded_grid);
        check(result,coupon_oracle({0,0},g,mv,l));
    }
    // With both +1 and -1 unlimited, close the remaining displacement
    // analytically. This checks the signed lifted model without guessing a box.
    for (I goal = -4; goal <= 4; ++goal) for (I supply = 0; supply <= 3; ++supply) {
        const std::vector<Move> mv{{{1},5},{{-1},2},{{3},1},{{-2},1}};
        I best = LLONG_MAX;
        for (I a = 0; a <= supply; ++a) for (I b = 0; b <= 2; ++b) {
            I rem = goal - 3*a + 2*b;
            best = std::min(best,a+b+(rem >= 0 ? 5*rem : -2*rem));
        }
        check(solve_bounded({0},{goal},mv,{{none,none,supply,2},none}),best);
    }
}

int main() {
    bounded_tests();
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

    // The first move disappears, making the second axis monotone too.
    check(solve({0,0}, {2,1}, {{{3,-1},0}, {{1,2},0}, {{1,0},1}, {{0,1},3}}), 5);
    std::vector<Move> axes;
    for (int i = 0; i < 20; ++i) {
        Point v(20);
        v[i] = 1;
        axes.push_back({v,1});
        v[i] = -1;
        axes.push_back({v,0});
    }
    r = solve(Point(20), Point(20,n), axes);
    check(r, Wide(20)*n);
    assert(r.method == Method::independent_axes);

    // Every step costs at least its x increment. (10,10) attains the bound.
    std::vector<Move> dense;
    dense.reserve(200000);
    for (int i = 0; i < 200000; ++i) {
        I x = i%21-10, y = i/21%21-10;
        dense.push_back({{x,y}, x == 10 && y == 10 ? 10 : 15});
    }
    r = solve({0,0}, {n,n}, dense);
    check(r, n);
    assert(r.method == Method::doubling);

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
