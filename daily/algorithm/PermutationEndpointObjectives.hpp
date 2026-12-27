// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationEndpointObjectives.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationEndpointObjectives.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"

namespace eez::daily::arrangement {
struct NegatingSwapMaxSumResult {std::int64_t sum;std::vector<std::int64_t> values;};
// Adjacent x,y -> -y,-x. Reachable arrangement maximizing sum.
inline NegatingSwapMaxSumResult maximum_sum_negating_neighbor_swaps(const std::vector<int>& a){
    using I=std::int64_t;int n=detail::size(a.size());std::vector<I> b(n);for(int i=0;i<n;++i)b[i]=(i&1)?-I(a[i]):I(a[i]);
    std::sort(b.begin(),b.end());NegatingSwapMaxSumResult out{0,std::vector<I>(n)};int low=0,high=n-1;
    for(int i=0;i<n;++i){out.values[i]=(i&1)?-b[low++]:b[high--];out.sum+=out.values[i];}
    return out;
}

// Remove arbitrary two distinct labels, move smaller to front and larger to
// back. Return minimum number of moves and the label pairs.
inline std::vector<Swap> minimum_pair_to_ends_sort_plan(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());if(n<2)return {};
    auto pos=move_detail::inverse(p);int k=n/2;
    int l=(n-1)/2,r=n/2;
    if(pos[l]<pos[r]||l==r){k=l;while(l>0&&pos[l-1]<pos[l]&&pos[r]<pos[r+1]){--l;++r;--k;}}
    std::vector<Swap> out;for(int i=k-1;i>=0;--i)out.emplace_back(i,n-1-i);return out;
}

struct PairSwapL1Result{std::uint64_t cost;std::optional<Swap> exchange;};
// One optional arbitrary swap in b, minimize sum_i |a[i]-b[i]|.
inline PairSwapL1Result minimum_l1_after_one_b_swap(const std::vector<int>& a,const std::vector<int>& b){
    using U=std::uint64_t;using I=std::int64_t;int n=detail::size(a.size());if(int(b.size())!=n)throw std::invalid_argument("one B swap length");
    struct IntervalRecord{int l,r,index,sign;};std::vector<IntervalRecord> intervals;
    U base=0;for(int i=0;i<n;++i){base+=U(std::abs(I(a[i])-b[i]));if(a[i]!=b[i])intervals.push_back({std::min(a[i],b[i]),std::max(a[i],b[i]),i,a[i]<b[i]});}
    std::sort(intervals.begin(),intervals.end(),[](auto x,auto y){return x.l<y.l;});
    std::array<int,2> highest{},index{-1,-1};I best=0;std::optional<Swap> chosen;
    for(auto x:intervals){
        int opposite=x.sign^1;
        if(index[opposite]>=0){I gain=I(std::min(x.r,highest[opposite]))-x.l;if(gain>best){best=gain;chosen=std::minmax(x.index,index[opposite]);}}
        if(index[x.sign]<0||x.r>highest[x.sign]){highest[x.sign]=x.r;index[x.sign]=x.index;}
    }
    return {base-2*U(best),chosen};
}

struct MaximumPartitionMaximaResult{std::uint64_t sum;std::uint32_t count;std::vector<int> cuts;};
// Split a permutation into exactly K nonempty consecutive blocks. Maximize
// sum of block maxima, count optimal partitions and return one cut sequence.
inline MaximumPartitionMaximaResult maximize_partition_maxima(const std::vector<int>& p,int k,std::uint32_t mod=998244353){
    using namespace counting_detail;require_mod(mod);detail::permutation(p);int n=int(p.size());
    if(k<=0||k>n)throw std::invalid_argument("partition count");
    std::vector<int> pos;for(int i=0;i<n;++i)if(p[i]>=n-k)pos.push_back(i);
    U sum=U(k)*(U(2)*n-k-1)/2;M count=1%mod;std::vector<int> cuts{0};
    for(int i=1;i<k;++i){count=mul(count,pos[i]-pos[i-1],mod);cuts.push_back(pos[i-1]+1);}cuts.push_back(n);
    return {sum,count,cuts};
}

// Start with labels 0..N-1 ordered, move exactly label t to the front.
// For every t, find the total distances along consecutive values in 'visit'.
inline std::vector<std::uint64_t> distance_profile_for_each_move_to_front(int n,const std::vector<int>& visit){
    using U=std::uint64_t;using I=std::int64_t;
    if(n<0||n>100000000)throw std::invalid_argument("move-to-front labels");
    for(int x:visit)if(x<0||x>=n)throw std::invalid_argument("move-to-front visit label");
    std::vector<I> delta(n+1);I base=0;
    auto add=[&](int l,int r,I d){delta[l]+=d;delta[r]-=d;};
    for(std::size_t i=1;i<visit.size();++i){int x=std::min(visit[i-1],visit[i]),y=std::max(visit[i-1],visit[i]);if(x==y)continue;
        base+=y-x;add(x,x+1,x);add(x+1,y,-1);add(y,y+1,2*I(x)+1-y);}
    std::vector<U> out(n);for(int i=0;i<n;++i){base+=delta[i];out[i]=U(base);}return out;
}
} // namespace eez::daily::arrangement
