#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicSubarrayMultiplicityTotals {
public:
    using Key = std::int64_t;
    using Count = std::uint64_t;

private:
    using Positions = std::set<std::size_t>;
    struct Group {
        Positions positions;
        std::vector<Count> totals;
        explicit Group(std::size_t k) : totals(k) {}
    };
    std::vector<Key> values_;
    std::size_t k_;
    std::map<Key,Group> groups_;
    std::vector<Count> totals_,before_,after_;

    static std::size_t check_size(std::size_t n,std::size_t k) {
        if (!k) throw std::invalid_argument("subarray multiplicity limit");
        constexpr auto max = std::numeric_limits<Count>::max();
        if (n > max-2 || n == std::numeric_limits<std::size_t>::max())
            throw std::length_error("subarray multiplicity size");
        std::array<Count,3> factors{Count(n),Count(n)+1,Count(n)+2};
        for (Count d : {Count{2},Count{3}}) {
            for (auto& x : factors) if (x%d == 0) { x /= d; break; }
        }
        Count size = 1;
        for (auto x : factors) {
            if (x && size > max/x) throw std::length_error("subarray multiplicity total");
            size *= x;
        }
        return k;
    }
    void validate(std::size_t t,bool exact) const {
        if (t == 0 || t > k_ || (exact && t == k_))
            throw std::out_of_range("subarray multiplicity threshold");
    }
    void anchor(const Positions& a,Positions::const_iterator i,std::vector<Count>& sums) const {
        const auto previous = i == a.begin() ? 0 : *std::prev(i);
        const Count left_choices = *i-previous;
        for (std::size_t t = 0; t < k_ && i != a.end(); ++t,++i)
            sums[t] += left_choices*(size()+1-*i);
    }
    void neighborhood(const Positions& a,std::size_t p,std::vector<Count>& out) const {
        std::fill(out.begin(),out.end(),0);
        auto begin = a.lower_bound(p), end = a.upper_bound(p);
        // The first successor is affected because its preceding occurrence may change.
        if (end != a.end()) ++end;
        for (std::size_t t = 1; t < k_ && begin != a.begin(); ++t) --begin;
        for (auto i = begin; i != end; ++i) anchor(a,i,out);
    }
    void apply(Group& g) {
        for (std::size_t t = 0; t < k_; ++t) {
            // Modulo arithmetic also permits the transient state while moving an occurrence.
            const auto d = after_[t]-before_[t];
            g.totals[t] += d;
            totals_[t] += d;
        }
    }
    void insert(Key x,std::size_t p) {
        auto [it,created] = groups_.try_emplace(x,k_);
        auto& g = it->second;
        neighborhood(g.positions,p,before_);
        try { g.positions.insert(p); }
        catch (...) { if (created) groups_.erase(it); throw; }
        neighborhood(g.positions,p,after_);
        apply(g);
    }
    void remove(Key x,std::size_t p) {
        const auto it = groups_.find(x);
        auto& g = it->second;
        neighborhood(g.positions,p,before_);
        g.positions.erase(p);
        neighborhood(g.positions,p,after_);
        apply(g);
        if (g.positions.empty()) groups_.erase(it);
    }

public:
    explicit DynamicSubarrayMultiplicityTotals(std::vector<Key> values,std::size_t max_threshold = 2)
        : values_(std::move(values)),k_(check_size(values_.size(),max_threshold)),
          totals_(k_),before_(k_),after_(k_) {
        for (std::size_t i = 0; i < size(); ++i)
            groups_.try_emplace(values_[i],k_).first->second.positions.insert(i+1);
        for (auto& [_,g] : groups_) {
            for (auto i = g.positions.begin(); i != g.positions.end(); ++i) anchor(g.positions,i,g.totals);
            for (std::size_t t = 0; t < k_; ++t) totals_[t] += g.totals[t];
        }
    }
    std::size_t size() const { return values_.size(); }
    std::size_t max_threshold() const { return k_; }
    Key get(std::size_t i) const { return values_.at(i); }

    void set(std::size_t i,Key key) {
        auto& old = values_.at(i);
        if (old == key) return;
        insert(key,i+1);
        remove(old,i+1);
        old = key;
    }
    Count at_least(std::size_t t) const {
        validate(t,false);
        return totals_[t-1];
    }
    Count at_least(Key key,std::size_t t) const {
        validate(t,false);
        const auto it = groups_.find(key);
        return it == groups_.end() ? 0 : it->second.totals[t-1];
    }
    Count exactly(std::size_t t) const {
        validate(t,true);
        return totals_[t-1]-totals_[t];
    }
    Count exactly(Key key,std::size_t t) const {
        validate(t,true);
        const auto it = groups_.find(key);
        return it == groups_.end() ? 0 : it->second.totals[t-1]-it->second.totals[t];
    }
};

}  // namespace eez::daily
