#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultiplicativePartitionIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativePartitionIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class MultiplicativePartitionIndex {
    using U=std::uint64_t;
    static constexpr U max=std::numeric_limits<U>::max();
    struct Direct {};

public:
    struct Count { U value; bool truncated; }; // value=min(actual,cap); truncated iff actual>cap.

private:
    U n_=1,cap_;
    std::size_t state_limit_;
    std::vector<U> divisors_{1};
    std::map<std::pair<U,U>,Count> memo_;

    static std::vector<U> trial(U n,U max_trial) {
        if (!n) throw std::invalid_argument("zero has no finite multiplicative partitions");
        std::vector<U> primes;
        for (U d=2;d<=n/d;d+=(d==2?1:2)) {
            if (d>max_trial) throw std::length_error("multiplicative trial division budget");
            while (n%d==0) { primes.push_back(d);n/=d; }
        }
        if (n>1) primes.push_back(n);
        return primes;
    }

    MultiplicativePartitionIndex(std::vector<U> factors,U cap,std::size_t states,Direct):
        cap_(cap),state_limit_(states) {
        if (!cap_) throw std::invalid_argument("multiplicative count cap must be positive");
        for (const auto p:factors) {
            if (p<2) throw std::invalid_argument("invalid multiplicative prime factor");
            if (n_>max/p) throw std::overflow_error("factor product exceeds uint64");
            n_*=p;
        }
        std::sort(factors.begin(),factors.end());
        for (std::size_t i=0;i<factors.size();) {
            const auto p=factors[i];
            const auto old=divisors_.size();
            U power=1;
            do {
                power*=p;
                for (std::size_t k=0;k<old;++k) divisors_.push_back(divisors_[k]*power);
                ++i;
            } while (i<factors.size()&&factors[i]==p);
        }
        std::sort(divisors_.begin(),divisors_.end());
    }

    Count count_from(U rest,U least) {
        if (rest==1) return {1,false};
        const auto state=std::pair{rest,least};
        if (const auto it=memo_.find(state);it!=memo_.end()) return it->second;
        if (memo_.size()>=state_limit_) throw std::length_error("multiplicative partition state budget");
        Count total{1,false}; // Last factor can be rest itself (least<=rest).
        for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);
             it!=divisors_.end()&&*it<=rest / (*it);++it) {
            const auto d=*it;
            if (rest%d) continue;
            const auto next=count_from(rest/d,d);
            if (next.truncated||next.value>cap_-total.value) { total={cap_,true};break; }
            total.value+=next.value;
        }
        if (memo_.size()>=state_limit_) throw std::length_error("multiplicative partition state budget");
        memo_.emplace(state,total);
        return total;
    }

public:
    explicit MultiplicativePartitionIndex(U n,U cap=max,std::size_t max_states=250000,
                                          U max_trial=1000000):
        MultiplicativePartitionIndex(trial(n,max_trial),cap,max_states,Direct{}) {}

    // Each supplied factor must be prime. Repeated factors encode multiplicity.
    static MultiplicativePartitionIndex from_prime_factors(
            std::span<const U> primes,U cap=max,std::size_t max_states=250000) {
        return MultiplicativePartitionIndex({primes.begin(),primes.end()},cap,max_states,Direct{});
    }

    U number() const noexcept { return n_; }
    Count count() { return count_from(n_,2); }

    std::optional<std::vector<U>> kth(U rank) {
        if (rank>=cap_||rank>=count().value) return std::nullopt;
        std::vector<U> parts;
        U rest=n_,least=2;
        while (rest>1) {
            U selected=rest;
            for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);
                 it!=divisors_.end()&&*it<=rest / (*it);++it) {
                const auto d=*it;
                if (rest%d) continue;
                const auto ways=count_from(rest/d,d).value;
                if (rank<ways) { selected=d;break; }
                rank-=ways;
            }
            parts.push_back(selected);
            rest/=selected;
            least=selected;
        }
        return parts;
    }

    std::optional<U> rank_of(std::span<const U> parts) {
        U rank=0,rest=n_,least=2;
        for (const auto f:parts) {
            if (f<least||f>rest||rest%f) return std::nullopt;
            for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);
                 it!=divisors_.end()&&*it<f&&*it<=rest / (*it);++it) {
                const auto d=*it;
                if (rest%d) continue;
                const auto ways=count_from(rest/d,d).value;
                if (ways>=cap_-rank) return std::nullopt;
                rank+=ways;
            }
            rest/=f;
            least=f;
        }
        return rest==1?std::optional<U>{rank}:std::nullopt;
    }
};

} // namespace eez::daily
