#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GlobalSymbolReplacementPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/string/GlobalSymbolReplacementPlan.hpp.html
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
namespace global_symbol_replacement_detail {
using IdMoves = std::vector<std::pair<int, int>>;

// f[x] is the unique final label required for positions originally labeled x;
// -1 denotes a symbol absent from the source.
inline std::optional<IdMoves> schedule(const std::vector<int>& f) {
    const int k = static_cast<int>(f.size());
    std::vector<int> indeg(k), pred(k), peel;
    std::vector<unsigned char> target(k), done(k);
    for (int x = 0; x < k; ++x) if (f[x] >= 0) {
        target[f[x]] = true;
        if (f[x] != x) ++indeg[f[x]];
    }
    int spare = -1;
    for (int x = 0; x < k; ++x) {
        if (!target[x]) spare = x;
        if (!indeg[x]) peel.push_back(x);
    }
    for (std::size_t i = 0; i < peel.size(); ++i) {
        const int x = peel[i], y = f[x];
        if (y >= 0 && y != x && !--indeg[y]) peel.push_back(y);
    }
    // Exactly the vertices in nontrivial cycles survive the peel.
    for (int x = 0; x < k; ++x) if (indeg[x]) pred[f[x]] = x;
    IdMoves ops;
    auto unwind = [&](int entry, int buffer) {
        int hole = pred[entry];
        ops.emplace_back(hole, buffer);
        while (hole != entry) {
            done[hole] = true;
            ops.emplace_back(pred[hole], hole);
            hole = pred[hole];
        }
        done[entry] = true;
        ops.emplace_back(buffer, entry);
    };
    // An incoming x->y is a free buffer: x and pred[y] have the same goal.
    for (int x : peel) {
        const int y = f[x];
        if (y >= 0 && indeg[y] && !done[y]) {
            unwind(y, x);
            done[x] = true;
        }
    }
    // Send all remaining tree vertices after their destinations are settled.
    for (auto it = peel.rbegin(); it != peel.rend(); ++it) {
        const int x = *it;
        if (!done[x] && f[x] >= 0 && f[x] != x) ops.emplace_back(x, f[x]);
    }
    // A symbol missing in the target is now empty. Reuse it for pure cycles.
    for (int x = 0; x < k; ++x) if (indeg[x] && !done[x]) {
        if (spare < 0) return std::nullopt;
        unwind(x, spare);
    }
    return ops;
}
} // namespace global_symbol_replacement_detail

// Return a shortest sequence of global replacements x->y over labels [0,k).
inline std::optional<std::vector<std::pair<int, int>>> global_symbol_replacement_plan(
    std::span<const int> source, std::span<const int> target, int k) {
    if (k < 0 || source.size() != target.size()) return std::nullopt;
    std::vector<int> f(k, -1);
    for (std::size_t i = 0; i < source.size(); ++i) {
        const int x = source[i], y = target[i];
        if (x < 0 || x >= k || y < 0 || y >= k || (f[x] >= 0 && f[x] != y))
            return std::nullopt;
        f[x] = y;
    }
    return global_symbol_replacement_detail::schedule(f);
}

// Byte strings, explicit distinct allowed symbols (including any temporary symbol).
inline std::optional<std::vector<std::pair<char, char>>> global_symbol_replacement_plan(
    std::string_view source, std::string_view target, std::string_view alphabet) {
    if (source.size() != target.size()) return std::nullopt;
    std::array<int, std::size_t{1} + std::numeric_limits<unsigned char>::max()> id;
    id.fill(-1);
    for (std::size_t j = 0; j < alphabet.size(); ++j) {
        int& v = id[static_cast<unsigned char>(alphabet[j])];
        if (v >= 0) return std::nullopt;
        v = static_cast<int>(j);
    }
    std::vector<int> f(alphabet.size(), -1);
    for (std::size_t i = 0; i < source.size(); ++i) {
        const int x = id[static_cast<unsigned char>(source[i])];
        const int y = id[static_cast<unsigned char>(target[i])];
        if (x < 0 || y < 0 || (f[x] >= 0 && f[x] != y)) return std::nullopt;
        f[x] = y;
    }
    const auto ids = global_symbol_replacement_detail::schedule(f);
    if (!ids) return std::nullopt;
    std::vector<std::pair<char, char>> ret;
    ret.reserve(ids->size());
    for (auto [x, y] : *ids) ret.emplace_back(alphabet[x], alphabet[y]);
    return ret;
}
} // namespace eez::daily
