#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineSubarrayMultisetRelations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayMultisetRelations.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct SubarrayMultisetQuery { std::size_t a_left,a_right,b_left,b_right; };
struct SubarrayMultisetMismatch {
    std::int64_t key;
    std::size_t a_count,b_count;
    friend bool operator==(const SubarrayMultisetMismatch&,const SubarrayMultisetMismatch&) = default;
};
struct SubarrayMultisetRelation {
    std::size_t a_size,b_size,a_distinct,b_distinct,multiset_intersection,set_intersection;
    std::optional<SubarrayMultisetMismatch> first_multiplicity_difference,first_presence_difference;
    std::size_t multiset_union() const { return a_size+b_size-multiset_intersection; }
    std::size_t set_union() const { return a_distinct+b_distinct-set_intersection; }
    bool a_submultiset() const { return a_size == multiset_intersection; }
    bool b_submultiset() const { return b_size == multiset_intersection; }
    bool a_subset() const { return a_distinct == set_intersection; }
    bool b_subset() const { return b_distinct == set_intersection; }
    bool same_multiset() const { return !first_multiplicity_difference; }
    bool same_set() const { return !first_presence_difference; }
    friend bool operator==(const SubarrayMultisetRelation&,const SubarrayMultisetRelation&) = default;
};

namespace subarray_multiset_detail {
class MinBitset {
    std::vector<std::vector<std::uint64_t>> layers_;
public:
    explicit MinBitset(std::size_t n) {
        if (n == 0) return;
        do {
            n = n/64 + (n%64 != 0);
            layers_.emplace_back(n);
        } while (n > 1);
    }
    void set(std::size_t i,bool flag) {
        for (auto& a : layers_) {
            const auto bit = std::uint64_t{1}<<(i%64);
            i /= 64;
            auto& word = a[i];
            const bool old = word != 0;
            if (flag) word |= bit;
            else word &= ~bit;
            flag = word != 0;
            if (flag == old) return;
        }
    }
    std::optional<std::size_t> first() const {
        if (layers_.empty() || layers_.back()[0] == 0) return std::nullopt;
        std::size_t i = 0;
        for (auto t = layers_.size(); t--;) i = 64*i+std::countr_zero(layers_[t][i]);
        return i;
    }
};
}  // namespace subarray_multiset_detail

inline std::vector<SubarrayMultisetRelation> offline_subarray_multiset_relations(
    std::span<const std::int64_t> a,std::span<const std::int64_t> b,
    std::span<const SubarrayMultisetQuery> queries,std::size_t block_width = 0) {
    if (a.size() > std::numeric_limits<std::uint32_t>::max() ||
        b.size() > std::numeric_limits<std::uint32_t>::max() ||
        a.size() > std::numeric_limits<std::size_t>::max()-b.size())
        throw std::length_error("subarray multiset size");
    for (auto [l,r,x,y] : queries)
        if (l > r || r > a.size() || x > y || y > b.size())
            throw std::out_of_range("subarray multiset range");
    if (queries.empty()) return {};
    if (!block_width) {
        const auto q = std::sqrt(std::sqrt(static_cast<long double>(queries.size())));
        block_width = std::max(std::size_t{1},std::size_t(std::max(a.size(),b.size())/q));
    }

    using Key = std::int64_t;
    std::vector<Key> keys(a.begin(),a.end());
    keys.insert(keys.end(),b.begin(),b.end());
    std::sort(keys.begin(),keys.end());
    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    const auto encode = [&](std::span<const Key> v) {
        std::vector<std::size_t> out;
        out.reserve(v.size());
        for (const auto x : v)
            out.push_back(std::size_t(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin()));
        return out;
    };
    const std::array<std::vector<std::size_t>,2> codes{encode(a),encode(b)};
    struct Event { std::array<std::size_t,4> order; std::size_t id; };
    std::vector<Event> order;
    order.reserve(queries.size());
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto [l,r,x,y] = queries[i];
        order.push_back({{l/block_width,r/block_width,x/block_width,y},i});
    }
    std::sort(order.begin(),order.end(),[](const Event& x,const Event& y) {
        bool reverse = false;
        for (std::size_t d = 0; d < x.order.size(); ++d) {
            if (x.order[d] != y.order[d]) return reverse ? x.order[d] > y.order[d] : x.order[d] < y.order[d];
            reverse ^= (x.order[d]%2 != 0);
        }
        return x.id < y.id;
    });

    std::vector<std::array<std::size_t,2>> count(keys.size());
    std::array<std::size_t,2> distinct{};
    std::size_t common = 0,shared = 0;
    subarray_multiset_detail::MinBitset multiplicity(keys.size()),presence(keys.size());
    const auto bump = [&](std::size_t side,std::size_t i,bool insert) {
        const auto code = codes[side][i];
        auto& f = count[code];
        auto& own = f[side];
        const auto old = own,other = f[1-side];
        if (insert) ++own; else --own;
        common += std::min(own,other)-std::min(old,other);
        if (old == 0 || own == 0) {
            const auto d = std::size_t(own != 0)-std::size_t(old != 0);
            distinct[side] += d;
            if (other) shared += d;
            presence.set(code,(own != 0) != (other != 0));
        }
        if ((old == other) != (own == other)) multiplicity.set(code,own != other);
    };
    std::array<std::size_t,2> l{},r{};
    const auto move = [&](std::size_t side,std::size_t x,std::size_t y) {
        while (l[side] > x) bump(side,--l[side],true);
        while (r[side] < y) bump(side,r[side]++,true);
        while (l[side] < x) bump(side,l[side]++,false);
        while (r[side] > y) bump(side,--r[side],false);
    };
    const auto witness = [&](const auto& bits) -> std::optional<SubarrayMultisetMismatch> {
        if (const auto i = bits.first()) return SubarrayMultisetMismatch{keys[*i],count[*i][0],count[*i][1]};
        return std::nullopt;
    };
    std::vector<SubarrayMultisetRelation> out(queries.size());
    for (const auto& e : order) {
        const auto [x,y,z,w] = queries[e.id];
        move(0,x,y);
        move(1,z,w);
        out[e.id] = {y-x,w-z,distinct[0],distinct[1],common,shared,witness(multiplicity),witness(presence)};
    }
    return out;
}

}  // namespace eez::daily
