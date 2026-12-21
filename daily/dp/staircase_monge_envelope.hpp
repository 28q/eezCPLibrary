#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/staircase_monge_envelope.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/staircase_monge_envelope.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {
// cost(row, column): rows are numbered by insertion from zero. Each row is
// valid on [first, columns); first must be nondecreasing across insertions.
// Wherever both rows are valid, if a newer row ties or beats an older one,
// it must also tie or beat it at every greater column. Ties favor newer rows.
// Existing valid costs and their order must remain unchanged.
template<class Cost>
class StaircaseMongeEnvelope {
    using Id = std::size_t;
    using Value = std::decay_t<std::invoke_result_t<const Cost&, Id, int>>;
    struct Segment { int first; Id row; };
    int columns_, last_ = 0;
    Id rows_ = 0;
    Cost cost_;
    std::vector<Segment> segments_;

public:
    StaircaseMongeEnvelope(int columns, Cost cost)
        : columns_(columns), cost_(std::move(cost)) {
        if (columns < 0) throw std::invalid_argument("negative column count");
    }

    // Return the inserted row ID. Amortized O(log(columns + 1)) comparisons.
    Id add(int first) {
        if (first < last_ || first > columns_) throw std::out_of_range("invalid activation column");
        const Id row = rows_;
        auto accept_id = [&] { last_ = first; return rows_++; };
        if (first == columns_) return accept_id();
        auto wins = [&](Id old, int x) { return !(cost_(old, x) < cost_(row, x)); };
        if (!segments_.empty() && !wins(segments_.back().row, columns_ - 1)) return accept_id();

        auto keep = segments_.size();
        while (keep && first <= segments_[keep - 1].first &&
               wins(segments_[keep - 1].row, segments_[keep - 1].first))
            --keep;

        int lo = first;
        if (keep) {
            const auto [start, old] = segments_[keep - 1];
            lo = std::max(first, start);
            // The new row wins at the horizon; any removed suffix could only
            // have been better than this surviving old row on its segments.
            int hi = columns_ - 1;
            while (lo < hi) {
                const int mid = lo + (hi - lo) / 2;
                if (wins(old, mid)) hi = mid;
                else lo = mid + 1;
            }
        }
        segments_.resize(keep);
        segments_.push_back({lo, row});
        return accept_id();
    }

    // Return (minimum cost, newest argmin), or nullopt if no active row.
    // O(log(rows + 1)) comparisons plus one cost evaluation.
    std::optional<std::pair<Value, Id>> query(int column) const {
        if (column < 0 || column >= columns_) throw std::out_of_range("column index");
        auto it = std::upper_bound(segments_.begin(), segments_.end(), column,
                                   [](int x, Segment s) { return x < s.first; });
        if (it == segments_.begin()) return std::nullopt;
        const Id row = (--it)->row;
        return std::pair<Value, Id>{cost_(row, column), row};
    }
};
} // namespace eez::daily
