// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRankAndMergePlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRankAndMergePlans.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationConstructiveProfiles.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <vector>

namespace eez::daily::arrangement {
// Count permutations for which the half-open upper-bound style binary search
// visits the prescribed position and reports value x there.
inline std::uint32_t count_binary_search_success_permutations(int n,int x,int index,
        std::uint32_t mod=1000000007) {
    using namespace counting_detail;require_mod(mod);
    if(n<=0||n>100000000||x<0||x>=n||index<0||index>=n)throw std::invalid_argument("binary search bounds");
    int lower=0,greater=0,l=0,r=n;
    while(l<r){int mid=l+(r-l)/2;if(mid<=index){lower+=mid<index;l=mid+1;}else{++greater;r=mid;}}
    if(lower>x||greater>n-1-x)return 0;
    M ans=1%mod;
    for(int i=0;i<lower;++i)ans=mul(ans,x-i,mod);
    for(int i=0;i<greater;++i)ans=mul(ans,n-1-x-i,mod);
    for(int i=2;i<=n-1-lower-greater;++i)ans=mul(ans,i,mod);
    return ans;
}

// Lexicographic 1-based rank among permutations with p[i+1]>=p[i]-1.
inline std::optional<std::vector<int>> kth_layered_almost_sorted_permutation(int n,std::uint64_t rank) {
    using U=std::uint64_t;if(n<0||n>100000000||!rank)throw std::invalid_argument("layered permutation rank");
    auto count=[](int len)->U {return len<=1?1:(len-1>=64?std::numeric_limits<U>::max():U(1)<<(len-1));};
    if(rank>count(n))return std::nullopt;
    std::vector<int> p;p.reserve(n);
    for(int left=0;left<n;){
        int length=1;for(;;){U ways=count(n-left-length);if(rank<=ways)break;rank-=ways;++length;}
        for(int x=left+length-1;x>=left;--x)p.push_back(x);
        left+=length;
    }
    return p;
}

struct OneInversionSwapResult {int target_boundary;std::vector<Swap> swaps;};
// Choose any permutation with exactly one inversion, minimize arbitrary swaps.
inline std::optional<OneInversionSwapResult> minimum_arbitrary_swaps_to_one_inversion(std::vector<int> p) {
    detail::permutation(p);int n=int(p.size());if(n<2)return std::nullopt;
    std::vector<int> cycle(n,-1);
    for(int i=0;i<n;++i)if(cycle[i]<0)for(int j=i;cycle[j]<0;j=p[j])cycle[j]=i;
    int chosen=0;for(int i=0;i<n-1;++i)if(cycle[i]==cycle[i+1]){chosen=i;break;}
    std::vector<int> target(n);std::iota(target.begin(),target.end(),0);std::swap(target[chosen],target[chosen+1]);
    auto pos=move_detail::inverse(p);OneInversionSwapResult out{chosen,{}};
    for(int i=0;i<n;++i)if(p[i]!=target[i]){int j=pos[target[i]];out.swaps.emplace_back(i,j);std::swap(p[i],p[j]);pos[p[i]]=i;pos[p[j]]=j;}
    return out;
}

// Construct a 0-based permutation whose i+p[i] is a perfect square for all i.
inline std::vector<int> square_index_sum_permutation(int n) {
    if(n<0||n>100000000)throw std::invalid_argument("square-sum permutation length");
    std::vector<int> p(n);for(int r=n-1;r>=0;){
        int root=int(std::sqrt(double(r)));if(root*root<r)++root;
        int l=root*root-r;
        for(int i=l;i<=r;++i)p[i]=root*root-i;
        r=l-1;
    }
    return p;
}

// 1-based values because GCD is evaluated on labels 1,...,N.
inline std::vector<int> maximize_distinct_circular_gcds(int n) {
    if(n<=0||n>100000000)throw std::invalid_argument("circular gcd arrangement length");
    std::vector<int> p;p.reserve(n);
    for(int x=1;x<=n;x+=2)for(int y=x;;y*=2){p.push_back(y);if(y>n/2)break;}
    return p;
}

// In step t=1..N, add t to a chosen suffix. Return each 0-based suffix start.
inline std::vector<int> increasing_suffix_add_sort_schedule(const std::vector<int>& p) {
    detail::permutation(p);int n=int(p.size());std::vector<int> schedule(n);
    for(int i=1;i<n;++i)if(p[i-1]>p[i])schedule[p[i-1]]=i;
    return schedule;
}

// Move input elements from the back to the middle of an auxiliary sequence,
// then repeatedly extract the auxiliary sequence's middle. An odd middle is
// unique, an even middle allows either central element.
inline std::vector<int> least_middle_insert_extract_order(std::vector<int> a) {
    int n=detail::size(a.size());
    for(int i=n%2;i+1<n;i+=2)if(a[i]>a[i+1])std::swap(a[i],a[i+1]);
    return a;
}
inline bool middle_insert_extract_reachable(const std::vector<int>& a,const std::vector<int>& b) {
    if(a.size()!=b.size())return false;
    return least_middle_insert_extract_order(a)==least_middle_insert_extract_order(b);
}

// Return a permutation of labels 1..N maximizing the fixed recurrence
// x = (x<p[i] ? x+p[i] : 0).
inline std::vector<int> maximize_resetting_accumulator(int n) {
    if(n<1||n>100000000)throw std::invalid_argument("reset permutation length");
    if(n==1)return {1};
    if(n==2)return {1,2};
    if(n==3)return {2,1,3};
    std::vector<int> a;a.reserve(n);int start=1;
    if(n&1){a={1,2,3};start=4;}
    for(int i=start;i<=n-2;i+=2){a.push_back(i+1);a.push_back(i);}
    a.push_back(n-1);a.push_back(n);return a;
}

// Sum, over all N! permutations P, of inversions in P followed by reverse(P).
inline std::uint32_t sum_reversed_concatenation_inversions(int n,std::uint32_t mod=1000000007) {
    using namespace counting_detail;require_mod(mod);if(n<0||n>100000000)throw std::invalid_argument("permutation length");
    if(n<2)return 0;
    M ans=mul(n,n-1,mod);for(int i=2;i<=n;++i)ans=mul(ans,i,mod);return ans;
}

// Count labeled pair orders where neither coordinate's sequence is nondecreasing.
inline std::uint32_t count_orders_unsorted_in_both_coordinates(std::vector<Swap> a,
        std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(a.size());
    auto fac=factorials(n,mod);std::map<int,int> first,second;std::map<Swap,int> pairs;
    for(auto [x,y]:a){++first[x];++second[y];++pairs[{x,y}];}
    auto count=[&](const auto& freq){M ans=1%mod;for(auto [key,c]:freq){(void)key;ans=mul(ans,fac[c],mod);}return ans;};
    M both=count(pairs);std::sort(a.begin(),a.end());for(int i=1;i<n;++i)if(a[i].second<a[i-1].second){both=0;break;}
    return add(sub(sub(fac[n],count(first),mod),count(second),mod),both,mod);
}

struct HeadMergeSplit {std::vector<int> first,second;};
// Merge unsorted, disjoint lists by repeatedly emitting the smaller head.
inline std::optional<HeadMergeSplit> unmerge_by_smaller_head(const std::vector<int>& p,int left_length) {
    detail::permutation(p);int n=int(p.size());if(left_length<0||left_length>n)throw std::invalid_argument("unmerge split length");
    std::vector<int> starts;int maximum=-1;
    for(int i=0;i<n;++i)if(p[i]>maximum){maximum=p[i];starts.push_back(i);}
    starts.push_back(n);std::vector<int> parent(left_length+1,-1);parent[0]=-2;
    for(int i=0;i+1<int(starts.size());++i){int len=starts[i+1]-starts[i];
        for(int j=left_length;j>=len;--j)if(parent[j]==-1&&parent[j-len]!=-1)parent[j]=i;
    }
    if(parent[left_length]==-1)return std::nullopt;
    std::vector<unsigned char> in_left(starts.size()-1);
    for(int x=left_length;x>0;){int i=parent[x];in_left[i]=1;x-=starts[i+1]-starts[i];}
    HeadMergeSplit out;
    for(int i=0;i+1<int(starts.size());++i){auto& a=in_left[i]?out.first:out.second;a.insert(a.end(),p.begin()+starts[i],p.begin()+starts[i+1]);}
    return out;
}

// Construct Q with all priority=1 ranks higher than priority=0, minimizing
// sum |p[i]-q[i]|. Values and output ranks are 0-based.
inline std::vector<int> minimum_l1_priority_reranking(const std::vector<int>& p,const std::vector<int>& priority) {
    detail::permutation(p);int n=int(p.size());if(int(priority.size())!=n)throw std::invalid_argument("rank flags length");
    int low=0;for(int x:priority){if(x!=0&&x!=1)throw std::invalid_argument("rank flags");low+=x==0;}
    int hi=low;auto pos=move_detail::inverse(p);std::vector<int> q(n);
    low=0;for(int i:pos)q[i]=priority[i]?hi++:low++;
    return q;
}
} // namespace eez::daily::arrangement
