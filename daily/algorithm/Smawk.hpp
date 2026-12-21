#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/Smawk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// better(row, candidate, incumbent) is strict; equal columns favor the earliest.
// For i<j and a<b, better(i,b,a) must imply better(j,b,a).
template<class Better>
std::vector<std::size_t> smawk(std::size_t rows, std::size_t cols, Better better) {
    using Size = std::size_t;
    using List = std::vector<Size>;
    if (!rows) return {};
    if (!cols) throw std::invalid_argument("SMAWK needs a column for every row");
    List ans(rows), row_ids(rows), col_ids(cols);
    std::iota(row_ids.begin(), row_ids.end(), Size(0));
    std::iota(col_ids.begin(), col_ids.end(), Size(0));
    const auto solve = [&](const auto& self, const List& rr, const List& cc) -> void {
        if (rr.empty()) return;
        List keep, odd;
        keep.reserve(std::min(rr.size(), cc.size()));
        for (Size c : cc) {
            while (!keep.empty() && better(rr[keep.size() - 1], c, keep.back())) keep.pop_back();
            if (keep.size() < rr.size()) keep.push_back(c);
        }
        odd.reserve(rr.size() / 2);
        for (Size i = 1; i < rr.size(); i += 2) odd.push_back(rr[i]);
        self(self, odd, keep);
        Size l = 0;
        for (Size i = 0; i < rr.size(); i += 2) {
            Size r = keep.size() - 1;
            if (i + 1 < rr.size()) {
                r = l;
                while (r < keep.size() && keep[r] != ans[rr[i + 1]]) ++r;
                if (r == keep.size()) throw std::logic_error("inconsistent SMAWK comparator");
            }
            Size best = l;
            for (Size j = l + 1; j <= r; ++j) if (better(rr[i], keep[j], keep[best])) best = j;
            ans[rr[i]] = keep[best];
            l = r;
        }
    };
    solve(solve, row_ids, col_ids);
    return ans;
}

} // namespace eez::daily
