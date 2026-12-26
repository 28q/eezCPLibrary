// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationLocalOperationPlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationLocalOperationPlans.hpp
#pragma once
#include "PermutationRestrictedMovePlans.hpp"
#include "../data-structure/WaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {

// Every move maps (a[i],a[j]) to (a[j]-1,a[i]+1), i<j.
// nullopt is proved impossible; exceeding witness_limit throws length_error.
inline std::optional<std::vector<Swap>> error_drift_arbitrary_swap_plan(
        const std::vector<int>& a,const std::vector<int>& b,std::size_t witness_limit=1000000) {
    if(a.size()!=b.size())return std::nullopt;
    int n=detail::size(a.size());
    std::vector<Swap> out;if(a==b)return out;
    if(n<2)return std::nullopt;
    if(n==2){
        if(std::int64_t(a[1])-1!=b[0]||std::int64_t(a[0])+1!=b[1])return std::nullopt;
        if(!witness_limit)throw std::length_error("error swap witness budget");
        return std::vector<Swap>{Swap{0,1}};
    }
    if(std::accumulate(a.begin(),a.end(),std::int64_t(0))!=std::accumulate(b.begin(),b.end(),std::int64_t(0)))
        return std::nullopt;
    auto push=[&](int i,int j){if(out.size()>=witness_limit)throw std::length_error("error swap witness budget");
        if(i>j)std::swap(i,j);
        out.emplace_back(i,j);};
    auto transfer=[&](int receiver,int donor) {
        int i=std::min(receiver,donor),k=std::max(receiver,donor),j=i+1;
        bool receive_left=receiver<donor;
        std::optional<Swap> conjugate;
        if(k==i+1) {
            if(k+1<n){conjugate=Swap{k,k+1};j=k;++k;}
            else {conjugate=Swap{i-1,i};j=i;--i;}
        }
        if(conjugate)push(conjugate->first,conjugate->second);
        if(!receive_left)push(i,k);
        push(i,j);push(j,k);push(i,j);
        if(receive_left)push(i,k);
        if(conjugate)push(conjugate->first,conjugate->second);
    };
    std::vector<std::int64_t> delta(n);std::vector<int> deficit,surplus;
    for(int i=0;i<n;++i){delta[i]=std::int64_t(b[i])-a[i];if(delta[i]>0)deficit.push_back(i);if(delta[i]<0)surplus.push_back(i);}
    while(!deficit.empty()) {
        int i=deficit.back(),j=surplus.back();std::int64_t m=std::min(delta[i],-delta[j]);
        if(std::uint64_t(m)>(witness_limit-out.size())/4)throw std::length_error("error swap witness budget");
        for(std::int64_t t=0;t<m;++t)transfer(i,j);
        delta[i]-=m;delta[j]+=m;if(!delta[i])deficit.pop_back();if(!delta[j])surplus.pop_back();
    }
    return out;
}

// Right cyclic shift of three CONSECUTIVE positions. Return legal sorting moves.
inline std::optional<std::vector<int>> adjacent_triple_right_rotation_sort(
        const std::vector<int>& a,std::size_t witness_limit=10000000) {
    int n=detail::size(a.size());std::vector<int> target=a;std::sort(target.begin(),target.end());
    if(a==target)return std::vector<int>{};
    if(n<3)return std::nullopt;
    auto dest=move_detail::stable_occurrence_map(a,target);auto p=std::move(*dest);
    int parity=0;std::vector<unsigned char> visited(n);
    for(int i=0;i<n;++i)if(!visited[i]){
        int len=0;for(int j=i;!visited[j];j=p[j]){visited[j]=1;++len;}
        parity^=(len-1)&1;
    }
    if(parity) {
        auto pos=move_detail::inverse(p);int i=1;
        for(;i<n;++i)if(target[i]==target[i-1]){std::swap(p[pos[i]],p[pos[i-1]]);break;}
        if(i==n)return std::nullopt;
    }
    auto pos=move_detail::inverse(p);std::vector<int> out;
    auto rotate=[&](int l){
        if(out.size()>=witness_limit)throw std::length_error("triple rotation witness budget");
        int x=p[l+2];p[l+2]=p[l+1];p[l+1]=p[l];p[l]=x;
        for(int j=l;j<l+3;++j)pos[p[j]]=j;
        out.push_back(l);
    };
    for(int i=0;i<n-2;++i) {
        while(pos[i]>=i+2)rotate(pos[i]-2);
        if(pos[i]==i+1){rotate(i);rotate(i);}
    }
    if(!std::is_sorted(p.begin(),p.end()))throw std::logic_error("rotation parity failure");
    return out;
}

// Exact arbitrary-swap plan for two arrays over at most four distinct labels.
inline std::optional<std::vector<Swap>> four_symbol_minimum_swap_plan(
        const std::vector<int>& a,const std::vector<int>& b) {
    if(a.size()!=b.size())return std::nullopt;
    int n=detail::size(a.size());
    auto labels=a;std::sort(labels.begin(),labels.end());labels.erase(std::unique(labels.begin(),labels.end()),labels.end());
    if(labels.size()>4)throw std::invalid_argument("four-symbol swap requires <=4 labels");
    int m=int(labels.size());std::array<std::array<std::vector<int>,4>,4> edges;
    std::array<int,4> balance{};
    for(int i=0;i<n;++i) {
        int x=int(std::lower_bound(labels.begin(),labels.end(),a[i])-labels.begin());
        int y=int(std::lower_bound(labels.begin(),labels.end(),b[i])-labels.begin());
        if(y>=m||labels[y]!=b[i])return std::nullopt;
        ++balance[x];--balance[y];if(x!=y)edges[x][y].push_back(i);
    }
    for(int x:balance)if(x)return std::nullopt;
    std::vector<Swap> out;
    auto take=[&](int x,int y){int i=edges[x][y].back();edges[x][y].pop_back();return i;};
    auto cycle=[&](const std::vector<int>& v){
        int last=take(v.front(),v[1]);
        for(int i=1;i<int(v.size());++i){int at=take(v[i],v[(i+1)%v.size()]);out.emplace_back(last,at);last=at;}
    };
    for(int i=0;i<m;++i)for(int j=i+1;j<m;++j)
        while(!edges[i][j].empty()&&!edges[j][i].empty())cycle({i,j});
    for(int i=0;i<m;++i)for(int j=i+1;j<m;++j)for(int k=i+1;k<m;++k) {
        while(!edges[i][j].empty()&&!edges[j][k].empty()&&!edges[k][i].empty())cycle({i,j,k});
        while(!edges[i][k].empty()&&!edges[k][j].empty()&&!edges[j][i].empty())cycle({i,k,j});
    }
    std::vector<int> v(m);std::iota(v.begin(),v.end(),0);
    if(m==4)do {
        while(!edges[v[0]][v[1]].empty()&&!edges[v[1]][v[2]].empty()&&
              !edges[v[2]][v[3]].empty()&&!edges[v[3]][v[0]].empty())cycle(v);
    }while(std::next_permutation(v.begin()+1,v.end()));
    for(auto const& row:edges)for(auto const& e:row)if(!e.empty())throw std::logic_error("nonempty residual");
    return out;
}

// An operation must perform exactly K adjacent swaps. We may swap equal values.
inline std::optional<std::uint64_t> minimum_exact_k_adjacent_swap_packages(
        const std::vector<int>& a,const std::vector<int>& b,std::uint64_t k) {
    using U=std::uint64_t;
    if(!k)throw std::invalid_argument("K must be positive");
    auto alignment=move_detail::stable_occurrence_map(a,b);if(!alignment)return std::nullopt;
    int n=detail::size(a.size());if(a==b)return U(0);if(n<2)return std::nullopt;
    auto const& p=*alignment;FenwickTree<int> bit(n);U d=0;
    for(int i=0;i<n;++i){d+=U(i-bit.prefix_sum(p[i]+1));bit.add(p[i],1);}
    WaveletMatrix<int> wm(p);std::map<int,int> previous;std::optional<U> odd_extra;
    for(int i=0;i<n;++i) {
        auto [it,fresh]=previous.try_emplace(a[i],i);
        if(!fresh){int j=it->second;U extra=1+2*U(wm.count(j+1,i,p[j]+1,p[i]));
            if(!odd_extra||extra<*odd_extra)odd_extra=extra;
            it->second=i;
        }
    }
    std::optional<U> best;
    auto consider=[&](U dist){
        U packs=dist/k+(dist%k!=0);
        if((k&1U)==0) {if(dist&1U)return;}
        else if((packs^dist)&1U)++packs;
        if(!best||packs<*best)best=packs;
    };
    consider(d);if(odd_extra)consider(d+*odd_extra);return best;
}

struct PrefixErasureSwapPlan {
    std::vector<int> swaps; // swap adjacent positions i,i+1 before erasures
    std::vector<int> erased_lengths; // remove this many equal leading values
    int count() const{return int(swaps.size()+erased_lengths.size());}
};

// ARC195 D: minimize swaps plus equal-prefix deletions. A minimum-swap optimal
// schedule can be tiled into disjoint adjacent swaps.
inline PrefixErasureSwapPlan minimum_adjacent_swaps_and_equal_prefix_erasures(const std::vector<int>& a) {
    int n=detail::size(a.size());PrefixErasureSwapPlan out;if(!n)return out;
    int inf=n+1;std::vector<std::array<int,2>> dp(n+1,std::array<int,2>{inf,inf}),parent(n+1);
    dp[0][0]=0;
    for(int i=0;i<n;++i)for(int state=0;state<2;++state)if(dp[i][state]<inf) {
        int prev=(i>0)?a[i-1-state]:0;
        int c=dp[i][state]+(i==0||prev!=a[i]);
        if(c<dp[i+1][0]){dp[i+1][0]=c;parent[i+1][0]=state;}
        if(i+1<n){
            c=dp[i][state]+1+(i==0||prev!=a[i+1])+(a[i+1]!=a[i]);
            if(c<dp[i+2][1]){dp[i+2][1]=c;parent[i+2][1]=state;}
        }
    }
    for(int i=n,t=dp[n][0]<=dp[n][1]?0:1;i>0;) {
        if(t)out.swaps.push_back(i-2);
        int p=parent[i][t];i-=t+1;t=p;
    }
    std::reverse(out.swaps.begin(),out.swaps.end());auto b=a;
    for(int i:out.swaps)std::swap(b[i],b[i+1]);
    for(int i=0,j;i<n;i=j){for(j=i+1;j<n&&b[j]==b[i];++j){}out.erased_lengths.push_back(j-i);}
    return out;
}

// Distance-two exchanges are free; adjacent exchanges cost one.
inline int minimum_paid_adjacent_swaps_with_free_distance_two(const std::vector<int>& a,
        const std::vector<int>& b) {
    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())throw std::invalid_argument("size mismatch");
    auto pos=move_detail::inverse(b);int wrong=0;
    for(int i=0;i<int(a.size());++i)wrong+=((i^pos[a[i]])&1);
    return wrong/2;
}
} // namespace eez::daily::arrangement
