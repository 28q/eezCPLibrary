// https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedPermutationOperations.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedPermutationOperations.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <cstdint>
#include <optional>
#include <array>
#include <cstdlib>
#include <map>
namespace eez::daily::arrangement {

// Target: no element at its own index, not a particular derangement.
inline std::optional<std::vector<Swap>> minimum_deranging_swaps(const std::vector<int>& p){
    detail::permutation(p);const int n=static_cast<int>(p.size());
    std::vector<int> fixed;for(int i=0;i<n;++i)if(p[i]==i)fixed.push_back(i);
    std::vector<Swap> ret;
    if(fixed.size()==1){if(n==1)return {};int i=fixed.front();ret.emplace_back(i,i==0?1:0);return ret;}
    for(std::size_t i=1;i<fixed.size();i+=2)ret.emplace_back(fixed[i-1],fixed[i]);
    if(fixed.size()%2)ret.emplace_back(fixed.back(),fixed.front());
    return ret;
}
namespace detail {
inline std::uint64_t arrangement_pow(std::uint64_t a,int e){
    constexpr std::uint64_t mod=998244353;std::uint64_t b=1;
    for(;e;e/=2,a=a*a%mod)if(e%2)b=b*a%mod;
    return b;
}
} // namespace detail
inline std::uint32_t shortest_swap_sequences(const std::vector<int>& p){
    detail::permutation(p);const int n=static_cast<int>(p.size());constexpr std::uint64_t mod=998244353;
    std::vector<std::uint64_t> fac(n+1,1);for(int i=1;i<=n;++i)fac[i]=fac[i-1]*i%mod;
    std::vector<unsigned char> seen(n);int d=0;std::uint64_t num=1,den=1;
    for(int i=0;i<n;++i)if(!seen[i]){
        int k=0;for(int v=i;!seen[v];v=p[v]){seen[v]=1;++k;}
        if(k<2)continue;
        d+=k-1;num=num*detail::arrangement_pow(k,k-2)%mod;den=den*fac[k-1]%mod;
    }
    return static_cast<std::uint32_t>(fac[d]*num%mod*detail::arrangement_pow(den,static_cast<int>(mod)-2)%mod);
}
template<class T> std::uint32_t one_round_adjacent_matchings(const std::vector<T>& p,const std::vector<T>& q,
                                                              std::uint32_t mod){
    if(!mod)throw std::invalid_argument("positive modulus required");
    if(p.size()!=q.size())return 0;
    const int n=detail::size(p.size());std::uint64_t older=0,prev=1%mod;
    for(int i=0;i<n;++i){
        auto v=p[i]==q[i]?prev:0;
        if(i&&p[i-1]==q[i]&&p[i]==q[i-1])v+=older;
        older=prev;prev=v%mod;
    }
    return static_cast<std::uint32_t>(prev);
}

// edges[t] gives the left index; selected schedule slots, not edge numbers.
inline std::optional<std::vector<int>> route_adjacent_schedule(std::vector<int> p,const std::vector<int>& edges){
    detail::permutation(p);const int n=static_cast<int>(p.size());const int m=detail::size(edges.size());
    std::vector<int> used;for(int t=0;t<m;++t){const int i=edges[t];
        if(i<0||i>=n-1)throw std::invalid_argument("invalid boundary");
        if(p[i]>p[i+1]){std::swap(p[i],p[i+1]);used.push_back(t);}
    }
    if(!std::is_sorted(p.begin(),p.end()))return {};
    return used;
}
inline std::optional<std::vector<int>> single_use_boundary_sort(std::vector<int> p,bool require_all=false){
    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<int> pos(n),ret;std::vector<unsigned char> seen(n);
    for(int i=0;i<n;++i)pos[p[i]]=i;
    for(int x=0;x<n;++x)while(pos[x]>x){const int j=pos[x]-1;
        if(seen[j])return {};
        seen[j]=1;pos[p[j]]=j+1;pos[x]=j;std::swap(p[j],p[j+1]);ret.push_back(j);
    }
    if(require_all&&static_cast<int>(ret.size())!=std::max(n-1,0))return {};
    return ret;
}
using Rotation3=std::array<int,3>; // right rotate values at the ordered triple of positions
inline std::optional<std::vector<Rotation3>> minimum_three_cycles(const std::vector<int>& p){
    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<unsigned char> seen(n);
    std::vector<Rotation3> ret;std::vector<Swap> tails;
    for(int i=0;i<n;++i)if(!seen[i]){
        std::vector<int> c;for(int v=i;!seen[v];v=p[v]){seen[v]=1;c.push_back(v);}
        for(std::size_t j=1;j+1<c.size();j+=2)ret.push_back({i,c[j],c[j+1]});
        if(c.size()%2==0)tails.emplace_back(i,c.back());
    }
    if(tails.size()%2)return {};
    for(std::size_t i=0;i<tails.size();i+=2){auto [a,b]=tails[i];auto [c,d]=tails[i+1];
        ret.push_back({a,b,c});ret.push_back({a,d,c});}
    return ret;
}
struct RotatedSwaps{int left_shift;std::uint64_t swaps;};
inline RotatedSwaps choose_cut_for_adjacent_swaps(const std::vector<int>& p){
    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<int> bit(n+1);
    std::int64_t inv=0;for(int i=n-1;i>=0;--i){
        for(int j=p[i];j>0;j-=j&-j)inv+=bit[j];
        for(int j=p[i]+1;j<=n;j+=j&-j)++bit[j];
    }
    RotatedSwaps best{0,static_cast<std::uint64_t>(inv)};
    for(int i=0;i+1<n;++i){inv+=(n-1)-2*p[i];
        if(static_cast<std::uint64_t>(inv)<best.swaps)best={i+1,static_cast<std::uint64_t>(inv)};
    }
    return best;
}

// Reorder pairs of rows together; new a[i] must equal new b[N-1-i] (not arbitrary swaps between rows).
inline std::optional<std::vector<int>> mirrored_pair_order(const std::vector<int>& a,const std::vector<int>& b) {
    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())return {};
    int n=static_cast<int>(a.size()),left=0,mid=-1;std::vector<int> where(n),out(n);
    for(int i=0;i<n;++i)where[a[i]]=i;
    for(int i=0;i<n;++i){
        int j=where[b[i]];if(b[j]!=a[i])return {};
        if(i==j){if(mid!=-1)return {};mid=i;}else if(i<j){out[left]=i;out[n-1-left]=j;++left;}
    }
    if((mid>=0)!=(n%2!=0))return {};
    if(mid>=0)out[n/2]=mid;
    return out;
}
inline std::optional<std::vector<Swap>> distant_swap_sort(std::vector<int> p,int gap){
    detail::permutation(p);if(gap<0)throw std::invalid_argument("negative gap");
    const int n=static_cast<int>(p.size());std::vector<int> at(n);for(int i=0;i<n;++i)at[p[i]]=i;
    std::vector<Swap> out;
    auto end=[&](int i){return i>=gap?0:n-1-i>=gap?n-1:-1;};
    for(int i=0;i<n;++i)if(p[i]!=i){
        int j=at[i],x=end(i),y=end(j);if(x<0||y<0)return {};
        std::array<int,4> path={i,j,0,0};int k=2;
        if(std::abs(i-j)<gap){
            if(x==y){path={i,x,j,0};k=3;}else{path={i,x,y,j};k=4;}
        }
        for(int t=0;t+1<k;++t)out.emplace_back(path[t],path[t+1]);
        for(int t=k-3;t>=0;--t)out.emplace_back(path[t],path[t+1]);
        at[p[i]]=j;at[i]=i;std::swap(p[i],p[j]);
    }
    return out;
}
struct OrientedBlocks{std::vector<int> source_order;std::vector<bool> reversed;int flips=0;};
template<class T> std::optional<OrientedBlocks> reorder_and_reverse_blocks(
    const std::vector<std::vector<T>>& a,const std::vector<std::vector<T>>& b){
    if(a.size()!=b.size())return {};
    const int n=detail::size(a.size());
    std::map<std::vector<T>,std::vector<int>> pool;for(int i=0;i<n;++i)pool[a[i]].push_back(i);
    OrientedBlocks out{std::vector<int>(n,-1),std::vector<bool>(n),0};
    auto take=[&](const std::vector<T>& key){auto it=pool.find(key);if(it==pool.end()||it->second.empty())return -1;
        int i=it->second.back();it->second.pop_back();return i;};
    for(int i=0;i<n;++i)out.source_order[i]=take(b[i]);
    for(int i=0;i<n;++i)if(out.source_order[i]<0){
        std::vector<T> key(b[i].rbegin(),b[i].rend());int v=take(key);if(v<0)return {};
        out.source_order[i]=v;out.reversed[i]=true;++out.flips;
    }
    return out;
}
} // namespace eez::daily::arrangement
