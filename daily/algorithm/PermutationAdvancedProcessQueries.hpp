// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdvancedProcessQueries.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdvancedProcessQueries.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"
#include "PermutationWeightedCounting.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <vector>

namespace eez::daily::arrangement {
// Sort successive cyclic windows of width m at starts 0,1,... modulo N.
inline std::uint32_t count_cyclic_window_sort_preimages(std::vector<int> goal,int m,
        std::uint64_t steps,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(goal);int n=int(goal.size());
    if(m<=0||m>n)throw std::invalid_argument("cyclic sorting window");
    if(!steps)return 1%mod;
    std::rotate(goal.begin(),goal.begin()+std::ptrdiff_t(steps%n),goal.end());
    int l=m-1,r=n-l;
    if(!std::is_sorted(goal.begin(),goal.begin()+l))return 0;
    if(steps>std::uint64_t(r)) {
        int extra=int((steps-r)%r);
        if(extra)std::rotate(goal.begin()+l,goal.end()-extra,goal.end());
    }
    int used=int(std::min(steps,std::uint64_t(r))),start=n-used;
    if(l&&*std::max_element(goal.begin()+start,goal.end())>goal.front())return 0;
    M count=1%mod;for(int i=1;i<=l;++i)count=mul(count,i,mod);
    int maximum=-1;
    for(int i=start;i<n;++i)if(goal[i]>maximum){maximum=goal[i];count=mul(count,m,mod);}
    return count;
}

// Count the permutations sorted by the comparator sequence so far, including
// all possible distinct initial orders. N<=15.
class ComparatorSortingInputCounter {
    int n_;unsigned states_;std::vector<unsigned> image_;
    std::vector<std::vector<int>> bad_;
    std::vector<std::uint64_t> ways_;
    std::uint64_t answer_=1;
    bool sorted_bits(unsigned mask,unsigned image) const {
        unsigned ones=std::popcount(mask);return image==((states_-1)^((1U<<(n_-ones))-1));
    }
    static bool inversion(unsigned mask,int i,int j){return (mask>>i&1U)&&!(mask>>j&1U);}
public:
    explicit ComparatorSortingInputCounter(int n):n_(n),states_(0){
        if(n<0||n>15)throw std::invalid_argument("comparator count N must be 0..15");
        states_=1U<<n;image_.resize(states_);std::iota(image_.begin(),image_.end(),0U);
        bad_.assign(n,std::vector<int>(n,n>=2?(1<<(n-2)):0));ways_.resize(states_);
    }
    std::uint64_t count() const{return answer_;}
    std::uint64_t compare_exchange(int i,int j) {
        if(i<0||i>=j||j>=n_)throw std::out_of_range("comparator endpoints");
        if(!bad_[i][j])return answer_;
        for(auto& x:image_)if(inversion(x,i,j)){
            unsigned y=x^(1U<<i)^(1U<<j);
            auto change=[&](int a,int b){if(a>b)std::swap(a,b);bad_[a][b]+=int(inversion(y,a,b))-int(inversion(x,a,b));};
            for(int k=0;k<n_;++k)if(k!=i&&k!=j){change(i,k);change(j,k);}
            --bad_[i][j];x=y;
        }
        std::fill(ways_.begin(),ways_.end(),0);ways_[0]=1;
        for(unsigned s=1;s<states_;++s)if(sorted_bits(s,image_[s]))
            for(unsigned rest=s;rest;rest&=rest-1)ways_[s]+=ways_[s^(rest&(-rest))];
        answer_=ways_.back();return answer_;
    }
};

struct FixedGapSwapCosts {std::uint64_t count,distance_cost;};
inline FixedGapSwapCosts minimum_fixed_gap_swap_costs(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());std::uint64_t displacement=0,inversions=0;FenwickTree<int> bit(n);
    for(int i=0;i<n;++i){displacement+=std::uint64_t(std::abs(i-p[i]));inversions+=std::uint64_t(i-bit.prefix_sum(p[i]+1));bit.add(p[i],1);}
    return {displacement-inversions,displacement/2};
}
// The same witness achieves both optima: swap a pair iff all strictly internal
// positions are fixed. Output limit does not affect the count-only API.
inline std::vector<Swap> minimum_fixed_gap_sort(std::vector<int> p,std::size_t move_limit=1000000){
    auto costs=minimum_fixed_gap_swap_costs(p);if(costs.count>move_limit)throw std::length_error("gap-swap output limit");
    int n=int(p.size());std::set<int> misplaced,candidates;std::vector<Swap> out;
    for(int i=0;i<n;++i)if(p[i]!=i)misplaced.insert(i);
    auto refresh=[&](int i){
        candidates.erase(i);auto it=misplaced.find(i);if(it==misplaced.end())return;
        auto jt=std::next(it);if(jt!=misplaced.end()&&p[i]>i&&p[*jt]<*jt)candidates.insert(i);
    };
    for(int i:misplaced)refresh(i);
    while(!misplaced.empty()){
        if(candidates.empty())throw std::logic_error("no crossing gap");
        int i=*candidates.begin();auto it=misplaced.find(i);int j=*std::next(it);
        auto prev=it==misplaced.begin()?std::optional<int>{}:std::optional<int>(*std::prev(it));
        std::swap(p[i],p[j]);out.emplace_back(i,j);
        if(p[i]==i)misplaced.erase(i);
        if(p[j]==j)misplaced.erase(j);
        refresh(i);refresh(j);if(prev)refresh(*prev);
    }
    return out;
}

struct MinimaxBlockDivisionResult {std::vector<int> block_starts,values;};
// Choose K contiguous blocks, adversary reorders them lexicographically maximally.
inline MinimaxBlockDivisionResult minimum_worst_block_reorder(const std::vector<int>& p,int k){
    detail::permutation(p);int n=int(p.size());if(k<=0||k>n)throw std::invalid_argument("block count");
    auto pos=move_detail::inverse(p);std::vector<int> starts;
    if(p[0]<k){for(int x=0;x<k;++x)starts.push_back(pos[x]);}
    else if(k==1)starts={0};
    else {
        using Pair=std::pair<int,int>;std::vector<Pair> tree(std::size_t(n)*2,Pair{0,-1});
        auto assign=[&](int index,Pair x){int v=index+n;tree[v]=x;while(v>1){v/=2;tree[v]=std::max(tree[v*2],tree[v*2+1]);}};
        auto query=[&](int l,int r){Pair best{0,-1};for(l+=n,r+=n;l<r;l/=2,r/=2){if(l&1)best=std::max(best,tree[l++]);if(r&1)best=std::max(best,tree[--r]);}return best;};
        std::vector<int> dp(n),parent(n,-1);dp[0]=1;assign(p[0],{1,0});int complete=-1;
        for(int i=1;i<n;++i){auto [len,prev]=query(p[i]+1,n);if(len){dp[i]=len+1;parent[i]=prev;assign(p[i],{dp[i],i});if(dp[i]>=k){complete=i;break;}}}
        auto chain=[&](int i){std::vector<int> a;for(;i>=0;i=parent[i])a.push_back(i);std::reverse(a.begin(),a.end());return a;};
        if(complete>=0){starts=chain(complete);starts.resize(k);}
        else{
            FenwickTree<int> bit(n);Pair best{-1,-1};int anchor=-1;
            for(int x=0;x<n;++x){
                int i=pos[x],need=k-dp[i];
                if(dp[i]>0&&need<=x&&need>0){int at=int(bit.lower_bound(x-need+1));if(at>i&&Pair{at,dp[i]}>best){best={at,dp[i]};anchor=i;}}
                bit.add(i,1);
            }
            if(anchor<0)throw std::logic_error("block division anchor");
            starts=chain(anchor);for(int i=best.first;i<n;++i)if(p[i]<p[anchor])starts.push_back(i);
        }
    }
    std::sort(starts.begin(),starts.end());if(int(starts.size())!=k||starts.front()!=0)throw std::logic_error("division count");
    std::vector<Interval> blocks;for(int i=0;i<k;++i)blocks.emplace_back(starts[i],i+1<k?starts[i+1]:n);
    std::sort(blocks.begin(),blocks.end(),[&](Interval a,Interval b){return p[a.first]>p[b.first];});
    MinimaxBlockDivisionResult out{starts,{}};out.values.reserve(n);
    for(auto [l,r]:blocks)out.values.insert(out.values.end(),p.begin()+l,p.begin()+r);
    return out;
}

// Exactly N-1 rounds: arbitrary reordering, then simultaneous adjacent XOR.
inline std::uint64_t maximum_rearranged_adjacent_xor_pyramid(const std::vector<std::uint64_t>& a) {
    using U=std::uint64_t;int n=detail::size(a.size());if(n<2)throw std::invalid_argument("xor pyramid N>=2");
    auto solve=[&](int omit){
        int anchor=omit==0?1:0;std::array<U,64> basis{};
        for(int i=0;i<n;++i)if(i!=omit&&i!=anchor){U x=a[i]^a[anchor];for(int b=63;b>=0;--b)if(x>>b&1U){if(!basis[b]){basis[b]=x;break;}x^=basis[b];}}
        U ans=0;for(int b=63;b>=0;--b)ans=std::max(ans,ans^basis[b]);return ans;
    };
    if(n==2)return a[0]^a[1];
    U best=solve(-1);if(n%4!=2)return best;
    // If all N labels are inadmissible, rank deficiency or a different maximizer
    // can still attain best. Explicitly exclude each label only in this case.
    U all=0;for(U x:a)all^=x;if(best!=all)return best;
    best=0;for(int i=0;i<n;++i)best=std::max(best,solve(i));return best;
}

struct ArbitraryPairMaximumConstraint {int i,j,maximum;};
struct PairMaximumPermutationResult {std::uint32_t count;std::vector<int> permutation;};
inline std::optional<PairMaximumPermutationResult> count_arbitrary_pair_maximum_permutations(int n,
        const std::vector<ArbitraryPairMaximumConstraint>& constraints,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);
    if(n<0||n>100000000)throw std::invalid_argument("pair maxima size");
    std::vector<int> upper(n,n-1),first(n,-1),second(n,-1);
    std::vector<unsigned char> forced(n),reserved(n);
    for(auto [i,j,c]:constraints){
        if(i<0||i>=n||j<0||j>=n||i==j||c<0||c>=n)throw std::invalid_argument("pair maximum constraint");
        upper[i]=std::min(upper[i],c);upper[j]=std::min(upper[j],c);
        if(!forced[c]){forced[c]=1;first[c]=i;second[c]=j;}
        else{
            if(first[c]!=i&&first[c]!=j)first[c]=-1;
            if(second[c]!=i&&second[c]!=j)second[c]=-1;
        }
    }
    PairMaximumPermutationResult out{1%mod,std::vector<int>(n,-1)};
    for(int c=0;c<n;++c)if(forced[c]){
        if(first[c]>=0&&upper[first[c]]!=c)first[c]=-1;
        if(second[c]>=0&&upper[second[c]]!=c)second[c]=-1;
        int choices=(first[c]>=0)+(second[c]>=0);if(!choices)return std::nullopt;
        int x=first[c]>=0?first[c]:second[c];out.permutation[x]=c;reserved[x]=1;
        out.count=mul(out.count,choices,mod);
    }
    std::vector<std::vector<int>> by(n);for(int i=0;i<n;++i)if(!reserved[i])by[upper[i]].push_back(i);
    std::vector<int> ready;
    for(int x=n-1;x>=0;--x){
        ready.insert(ready.end(),by[x].begin(),by[x].end());
        if(!forced[x]){
            if(ready.empty())return std::nullopt;
            out.count=mul(out.count,ready.size(),mod);out.permutation[ready.back()]=x;ready.pop_back();
        }
    }
    return out;
}

struct RangeThresholdShuffleQuery {int l,r,threshold;};
// For each range, discard values >= threshold and count distinct arrangements.
inline std::vector<std::uint32_t> range_threshold_shuffle_counts(const std::vector<int>& a,
        const std::vector<RangeThresholdShuffleQuery>& queries,int limit=250000) {
    using namespace weighted_count_detail;int n=detail::size(a.size()),q=detail::size(queries.size());
    if(n>limit||q>limit||n>=int(prime))throw std::length_error("range shuffle query limit");
    if(!q)return {};
    std::vector<int> values=a;std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());
    int m=int(values.size()),width=int(std::sqrt(double(std::max(1,m))))+1,blocks=(m+width-1)/width;
    std::vector<int> ids(n);for(int i=0;i<n;++i)ids[i]=int(std::lower_bound(values.begin(),values.end(),a[i])-values.begin());
    std::vector<int> order(q);std::iota(order.begin(),order.end(),0);int mo=std::max(1,int(n/std::sqrt(double(q))));
    for(auto [l,r,x]:queries){(void)x;if(l<0||l>r||r>n)throw std::out_of_range("shuffle query range");}
    std::sort(order.begin(),order.end(),[&](int i,int j){
        auto a=queries[i],b=queries[j];int x=a.l/mo,y=b.l/mo;return x!=y?x<y:((x&1)?a.r>b.r:a.r<b.r);
    });
    Binomial bin(n);std::vector<M> inverse(n+1,1),prod(blocks,1),ans(q);
    for(int i=2;i<=n;++i)inverse[i]=sub(0,mul(prime/i,inverse[prime%i]));
    std::vector<int> freq(m),total(blocks);
    auto push=[&](int index){int x=ids[index],b=x/width;++total[b];prod[b]=mul(prod[b],inverse[++freq[x]]);};
    auto pop=[&](int index){int x=ids[index],b=x/width;--total[b];prod[b]=mul(prod[b],freq[x]--);};
    int l=0,r=0;
    for(int id:order){
        auto qu=queries[id];while(l>qu.l)push(--l);while(r<qu.r)push(r++);while(l<qu.l)pop(l++);while(r>qu.r)pop(--r);
        int end=int(std::lower_bound(values.begin(),values.end(),qu.threshold)-values.begin()),k=0;M p=1;
        for(int b=0;b<end/width;++b){k+=total[b];p=mul(p,prod[b]);}
        for(int v=end/width*width;v<end;++v){k+=freq[v];p=mul(p,bin.ifac[freq[v]]);}
        ans[id]=mul(bin.fac[k],p);
    }
    return ans;
}

// Return the 1-based time of the K-th mismatch between two periodic sequences
// with distinct labels within each period. nullopt = no mismatches.
inline std::optional<std::uint64_t> kth_periodic_word_mismatch(const std::vector<int>& a,const std::vector<int>& b,std::uint64_t k) {
    using U=std::uint64_t;using I=std::int64_t;
    int n=detail::size(a.size()),m=detail::size(b.size());if(!n||!m||!k)throw std::invalid_argument("periodic word bounds");
    int g=std::gcd(n,m),na=n/g,mb=m/g;I x=0,y=1,s=mb,t=na;
    while(t){I q=s/t;s%=t;std::swap(s,t);x-=q*y;std::swap(x,y);}
    I inv=(x%mb+mb)%mb;
    std::map<int,int> pos;for(int i=0;i<n;++i)if(!pos.emplace(a[i],i).second)throw std::invalid_argument("distinct first period");
    std::set<int> seen;std::vector<U> same;
    U period=U(n)*mb;
    for(int j=0;j<m;++j){
        if(!seen.insert(b[j]).second)throw std::invalid_argument("distinct second period");
        auto it=pos.find(b[j]);if(it==pos.end())continue;I d=I(j)-it->second;if(d%g)continue;
        I shift=((d/g)*inv%mb+mb)%mb;same.push_back(U(it->second)+U(n)*U(shift));
    }
    std::sort(same.begin(),same.end());U miss=period-same.size();if(!miss)return std::nullopt;
    U cycles=(k-1)/miss,need=(k-1)%miss+1,lo=0,hi=period;
    while(hi-lo>1){U midpoints=lo+(hi-lo)/2;U match=std::lower_bound(same.begin(),same.end(),midpoints)-same.begin();
        if(midpoints-match>=need)hi=midpoints;else lo=midpoints;}
    if(cycles>(std::numeric_limits<U>::max()-hi)/period)throw std::overflow_error("periodic mismatch time");
    return cycles*period+hi;
}
} // namespace eez::daily::arrangement
