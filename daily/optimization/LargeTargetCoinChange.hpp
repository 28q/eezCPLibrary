#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/LargeTargetCoinChange.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/LargeTargetCoinChange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <set>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

enum class CoinChangeStatus { Optimal, Impossible, OutsideBudget };
struct CoinChangeCount { CoinChangeStatus status; std::uint64_t count=0; };
struct CoinChangePlan {
    CoinChangeCount summary;
    std::vector<std::pair<std::uint64_t,std::uint64_t>> denomination_counts;
};

class LargeTargetCoinChange {
    using U=std::uint64_t;
    using I=std::size_t;
    static constexpr auto inf=std::numeric_limits<U>::max();
    struct Label { U deficit=inf, paid=inf; I coin=0; };
    U gcd_=0,mod_=0;
    std::vector<U> coins_,dp_;
    std::vector<I> choice_;
    std::vector<Label> dist_;

public:
    // small_limit is expressed in units of gcd(denominations).
    LargeTargetCoinChange(std::vector<U> denominations,I residue_budget=100000,I small_limit=100000)
        : coins_(std::move(denominations)) {
        static_assert(std::numeric_limits<I>::digits<=64);
        if(coins_.empty() || small_limit>=dp_.max_size()) throw std::invalid_argument("invalid coin-change bounds");
        for(auto c:coins_) {
            if(!c) throw std::invalid_argument("coin denomination must be positive");
            gcd_=std::gcd(gcd_,c);
        }
        std::sort(coins_.begin(),coins_.end());
        coins_.erase(std::unique(coins_.begin(),coins_.end()),coins_.end());
        for(auto& c:coins_) c/=gcd_;
        mod_=coins_.back();
        if(mod_>std::numeric_limits<std::uint32_t>::max() || mod_>residue_budget)
            throw std::length_error("coin-change residue budget exceeded");
        dist_.resize(static_cast<I>(mod_));
        dist_[0]={0,0,0};
        using Entry=std::tuple<U,U,U>;
        std::set<Entry> queue;
        queue.emplace(0,0,0);
        while(!queue.empty()) {
            const auto [def,paid,r]=*queue.begin();
            queue.erase(queue.begin());
            for(I j=0;j+1<coins_.size();++j) {
                const auto c=coins_[j],v=(r+c)%mod_,nd=def+mod_-c,np=paid+c;
                auto& cur=dist_[v];
                if(std::pair{nd,np}>=std::pair{cur.deficit,cur.paid}) continue;
                if(cur.deficit!=inf) queue.erase({cur.deficit,cur.paid,v});
                cur={nd,np,j};
                queue.emplace(nd,np,v);
            }
        }
        dp_.assign(small_limit+1,inf);
        choice_.resize(small_limit+1);
        dp_[0]=0;
        for(I x=1;x<=small_limit;++x) for(I j=0;j<coins_.size() && coins_[j]<=x;++j) {
            const auto from=dp_[x-coins_[j]];
            if(from!=inf && from+1<dp_[x]) { dp_[x]=from+1;choice_[x]=j; }
        }
    }

    CoinChangeCount minimum_count(U amount) const {
        using S=CoinChangeStatus;
        if(amount%gcd_) return {S::Impossible};
        const auto x=amount/gcd_;
        const auto& l=dist_[x%mod_];
        if(l.deficit==inf) return {S::Impossible};
        if(x>=l.paid) return {S::Optimal,(x-l.paid)/mod_+(l.deficit+l.paid)/mod_};
        if(x>=dp_.size()) return {S::OutsideBudget};
        return dp_[x]==inf?CoinChangeCount{S::Impossible}:CoinChangeCount{S::Optimal,dp_[x]};
    }

    CoinChangePlan representation(U amount) const {
        const auto out=minimum_count(amount);
        CoinChangePlan plan{out,{}};
        if(out.status!=CoinChangeStatus::Optimal) return plan;
        auto x=amount/gcd_;
        std::vector<U> count(coins_.size(),0);
        auto r=x%mod_;
        if(x>=dist_[r].paid) {
            count.back()=(x-dist_[r].paid)/mod_;
            while(r) {
                const auto j=dist_[r].coin;
                ++count[j];
                r=(r+mod_-coins_[j])%mod_;
            }
        } else {
            while(x) {
                const auto j=choice_[x];
                ++count[j];x-=coins_[j];
            }
        }
        for(I j=0;j<coins_.size();++j) if(count[j])
            plan.denomination_counts.push_back({coins_[j]*gcd_,count[j]});
        return plan;
    }
};
}  // namespace eez::daily
