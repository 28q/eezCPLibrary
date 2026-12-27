// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrbitCounting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrbitCounting.hpp
#pragma once
#include "PermutationAdvancedProcessQueries.hpp"
#include "../convolution/ntt998.hpp"
#include <functional>

namespace eez::daily::arrangement {
// Swap adjacent values if their sum is divisible by k. Count all reachable
// distinct arrays, including duplicate-valued arrays as one outcome.
inline std::uint32_t count_divisible_sum_neighbor_swap_results(const std::vector<int>& a,int k){
    using namespace weighted_count_detail;
    if(k<=0)throw std::invalid_argument("positive swap modulus");
    int n=detail::size(a.size());if(n>=int(prime))throw std::length_error("divisible swap count modulus");
    Binomial bin(n);M ans=1;
    auto residue=[&](int x){int r=x%k;return r<0?r+k:r;};
    auto group=[&](int x){int r=residue(x);return std::min(r,k-r);};
    for(int l=0;l<n;){
        int r=l+1,g=group(a[l]);while(r<n&&group(a[r])==g)++r;
        if(g==0||g==k-g){
            std::map<int,int> freq;for(int i=l;i<r;++i)++freq[a[i]];
            M ways=bin.fac[r-l];for(auto [x,c]:freq){(void)x;ways=mul(ways,bin.ifac[c]);}ans=mul(ans,ways);
        }else{int c=0;for(int i=l;i<r;++i)c+=residue(a[i])==g;ans=mul(ans,bin.choose(r-l,c));}
        l=r;
    }
    return ans;
}

// Sum the K-th power of the order of every permutation of N items, N<=50.
inline std::uint32_t sum_permutation_order_powers(int n,std::uint64_t exponent){
    using namespace weighted_count_detail;
    if(n<0||n>50)throw std::invalid_argument("cycle-partition enumeration N<=50");
    Binomial bin(n);std::vector<M> inv(n+1,1);for(int i=2;i<=n;++i)inv[i]=sub(0,mul(prime/i,inv[prime%i]));
    M ans=0;auto dfs=[&](auto&& self,int remaining,int min_len,int repeats,U order,M ways)->void{
        if(!remaining){ans=add(ans,mul(ways,power(M(order%prime),exponent)));return;}
        for(int len=min_len;len<=remaining;++len){
            int next=len==min_len?repeats+1:1;
            self(self,remaining-len,len,next,std::lcm(order,U(len)),mul(ways,mul(inv[len],inv[next])));
        }
    };
    dfs(dfs,n,1,0,1,bin.fac[n]);return ans;
}

// Count distinct outcomes after any even number of swaps on the given edges
// that is at least 2*N^2, with at least one edge. No huge integer input needed.
inline std::uint32_t count_saturated_even_edge_swap_orbit(const std::vector<int>& a,const std::vector<Swap>& edges){
    using namespace weighted_count_detail;
    int n=detail::size(a.size());if(n>=int(prime))throw std::length_error("even swap orbit modulus");
    std::vector<int> parent(n,-1);auto root=[&](int x){int r=x;while(parent[r]>=0)r=parent[r];while(x!=r){int y=parent[x];parent[x]=r;x=y;}return r;};
    for(auto [i,j]:edges){
        if(i<0||i>=n||j<0||j>=n||i==j)throw std::invalid_argument("swap graph edge");
        int x=root(i),y=root(j);if(x!=y){if(parent[x]>parent[y])std::swap(x,y);parent[x]+=parent[y];parent[y]=x;}
    }
    if(edges.empty())return 0;
    Binomial bin(n);std::map<Swap,int> frequency;bool duplicate=false;M ans=1;
    for(int i=0;i<n;++i){int r=root(i);if(++frequency[{r,a[i]}]>=2)duplicate=true;}
    for(int i=0;i<n;++i)if(parent[i]<0)ans=mul(ans,bin.fac[-parent[i]]);
    for(auto [key,c]:frequency){(void)key;ans=mul(ans,bin.ifac[c]);}
    return duplicate?ans:mul(ans,(prime+1)/2);
}

namespace orbit_poly_detail {
using F=ntt998::mint;using Poly=std::vector<F>;using Matrix=std::array<Poly,4>;
inline Poly plus(Poly a,const Poly& b){a.resize(std::max(a.size(),b.size()));for(std::size_t i=0;i<b.size();++i)a[i]+=b[i];return a;}
inline Matrix multiply(const Matrix& a,const Matrix& b){
    Matrix c;for(int i=0;i<2;++i)for(int j=0;j<2;++j)c[2*i+j]=plus(ntt998::convolution(a[2*i],b[j]),ntt998::convolution(a[2*i+1],b[2+j]));return c;
}
inline Poly run_polynomial(int len){
    if(!len)return {1};
    // A run of consecutive selected edges has two orientations.
    Matrix transform{Poly{1},Poly{0,2},Poly{1},Poly{0,1}},power{Poly{1},Poly{},Poly{},Poly{1}};
    for(;len;len>>=1){if(len&1)power=multiply(power,transform);if(len>1)transform=multiply(transform,transform);}
    return plus(power[0],power[1]);
}
inline Poly pow_poly(Poly base,int exp){
    Poly ans{1};for(;exp;exp>>=1){if(exp&1)ans=ntt998::convolution(ans,base);if(exp>1)base=ntt998::convolution(base,base);}return ans;
}
} // namespace orbit_poly_detail

// Distribution: number of adjacent pairs whose absolute value difference is d,
// over all permutations of N labels (mod 998244353).
inline std::vector<std::uint32_t> count_neighbor_difference_histogram(int n,int d,int limit=250000){
    using namespace orbit_poly_detail;
    if(n<1||d<=0||n>limit||n>1000000)throw std::invalid_argument("neighbor histogram N/d");
    int paths=std::min(n,d),len=n/paths,extra=n%paths;
    Poly result=ntt998::convolution(pow_poly(run_polynomial(len-1),paths-extra),pow_poly(run_polynomial(len),extra));
    int m=int(result.size())-1;
    weighted_count_detail::Binomial bin(n);Poly mom(m+1),sign(m+1);
    for(int j=0;j<=m;++j){mom[m-j]=result[j]*F(bin.fac[n-j])*F(bin.fac[j]);sign[j]=F(bin.ifac[j]);if(j&1)sign[j]=-sign[j];}
    Poly inv=ntt998::convolution(mom,sign);std::vector<std::uint32_t> out(n);
    for(int k=0;k<=m;++k)out[k]=(inv[m-k]*F(bin.ifac[k])).val();
    return out;
}

// For labels 0,1,2 and N<=30, count distinct outcomes within K adjacent swaps.
inline std::uint64_t count_three_label_adjacent_swap_ball(const std::vector<int>& a,int budget){
    int n=detail::size(a.size());if(n>30||budget<0)throw std::invalid_argument("three-label adjacent budget N<=30");
    int max_cost=std::min(budget,n*(n-1)/2);using U=std::uint64_t;
    std::array<std::vector<int>,3> positions;std::vector<std::array<int,3>> before(n);
    std::array<int,3> count{};
    for(int i=0;i<n;++i){int x=a[i];if(x<0||x>=3)throw std::invalid_argument("three-label value");before[i]=count;++count[x];positions[x].push_back(i);}
    std::size_t columns=std::size_t(max_cost)+1;
    auto id=[&](std::array<int,3> used,int cost){return ((std::size_t(used[0])*(count[1]+1)+used[1])*(count[2]+1)+used[2])*columns+cost;};
    std::vector<U> dp(std::size_t(count[0]+1)*(count[1]+1)*(count[2]+1)*columns);dp[0]=1;
    for(int i=0;i<=count[0];++i)for(int j=0;j<=count[1];++j)for(int k=0;k<=count[2];++k){
        std::array<int,3> used{i,j,k};
        for(int c=0;c<3;++c)if(used[c]<count[c]){
            int x=positions[c][used[c]],extra=x;
            for(int t=0;t<3;++t)extra-=std::min(used[t],before[x][t]);
            auto next=used;++next[c];
            for(int cost=extra;cost<=max_cost;++cost)dp[id(next,cost)]+=dp[id(used,cost-extra)];
        }
    }
    U ans=0;for(int c=0;c<=max_cost;++c)ans+=dp[id(count,c)];return ans;
}

// For labels 0,1,2, count distinct results within K arbitrary transpositions.
inline std::uint32_t count_three_label_arbitrary_swap_ball(const std::vector<int>& a,int budget){
    using namespace weighted_count_detail;
    int n=detail::size(a.size());if(n>=int(prime)||budget<0||budget>100)throw std::invalid_argument("three-label arbitrary swap budget 0..100");
    std::array<int,3> c{};for(int x:a){if(x<0||x>=3)throw std::invalid_argument("three-label value");++c[x];}
    Binomial bin(n);M ans=0;
    for(int x=0;x<=std::min({budget,c[0],c[1]});++x)
    for(int y=0;y<=std::min({budget-x,c[0]-x,c[2]});++y)
    for(int z=0;z<=std::min({budget-x-y,c[1]-x,c[2]-y});++z)
    for(int t=0;t<=std::min({(budget-x-y-z)/2,c[0]-x-y,c[1]-x-z,c[2]-y-z});++t){
        M common=mul(mul(bin.fac[c[0]],bin.fac[c[1]]),bin.fac[c[2]]);
        common=mul(common,mul(mul(bin.ifac[c[0]-x-y-t],bin.ifac[c[1]-x-z-t]),bin.ifac[c[2]-y-z-t]));
        M v=mul(common,mul(mul(bin.ifac[x],bin.ifac[y]),bin.ifac[z]));v=mul(v,mul(mul(bin.ifac[x+t],bin.ifac[y+t]),bin.ifac[z+t]));
        ans=add(ans,t?add(v,v):v);
    }
    return ans;
}

// Each tree edge can be used for at most one transposition. Count distinct outcomes.
inline std::uint32_t count_single_use_tree_edge_swaps(int n,const std::vector<Swap>& edges,int limit=3000){
    using namespace weighted_count_detail;
    if(n<0||n>limit||int(edges.size())!=std::max(0,n-1))throw std::invalid_argument("single-use tree shape/size");
    if(!n)return 1;
    std::vector<std::vector<int>> graph(n);for(auto [u,v]:edges){if(u<0||u>=n||v<0||v>=n||u==v)throw std::invalid_argument("tree edge");graph[u].push_back(v);graph[v].push_back(u);}
    std::vector<int> parent(n,-2),order{0};parent[0]=-1;
    for(std::size_t i=0;i<order.size();++i)for(int x:graph[order[i]])if(x!=parent[order[i]]){if(parent[x]!=-2)throw std::invalid_argument("tree cycle");parent[x]=order[i];order.push_back(x);}
    if(int(order.size())!=n)throw std::invalid_argument("tree disconnected");
    Binomial bin(n);std::vector<std::array<M,2>> f(n);
    for(int k=n-1;k>=0;--k){
        int v=order[k];std::vector<M> g{1};for(int x:graph[v])if(parent[x]==v){
            g.push_back(0);for(int i=int(g.size())-1;i>=0;--i)g[i]=add(mul(g[i],f[x][0]),i?mul(g[i-1],f[x][1]):0);
        }
        for(int i=0;i<int(g.size());++i){f[v][0]=add(f[v][0],mul(g[i],bin.fac[i]));f[v][1]=add(f[v][1],mul(g[i],bin.fac[i+1]));}
    }
    return f[0][0];
}
} // namespace eez::daily::arrangement
