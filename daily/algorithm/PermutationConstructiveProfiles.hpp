// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructiveProfiles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructiveProfiles.hpp
#pragma once
#include "PermutationRestrictedMovePlans.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {

// S[i] = sum of (p[j]+1) over j<i with p[j]<p[i], for a 0-based permutation.
inline std::optional<std::vector<int>> permutation_from_smaller_predecessor_sums(const std::vector<std::uint64_t>& s) {
    using I=std::int64_t;int n=detail::size(s.size());FenwickTree<I> bit(n);std::vector<int> p(n);
    for(int i=0;i<n;++i)bit.add(i,I(i)+1);
    for(int i=n-1;i>=0;--i){
        I total=bit.prefix_sum(n);if(s[i]>=std::uint64_t(total))return std::nullopt;
        int x=int(bit.lower_bound(I(s[i])+1));
        if(x>=n||bit.prefix_sum(x)!=I(s[i]))return std::nullopt;
        p[i]=x;bit.add(x,-(I(x)+1));
    }
    return p;
}

struct TwoRowLexSwapResult {std::uint64_t count;int first_index,second_index;};
// Values of the two rows must be disjoint. Independently adjacent-swap each row
// to achieve strict lexicographic order A < B.
inline std::optional<TwoRowLexSwapResult> minimum_two_row_adjacent_swaps_for_lex_order(
        const std::vector<int>& a,const std::vector<int>& b) {
    if(a.size()!=b.size())throw std::invalid_argument("lex rows must have same length");
    int n=detail::size(a.size());std::vector<std::pair<int,int>> sorted(n);
    for(int i=0;i<n;++i)sorted[i]={b[i],i};
    std::sort(sorted.begin(),sorted.end());std::vector<int> indices(n+1,n);
    for(int i=n-1;i>=0;--i)indices[i]=std::min(indices[i+1],sorted[i].second);
    std::optional<TwoRowLexSwapResult> answer;
    for(int i=0;i<n;++i){
        auto low=std::lower_bound(sorted.begin(),sorted.end(),std::pair<int,int>{a[i],-1});
        if(low!=sorted.end()&&low->first==a[i])throw std::invalid_argument("disjoint row values required");
        int j=indices[low-sorted.begin()];if(j==n)continue;
        std::uint64_t cost=std::uint64_t(i)+j;
        if(!answer||cost<answer->count)answer=TwoRowLexSwapResult{cost,i,j};
    }
    return answer;
}

struct DirectedGcdReorderResult {std::uint64_t score;std::vector<int> values;};
// Maximize number of i<j with gcd(a[i],2*a[j])>1 by arbitrary reordering.
inline DirectedGcdReorderResult maximum_directed_gcd_pair_reorder(std::vector<int> a,int quadratic_limit=10000) {
    int n=detail::size(a.size());if(n>quadratic_limit)throw std::length_error("gcd pair quadratic limit");
    for(int x:a)if(x<=0)throw std::invalid_argument("positive gcd values");
    std::stable_partition(a.begin(),a.end(),[](int x){return x%2==0;});
    std::uint64_t score=0;
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
        score+=a[i]%2==0||std::gcd(a[i],a[j])>1;
    return {score,std::move(a)};
}

namespace constructive_profile_detail {
inline std::vector<int> compose(const std::vector<int>& a,const std::vector<int>& b){
    std::vector<int> q(a.size());for(int i=0;i<int(q.size());++i)q[i]=a[b[i]];return q;
}
inline std::vector<int> permutation_power(const std::vector<int>& p,std::uint64_t k){
    int n=int(p.size());std::vector<int> result(n);std::vector<unsigned char> seen(n);
    for(int i=0;i<n;++i)if(!seen[i]){
        std::vector<int> cycle;for(int j=i;!seen[j];j=p[j]){seen[j]=1;cycle.push_back(j);}
        auto shift=std::size_t(k%cycle.size());for(std::size_t j=0;j<cycle.size();++j)result[cycle[j]]=cycle[(j+shift)%cycle.size()];
    }
    return result;
}
} // namespace constructive_profile_detail

// Recurrence A_1=p, A_2=q, A_{t+2}=A_{t+1} composed with A_t^{-1}.
inline std::vector<int> inverse_compose_recurrence(const std::vector<int>& p,const std::vector<int>& q,std::uint64_t k) {
    using namespace constructive_profile_detail;
    detail::permutation(p);detail::permutation(q);if(p.size()!=q.size()||!k)throw std::invalid_argument("permutation recurrence");
    std::array<std::vector<int>,6> initial;initial[0]=p;initial[1]=q;
    for(int i=2;i<6;++i)initial[i]=compose(initial[i-1],move_detail::inverse(initial[i-2]));
    auto c=compose(compose(compose(q,move_detail::inverse(p)),move_detail::inverse(q)),p);
    auto power=permutation_power(c,(k-1)/6);return compose(compose(power,initial[(k-1)%6]),move_detail::inverse(power));
}

// Given the prescribed first label, maximize LIS of adjacent absolute gaps.
inline std::vector<int> maximize_gap_lis_permutation(int n,int first) {
    if(n<1||n>100000000||first<0||first>=n)throw std::invalid_argument("gap LIS bounds");
    auto alternating_reverse=[](const std::vector<int>& labels){
        std::vector<int> out;int l=0,r=int(labels.size())-1;
        while(l<=r){out.push_back(labels[l++]);if(l<=r)out.push_back(labels[r--]);}
        std::reverse(out.begin(),out.end());return out;
    };
    std::vector<int> values(n);std::iota(values.begin(),values.end(),0);
    auto a=alternating_reverse(values);if(a.front()==first)return a;
    if(n-1-a.front()==first){for(int& x:a)x=n-1-x;return a;}
    values.erase(values.begin()+first);a=alternating_reverse(values);a.insert(a.begin(),first);return a;
}

struct ProbabilisticPrefixSort {int length;long double probability;};
// Independent Bernoulli decisions, in the supplied order, to sort each prefix.
inline long double probability_sorted_after_prefix_sorts(const std::vector<int>& p,
        const std::vector<ProbabilisticPrefixSort>& steps) {
    detail::permutation(p);int n=int(p.size()),last=n;
    while(last>0&&p[last-1]==last-1)--last;
    long double success=last==0?1:0;
    for(auto [length,prob]:steps) {
        if(length<0||length>n||!std::isfinite(prob)||prob<0||prob>1)throw std::invalid_argument("prefix sort probability");
        if(length>=last)success+=(1-success)*prob;
    }
    return success;
}

struct EndpointRotationResult {std::int64_t difference;Interval interval;int left_shift;};
// Exactly one arbitrary nonempty interval cyclic rotation, maximize back-front.
inline EndpointRotationResult maximum_endpoint_difference_after_rotation(const std::vector<int>& a) {
    int n=detail::size(a.size());if(!n)throw std::invalid_argument("nonempty rotation array");
    EndpointRotationResult out{std::int64_t(a.back())-a.front(),{0,1},0};
    auto consider=[&](std::int64_t cost,int l,int r,int k){if(cost>out.difference)out={cost,{l,r},k};};
    for(int i=0;i<n-1;++i)consider(std::int64_t(a.back())-a[i],0,i+1,i);
    for(int i=1;i<n;++i)consider(std::int64_t(a[i])-a.front(),i,n,(n-i>1)?1:0);
    for(int i=0;i<n;++i)consider(std::int64_t(a[(i+n-1)%n])-a[i],0,n,i);
    return out;
}

struct BalancedIncreasingDecreasingResult {int score;std::vector<int> values;};
// Maximize min(LIS,LDS) over arbitrary rearrangements of the input multiset.
inline BalancedIncreasingDecreasingResult maximum_balanced_lis_lds_reorder(const std::vector<int>& a) {
    int n=detail::size(a.size());std::map<int,int> count;for(int x:a)++count[x];
    std::vector<int> singles,inc,dec,extra;
    for(auto [x,c]:count)if(c==1)singles.push_back(x);else {
        inc.push_back(x);dec.push_back(x);for(int i=2;i<c;++i)extra.push_back(x);
    }
    bool shared=singles.size()%2;
    int half=int(singles.size()/2);std::optional<int> pivot;
    if(shared)pivot=singles.back();
    for(int i=0;i<half;++i)inc.push_back(singles[i]);
    for(int i=half;i<int(singles.size())-int(shared);++i)dec.push_back(singles[i]);
    std::sort(inc.begin(),inc.end());std::sort(dec.begin(),dec.end(),std::greater<int>());
    BalancedIncreasingDecreasingResult out{int(inc.size())+int(shared),{}};out.values.reserve(n);
    if(pivot){
        auto i=std::lower_bound(inc.begin(),inc.end(),*pivot);
        auto j=std::lower_bound(dec.begin(),dec.end(),*pivot,std::greater<int>());
        out.values.insert(out.values.end(),inc.begin(),i);out.values.insert(out.values.end(),dec.begin(),j);
        out.values.push_back(*pivot);out.values.insert(out.values.end(),i,inc.end());out.values.insert(out.values.end(),j,dec.end());
    }else{
        out.values.insert(out.values.end(),inc.begin(),inc.end());out.values.insert(out.values.end(),dec.begin(),dec.end());
    }
    out.values.insert(out.values.end(),extra.begin(),extra.end());return out;
}

// records[t] is the number of prefix maxima of the t-th right cyclic rotation.
// Construct any compatible 0-based permutation.
inline std::optional<std::vector<int>> permutation_from_cyclic_record_counts(const std::vector<int>& records) {
    int n=detail::size(records.size());if(!n)return std::vector<int>{};
    int root=-1,turn=-1;
    for(int t=0;t<n;++t){
        if(records[t]<1||records[t]>n)return std::nullopt;
        if(records[t]==1){if(turn>=0)return std::nullopt;turn=t;root=(n-t)%n;}
    }
    if(turn<0)return std::nullopt;
    std::vector<int> parent(n,-1),stack{root};
    for(int off=1;off<n;++off){
        int t=(turn+off)%n,idx=(n-t)%n,len=records[t];
        if(len<2||len>int(stack.size())+1)return std::nullopt;
        int popped=-1;
        while(int(stack.size())>=len){popped=stack.back();stack.pop_back();}
        if(popped>=0)parent[popped]=idx;
        parent[idx]=stack.back();stack.push_back(idx);
    }
    std::vector<std::vector<int>> children(n);
    for(int i=0;i<n;++i)if(parent[i]>=0)children[parent[i]].push_back(i);
    std::vector<int> q{root},p(n);int label=n-1;
    while(!q.empty()){int v=q.back();q.pop_back();p[v]=label--;for(int u:children[v])q.push_back(u);}
    return p;
}

// A path on distinct labels is given only as unordered neighboring pairs.
inline std::optional<std::vector<int>> restore_distinct_path_from_adjacent_pairs(const std::vector<Swap>& pairs) {
    if(pairs.empty())return std::vector<int>{};
    std::map<int,std::vector<int>> adj;
    for(auto [x,y]:pairs){
        if(x==y)return std::nullopt;
        for(auto [u,v]:std::array<Swap,2>{Swap{x,y},Swap{y,x}}){
            auto& list=adj[u];if(list.size()>=2||std::find(list.begin(),list.end(),v)!=list.end())return std::nullopt;list.push_back(v);
        }
    }
    if(adj.size()!=pairs.size()+1)return std::nullopt;
    std::optional<int> start;int leaves=0;for(auto& [x,list]:adj)if(list.size()==1){++leaves;if(!start)start=x;}
    if(leaves!=2)return std::nullopt;
    std::vector<int> q;std::optional<int> before;int v=*start;
    for(;;){q.push_back(v);std::optional<int> next;for(int u:adj.at(v))if(!before||u!=*before)next=u;
        if(!next)break;
        if(q.size()>=adj.size())return std::nullopt;
        before=v;v=*next;
    }
    if(q.size()!=adj.size())return std::nullopt;
    return q;
}
} // namespace eez::daily::arrangement
