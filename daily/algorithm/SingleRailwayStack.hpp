#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRailwayStack.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRailwayStack.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Read P left-to-right into ONE stack, pop it to emit Q. Schedules distinguish
// push/pop decisions, not arbitrary labelings of equal occurrences.
class SingleRailwayStack {
    using S=std::size_t;
    using U=std::uint32_t;
    using V=std::vector<S>;
public:
    static constexpr S max_duplicate_length=160;
    enum class State { feasible, infeasible, unknown };
    enum class Action { push, pop };
    struct Step { Action action; S source_id; };
    struct Result {
        State state=State::unknown;
        std::optional<S> min_peak;
        std::optional<U> count_mod;
        S witness_peak=0;
        std::vector<Step> witness; // empty for unknown or impossible
        std::optional<bool> fits_capacity(S capacity) const {
            if (state==State::infeasible) return false;
            if (min_peak) return *min_peak<=capacity;
            if (state==State::feasible && capacity>=witness_peak) return true;
            if (state==State::feasible && !capacity && !witness.empty()) return false;
            return std::nullopt;
        }
    };

private:
    static Result no() {Result r;r.state=State::infeasible;r.count_mod=0;return r;}
    static void modulus(U mod) {
        if (!mod) throw std::invalid_argument("SingleRailwayStack: positive modulus required");
    }
    struct Cell {U ways=0;std::uint8_t peak=255,cut=0;};
    static Result duplicate_dp(const V& p,const V& q,U mod) {
        const S n=p.size();
        // (length,i,j): P[i,i+len), Q[j,j+len); i>=j in this recurrence.
        // Flat triangular slices; the universal empty interval has one schedule.
        std::vector<S> base(n+1); S total=0;
        for (S len=1;len<=n;++len) {
            base[len]=total;const S m=n-len+1;total+=m*(m+1)/2;
        }
        std::vector<Cell> dp(total);
        const Cell empty{U(1%mod),0,0};
        auto idx=[&](S len,S i,S j){return base[len]+i*(i+1)/2+j;};
        auto get=[&](S len,S i,S j)->const Cell&{return len?dp[idx(len,i,j)]:empty;};
        for(S len=1;len<=n;++len) for(S i=0;i+len<=n;++i) for(S j=0;j<=i;++j) {
            Cell& c=dp[idx(len,i,j)];
            for(S k=0;k<len;++k) if(p[i]==q[j+k]) {
                const auto& a=get(k,i+1,j); if(a.peak==255)continue;
                const auto& b=get(len-k-1,i+k+1,j+k+1);if(b.peak==255)continue;
                const int h=std::max(1+int(a.peak),int(b.peak));
                if(h<c.peak){c.peak=std::uint8_t(h);c.cut=std::uint8_t(k);}
                c.ways=U((std::uint64_t(a.ways)*b.ways+c.ways)%mod);
            }
        }
        const auto& root=get(n,0,0);
        if(root.peak==255)return no();
        Result r;r.state=State::feasible;r.min_peak=r.witness_peak=root.peak;r.count_mod=root.ways;
        auto emit=[&](auto&& self,S len,S i,S j)->void {
            if(!len)return;
            S k=get(len,i,j).cut;
            r.witness.push_back({Action::push,i});
            self(self,k,i+1,j);
            r.witness.push_back({Action::pop,i});
            self(self,len-k-1,i+k+1,j+k+1);
        };
        emit(emit,n,0,0);return r;
    }

    static Result greedy_duplicates(const V& p,const V& q) {
        Result r;V stack;S j=0;
        for(S i=0;i<p.size();++i) {
            stack.push_back(i);r.witness.push_back({Action::push,i});
            r.witness_peak=std::max(r.witness_peak,stack.size());
            while(!stack.empty() && p[stack.back()]==q[j]) {
                r.witness.push_back({Action::pop,stack.back()});stack.pop_back();++j;
            }
        }
        // Greedy failure is not a proof with equal labels.
        if(j!=q.size())return {};
        r.state=State::feasible;
        if(p==q)r.min_peak=p.empty()?0:1;
        return r; // valid upper bound, schedule multiplicity not computed
    }
public:
    // Input is [0,n) in increasing order. q contains the desired original IDs.
    static Result from_permutation(const V& q,U mod=998244353) {
        modulus(mod);Result r;V stack;S next=0;
        for (S want:q) {
            if(want>=q.size())return no();
            while(next<=want) {stack.push_back(next);r.witness.push_back({Action::push,next++});}
            r.witness_peak=std::max(r.witness_peak,stack.size());
            if(stack.empty() || stack.back()!=want)return no();
            stack.pop_back();r.witness.push_back({Action::pop,want});
        }
        r.state=State::feasible;r.min_peak=r.witness_peak;r.count_mod=1%mod;return r;
    }

    // Above the duplicate cap, a successful greedy simulation is still a
    // certificate of feasibility; its failure returns unknown, not infeasible.
    template<class Seq,class Compare=std::less<>>
    static Result solve(const Seq& p,const Seq& q,U mod=998244353,S duplicate_limit=96,Compare cmp={}) {
        modulus(mod);const S n=p.size();
        if(q.size()!=n)return no();
        std::map<typename Seq::value_type,S,Compare> id(cmp);
        V a,b,need;
        for(const auto& x:p) {
            auto [it,fresh]=id.try_emplace(x,id.size());
            if(fresh) need.push_back(0);
            a.push_back(it->second);++need[it->second];
        }
        for(const auto& x:q) {
            auto it=id.find(x);
            if(it==id.end() || !need[it->second])return no();
            b.push_back(it->second);--need[it->second];
        }
        if(id.size()==n)return from_permutation(b,mod); // first-seen IDs = source IDs
        if(n<=std::min(duplicate_limit,max_duplicate_length))return duplicate_dp(a,b,mod);
        return greedy_duplicates(a,b);
    }
};
} // namespace eez::daily
