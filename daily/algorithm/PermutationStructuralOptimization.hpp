// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationStructuralOptimization.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationStructuralOptimization.hpp
#pragma once
#include "PermutationRestrictedMovePlans.hpp"
#include "../graph/MaxFlow.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {
struct CutReorderEditResult {std::int64_t cost;std::vector<Interval> block_order;};
// Pay C per cut, reorder blocks arbitrarily, then pay absolute element changes.
inline CutReorderEditResult minimum_cut_reorder_edit_cost(const std::vector<std::int64_t>& a,
        const std::vector<std::int64_t>& b,std::int64_t cut_cost) {
    if(a.size()!=b.size())throw std::invalid_argument("cut reorder lengths");
    int n=detail::size(a.size());
    if(n>22)throw std::length_error("cut-reorder subset DP N>22");
    constexpr std::int64_t lim=1000000000000000LL;
    if(cut_cost<0||cut_cost>lim)throw std::invalid_argument("cut cost");
    for(auto x:a)if(x<-lim||x>lim)throw std::invalid_argument("cut reorder value");
    for(auto x:b)if(x<-lim||x>lim)throw std::invalid_argument("cut reorder value");
    if(!n)return {0,{}};
    unsigned all=1U<<n;constexpr auto inf=std::numeric_limits<std::int64_t>::max();
    std::vector<std::int64_t> dp(all,inf);std::vector<unsigned short> parent(all);
    dp[0]=0;
    for(unsigned mask=0;mask<all;++mask)if(dp[mask]!=inf) {
        int k=std::popcount(mask);unsigned free=(all-1)^mask;
        for(unsigned starts=free;starts;starts&=starts-1) {
            int l=std::countr_zero(starts);unsigned to=mask;
            std::int64_t cost=dp[mask]+(mask?cut_cost:0);
            for(int r=l;r<n&&((free>>r)&1U);++r) {
                to|=1U<<r;cost+=std::abs(a[r]-b[k+r-l]);
                if(cost<dp[to]){dp[to]=cost;parent[to]=static_cast<unsigned short>((l<<5)|(r+1));}
            }
        }
    }
    CutReorderEditResult out{dp.back(),{}};
    for(unsigned s=all-1;s;) {
        int l=parent[s]>>5,r=parent[s]&31;
        out.block_order.emplace_back(l,r);s^=((1U<<(r-l))-1)<<l;
    }
    std::reverse(out.block_order.begin(),out.block_order.end());return out;
}

struct DirectionRotationSortResult {std::uint64_t cost;std::vector<int> unmoved_values;};
// Left unit rotation moves the first element right (cost rightward_cost);
// right unit rotation moves the last element left (cost leftward_cost).
inline DirectionRotationSortResult minimum_directional_rotation_sort(const std::vector<int>& p,
        std::uint64_t rightward_cost,std::uint64_t leftward_cost,int limit=5000) {
    detail::permutation(p);int n=int(p.size());
    if(n>limit||n>5000)throw std::length_error("directional rotation quadratic budget");
    if(rightward_cost>1000000000000ULL||leftward_cost>1000000000000ULL)throw std::invalid_argument("rotation cost bound");
    auto pos=move_detail::inverse(p);
    std::size_t stride=std::size_t(n)+1;
    std::vector<std::uint16_t> pref(stride*stride);
    auto idx=[&](int v,int x){return std::size_t(v)*stride+std::size_t(x);};
    for(int v=0;v<n;++v)for(int x=0;x<=n;++x)pref[idx(v+1,x)]=pref[idx(v,x)]+(pos[v]<x);
    const std::uint64_t inf=std::numeric_limits<std::uint64_t>::max();
    std::vector<std::uint64_t> dp(n+2,inf);std::vector<int> parent(n+2,-1);dp[0]=0;
    for(int a=-1;a<n;++a) {
        int x=a<0?-1:pos[a];
        if(dp[a+1]==inf)continue;
        for(int b=a+1;b<=n;++b) {
            int y=b==n?n:pos[b];if(x>=y)continue;
            int total=b-a-1,left=x<0?0:pref[idx(b,x)]-pref[idx(a+1,x)];
            int y1=std::min(y+1,n),right=total-(pref[idx(b,y1)]-pref[idx(a+1,y1)]);
            std::uint64_t cand=dp[a+1]+std::uint64_t(left)*rightward_cost+
                std::uint64_t(right)*leftward_cost+std::uint64_t(total-left-right)*std::min(rightward_cost,leftward_cost);
            if(cand<dp[b+1]){dp[b+1]=cand;parent[b+1]=a+1;}
        }
    }
    DirectionRotationSortResult out{dp.back(),{}};
    for(int at=parent.back();at>0;at=parent[at])out.unmoved_values.push_back(at-1);
    std::reverse(out.unmoved_values.begin(),out.unmoved_values.end());return out;
}

struct CycleChoiceHammingResult {int distance;std::vector<int> first,second;};
// Each output entry chooses identity or supplied permutation; each output is a permutation.
inline CycleChoiceHammingResult maximum_cycle_choice_hamming_distance(const std::vector<int>& a,const std::vector<int>& b) {
    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())throw std::invalid_argument("cycle choice lengths");
    int n=int(a.size()),count=0;
    auto label=[&](const std::vector<int>& p){
        std::vector<int> id(n,-1);
        for(int i=0;i<n;++i)if(id[i]<0){for(int j=i;id[j]<0;j=p[j])id[j]=count;++count;}
        return id;
    };
    auto x=label(a),y=label(b);int s=count,t=s+1,always=0;
    MaxFlow flow(t+1);
    for(int i=0;i<n;++i) {
        bool af=a[i]==i,bf=b[i]==i;
        if(af&&bf)++always;
        else if(af)flow.add_edge(y[i],t,1);
        else if(bf)flow.add_edge(s,x[i],1);
        else if(a[i]==b[i]){flow.add_edge(x[i],y[i],1);flow.add_edge(y[i],x[i],1);}
        else flow.add_edge(y[i],x[i],1);
    }
    int equal=always+int(flow.flow(s,t));auto reachable=flow.min_cut(s);
    CycleChoiceHammingResult out{n-equal,std::vector<int>(n),std::vector<int>(n)};
    for(int i=0;i<n;++i){out.first[i]=reachable[x[i]]?a[i]:i;out.second[i]=reachable[y[i]]?i:b[i];}
    return out;
}

struct MountainSwapResult {std::uint64_t count;std::vector<int> mountain;};
// Strictly rising up to the maximum, strictly falling afterwards.
// If peak_position is supplied, exactly that many values must be on its left.
inline MountainSwapResult minimum_adjacent_mountain_swaps(const std::vector<int>& p,
        std::optional<int> peak_position=std::nullopt) {
    detail::permutation(p);int n=int(p.size());
    if(peak_position&&(*peak_position<0||*peak_position>=n))throw std::invalid_argument("mountain peak position");
    if(!n)return {0,{}};
    auto pos=move_detail::inverse(p);FenwickTree<int> bit(std::vector<int>(n,1));
    std::vector<std::pair<int,int>> diff;std::uint64_t cost=0;
    std::vector<unsigned char> left(n-1);
    for(int x=0;x<n-1;++x) {
        int before=bit.prefix_sum(pos[x]),after=n-x-1-before;
        cost+=after;diff.emplace_back(before-after,x);bit.add(pos[x],-1);
    }
    std::sort(diff.begin(),diff.end());
    int k=peak_position.value_or(int(std::lower_bound(diff.begin(),diff.end(),std::pair<int,int>{0,-1})-diff.begin()));
    std::int64_t signed_cost=static_cast<std::int64_t>(cost);
    for(int i=0;i<k;++i){signed_cost+=diff[i].first;left[diff[i].second]=1;}
    MountainSwapResult out{std::uint64_t(signed_cost),{}};out.mountain.reserve(n);
    for(int x=0;x<n-1;++x)if(left[x])out.mountain.push_back(x);
    out.mountain.push_back(n-1);for(int x=n-2;x>=0;--x)if(!left[x])out.mountain.push_back(x);
    return out;
}

struct CircularArbitrarySortResult {int shift;std::vector<Swap> swaps;};
// Target can be any cyclic rotation of the increasing permutation.
inline CircularArbitrarySortResult minimum_circular_arbitrary_sort(const std::vector<int>& p,
        std::uint64_t cell_budget=100000000) {
    detail::permutation(p);int n=int(p.size());if(!n)return {0,{}};
    if(std::uint64_t(n)*n>cell_budget)throw std::length_error("circular transposition budget");
    int best=n,shift=0;std::vector<int> seen(n,-1);
    for(int s=0;s<n;++s){
        int cycles=0;
        for(int i=0;i<n;++i)if(seen[i]!=s){
            ++cycles;
            for(int j=i;seen[j]!=s;){seen[j]=s;int k=p[j]-s;j=k<0?k+n:k;}
        }
        if(n-cycles<best){best=n-cycles;shift=s;}
    }
    CircularArbitrarySortResult out{shift,{}};auto a=p,pos=move_detail::inverse(p);
    for(int i=0;i<n;++i){int x=(i+shift)%n;if(a[i]!=x){int j=pos[x];out.swaps.emplace_back(i,j);std::swap(a[i],a[j]);pos[a[i]]=i;pos[a[j]]=j;}}
    return out;
}

// Each step adds a permutation of the integers 1,...,N, componentwise.
inline std::optional<std::vector<std::vector<int>>> equalize_by_permutation_additions(
        const std::vector<int>& a,std::uint64_t witness_cells=10000000) {
    int n=detail::size(a.size());std::vector<std::vector<int>> out;if(n<2)return out;
    std::vector<std::int64_t> b(a.begin(),a.end());
    std::int64_t sum=std::accumulate(b.begin(),b.end(),std::int64_t(0));
    int rem=int(sum%n);if(rem<0)rem+=n;
    auto push=[&](std::vector<int> p){
        if(std::uint64_t(out.size()+1)*n>witness_cells)throw std::length_error("permutation addition witness budget");
        out.push_back(std::move(p));
    };
    if(rem) {
        if(n%2||rem!=n/2)return std::nullopt;
        std::vector<int> p(n);std::iota(p.begin(),p.end(),1);
        for(int i=0;i<n;++i){b[i]+=p[i];sum+=p[i];}push(std::move(p));
    }
    std::int64_t average=sum/n;std::vector<int> deficit,surplus;
    for(int i=0;i<n;++i)if(b[i]<average)deficit.push_back(i);else if(b[i]>average)surplus.push_back(i);
    while(!deficit.empty()){
        int i=deficit.back(),j=surplus.back();std::int64_t units=std::min(average-b[i],b[j]-average);
        if(std::uint64_t(units)>(witness_cells/std::uint64_t(n)-out.size())/2)throw std::length_error("permutation addition witness budget");
        std::vector<int> p(n),q(n);p[i]=2;p[j]=1;int rank=3;
        for(int k=0;k<n;++k)if(k!=i&&k!=j)p[k]=rank++;
        for(int k=0;k<n;++k)q[k]=n+1-p[k];
        std::swap(q[i],q[j]);
        for(std::int64_t t=0;t<units;++t){push(p);push(q);}
        b[i]+=units;b[j]-=units;if(b[i]==average)deficit.pop_back();if(b[j]==average)surplus.pop_back();
    }
    return out;
}

struct ParityCompletionResult {int changes;std::vector<int> permutation;};
// -1 represents a missing label. Fill labels from [0,N) exactly once.
inline std::optional<ParityCompletionResult> minimum_parity_change_completion(const std::vector<int>& a,
        std::uint64_t cell_budget=20000000) {
    int n=detail::size(a.size());std::vector<unsigned char> used(n);std::array<std::vector<int>,2> missing;
    for(int x:a)if(x!=-1){if(x<0||x>=n)throw std::invalid_argument("partial permutation label");if(used[x])return std::nullopt;used[x]=1;}
    for(int i=0;i<n;++i)if(!used[i])missing[i&1].push_back(i);
    int e=int(missing[0].size()),o=int(missing[1].size()),inf=n+1;
    if(std::uint64_t(n+1)*(e+1)>cell_budget)throw std::length_error("parity completion DP budget");
    std::vector<std::array<unsigned char,2>> parent(std::size_t(n+1)*(e+1));
    auto id=[&](int i,int j){return std::size_t(i)*(e+1)+j;};
    std::vector<std::array<int,2>> dp(e+1,std::array<int,2>{inf,inf}),next=dp;
    dp[0]={0,0};int holes=0;
    for(int i=0;i<n;++i){
        std::fill(next.begin(),next.end(),std::array<int,2>{inf,inf});
        for(int j=0;j<=e;++j)for(int t=0;t<2;++t)if(dp[j][t]<inf)for(int b=0;b<2;++b){
            if(a[i]>=0&&(a[i]&1)!=b)continue;
            int k=j+(a[i]==-1&&b==0),odds=holes-j+(a[i]==-1&&b==1);
            if(k>e||odds<0||odds>o)continue;
            int c=dp[j][t]+(i>0&&b!=t);
            if(c<next[k][b]){next[k][b]=c;parent[id(i+1,k)][b]=static_cast<unsigned char>(t);}
        }
        holes+=a[i]==-1;dp.swap(next);
    }
    int t=dp[e][0]<=dp[e][1]?0:1;
    ParityCompletionResult out{dp[e][t],a};
    for(int i=n,j=e;i>0;--i){
        int prev=parent[id(i,j)][t];
        if(a[i-1]<0){out.permutation[i-1]=missing[t].back();missing[t].pop_back();if(t==0)--j;}
        t=prev;
    }
    return out;
}
} // namespace eez::daily::arrangement
