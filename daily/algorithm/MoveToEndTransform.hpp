#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoveToEndTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

// An operation removes one occurrence, then inserts it at the front/back.
// Values equivalent under Compare are interchangeable; witnesses identify
// physical occurrences by both original index and current (pre-move) index.
class MoveToEndTransform {
    using S = std::size_t;
    using Segment = std::pair<S,S>;
    std::vector<S> p_, q_;
    std::vector<std::vector<S>> pos_; // target positions for each symbol
    bool ok_ = false, equal_ = false;

    Segment front_segment() const {
        S j = q_.size();
        for (S i = p_.size(); i && j; --i)
            if (p_[i-1] == q_[j-1]) --j;
        return {j,q_.size()};
    }
    Segment back_segment() const {
        S j = 0;
        for (S x : p_)
            if (j < q_.size() && q_[j] == x) ++j;
        return {0,j};
    }
    // d[r] = maximum length of a suffix of q[0,r) that is a subsequence of p.
    // Descend through matches, so one source occurrence is never used twice.
    std::vector<S> lengths() const {
        std::vector<S> d(q_.size()+1, 0);
        for (S x : p_) {
            const auto& v = pos_[x];
            for (auto it = v.rbegin(); it != v.rend(); ++it) {
                const S j = *it;
                d[j+1] = std::max(d[j+1], d[j]+1);
            }
        }
        return d;
    }
    Segment either_segment() const {
        if (equal_) return {0,q_.size()};
        const auto d = lengths();
        const S r = static_cast<S>(std::max_element(d.begin(),d.end())-d.begin());
        return {r-d[r],r};
    }
public:
    enum class End { front, back };
    struct Move { S original_index, current_index; End to; };
    struct Plan {
        S kept_first, kept_last; // half-open target block of unmoved occurrences
        std::vector<Move> moves; // in execution order
    };

    // Seq: vector, string, span, ...; indices [0,size()), copyable ordered keys.
    template<class Seq, class Compare = std::less<>>
    MoveToEndTransform(const Seq& p, const Seq& q, Compare cmp = {}) {
        const S n = p.size();
        if (n != q.size()) return;
        std::map<typename Seq::value_type,S,Compare> id(cmp);
        p_.reserve(n); q_.reserve(n);
        std::vector<S> freq;
        for (const auto& x : p) {
            auto [it, fresh] = id.try_emplace(x,id.size());
            if (fresh) freq.push_back(0);
            p_.push_back(it->second);
            ++freq[it->second];
        }
        pos_.resize(id.size());
        for (const auto& x : q) {
            auto it = id.find(x);
            if (it == id.end() || !freq[it->second]) return;
            const S k = it->second;
            --freq[k]; pos_[k].push_back(q_.size()); q_.push_back(k);
        }
        ok_ = true; equal_ = (p_ == q_);
    }
    bool reachable() const { return ok_; }

    std::optional<S> front_count() const {
        if (!ok_) return std::nullopt;
        return front_segment().first;
    }
    std::optional<S> back_count() const {
        if (!ok_) return std::nullopt;
        return q_.size()-back_segment().second;
    }
    std::optional<S> either_count() const {
        if (!ok_) return std::nullopt;
        auto [l,r] = either_segment();
        return q_.size()-(r-l);
    }

private:
    // A move to the front in reverse target-prefix order, then moves to the
    // back in suffix order. Fenwick stores only as-yet-unmoved source tokens.
    std::optional<Plan> make_plan(Segment block) const {
        if (!ok_) return std::nullopt;
        const S n = p_.size(); const auto [l,r] = block;
        Plan out{l,r,{}};
        if (r-l == n) return equal_ ? std::optional<Plan>(std::move(out)) : std::nullopt;
        std::vector<std::vector<S>> spare(pos_.size());
        S j = l;
        for (S i = 0; i < n; ++i) {
            if (j < r && p_[i] == q_[j]) ++j;
            else spare[p_[i]].push_back(i);
        }
        if (j != r) return std::nullopt;
        out.moves.reserve(n-(r-l));
        std::vector<S> bit(n+1);
        for (S i = 1; i <= n; ++i) bit[i] = i & (S(0)-i);
        S front = 0;
        auto emit = [&](S dst, End to) {
            auto& v = spare[q_[dst]]; const S src = v.back(); v.pop_back();
            S current = front;
            for (S i = src; i; i &= i-1) current += bit[i];
            // A budget witness need not move an element already at that end.
            if (!((to == End::front && current == 0) ||
                  (to == End::back && current == n-1)))
                out.moves.push_back({src,current,to});
            for (S i = src+1; i <= n;) {
                --bit[i];
                const S step = i & (S(0)-i);
                if (step > n-i) break;
                i += step;
            }
            if (to == End::front) ++front;
        };
        for (S k = l; k; --k) emit(k-1, End::front);
        for (S k = r; k < n; ++k) emit(k, End::back);
        return out;
    }
public:
    std::optional<Plan> front_plan() const {
        if (!ok_) return std::nullopt;
        return make_plan(front_segment());
    }
    std::optional<Plan> back_plan() const {
        if (!ok_) return std::nullopt;
        return make_plan(back_segment());
    }
    std::optional<Plan> either_plan() const {
        if (!ok_) return std::nullopt;
        return make_plan(either_segment());
    }
    // At most front_limit front moves and back_limit back moves. Only the
    // target block between the budgets is forced to remain a subsequence.
    bool reachable_with_limits(S front_limit, S back_limit) const {
        if (!ok_) return false;
        const S n = q_.size(), l = std::min(n,front_limit);
        const S r = n-std::min(n,back_limit);
        if (l >= r) return true;
        S j = l;
        for (S x : p_) if (x == q_[j] && ++j == r) return true;
        return false;
    }
    // One witness respecting both budgets. Does not promise minimum length.
    std::optional<Plan> with_limits(S front_limit, S back_limit) const {
        if (!ok_) return std::nullopt;
        const S n = q_.size(), l = std::min(n,front_limit);
        if (equal_) return make_plan({0,n});
        const S r = std::max(l,n-std::min(n,back_limit));
        return make_plan({l,r});
    }
    // All undominated feasible (front count, back count) pairs, in order
    // of increasing front count (and strictly decreasing back count).
    std::vector<Segment> pareto_counts() const {
        if (!ok_) return {};
        if (equal_) return {{0,0}};
        const auto d = lengths(); const S n = q_.size();
        std::vector<Segment> out;
        for (S r = 0; r <= n; ++r) {
            const S l = r-d[r];
            if (!out.empty() && out.back().first == l) out.back().second = n-r;
            else out.emplace_back(l,n-r);
        }
        return out;
    }
};

} // namespace eez::daily
