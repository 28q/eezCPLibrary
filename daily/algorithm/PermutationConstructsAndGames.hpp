// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructsAndGames.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructsAndGames.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
namespace eez::daily::arrangement {
// For every value u<v, edge(u,v)=1 iff u precedes v.
inline std::optional<std::vector<int>> permutation_from_complete_pair_order(const std::vector<std::vector<char>>& edge){
    int n=detail::size(edge.size());for(auto& r:edge)if(int(r.size())!=n)throw std::invalid_argument("pair-order square matrix");
    std::vector<int> rank(n),p(n,-1);
    for(int i=0;i<n;++i){
        if(edge[i][i])return std::nullopt;
        for(int j=i+1;j<n;++j){
            if((edge[i][j]!=0&&edge[i][j]!=1)||edge[i][j]!=edge[j][i])return std::nullopt;
            ++rank[edge[i][j]?j:i];
        }
    }
    for(int i=0;i<n;++i){if(p[rank[i]]!=-1)return std::nullopt;p[rank[i]]=i;}
    return p;
}
enum class UnlockSortGameOutcome {ascending,descending,draw};
inline UnlockSortGameOutcome ascending_descending_unlock_game(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size()),x=0,y=0,c=0;
    for(int i=0;i<n;++i){bool a=p[i]!=i,b=p[i]!=n-1-i;if(a&&b)++c;else if(a)++x;else if(b)++y;}
    if(x+c==0)return UnlockSortGameOutcome::ascending;
    if(y+c==0)return UnlockSortGameOutcome::descending;
    if(x+c<=y)return UnlockSortGameOutcome::ascending;
    if(y+c<x)return UnlockSortGameOutcome::descending;
    return UnlockSortGameOutcome::draw;
}
// i<j: odd sum copies left to right; even sum copies right to left.
inline std::vector<Swap> parity_pair_copy_sort_plan(std::vector<int> a){
    int n=detail::size(a.size());if(n<2||std::is_sorted(a.begin(),a.end()))return {};
    std::vector<Swap> out;auto apply=[&](int i,int j){if((a[i]&1)!=(a[j]&1))a[j]=a[i];else a[i]=a[j];out.emplace_back(i,j);};
    apply(0,n-1);
    for(int i=1;i+1<n;++i)if(a[i]!=a[0]){if((a[i]&1)==(a[0]&1))apply(i,n-1);else apply(0,i);}
    return out;
}
inline std::vector<int> permutation_with_few_coprime_triples(int n){
    if(n<1||n>200000)throw std::invalid_argument("coprime triple construction size");
    std::vector<int> spf(n+1),evens,single{1},out;std::vector<std::vector<int>> groups(n+1);
    for(int i=2;i<=n;++i)if(!spf[i])for(int j=i;j<=n;j+=i)if(!spf[j])spf[j]=i;
    for(int i=2;i<=n;++i)if(!(i&1))evens.push_back(i);else groups[spf[i]].push_back(i);
    for(int i=3;i<=n;i+=2)if(groups[i].size()==1)single.push_back(groups[i][0]);
    std::size_t j=0;for(int x:single){out.push_back(x);for(int t=0;t<2&&j<evens.size();++t)out.push_back(evens[j++]);}
    out.insert(out.end(),evens.begin()+std::ptrdiff_t(j),evens.end());
    for(auto& g:groups)if(g.size()>=2)out.insert(out.end(),g.begin(),g.end());
    for(int& x:out)--x;
    return out;
}
inline std::optional<std::vector<int>> lex_max_stack_sortable_completion(int n,const std::vector<int>& prefix){
    if(n<0||n>100000000||prefix.size()>std::size_t(n))throw std::invalid_argument("stack completion size");
    std::set<int> free;for(int i=0;i<n;++i)free.insert(free.end(),i);
    std::vector<int> p=prefix,stack;int need=0;
    auto push=[&](int x){if(!stack.empty()&&stack.back()<x)return false;stack.push_back(x);while(!stack.empty()&&stack.back()==need){stack.pop_back();++need;}return true;};
    for(int x:prefix){if(!free.erase(x)||!push(x))return std::nullopt;}
    while(!free.empty()){
        auto it=stack.empty()?free.end():free.lower_bound(stack.back());
        if(it==free.begin())return std::nullopt;
        int x=*--it;free.erase(it);p.push_back(x);if(!push(x))return std::nullopt;
    }
    if(need!=n)return std::nullopt;
    return p;
}
inline std::optional<std::vector<int>> permutation_cycles_of_two_lengths(int n,int a,int b){
    if(n<0||n>100000000||a<=0||b<=0)throw std::invalid_argument("cycle lengths");
    int ca=-1,cb=0;for(int i=0;i<=n/a;++i)if((n-i*a)%b==0){ca=i;cb=(n-i*a)/b;break;}
    if(ca<0)return std::nullopt;
    std::vector<int> p(n);int k=0;
    for(auto [cnt,len]:{std::pair(ca,a),std::pair(cb,b)})while(cnt--){
        for(int j=0;j<len;++j)p[k+j]=k+(j+1)%len;
        k+=len;
    }
    return p;
}
struct AlternatingAndOrPlan {int value{};std::vector<int> permutation;}; // values 1..N
inline AlternatingAndOrPlan maximize_alternating_and_or_fold(int n){
    if(n<1||n>100000000)throw std::invalid_argument("AND/OR permutation size");
    auto eval=[](const std::vector<int>& p){int x=0;for(int i=0;i<int(p.size());++i){if(i&1)x|=p[i];else x&=p[i];}return x;};
    std::vector<int> p(n);std::iota(p.begin(),p.end(),1);std::vector<int> tail;
    if(n<=4){AlternatingAndOrPlan best;do{int x=eval(p);if(best.permutation.empty()||x>best.value)best={x,p};}while(std::next_permutation(p.begin(),p.end()));return best;}
    int hi=int(std::bit_floor(unsigned(n)));
    if(n&1)tail={3,1,n-1,n};
    else if(n==hi)tail={3,1,n-2,n-1,n};
    else tail={hi+1,hi,hi-1};
    p.clear();for(int i=1;i<=n;++i)if(std::find(tail.begin(),tail.end(),i)==tail.end())p.push_back(i);
    p.insert(p.end(),tail.begin(),tail.end());return {eval(p),p};
}
// result[len-1] = # windows of length len, with ratio^offset-scaled values strictly increasing.
inline std::vector<std::uint64_t> geometric_increasing_window_counts(const std::vector<int>& a,int ratio=2){
    int n=detail::size(a.size());if(ratio<=0)throw std::invalid_argument("positive geometric ratio");
    std::vector<std::uint64_t> freq(n+1),out(n);int len=0;
    for(int i=0;i<n;++i){if(i&&std::int64_t(a[i-1])>=std::int64_t(a[i])*ratio){++freq[len];len=0;}++len;}
    if(len)++freq[len];
    std::uint64_t segments=0,sum=0;for(int k=n;k>0;--k){segments+=freq[k];sum+=segments;out[k-1]=sum;}
    return out;
}
// All xor steps belong to input set; maximum full power-of-two value domain.
inline std::vector<unsigned> longest_allowed_xor_gray_permutation(const std::vector<unsigned>& allowed,int max_bits=20){
    if(max_bits<0||max_bits>24)throw std::invalid_argument("XOR output bit cap");
    std::vector<std::vector<unsigned>> bucket(33);for(unsigned x:allowed)if(x)bucket[std::bit_width(x)].push_back(x);
    std::array<unsigned,32> basis{};std::vector<unsigned> orig,best;
    for(int k=1;k<=32;++k){
        for(unsigned v:bucket[k]){unsigned x=v;
            while(x){int bit=int(std::bit_width(x))-1;if(!basis[bit]){basis[bit]=x;orig.push_back(v);break;}x^=basis[bit];}
        }
        if(int(orig.size())==k){if(k>max_bits)throw std::length_error("XOR permutation output cap");best=orig;}
    }
    std::vector<unsigned> p(std::size_t(1)<<best.size());for(unsigned i=1;i<p.size();++i)p[i]=p[i-1]^best[std::countr_zero(i)];
    return p;
}
// Sort both strict sides of a chosen pivot, leaving pivot itself fixed.
inline std::vector<int> minimum_excluded_pivot_sort_plan(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());if(std::is_sorted(p.begin(),p.end()))return {};
    if(n<3)throw std::invalid_argument("excluded-pivot sort requires N>=3");
    int mx=-1;for(int i=0;i<n;++i){if(p[i]==i&&mx==i-1)return {i};mx=std::max(mx,p[i]);}
    if(p[0]!=n-1)return {0,n-1};
    if(p[n-1]!=0)return {n-1,0};
    return {0,n-1,0};
}

// L x R -> R x L in both arrays on every single turn.
inline std::optional<std::vector<Swap>> synchronous_pivot_block_swap_sort(
        const std::vector<int>& a,const std::vector<int>& b){
    detail::permutation(a);detail::permutation(b);
    if(a.empty()||b.empty())throw std::invalid_argument("nonempty pivot sequences");
    auto sort_one=[](const auto& p){
        int n=int(p.size());std::vector<int> ring{n},pos(n+1),plan;ring.insert(ring.end(),p.begin(),p.end());
        for(int j=0;j<=n;++j)pos[ring[j]]=j;
        auto swap_sentinel=[&](int j){
            int i=pos[n];plan.push_back((j-i+n+1)%(n+1)-1);
            std::swap(ring[i],ring[j]);pos[ring[i]]=i;pos[n]=j;
        };
        for(int s=1;s<=n;++s)if(ring[s]!=s-1){
            swap_sentinel(s);
            while(pos[n]!=0)swap_sentinel(pos[pos[n]-1]);
        }
        return plan;
    };
    int n=int(a.size()),m=int(b.size());auto x=sort_one(a),y=sort_one(b);
    if(x.size()%2!=y.size()%2){
        if(n%2)x.insert(x.end(),n,0);
        else if(m%2)y.insert(y.end(),m,0);
        else return std::nullopt;
    }
    while(x.size()<y.size()){x.push_back(0);x.push_back(n-1);}
    while(y.size()<x.size()){y.push_back(0);y.push_back(m-1);}
    std::vector<Swap> out;out.reserve(x.size());for(std::size_t j=0;j<x.size();++j)out.emplace_back(x[j],y[j]);
    return out;
}
}
