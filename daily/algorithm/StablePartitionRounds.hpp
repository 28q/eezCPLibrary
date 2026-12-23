#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StablePartitionRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StablePartitionRounds.hpp.html
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>
namespace eez::daily {
// Distinct labeled tokens: one round of stable k-way bucketing.
class StablePartitionRounds {
    using S=std::size_t;
    std::vector<S> group_; // original ID -> monotone target run
    S runs_;
    StablePartitionRounds(std::vector<S> g,S r) : group_(std::move(g)),runs_(r) {}
public:
    // q[j] is the original 0-based ID of target token j.
    static std::optional<StablePartitionRounds> from_permutation(const std::vector<S>& q) {
        const S n=q.size();
        std::vector<S> g(n,n);
        S r=0;
        for (S j=0;j<n;++j) {
            const S x=q[j];
            if (x>=n || g[x]!=n) return std::nullopt;
            if (!j || q[j-1]>x) ++r;
            g[x]=r-1;
        }
        return StablePartitionRounds(std::move(g),r);
    }
    // Duplicate or mismatched keys are invalid; this does not solve the
    // unlabeled duplicate-valued version of the problem.
    template<class Seq,class Compare=std::less<>>
    static std::optional<StablePartitionRounds> from_sequences(const Seq& p,const Seq& q,Compare cmp={}) {
        const S n=p.size();
        if (q.size()!=n) return std::nullopt;
        std::map<typename Seq::value_type,S,Compare> id(cmp);
        S i=0;
        for (const auto& x : p) if (!id.try_emplace(x,i++).second) return std::nullopt;
        std::vector<S> target; target.reserve(n);
        for (const auto& x : q) {
            auto it=id.find(x); if (it==id.end()) return std::nullopt;
            target.push_back(it->second);
        }
        return from_permutation(target);
    }
    S rising_runs() const { return runs_; }
    const std::vector<S>& run_of_source() const { return group_; }
    // At k=0 or 1, only the zero-round identity is possible.
    std::optional<S> min_rounds(S k=2) const {
        if (runs_<=1) return 0;
        if (k<2) return std::nullopt;
        S r=0;
        for (S x=runs_-1;x;x/=k) ++r;
        return r;
    }
    // Minimum POSITIVE k that suffices in at most d rounds.
    std::optional<S> min_buckets(S d) const {
        if (runs_<=1) return 1;
        if (d==0) return std::nullopt;
        S lo=2,hi=runs_;
        while (lo<hi) {
            const S k=lo+(hi-lo)/2;
            if (*min_rounds(k)<=d) hi=k; else lo=k+1;
        }
        return lo;
    }
    class Plan {
        friend class StablePartitionRounds;
        std::vector<S> g_, power_; // least-significant digit first
        S runs_,k_;
        Plan(const StablePartitionRounds& t,S k) : g_(t.group_),runs_(t.runs_),k_(k) {
            if (runs_<=1) return;
            for (S p=1;;) {
                power_.push_back(p);
                if (p>(runs_-1)/k) break;
                p*=k;
            }
        }
    public:
        S rounds() const { return power_.size(); }
        // An original ID always refers to the same token.
        S bucket(S original_id,S round) const {
            return (g_.at(original_id)/power_.at(round))%k_;
        }
        std::vector<S> order_after(S completed) const {
            if (completed>rounds()) throw std::out_of_range("stable partition round");
            if (g_.empty()) return {};
            const S mod=completed==rounds()?runs_:power_[completed];
            std::vector<S> next(mod),out(g_.size());
            for (S x:g_) ++next[x%mod];
            S sum=0;
            for (auto& count:next) {const S old=count;count=sum;sum+=old;}
            for (S i=0;i<g_.size();++i) out[next[g_[i]%mod]++]=i;
            return out;
        }
        // Colors indexed by position immediately before this round.
        std::vector<S> labels(S round) const {
            if (round>=rounds()) throw std::out_of_range("stable partition round");
            auto a=order_after(round);
            for (auto& i:a) i=bucket(i,round);
            return a;
        }
    };
    std::optional<Plan> plan(S k=2) const {
        if (!min_rounds(k)) return std::nullopt;
        return Plan(*this,k);
    }
};
} // namespace eez::daily
