#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeAbsoluteDifferences.hpp.html
#include "MoOrder.hpp"
#include "MoWithUpdates.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {

struct RangeAbsoluteCost {
    std::uint64_t hi = 0,lo = 0;
    friend bool operator==(const RangeAbsoluteCost&,const RangeAbsoluteCost&) = default;
    std::string decimal() const {
        std::array<std::uint32_t,4> a{std::uint32_t(lo),std::uint32_t(lo>>32),
                                    std::uint32_t(hi),std::uint32_t(hi>>32)};
        std::string out;
        bool nonzero;
        do {
            std::uint64_t carry = 0;
            nonzero = false;
            for (auto i = a.size(); i--;) {
                const auto v = (carry<<32)|a[i];
                a[i] = std::uint32_t(v/10);
                carry = v%10;
                nonzero |= (a[i] != 0);
            }
            out.push_back(char('0'+carry));
        } while (nonzero);
        std::reverse(out.begin(),out.end());
        return out;
    }
};

struct RangeAbsoluteDifferences {
    RangeAbsoluteCost pair_sum, minimum_l1;
    std::optional<std::int64_t> lower_median,upper_median;
    friend bool operator==(const RangeAbsoluteDifferences&,const RangeAbsoluteDifferences&) = default;
};

namespace range_absolute_detail {
using Key = std::int64_t;
using U = std::uint64_t;
using Cost = RangeAbsoluteCost;
inline U encode(Key x) { return U(x)^(U{1}<<63); }

inline Cost add(Cost a,Cost b) {
    const auto lo = a.lo+b.lo;
    return {a.hi+b.hi+(lo<a.lo),lo};
}
inline Cost sub(Cost a,Cost b) {
    return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};
}
// c is a window size, bounded by INT32_MAX.
inline Cost mul(U x,U c) {
    const auto a = U(std::uint32_t(x))*c,b = (x>>32)*c;
    return add({0,a},{b>>32,b<<32});
}
struct Fenwick {
    struct Moment { std::size_t count = 0; Cost sum; };
    std::vector<Moment> bit;
    explicit Fenwick(std::size_t n) : bit(n+1) {}
    static std::size_t lowbit(std::size_t x) { return x&(0-x); }
    Moment prefix(std::size_t i) const {
        Moment m;
        for (; i; i -= lowbit(i)) {
            m.count += bit[i].count;
            m.sum = add(m.sum,bit[i].sum);
        }
        return m;
    }
    void bump(std::size_t i,U value,bool insert) {
        for (++i; i < bit.size(); i += lowbit(i)) {
            if (insert) { ++bit[i].count; bit[i].sum = add(bit[i].sum,{0,value}); }
            else { --bit[i].count; bit[i].sum = sub(bit[i].sum,{0,value}); }
        }
    }
    std::size_t kth(std::size_t k) const {
        std::size_t p = 0;
        for (auto d = std::bit_floor(bit.size()-1); d; d /= 2) {
            if (d >= bit.size()-p) continue;
            const auto q = p+d;
            if (bit[q].count <= k) { k -= bit[q].count; p = q; }
        }
        return p;
    }
};
}  // namespace range_absolute_detail

inline std::vector<RangeAbsoluteDifferences> offline_range_absolute_differences(
    std::span<const std::int64_t> initial,std::span<const MoPointAssignment<std::int64_t>> edits,
    std::span<const TimedRange> queries) {
    using namespace range_absolute_detail;
    if (initial.size() > std::numeric_limits<std::int32_t>::max() ||
        !std::in_range<int>(initial.size())) throw std::length_error("absolute range size");
    const auto n = static_cast<int>(initial.size());
    for (const auto& e : edits)
        if (e.index < 0 || e.index >= n) throw std::out_of_range("absolute range edit");
    for (auto [l,r,t] : queries)
        if (l < 0 || l > r || r > n || t > edits.size()) throw std::out_of_range("absolute range query");
    if (queries.empty()) return {};
    std::vector<Key> keys(initial.begin(),initial.end());
    for (const auto& e : edits) keys.push_back(e.value);
    std::sort(keys.begin(),keys.end());
    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    const auto code = [&](Key x) {
        return std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin());
    };
    std::vector<std::size_t> a;
    a.reserve(initial.size());
    for (auto x : initial) a.push_back(code(x));
    std::vector<RangeAbsoluteDifferences> result(queries.size());

    struct State {
        const std::vector<Key>& keys;
        const std::vector<std::size_t>& initial;
        std::vector<RangeAbsoluteDifferences>& out;
        Fenwick tree;
        std::size_t n = 0;
        Cost sum,pairs;

        Cost distance(std::size_t id) const {
            const auto x = encode(keys[id]);
            const auto low = tree.prefix(id);
            return add(sub(mul(x,low.count),low.sum),sub(sub(sum,low.sum),mul(x,n-low.count)));
        }
        void insert(std::size_t id) {
            pairs = add(pairs,distance(id));
            const auto x = encode(keys[id]);
            tree.bump(id,x,true);
            sum = add(sum,{0,x});
            ++n;
        }
        void erase(std::size_t id) {
            pairs = sub(pairs,distance(id));
            const auto x = encode(keys[id]);
            tree.bump(id,x,false);
            sum = sub(sum,{0,x});
            --n;
        }
        void add_left(int i) { insert(initial[i]); }
        void add_right(int i) { insert(initial[i]); }
        void remove_left(int i) { erase(initial[i]); }
        void remove_right(int i) { erase(initial[i]); }
        void add_left(int,std::size_t id) { insert(id); }
        void add_right(int,std::size_t id) { insert(id); }
        void remove_left(int,std::size_t id) { erase(id); }
        void remove_right(int,std::size_t id) { erase(id); }
        void replace(int,std::size_t old,std::size_t next) {
            if (next != old) { erase(old); insert(next); }
        }
        void answer(std::size_t q) {
            if (!n) return;
            const auto k = tree.kth((n-1)/2);
            out[q] = {pairs,distance(k),keys[k],keys[tree.kth(n/2)]};
        }
    } state{keys,a,result,Fenwick(keys.size()),0,{},{}};
    if (edits.empty()) {
        std::vector<std::pair<int,int>> ranges;
        ranges.reserve(queries.size());
        for (auto [l,r,t] : queries) { (void)t; ranges.emplace_back(l,r); }
        run_mo(n,ranges,state);
    } else {
        std::vector<MoPointAssignment<std::size_t>> e;
        e.reserve(edits.size());
        for (auto [i,x] : edits) e.push_back({i,code(x)});
        run_mo_with_updates<std::size_t>(a,e,queries,state);
    }
    return result;
}

}  // namespace eez::daily
