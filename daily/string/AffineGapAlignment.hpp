#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AffineGapAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

enum class AlignmentColumn { pair, first_only, second_only };
struct AffineGapCosts {
    std::uint64_t mismatch, open, extend;
};
struct AffineGapAlignment {
    std::uint64_t cost;
    std::vector<AlignmentColumn> columns;
};

// A consecutive gap of length l costs open+(l-1)*extend.
inline AffineGapAlignment affine_gap_alignment(std::string_view a, std::string_view b,
                                               AffineGapCosts c, bool traceback = true) {
    using U = std::uint64_t;
    using Row = std::array<U, 3>;
    constexpr U inf = std::numeric_limits<U>::max();
    const std::size_t n = a.size(), m = b.size();
    const U max_cost = std::max({c.mismatch, c.open, c.extend});
    if (n == std::numeric_limits<std::size_t>::max() || m == std::numeric_limits<std::size_t>::max() ||
        (max_cost && (n > (inf - 1) / max_cost || m > (inf - 1) / max_cost - n)))
        throw std::length_error("affine alignment length/cost overflow");
    std::vector<unsigned char> table;
    if (traceback) {
        if (n + 1 > table.max_size() / (m + 1))
            throw std::length_error("affine alignment trace too large");
        table.resize((n + 1) * (m + 1));
    }
    const Row unreachable{inf, inf, inf};
    std::vector<Row> prev(m + 1, unreachable), cur = prev;
    const auto add = [&](U v, U x) { return v == inf ? inf : v + x; };
    for (std::size_t i = 0; i <= n; ++i) {
        for (std::size_t j = 0; j <= m; ++j) {
            if (!i && !j) {
                cur[0] = {0, inf, inf};
                continue;
            }
            unsigned char code = 0;
            for (unsigned state = 0; state < 3; ++state) {
                cur[j][state] = inf;
                if ((state != 2 && !i) || (state != 1 && !j)) continue;
                const Row& src = state == 0 ? prev[j - 1] : state == 1 ? prev[j] : cur[j - 1];
                for (unsigned from = 0; from < 3; ++from) {
                    const U delta = state == 0 ? (a[i - 1] == b[j - 1] ? 0 : c.mismatch)
                                               : from == state ? c.extend : c.open;
                    if (const U x = add(src[from], delta); x < cur[j][state]) {
                        cur[j][state] = x;
                        code = static_cast<unsigned char>((code & ~(3u << (2 * state))) | (from << (2 * state)));
                    }
                }
            }
            if (traceback) table[i * (m + 1) + j] = code;
        }
        cur.swap(prev);
    }
    const auto best = std::min_element(prev[m].begin(), prev[m].end());
    AffineGapAlignment out{*best, {}};
    if (traceback) {
        unsigned state = unsigned(best - prev[m].begin());
        for (std::size_t i = n, j = m; i || j;) {
            const auto from = (table[i * (m + 1) + j] >> (2 * state)) & 3u;
            out.columns.push_back(static_cast<AlignmentColumn>(state));
            if (state != 2) --i;
            if (state != 1) --j;
            state = from;
        }
        std::reverse(out.columns.begin(), out.columns.end());
    }
    return out;
}

} // namespace eez::daily
