// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockRearrangementPlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockRearrangementPlans.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <string_view>

namespace eez::daily::arrangement {
namespace detail {
// For each possible start j, LCP(pattern[l..], text[j..]); the separator is not a value of T.
template<class T> std::vector<int> literal_lcp(const std::vector<T>& pattern,int l,const std::vector<T>& text) {
    const int m=static_cast<int>(pattern.size())-l,n=static_cast<int>(text.size()),sz=m+1+n;
    auto equal=[&](int a,int b){
        if(a==m||b==m)return a==b;
        if(a<m){if(b<m)return pattern[l+a]==pattern[l+b];return pattern[l+a]==text[b-m-1];}
        if(b<m)return text[a-m-1]==pattern[l+b];
        return text[a-m-1]==text[b-m-1];
    };
    std::vector<int> z(sz);
    for(int i=1,x=0,y=0;i<sz;++i){if(i<y)z[i]=std::min(y-i,z[i-x]);
        while(i+z[i]<sz&&equal(z[i],i+z[i]))++z[i];
        if(y<i+z[i]){x=i;y=i+z[i];}}
    return std::vector<int>(z.begin()+m+1,z.end());
}
} // namespace detail

enum class BlockDecision {no,yes,unknown};
struct BlockCut {BlockDecision status;int left,mid,right;}; // AB -> BA; (0,0,0) = no operation
template<class T> BlockCut one_adjacent_block_interchange(const std::vector<T>& p,const std::vector<T>& q,
                                                           std::size_t max_left_candidates=std::numeric_limits<std::size_t>::max()){
    if(p.size()!=q.size())return {BlockDecision::no,0,0,0};
    const int n=detail::size(p.size());int f=0;while(f<n&&p[f]==q[f])++f;
    if(f==n)return {BlockDecision::yes,0,0,0};
    int g=n;while(g>f&&p[g-1]==q[g-1])--g;
    for(int l=f;l>=0;--l){
        if(!max_left_candidates)return {BlockDecision::unknown,0,0,0};
        --max_left_candidates;
        auto a=detail::literal_lcp(p,l,q),b=detail::literal_lcp(q,l,p);
        std::vector<int> head(n+1,-1),next(n,-1),succ(n+1);std::iota(succ.begin(),succ.end(),0);
        for(int i=0;i<n;++i){next[i]=head[a[i]];head[a[i]]=i;}
        auto find=[&](int i){while(i!=succ[i]){succ[i]=succ[succ[i]];i=succ[i];}return i;};
        for(int len=1;l+len<n;++len){
            for(int j=head[len-1];j!=-1;j=next[j])succ[j]=find(j+1);
            int mid=l+len,low=std::max(1,g-mid),high=std::min(n-mid,b[mid]);
            if(low>high)continue;
            int x=find(l+low);
            if(x<=l+high)return {BlockDecision::yes,l,mid,mid+x-l};
        }
    }
    return {BlockDecision::no,0,0,0};
}
struct ExchangedBlocks{int left,right,length;}; // two nonoverlapping blocks; zero length means identity
template<class T> std::optional<ExchangedBlocks> equal_length_block_exchange(const std::vector<T>& p,const std::vector<T>& q){
    if(p.size()!=q.size())return {};
    int n=detail::size(p.size()),f=0;while(f<n&&p[f]==q[f])++f;
    if(f==n)return ExchangedBlocks{0,0,0};
    int g=n;while(g>f&&p[g-1]==q[g-1])--g;
    auto a=detail::literal_lcp(p,f,q),b=detail::literal_lcp(q,f,p);
    std::vector<int> bad(n+1);
    for(int i=0;i<n;++i)bad[i+1]=bad[i]+int(!(p[i]==q[i]));
    for(int k=1;k<=(g-f)/2;++k){int j=g-k;
        if(a[j]>=k&&b[j]>=k&&bad[j]==bad[f+k])return ExchangedBlocks{f,j,k};}
    return {};
}
template<class T> std::optional<std::vector<int>> one_subsequence_reversal(const std::vector<T>& p,const std::vector<T>& q){
    if(p.size()!=q.size())return {};
    int n=detail::size(p.size());std::vector<int> ids;
    for(int i=0;i<n;++i)if(!(p[i]==q[i]))ids.push_back(i);
    for(std::size_t i=0;i<ids.size();++i)if(!(p[ids[i]]==q[ids[ids.size()-1-i]]))return {};
    return ids;
}

// Swapping arbitrary positions i,j costs |i-j|; minimum price and a doubly optimal optional witness.
inline std::uint64_t distance_priced_swap_cost(const std::vector<int>& p) {
    detail::permutation(p);std::uint64_t ret=0;for(int i=0;i<static_cast<int>(p.size());++i)if(p[i]>i)ret+=p[i]-i;
    return ret;
}
inline std::vector<Swap> distance_priced_swap_plan(std::vector<int> p){
    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<unsigned char> seen(n);
    std::vector<int> roots;for(int i=0;i<n;++i)if(!seen[i]){
        roots.push_back(i);for(int v=i;!seen[v];v=p[v])seen[v]=1;}
    std::vector<Swap> out;
    while(!roots.empty()){int v=roots.back();roots.pop_back();if(p[v]==v)continue;
        int j=n;
        for(int i=v;;){if(p[i]<i)j=std::min(j,i);i=p[i];if(i==v)break;}
        int i=v;
        while(!(p[j]<=i&&i<j&&p[i]>=j))i=p[i];
        std::swap(p[i],p[j]);out.emplace_back(i,j);roots.push_back(i);roots.push_back(j);
    }
    return out;
}

// source labels are free to permute, and at each position the single forbidden label is given by banned.
template<class T> std::optional<std::vector<int>> avoid_forbidden_positions(const std::vector<T>& source,
                                                                            const std::vector<T>& banned){
    if(source.size()!=banned.size())return {};
    const int n=detail::size(source.size());if(!n)return std::vector<int>{};
    std::vector<int> a(n),b(n),out(n);std::iota(a.begin(),a.end(),0);std::iota(b.begin(),b.end(),0);
    std::stable_sort(a.begin(),a.end(),[&](int i,int j){return banned[i]<banned[j];});
    std::stable_sort(b.begin(),b.end(),[&](int i,int j){return source[i]<source[j];});
    int shift=0,i=0,j=0;
    while(i<n&&j<n){
        if(banned[a[i]]<source[b[j]]){++i;continue;}if(source[b[j]]<banned[a[i]]){++j;continue;}
        int r=i+1,s=j+1;while(r<n&&!(banned[a[i]]<banned[a[r]]))++r;
        while(s<n&&!(source[b[j]]<source[b[s]]))++s;
        if(r-i+s-j>n)return {};
        shift=std::max(shift,r-j);i=r;j=s;
    }
    for(int k=0;k<n;++k)out[a[(k+shift)%n]]=b[k];
    return out;
}
template<class T> std::optional<std::vector<T>> space_equal_labels(const std::vector<T>& a,int gap){
    if(gap<0)throw std::invalid_argument("negative separation");
    const int n=detail::size(a.size());if(gap<=1||!n)return a;
    std::map<T,int> count;for(const auto& x:a)++count[x];
    std::vector<T> keys;std::priority_queue<Swap> ready;int max=0,ties=0;
    for(const auto& [x,k]:count){ready.emplace(k,static_cast<int>(keys.size()));keys.push_back(x);
        if(k>max){max=k;ties=1;}else if(k==max)++ties;}
    if(static_cast<std::int64_t>(max-1)*gap+ties>n)return {};
    struct Wait{std::int64_t time;int rem,id;};std::deque<Wait> wait;std::vector<T> out;out.reserve(n);
    for(int i=0;i<n;++i){while(!wait.empty()&&wait.front().time<=i){auto w=wait.front();wait.pop_front();ready.emplace(w.rem,w.id);}
        if(ready.empty())throw std::logic_error("cooldown schedule invariant");
        auto [rem,id]=ready.top();ready.pop();out.push_back(keys[id]);if(rem>1)wait.push_back({static_cast<std::int64_t>(i)+gap,rem-1,id});}
    return out;
}
struct AdvantageOrder{std::vector<int> source_order;int wins;};
template<class T> AdvantageOrder advantage_permutation(const std::vector<T>& a,const std::vector<T>& targets){
    if(a.size()!=targets.size())throw std::invalid_argument("length mismatch");
    const int n=detail::size(a.size());std::vector<int> x(n),y(n),assign(n);
    std::iota(x.begin(),x.end(),0);std::iota(y.begin(),y.end(),0);
    std::stable_sort(x.begin(),x.end(),[&](int i,int j){return a[i]<a[j];});
    std::stable_sort(y.begin(),y.end(),[&](int i,int j){return targets[i]<targets[j];});
    int l=0,r=n-1;for(int i:x){if(targets[y[l]]<a[i])assign[y[l++]]=i;else assign[y[r--]]=i;}
    return {std::move(assign),l};
}
inline std::vector<int> least_descent_pattern(std::string_view pattern){
    const int n=detail::size(pattern.size())+1;std::vector<int> p(n);std::iota(p.begin(),p.end(),0);
    for(int i=0;i<n-1;){if(pattern[i]=='<'||pattern[i]=='?'){++i;continue;}
        if(pattern[i]!='>')throw std::invalid_argument("pattern must be <, >, or ?");
        int j=i;while(j<n-1&&pattern[j]=='>')++j;std::reverse(p.begin()+i,p.begin()+j+1);i=j;}
    return p;
}
inline std::vector<Swap> bound_permutation_cycle_lengths(const std::vector<int>& p,int cap){
    detail::permutation(p);if(cap<=0)throw std::invalid_argument("positive cap required");
    std::vector<unsigned char> seen(p.size());std::vector<Swap> out;
    for(int i=0;i<static_cast<int>(p.size());++i)if(!seen[i]){
        std::vector<int> cycle;for(int v=i;!seen[v];v=p[v]){seen[v]=1;cycle.push_back(v);}
        for(std::size_t k=static_cast<std::size_t>(cap);k<cycle.size();k+=static_cast<std::size_t>(cap))
            out.emplace_back(cycle[k-1],cycle.back());}
    return out;
}
template<class T> int longest_equal_run_one_swap(const std::vector<T>& a){
    const int n=detail::size(a.size());std::map<T,std::vector<int>> occ;
    for(int i=0;i<n;++i)occ[a[i]].push_back(i);
    int best=0;
    for(const auto& entry:occ){const auto& p=entry.second;const int m=static_cast<int>(p.size());
        for(int r=0,l=0;r<m;++r){while(p[r]-p[l]-(r-l)>1)++l;best=std::max(best,std::min(m,r-l+2));}}
    return best;
}
} // namespace eez::daily::arrangement
