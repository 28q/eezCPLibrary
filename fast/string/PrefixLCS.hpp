#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/PrefixLCS.hpp
// https://28q.github.io/eezCPLibrary/fast/string/PrefixLCS.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Prefix vs substring LCS for arbitrary match predicates. A chain is
// strictly increasing in both coordinates. The column universe is fixed.
class PrefixLCS {
    using Word = std::uint64_t;
    struct Plane {
        int zero = 0;
        std::vector<Word> bits;
        std::vector<int> before;
        int ones(int p) const {
            return before[p/64]+std::popcount(bits[p/64]&((Word(1)<<(p%64))-1));
        }
    };
    struct Row {
        int tail = 0;
        std::vector<Word> swaps;
        std::vector<Plane> index;

        void build(std::vector<int> a) {
            const int n = int(a.size());
            std::vector<int> tmp(n);
            int h = std::bit_width(unsigned(n));
            index.resize(h);
            for (auto& plane : index) {
                const int mask = 1 << --h;
                auto& bits = plane.bits;
                bits.assign(n/64+1,0);
                for (int i = 0; i < n; ++i) {
                    if (a[i]&mask) bits[i/64] |= Word(1)<<(i%64);
                    else ++plane.zero;
                }
                auto& before = plane.before;
                before.resize(bits.size());
                for (std::size_t i = 1; i < bits.size(); ++i)
                    before[i] = before[i-1]+std::popcount(bits[i-1]);
                int lo = 0, hi = plane.zero;
                for (int x : a) tmp[(x&mask) ? hi++ : lo++] = x;
                tmp.swap(a);
            }
        }

        int less(int a,int b,int upper) const {
            int h = int(index.size()), ans = 0;
            for (const auto& plane : index) {
                const int x = plane.ones(a), y = plane.ones(b);
                if ((upper>>--h)&1) {
                    ans += (b-y)-(a-x);
                    a = plane.zero+x;
                    b = plane.zero+y;
                } else {
                    a -= x;
                    b -= y;
                }
            }
            return ans;
        }
    };
    std::vector<int> frontier_;
    std::deque<Row> history_;

    void check(int i,int l,int r) const {
        if (i < 0 || i > rows() || l < 0 || l > r || r > columns())
            throw std::out_of_range("prefix or column interval");
    }
    template<class Predicate>
    static std::optional<int> lower(int a,int b,Predicate reaches) {
        if (!reaches(b)) return std::nullopt;
        while (a < b) {
            int mid = a+(b-a)/2;
            if (reaches(mid)) b = mid;
            else a = mid+1;
        }
        return a;
    }

public:
    explicit PrefixLCS(int n) {
        if (n < 0) throw std::invalid_argument("negative column count");
        frontier_.resize(n);
        for (int i = 0; i < n; ++i) frontier_[i] = i+1;
    }
    int rows() const { return int(history_.size()); }
    int columns() const { return int(frontier_.size()); }

    // For an interval starting at l, an incoming vertical label <= l
    // means the column gains one. A horizontal label <= l means the
    // row gains zero. Matching swaps; on mismatch use AND and OR.
    template<class Match>
    void append(Match&& match) {
        if (rows() == std::numeric_limits<int>::max()) throw std::length_error("too many rows");
        Row row;
        row.swaps.assign(columns()/64+1,0);
        auto next = frontier_;
        for (int j = 0; j < columns(); ++j) {
            if (bool(match(j)) || row.tail > next[j]) {
                row.swaps[j/64] |= Word(1)<<(j%64);
                std::swap(row.tail,next[j]);
            }
        }
        row.build(next);
        history_.push_back(std::move(row));
        frontier_.swap(next);
    }
    void pop() {
        if (!rows()) throw std::out_of_range("empty history");
        Row& row = history_.back();
        for (int j = columns(); j-- > 0;)
            if ((row.swaps[j/64]>>(j%64))&1) std::swap(row.tail,frontier_[j]);
        history_.pop_back();
    }

    // Rows [0,i), columns [l,r).
    int query(int i,int l,int r) const {
        check(i,l,r);
        return !i || l == r ? 0 : history_[i-1].less(l,r,l+1);
    }
    std::optional<int> first_row(int l,int r,int length) const {
        check(0,l,r);
        if (length < 0) throw std::invalid_argument("negative length");
        return lower(0,rows(),[&](int i) { return query(i,l,r) >= length; });
    }
    std::optional<int> first_end(int i,int l,int length) const {
        check(i,l,l);
        if (length < 0) throw std::invalid_argument("negative length");
        return lower(l,columns(),[&](int r) { return query(i,l,r) >= length; });
    }
    std::vector<std::pair<int,int>> witness(int i,int l,int r) const {
        std::vector<std::pair<int,int>> out(query(i,l,r));
        for (int k = int(out.size()); k > 0; --k) {
            // Minimize both upper endpoints while keeping length k.
            // Every optimal chain now ends at their common corner.
            i = *lower(0,i,[&](int x) { return query(x,l,r) >= k; });
            r = *lower(l,r,[&](int y) { return query(i,l,y) >= k; });
            out[k-1] = {i-1,r-1};
            --i;
            --r;
        }
        return out;
    }
};
} // namespace eez::fast
