// https://28q.github.io/eezCPLibrary/daily/algorithm/StructuredPermutationSortStatistics.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StructuredPermutationSortStatistics.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>

namespace eez::daily::arrangement {
inline bool all_stable_lower_middle_pivots_are_extreme(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size()); if(!n)return true;
    int pivot=(n-1)/2,l=pivot-1,r=pivot+1,lo=0,hi=n-1;
    for(int m=n;m>1;--m){
        if(p[pivot]==lo)++lo;else if(p[pivot]==hi)--hi;else return false;
        pivot=m%2?l--:r++;
    }
    return true;
}
inline int minimum_expected_freeze_shuffle_rounds(const std::vector<int>& p){
    detail::permutation(p);int a=0;for(int i=0;i<int(p.size());++i)a+=p[i]!=i;return a;
}
inline std::vector<int> pure_subset_rank_counts(int limit){
    if(limit<0||limit>500)throw std::invalid_argument("pure rank bound");
    constexpr int mod=100003;std::vector<std::vector<int>> c(limit+1,std::vector<int>(limit+1));
    for(int i=0;i<=limit;++i){
        c[i][0]=c[i][i]=1;
        for(int j=1;j<i;++j)c[i][j]=(c[i-1][j-1]+c[i-1][j])%mod;
    }
    std::vector<std::vector<int>> f(limit+1,std::vector<int>(limit+1));std::vector<int> out(limit+1);
    for(int n=2;n<=limit;++n){
        f[n][1]=out[n]=1;
        for(int k=2;k<n;++k){
            std::int64_t sum=0;
            for(int j=std::max(1,2*k-n);j<k;++j)sum+=std::int64_t(f[k][j])*c[n-k-1][k-j-1];
            f[n][k]=int(sum%mod);out[n]=(out[n]+f[n][k])%mod;
        }
    }
    return out;
}
inline int squared_sortable_chunk_sum(int n,int mod){
    if(n<0||n>10000||mod<1||mod>1000000000)throw std::invalid_argument("sortable chunk bound");
    std::vector<std::int64_t> fac(n+1,1%mod);for(int i=1;i<=n;++i)fac[i]=i*fac[i-1]%mod;
    std::int64_t ans=0;
    for(int j=1;j<=n;++j){
        std::int64_t both=0;for(int i=1;i<j;++i)both=(both+fac[i]*fac[j-i])%mod;
        ans=(ans+(fac[j]+2*both)%mod*fac[n-j])%mod;
    }
    return int(ans);
}
inline std::vector<std::pair<int,int>> shortest_rank_deck_top_pile_swaps(int r,int s){
    if(r<1||s<1||std::int64_t(r)*s>10000)throw std::invalid_argument("rank deck bound");
    std::vector<std::pair<int,int>> ops;if(r==1||s==1)return ops;
    int n=r*s;std::vector<int> deck(n);for(int i=0;i<n;++i)deck[i]=i%r;
    while(!std::is_sorted(deck.begin(),deck.end())){
        int x=deck.front(),l=1;while(l<n&&deck[l]==x)++l;
        int y=deck[l],a=l+1;while(a<n&&deck[a]==y)++a;
        int end=a;while(end<n&&!(deck[end-1]==x&&deck[end]==y))++end;
        if(end==n)a=l;
        ops.emplace_back(a,end-a);std::rotate(deck.begin(),deck.begin()+a,deck.begin()+end);
    }
    return ops;
}
namespace feature_order_detail {
using Pair=std::pair<std::int64_t,std::int64_t>;
inline std::int64_t det(Pair a,Pair b){return a.first*b.second-a.second*b.first;}
inline void check(const std::vector<std::pair<int,int>>& p){detail::size(p.size());for(auto [x,y]:p)if(x<0||y<0||x>1000000000||y>1000000000)throw std::invalid_argument("feature range [0,1e9]");}
}
inline std::optional<std::pair<std::int64_t,std::int64_t>> smallest_strict_feature_order_weights(const std::vector<std::pair<int,int>>& p){
    using namespace feature_order_detail;check(p);Pair lo{0,1},hi{1,0};
    for(std::size_t i=1;i<p.size();++i){
        int x=p[i].first-p[i-1].first,y=p[i].second-p[i-1].second;
        if(x<=0&&y<=0)return std::nullopt;
        if(x<=0&&y>0){Pair a{-x,y};if(det(a,lo)>0)lo=a;}
        if(y<0&&x>0){Pair a{x,-y};if(det(a,hi)<0)hi=a;}
    }
    if(det(lo,hi)>=0)return std::nullopt;
    Pair l{0,1},r{1,0};
    for(;;){
        Pair m{l.first+r.first,l.second+r.second};
        if(det(m,lo)<=0){auto t=det(lo,l)/det(r,lo);l={l.first+t*r.first,l.second+t*r.second};}
        else if(det(m,hi)>=0){auto t=det(r,hi)/det(hi,l);r={r.first+t*l.first,r.second+t*l.second};}
        else return Pair{m.second,m.first};
    }
}
inline std::int64_t count_strict_positive_feature_orders(const std::vector<std::pair<int,int>>& p){
    feature_order_detail::check(p);std::set<std::pair<int,int>> cross;int n=int(p.size());
    for(int i=0;i<n;++i){
        for(int j=0;j<i;++j){
            int a=p[i].first-p[j].first,b=p[i].second-p[j].second;
            if(!a&&!b)return 0;
            if((a>0&&b<0)||(a<0&&b>0)){
                if(a<0){a=-a;b=-b;} int g=std::gcd(a,-b);cross.emplace(a/g,-b/g);
            }
        }
    }
    return std::int64_t(cross.size())+1;
}
} // namespace eez::daily::arrangement
