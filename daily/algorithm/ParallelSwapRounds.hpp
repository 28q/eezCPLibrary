#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelSwapRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelSwapRounds.hpp.html
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {
// In a round ANY pairs may be swapped, once per position. Pairs may cross.
struct ParallelSwapRounds {
    using S=std::size_t;
    using Round=std::vector<std::pair<S,S>>;
    std::vector<Round> rounds; // minimum number of rounds (0, 1 or 2)
    S swap_count() const {
        S n=0;for(const auto& r:rounds)n+=r.size();return n;
    }
private:
    static ParallelSwapRounds factor(const std::vector<S>& dest) {
        Round first,second;
        std::vector<char> seen(dest.size());
        std::vector<S> c;
        for(S i=0;i<dest.size();++i) if(!seen[i]) {
            c.clear();
            for(S j=i;!seen[j];j=dest[j]){seen[j]=true;c.push_back(j);}
            const S m=c.size(); if(m<=1)continue;
            // Cycle coordinates t -> t+1 = (t -> 1-t) after (t -> -t).
            for(S t=0;t<m;++t) {
                const S a=t?m-t:0, b=t<=1?1-t:m-(t-1);
                if(t<a)first.emplace_back(c[t],c[a]);
                if(t<b)second.emplace_back(c[t],c[b]);
            }
        }
        ParallelSwapRounds out;
        if(!first.empty())out.rounds.push_back(std::move(first));
        if(!second.empty())out.rounds.push_back(std::move(second));
        return out;
    }
public:
    // q[j] = original ID of token that should finish at position j.
    static std::optional<ParallelSwapRounds> from_permutation(const std::vector<S>& q) {
        const S n=q.size();std::vector<S> dest(n,n);
        for(S j=0;j<n;++j) {
            if(q[j]>=n || dest[q[j]]!=n)return std::nullopt;
            dest[q[j]]=j;
        }
        return factor(dest);
    }
    // Equal values are interchangeable. Optimizes rounds, not the number of
    // individual swaps among all possible duplicate-occurrence matchings.
    template<class Seq,class Compare=std::less<>>
    static std::optional<ParallelSwapRounds> solve(const Seq& p,const Seq& q,Compare cmp={}) {
        const S n=p.size(); if(n!=q.size())return std::nullopt;
        std::map<typename Seq::value_type,S,Compare> id(cmp);
        std::vector<S> a,b,need;
        for(const auto& x:p) {
            auto [it,fresh]=id.try_emplace(x,id.size());
            if(fresh)need.push_back(0);
            a.push_back(it->second);++need[it->second];
        }
        for(const auto& x:q) {
            auto it=id.find(x);if(it==id.end() || !need[it->second])return std::nullopt;
            b.push_back(it->second);--need[it->second];
        }
        S wrong=0;
        std::map<std::pair<S,S>,std::vector<S>> waiting;
        std::vector<S> dest(n,n);Round pairs;
        for(S i=0;i<n;++i) {
            if(a[i]==b[i]) {dest[i]=i;continue;}
            ++wrong;
            auto it=waiting.find({b[i],a[i]});
            if(it!=waiting.end() && !it->second.empty()) {
                const S j=it->second.back();it->second.pop_back();
                dest[i]=j;dest[j]=i;pairs.emplace_back(i,j);
            } else waiting[{a[i],b[i]}].push_back(i);
        }
        if(!wrong)return ParallelSwapRounds{};
        if(wrong%2==0 && pairs.size()==wrong/2) {
            ParallelSwapRounds out;out.rounds.push_back(std::move(pairs));return out;
        }
        // Keep direct reciprocal matches; arbitrarily assign the other
        // occurrences to unused target slots that request the same value.
        std::vector<std::vector<S>> want(need.size());
        for(S i=0;i<n;++i)if(dest[i]==n)want[b[i]].push_back(i);
        for(S i=0;i<n;++i)if(dest[i]==n) {
            auto& v=want[a[i]];dest[i]=v.back();v.pop_back();
        }
        return factor(dest);
    }
};
} // namespace eez::daily
