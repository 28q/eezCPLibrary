#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorGatherRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorGatherRoute.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
enum class KeyDoorVerdict { solved, impossible, state_limit };
struct KeyDoorPlan {
    KeyDoorVerdict verdict;
    std::string commands;
};
// Collect all distinct lowercase keys a..f; each door A..F needs the corresponding key.
inline KeyDoorPlan key_door_gather_route(const Bits &field, Cell start, std::size_t max_states = 300000) {
    auto [h, w] = detail::shape(field);
    unsigned goal = 0;
    for (const auto &row : field)
        for (char v : row) {
            if (v >= 'a' && v <= 'f')
                goal |= 1U << (v - 'a');
            else if (v != '#' && v != '.' && !(v >= 'A' && v <= 'F'))
                throw std::invalid_argument("invalid key maze tile");
        }
    if (start.r < 0 || start.c < 0 || start.r >= h || start.c >= w)
        throw std::invalid_argument("bad start");
    char first = field[start.r][start.c];
    if (first == '#' || (first >= 'A' && first <= 'F'))
        throw std::invalid_argument("start blocked");
    unsigned initial = first >= 'a' && first <= 'f' ? 1U << (first - 'a') : 0;
    if (initial == goal)
        return {KeyDoorVerdict::solved, {}};
    if (!max_states)
        return {KeyDoorVerdict::state_limit, {}};
    struct Node {
        Cell p;
        unsigned keys;
        std::size_t parent;
        int d;
    };
    auto key = [&](Cell x, unsigned k) { return (std::uint64_t(x.r * w + x.c) << 6) | k; };
    std::map<std::uint64_t, std::size_t> seen{{key(start, initial), 0}};
    std::vector<Node> q{{start, initial, 0, -1}};
    for (std::size_t z = 0; z < q.size(); ++z) {
        auto n = q[z];
        for (int d = 0; d < 4; ++d) {
            Cell y{n.p.r + detail::dr[d], n.p.c + detail::dc[d]};
            if (y.r < 0 || y.c < 0 || y.r >= h || y.c >= w)
                continue;
            char ch = field[y.r][y.c];
            if (ch == '#' || (ch >= 'A' && ch <= 'F' && !(n.keys >> (ch - 'A') & 1)))
                continue;
            auto k = n.keys;
            if (ch >= 'a' && ch <= 'f')
                k |= 1U << (ch - 'a');
            if (k == goal) {
                std::string s(1, "URDL"[d]);
                for (auto i = z; q[i].d >= 0; i = q[i].parent)
                    s += "URDL"[q[i].d];
                std::reverse(s.begin(), s.end());
                return {KeyDoorVerdict::solved, std::move(s)};
            }
            auto id = key(y, k);
            if (seen.contains(id))
                continue;
            if (q.size() == max_states)
                return {KeyDoorVerdict::state_limit, {}};
            seen[id] = q.size();
            q.push_back({y, k, z, d});
        }
    }
    return {KeyDoorVerdict::impossible, {}};
}
} // namespace eez::daily::board
