// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExactReordering.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExactReordering.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "../graph/EulerTrailCover.hpp"
#include <algorithm>
#include <bit>
#include <functional>
#include <limits>
#include <array>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
namespace eez::daily::arrangement {
// For each right endpoint other than 0, exactly one segment ending there
// (length>=2) is supplied as an unordered set. Segment list order arbitrary.
inline std::optional<std::vector<int>> permutation_from_unordered_ending_segments(int n,const std::vector<std::vector<int>>& segments){
    if(n<1||n>400||int(segments.size())!=n-1)throw std::invalid_argument("ending segment input size");
    std::vector<std::vector<int>> member(n);
    for(int i=0;i<n-1;++i){if(segments[i].size()<2||int(segments[i].size())>n)return std::nullopt;std::vector<char> seen(n);
        for(int x:segments[i]){if(x<0||x>=n||seen[x])return std::nullopt;seen[x]=1;member[x].push_back(i);}
    }
    for(int first=0;first<n;++first){std::vector<int> left(n-1),lo(n-1,n),p,where(n,-1);std::queue<int> q;bool fail=false;
        for(int i=0;i<n-1;++i)left[i]=int(segments[i].size());
        auto append=[&](int x){int i=int(p.size());p.push_back(x);where[x]=i;
            for(int e:member[x]){lo[e]=std::min(lo[e],i);if(--left[e]==1)q.push(e);}
        };
        append(first);
        for(int i=1;i<n;++i){
            while(!q.empty()&&left[q.front()]!=1)q.pop();
            if(q.empty()){fail=true;break;}
            int e=q.front();q.pop();int x=-1;for(int v:segments[e])if(where[v]==-1)x=v;
            if(x<0||i-lo[e]+1!=int(segments[e].size())){fail=true;break;}
            append(x);
        }
        if(!fail)return p;
    }
    return std::nullopt;
}
// A[i],B[i] may be swapped once; after the swaps multisets must be equal.
inline std::optional<std::vector<int>> equal_multisets_by_column_swaps(const std::vector<int>& a,const std::vector<int>& b){
    int n=detail::size(a.size());if(a.size()!=b.size())throw std::invalid_argument("column swap sizes");
    std::vector<int> v=a;v.insert(v.end(),b.begin(),b.end());std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());
    auto id=[&](int x){return int(std::lower_bound(v.begin(),v.end(),x)-v.begin());};
    std::vector<int> degree(v.size());std::vector<std::pair<int,int>> edges;edges.reserve(n);
    for(int i=0;i<n;++i){int x=id(a[i]),y=id(b[i]);edges.emplace_back(x,y);++degree[x];++degree[y];}
    for(int d:degree)if(d%2)return std::nullopt;
    auto trails=eez::daily::minimum_euler_trail_cover(int(v.size()),edges,eez::daily::EulerGraph::undirected);
    std::vector<int> plan;for(auto& t:trails)for(std::size_t i=0;i<t.edges.size();++i){int e=int(t.edges[i]);if(t.vertices[i]!=edges[e].first)plan.push_back(e);}
    return plan;
}
inline std::vector<int> lex_min_permutation_with_fixed_lis(int n,const std::vector<int>& lis){
    if(n<1||n>100000000||lis.empty()||int(lis.size())>n)throw std::invalid_argument("fixed LIS input");
    std::vector<char> used(n);for(std::size_t i=0;i<lis.size();++i)if(lis[i]<0||lis[i]>=n||(i&&lis[i]<=lis[i-1]))throw std::invalid_argument("LIS strictly increasing labels");
    std::vector<int> p;int least=0;
    auto emit=[&](int x){used[x]=1;p.push_back(x);while(least<n&&used[least])++least;};
    for(std::size_t i=0;i+1<lis.size();++i){int x=lis[i];emit(x);if(least<x)emit(least);}
    for(int x=n-1;x>=0;--x)if(!used[x])p.push_back(x);
    return p;
}
inline int prefix_records_to_tail_sort_rounds(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());if(n<=1)return 0;
    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;
    int rounds=0,f=n-1;
    for(int x=n-2;x>=0;--x){
        if(!rounds){if(pos[x]>pos[x+1]){rounds=1;f=x+1;}}
        else{
            int a=pos[f],b=pos[x],c=pos[x+1];
            bool same=(a<b&&b<c)||(b<c&&c<a)||(c<a&&a<b);
            if(!same){++rounds;f=x+1;}
        }
    }
    return rounds;
}
using TwoBlocks=std::array<int,4>; // [l,m),[r,s)
inline std::optional<std::vector<TwoBlocks>> equal_length_equal_sum_binary_swap_plan(
        const std::vector<int>& a,const std::vector<int>& b){
    int n=detail::size(a.size());if(a.size()!=b.size())return std::nullopt;
    auto binary=[](const auto& v){return std::all_of(v.begin(),v.end(),[](int x){return x==0||x==1;});};
    if(!binary(a)||!binary(b))throw std::invalid_argument("binary blocks");
    int one=int(std::count(a.begin(),a.end(),1));if(one!=std::count(b.begin(),b.end(),1))return std::nullopt;
    int bit=one<=n-one?1:0;std::vector<int>x,y;for(int i=0;i<n;++i){if(a[i]==bit)x.push_back(i);if(b[i]==bit)y.push_back(i);}
    auto sum=[](const auto& v){return std::accumulate(v.begin(),v.end(),std::int64_t(0));};if(sum(x)!=sum(y))return std::nullopt;
    std::vector<int> right,left;for(int i=0;i<int(x.size());++i){if(x[i]<y[i])right.push_back(i);if(x[i]>y[i])left.push_back(i);}std::reverse(left.begin(),left.end());
    std::vector<TwoBlocks> plan;while(!right.empty()){
        int i=right.back(),j=left.back(),d=std::min(y[i]-x[i],x[j]-y[j]);
        TwoBlocks z{x[i],x[i]+d+1,x[j]-d,x[j]+1};if(z[0]>z[2]){std::swap(z[0],z[2]);std::swap(z[1],z[3]);}
        if(z[1]>z[2])throw std::logic_error("disjoint equal blocks invariant");
        plan.push_back(z);x[i]+=d;x[j]-=d;if(x[i]==y[i])right.pop_back();if(x[j]==y[j])left.pop_back();
    }
    return plan;
}
inline std::optional<std::vector<TwoBlocks>> equal_sum_variable_length_binary_swap_plan(
        const std::vector<int>& a,const std::vector<int>& b){
    int n=detail::size(a.size());if(a.size()!=b.size())return std::nullopt;
    std::vector<int>x,y;for(int i=0;i<n;++i){if(a[i]<0||a[i]>1||b[i]<0||b[i]>1)throw std::invalid_argument("binary blocks");if(a[i])x.push_back(i);if(b[i])y.push_back(i);}
    if(x.size()!=y.size())return std::nullopt;
    if(x==y)return std::vector<TwoBlocks>{};
    if(x.size()==1){
        int i=x[0],j=y[0];if(i==0||i==n-1||j==0||j==n-1)return std::nullopt;
        if(i<j)return std::vector<TwoBlocks>{ {0,1,i+1,i+1+(j-i+1)} };
        return std::vector<TwoBlocks>{ {0,i-j+1,i+1,i+2} };
    }
    auto pack=[&](const std::vector<int>& pos){std::vector<TwoBlocks> out;int k=int(pos.size());std::vector<int> gaps(k);
        int lead=pos[0],last=pos.back();for(int i=1;i<k;++i)gaps[i]=pos[i]-pos[i-1]-1;
        if(lead){out.push_back({0,lead+1,last,last+1});gaps.back()+=lead;}
        for(int i=0;i+1<k;++i){int gap=gaps[i+1];if(gap){out.push_back({i,i+gap+1,last,last+1});last-=gap;}}
        return out;
    };
    auto p=pack(x),q=pack(y);for(auto it=q.rbegin();it!=q.rend();++it){auto[l,m,r,s]=*it;int len1=m-l,len2=s-r;p.push_back({l,l+len2,r+len2-len1,s});}
    return p;
}
// Exact mergesort calls when recursion stops at already-sorted intervals.
inline std::optional<std::vector<int>> permutation_with_early_stop_mergesort_calls(int n,int calls){
    if(n<1||n>100000000)throw std::invalid_argument("merge calls size");
    if(calls<1||calls>2*n-1||!(calls&1))return std::nullopt;
    std::vector<int> p(n);std::iota(p.begin(),p.end(),0);int remaining=(calls-1)/2;std::vector<std::pair<int,int>> todo{{0,n}};
    while(remaining){auto[l,r]=todo.back();todo.pop_back();if(r-l<=1)continue;int m=(l+r)/2;std::swap(p[m-1],p[m]);--remaining;todo.emplace_back(m,r);todo.emplace_back(l,m);}
    return p;
}
struct PermutationReplacementPlan {int replacements{};std::vector<int> permutation;};
inline PermutationReplacementPlan minimum_replacements_lex_min_permutation(std::vector<int> a){
    int n=detail::size(a.size());std::vector<int> freq(n),missing;std::vector<char> keep(n);
    for(int x:a){if(x<0||x>=n)throw std::invalid_argument("replacement label");++freq[x];}
    for(int x=0;x<n;++x)if(!freq[x])missing.push_back(x);
    std::size_t j=0;for(int& x:a){--freq[x];
        if(keep[x]||(freq[x]&&j<missing.size()&&missing[j]<x))x=missing[j++];
        else keep[x]=1;
    }
    return {int(missing.size()),a};
}
inline std::vector<std::vector<int>> extract_repeated_prefix_record_piles(const std::vector<int>& a){
    std::vector<int> tails;std::vector<std::vector<int>> out;
    for(int x:a){int i=int(std::upper_bound(tails.begin(),tails.end(),x,std::greater<int>())-tails.begin());if(i==int(tails.size())){tails.push_back(x);out.push_back({x});}else{tails[i]=x;out[i].push_back(x);}}
    return out;
}
inline std::optional<std::vector<int>> kth_self_cycle_flattened_permutation(int n,std::uint64_t k){
    if(n<0||n>100000000||!k)throw std::invalid_argument("cycle flatten rank");
    std::vector<std::uint64_t> f(n+1,1);for(int i=2;i<=n;++i){auto mx=std::numeric_limits<std::uint64_t>::max();f[i]=mx-f[i-1]<f[i-2]?mx:f[i-1]+f[i-2];}
    if(k>f[n])return std::nullopt;
    std::vector<int> p;int i=0;while(i<n){auto count=f[n-i-1];if(k<=count)p.push_back(i++);else{k-=count;p.push_back(i+1);p.push_back(i);i+=2;}}
    return p;
}
// Exactly target unrestricted distance to identity; lexicographically least shortest swap list.
inline std::vector<Swap> lex_min_swap_plan_for_exact_sort_distance(std::vector<int> p,int target){
    detail::permutation(p);int n=int(p.size());if(n<1||n>10000||target<0||target>=n)throw std::invalid_argument("exact distance target");
    std::vector<Swap> plan;
    for(;;){std::vector<int> g(n,-1);int c=0;for(int i=0;i<n;++i)if(g[i]<0){for(int j=i;g[j]<0;j=p[j])g[j]=c;++c;}
        int d=n-c;if(d==target)return plan;int l=-1,r=-1;
        if(d<target){l=0;r=1;while(g[l]==g[r])++r;}
        else{std::vector<int> last(c,-1);for(int i=0;i<n;++i){int x=g[i];if(last[x]<0)last[x]=i;else if(l<0||last[x]<l){l=last[x];r=i;}}}
        std::swap(p[l],p[r]);plan.emplace_back(l,r);
    }
}
inline std::optional<std::vector<int>> lex_min_permutation_from_gap_predecessor_counts(
        const std::vector<int>& counts,int gap){
    int n=detail::size(counts.size());if(gap<=0||n>10000)throw std::invalid_argument("gap predecessor count size");std::vector<int> p;
    for(int x=n-1;x>=0;--x){int need=counts[x];if(need<0)return std::nullopt;auto it=p.begin();
        while(it!=p.end()&&need>0){if(*it-x>=gap)--need;++it;}
        if(need)return std::nullopt;
        p.insert(it,x);
    }
    return p;
}
inline std::optional<std::vector<int>> permutation_with_exact_gcd_aligned_count(int n,int k){
    if(n<1||n>100000000||k<0||k>=n)return std::nullopt;
    std::vector<int> p(n);std::iota(p.begin(),p.end(),0);std::rotate(p.begin(),p.begin()+1,p.begin()+n-k);return p;
}
struct AndConstrainedDerangements {std::optional<std::vector<int>> zero,nonzero;}; // 1-based values.
inline AndConstrainedDerangements construct_and_constrained_derangements(int n){
    if(n<1||n>100000000)throw std::invalid_argument("AND permutation size");
    AndConstrainedDerangements out;
    if(n%2==0){std::vector<int> p(n);for(int r=n;r>0;){unsigned h=std::bit_floor(unsigned(r)),mask=(h<<1)-1;int l=int(mask)-r;for(int i=l;i<=r;++i)p[i-1]=int(mask)-i;r=l-1;}out.zero=std::move(p);}
    if(n>=6&&!std::has_single_bit(unsigned(n))){std::vector<int> q(n);
        int r=n;while(r>7){int h=int(std::bit_floor(unsigned(r)));for(int i=h;i<r;++i)q[i-1]=i+1;q[r-1]=h;r=h-1;}
        q[0]=3;q[2]=1;q[1]=6;q[5]=2;
        if(r==6){q[3]=5;q[4]=4;}
        else{q[3]=5;q[4]=7;q[6]=4;}
        out.nonzero=std::move(q);
    }
    return out;
}
}
