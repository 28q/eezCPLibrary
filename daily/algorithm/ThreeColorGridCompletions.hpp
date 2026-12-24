#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorGridCompletions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorGridCompletions.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct GridColorCount {
    bool within_width;
    std::uint32_t count;
};
// Fill '.' with 0,1,2, keeping given digits. Orthogonal neighbours must differ.
inline GridColorCount three_color_grid_completions(const Bits &p, std::uint32_t mod, int width_limit = 6) {
    if (!mod || width_limit < 0 || width_limit > 8)
        throw std::invalid_argument("invalid color count parameters");
    auto [h, w] = detail::shape(p);
    for (auto const &row : p)
        for (auto c : row)
            if (c != '.' && (c < '0' || c > '2'))
                throw std::invalid_argument("invalid color clue");
    if (!h || !w)
        return {true, 1 % mod};
    bool tr = w > h;
    if (tr)
        std::swap(h, w);
    if (w > width_limit)
        return {false, 0};
    std::vector<std::string> profiles{""};
    for (int j = 0; j < w; ++j) {
        std::vector<std::string> q;
        for (auto const &s : profiles)
            for (char c = '0'; c <= '2'; ++c)
                if (s.empty() || c != s.back())
                    q.push_back(s + c);
        profiles = std::move(q);
    }
    int n = static_cast<int>(profiles.size());
    std::vector<std::vector<int>> adj(n);
    for (int a = 0; a < n; ++a)
        for (int b = 0; b < n; ++b) {
            bool ok = true;
            for (int i = 0; i < w; ++i)
                if (profiles[a][i] == profiles[b][i]) {
                    ok = false;
                    break;
                }
            if (ok)
                adj[a].push_back(b);
        }
    std::vector<std::uint32_t> ways(n), next(n);
    for (int i = 0; i < h; ++i) {
        std::fill(next.begin(), next.end(), 0);
        for (int a = 0; a < n; ++a) {
            bool ok = true;
            for (int j = 0; j < w; ++j) {
                char c = tr ? p[j][i] : p[i][j];
                if (c != '.' && c != profiles[a][j]) {
                    ok = false;
                    break;
                }
            }
            if (!ok)
                continue;
            if (!i) {
                next[a] = 1 % mod;
                continue;
            }
            std::uint64_t sum = 0;
            for (int b : adj[a])
                sum += ways[b];
            next[a] = static_cast<std::uint32_t>(sum % mod);
        }
        ways.swap(next);
    }
    std::uint64_t total = 0;
    for (auto x : ways)
        total += x;
    return {true, static_cast<std::uint32_t>(total % mod)};
}
} // namespace eez::daily::board
