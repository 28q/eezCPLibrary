#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LZFactorization.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html
#include "SuffixIndex.hpp"
#include "../data-structure/RangeExtremumIndex.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

struct PreviousFactor { int source = -1, length = 0; };
struct LZPhrase { int start, length, source; };

class LZFactorization {
    SuffixIndex suffix_;
    RangeExtremumIndex<int> earliest_;
    std::vector<PreviousFactor> overlap_;

    void build() {
        const auto sa = suffix_.suffix_array();
        earliest_ = RangeExtremumIndex<int>(std::vector<int>(sa.begin(), sa.end()));
        overlap_.resize(sa.size());
        auto offer = [&](int p, int source) {
            const int d = suffix_.lce(p, source);
            if (d > overlap_[p].length) overlap_[p] = {source, d};
        };
        // Nearest smaller suffix starts on both sides suffice: LCP decreases when the rank interval grows.
        std::vector<int> stack;
        for (int p : sa) {
            while (!stack.empty() && stack.back() > p) {
                offer(stack.back(), p);
                stack.pop_back();
            }
            if (!stack.empty()) offer(p, stack.back());
            stack.push_back(p);
        }
    }

    int earliest_at_least(int p, int length) const {
        const auto sa = suffix_.suffix_array();
        const int r = suffix_.rank(p);
        int lo = 0, hi = r;
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2;
            if (suffix_.lce(p, sa[mid]) >= length) hi = mid;
            else lo = mid + 1;
        }
        const int l = lo;
        lo = r;
        hi = size() - 1;
        while (lo < hi) {
            const int mid = lo + (hi - lo) / 2 + 1;
            if (suffix_.lce(p, sa[mid]) >= length) lo = mid;
            else hi = mid - 1;
        }
        return *earliest_.extremum(l, lo + 1);
    }

public:
    explicit LZFactorization(std::string_view s) : suffix_(s) { build(); }
    template<std::integral T, std::size_t Extent>
    explicit LZFactorization(std::span<T, Extent> s) : suffix_(s) { build(); }

    int size() const { return suffix_.size(); }

    PreviousFactor previous(int p, bool allow_overlap = true) const {
        if (p < 0 || p >= size()) throw std::out_of_range("factor position");
        if (allow_overlap) return overlap_[p];
        PreviousFactor best;
        int lo = 1, hi = std::min(p, size() - p);
        while (lo <= hi) {
            const int mid = lo + (hi - lo) / 2;
            const int q = earliest_at_least(p, mid);
            if (q <= p - mid) {
                best = {q, mid};
                lo = mid + 1;
            } else hi = mid - 1;
        }
        return best;
    }

    std::vector<LZPhrase> phrases(bool allow_overlap = true) const {
        std::vector<LZPhrase> out;
        for (int p = 0; p < size();) {
            auto [source, length] = previous(p, allow_overlap);
            if (!length) length = 1;
            out.push_back({p, length, source});
            p += length;
        }
        return out;
    }
};

} // namespace eez::daily
