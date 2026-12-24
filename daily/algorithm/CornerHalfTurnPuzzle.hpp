#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerHalfTurnPuzzle.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerHalfTurnPuzzle.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
enum class HalfTurnVerdict { solved, no_path_within_bound, state_limit };
struct HalfTurnPlan {
    HalfTurnVerdict verdict;
    std::vector<Cell> corners;
};
// Rotate one of the four (H-1)x(W-1) corner submatrices by 180 degrees. Involutive moves.
inline HalfTurnPlan corner_half_turn_puzzle(const Matrix &p, const Matrix &q, int bound = 20,
                                            std::size_t max_states = 400000) {
    if (bound < 0 || bound > 30)
        throw std::invalid_argument("bound outside [0,30]");
    auto [h, w] = detail::shape(p);
    if (detail::shape(q) != detail::Shape{h, w})
        return {HalfTurnVerdict::no_path_within_bound, {}};
    if (p == q)
        return {HalfTurnVerdict::solved, {}};
    if (!bound || h < 2 || w < 2)
        return {HalfTurnVerdict::no_path_within_bound, {}};
    using State = std::vector<std::int32_t>;
    using Ref = std::size_t;
    auto flat = [](const Matrix &m) {
        State v;
        for (auto const &r : m)
            v.insert(v.end(), r.begin(), r.end());
        return v;
    };
    auto turn = [&](State z, int d) {
        int top = d / 2, l = d % 2;
        for (int i = 0; i < h - 1; ++i)
            for (int j = 0; j < w - 1; ++j) {
                int a = (top + i) * w + l + j, b = (top + h - 2 - i) * w + l + w - 2 - j;
                if (a < b)
                    std::swap(z[a], z[b]);
            }
        return z;
    };
    struct Node {
        State s;
        Ref parent;
        int d, level;
    };
    using Side = std::pair<std::vector<Node>, std::map<State, Ref>>;
    std::size_t count = 0;
    auto side = [&](const Matrix &m, int depth) -> std::optional<Side> {
        if (count == max_states)
            return {};
        Side a;
        auto start = flat(m);
        a.first.push_back({start, 0, -1, 0});
        a.second.emplace(std::move(start), 0);
        ++count;
        for (Ref i = 0; i < a.first.size(); ++i) {
            int lev = a.first[i].level;
            if (lev == depth)
                break;
            for (int d = 0; d < 4; ++d) {
                if (d == a.first[i].d)
                    continue;
                auto n = turn(a.first[i].s, d);
                if (a.second.contains(n))
                    continue;
                if (count == max_states)
                    return {};
                a.second.emplace(n, a.first.size());
                a.first.push_back({std::move(n), i, d, lev + 1});
                ++count;
            }
        }
        return a;
    };
    auto left = side(p, bound / 2);
    if (!left)
        return {HalfTurnVerdict::state_limit, {}};
    auto right = side(q, bound - bound / 2);
    if (!right)
        return {HalfTurnVerdict::state_limit, {}};
    int best = bound + 1;
    Ref li = 0, ri = 0;
    for (Ref i = 0; i < left->first.size(); ++i) {
        auto it = right->second.find(left->first[i].s);
        if (it == right->second.end())
            continue;
        int c = left->first[i].level + right->first[it->second].level;
        if (c < best) {
            best = c;
            li = i;
            ri = it->second;
        }
    }
    if (best > bound)
        return {HalfTurnVerdict::no_path_within_bound, {}};
    auto path = [](const Side &a, Ref k) {
        std::vector<Cell> v;
        while (a.first[k].d >= 0) {
            auto d = a.first[k].d;
            v.push_back({d / 2, d % 2});
            k = a.first[k].parent;
        }
        return v;
    };
    auto a = path(*left, li), b = path(*right, ri);
    std::reverse(a.begin(), a.end());
    a.insert(a.end(), b.begin(), b.end());
    return {HalfTurnVerdict::solved, std::move(a)};
}
} // namespace eez::daily::board
