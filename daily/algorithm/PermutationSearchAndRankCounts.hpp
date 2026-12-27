// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationSearchAndRankCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationSearchAndRankCounts.hpp
#pragma once
#include "PermutationOrderExpectation.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <map>
#include <array>
namespace eez::daily::arrangement {
// Swap every unordered pair in the identity separately; count successful
// ordinary binary-search targets after that swap, grouped by success count.
inline std::vector<std::uint64_t> binary_search_hit_counts_after_one_swap(int n){
    if(n<0||n>10000000)throw std::invalid_argument("binary search histogram output size");
    using U=std::uint64_t;using Hist=std::map<int,U>;
    struct Stats {Hist left,right;};
    std::map<int,Stats> memo;
    auto get=[&](auto&& self,int s)->const Stats&{
        auto it=memo.find(s);if(it!=memo.end())return it->second;
        Stats q;
        if(s){int l=(s-1)/2,r=s-1-l;auto& a=self(self,l);auto& b=self(self,r);
            for(auto [k,v]:a.left)q.left[k]+=v;
            for(auto [k,v]:b.left)q.left[k]+=v;
            for(auto [k,v]:a.right)q.right[k]+=v;
            for(auto [k,v]:b.right)q.right[k]+=v;
            ++q.left[l];++q.right[r];
        }
        return memo.emplace(s,std::move(q)).first->second;
    };
    get(get,n);
    std::map<int,U,std::greater<int>> count;count[n]=1;
    std::vector<std::int64_t> diff(n+2);std::vector<U> misses(n+1),out(n+1);
    for(auto [s,mult]:count)if(s){
        int l=(s-1)/2,r=s-1-l;
        if(l){count[l]+=mult;diff[1]+=std::int64_t(mult);diff[l+1]-=std::int64_t(mult);}
        if(r){count[r]+=mult;diff[1]+=std::int64_t(mult);diff[r+1]-=std::int64_t(mult);}
        for(auto [x,a]:memo[l].right)for(auto [y,b]:memo[r].left)misses[x+y+2]+=mult*a*b;
    }
    std::int64_t now=0;for(int i=0;i<=n;++i){now+=diff[i];out[n-i]=misses[i]+U(now);}
    return out;
}
// For each (k,l,r), l<= #prefixes needing <=k bubble sweeps <=r.
inline std::uint32_t count_prefix_bubble_round_constraints(int n,const std::vector<std::array<int,3>>& constraints){
    using namespace counting_detail;constexpr M p=998244353;
    if(n<0||n>3000000||constraints.size()>3000)throw std::invalid_argument("bubble constraint size");
    std::map<int,int> upper{{n,n}},failure;
    for(auto [k,l,r]:constraints){
        if(k<0||k>=n||l<0||l>r||r>n)return 0;
        if(l){auto [it,newkey]=upper.try_emplace(l,k+1);if(!newkey)it->second=std::min(it->second,k+1);}
        if(r<n){auto [it,newkey]=failure.try_emplace(r+1,k+1);if(!newkey)it->second=std::max(it->second,k+1);}
    }
    if(!n)return 1;
    std::vector<std::pair<int,int>> segments(upper.begin(),upper.end());
    for(int i=int(segments.size())-2;i>=0;--i)segments[i].second=std::min(segments[i].second,segments[i+1].second);
    std::vector<int> times,caps;int high=0;
    for(auto [t,cap]:failure)if(cap>high){times.push_back(t);caps.push_back(cap);high=cap;}
    expectation_detail::PrimeBinomial comb(n,p);
    auto products=[&](const std::vector<int>& queries,int limit){
        std::vector<M> res;res.reserve(queries.size());int i=1,seg=0;M value=1;
        for(int t:queries){
            while(i<=t){auto [end,c]=segments[seg];int r=std::min(t,end),cap=std::min(c,limit),s=std::min(r,cap);
                if(i<=s)value=mul(value,mul(comb.fac[s],comb.ifac[i-1],p),p);
                int l=std::max(i,cap+1);if(l<=r)value=mul(value,wide_pow(cap,unsigned(r-l+1),p),p);
                i=r+1;if(r==end)++seg;
            }
            res.push_back(value);
        }
        return res;
    };
    std::vector<M> bad(times.size());std::vector<int> prefix;
    for(int j=0;j<int(times.size());++j){
        prefix.push_back(times[j]);auto f=products(prefix,caps[j]);M remain=1;
        for(int i=0;i<j;++i)remain=sub(remain,mul(bad[i],wide_pow(f[i],p-2,p),p),p);
        bad[j]=mul(remain,f[j],p);
    }
    prefix.push_back(n);auto f=products(prefix,n);M remain=1;
    for(int i=0;i<int(times.size());++i)remain=sub(remain,mul(bad[i],wide_pow(f[i],p-2,p),p),p);
    return mul(remain,f.back(),p);
}
namespace permutation_rank_detail {
inline std::vector<int> digits(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());eez::daily::FenwickTree<int> bit(std::vector<int>(n,1));std::vector<int> d(n);
    for(int i=0;i<n;++i){d[i]=bit.prefix_sum(p[i]);bit.add(p[i],-1);}return d;
}
inline std::vector<int> from_digits(const std::vector<int>& d){
    int n=detail::size(d.size());eez::daily::FenwickTree<int> bit(std::vector<int>(n,1));std::vector<int> p(n);
    for(int i=0;i<n;++i){if(d[i]<0||d[i]>=n-i)throw std::invalid_argument("factoradic digit");p[i]=int(bit.lower_bound(d[i]+1));bit.add(p[i],-1);}return p;
}
}
inline std::vector<int> add_lexicographic_permutation_ranks(const std::vector<int>& a,const std::vector<int>& b){
    if(a.size()!=b.size())throw std::invalid_argument("rank addition sizes");
    auto d=permutation_rank_detail::digits(a),e=permutation_rank_detail::digits(b);int n=int(d.size()),carry=0;
    for(int i=n-1;i>=0;--i){int x=d[i]+e[i]+carry;d[i]=x%(n-i);carry=x/(n-i);}
    return permutation_rank_detail::from_digits(d);
}
inline std::uint32_t sum_inversions_of_lexicographic_prefix(const std::vector<int>& p){
    using namespace counting_detail;constexpr M mod=1000000007;auto d=permutation_rank_detail::digits(p);int n=int(p.size());
    auto f=factorials(n,mod);M pref=0,ans=0,inv2=(mod+1)/2,inv4=mul(inv2,inv2,mod);
    for(int i=0;i<n;++i){M x=M(d[i]);int m=n-1-i;M common=add(mul(x,pref,mod),mul(U(x)*(x?x-1:0),inv2,mod),mod);
        M sumrest=mul(mul(U(m)*U(m?m-1:0),inv4,mod),f[m],mod);
        ans=add(ans,add(mul(f[m],common,mod),mul(x,sumrest,mod),mod),mod);
        pref=add(pref,x,mod);
    }
    return add(ans,pref,mod);
}
// Histogram for paired completions of partial permutations (-1 unknown),
// indexed by their minimum unrestricted transposition distance.
inline std::vector<std::uint32_t> count_partial_permutation_pairs_by_swap_distance(
        const std::vector<int>& a,const std::vector<int>& b){
    using namespace counting_detail;constexpr M p=998244353;
    int n=detail::size(a.size());if(b.size()!=a.size()||n>400)throw std::invalid_argument("partial pairs size");
    std::vector<int> pa(n,-1),pb(n,-1),next(n,-1),prev(n,-1);int bothfree=0;
    for(int i=0;i<n;++i){
        if(a[i]!=-1){if(a[i]<0||a[i]>=n||pa[a[i]]!=-1)throw std::invalid_argument("partial permutation A");pa[a[i]]=i;}
        if(b[i]!=-1){if(b[i]<0||b[i]>=n||pb[b[i]]!=-1)throw std::invalid_argument("partial permutation B");pb[b[i]]=i;}
    }
    for(int v=0;v<n;++v)if(pa[v]>=0&&pb[v]>=0){next[pa[v]]=pb[v];prev[pb[v]]=pa[v];}
    else if(pa[v]<0&&pb[v]<0)++bothfree;
    int m=0,A=0,B=0,C=0,closed=0;std::vector<char> seen(n);
    for(int i=0;i<n;++i)if(prev[i]<0){int u=i;while(next[u]>=0){seen[u]=1;u=next[u];}seen[u]=1;
        bool x=a[u]>=0,y=b[i]>=0;A+=x;B+=y;C+=x&&y;++m;
    }
    for(int i=0;i<n;++i)if(!seen[i]){++closed;for(int u=i;!seen[u];u=next[u])seen[u]=1;}
    expectation_detail::PrimeBinomial c(n,p);
    auto rising=[&](int s,int shift){std::vector<std::vector<M>> out(s+1);out[0]={1};
        for(int i=1;i<=s;++i){out[i].assign(i+1,0);M k=c.signed_residue(i-1+shift);
            for(int j=0;j<i;++j){out[i][j]=add(out[i][j],mul(out[i-1][j],k,p),p);out[i][j+1]=add(out[i][j+1],out[i-1][j],p);}
        }return out;
    };
    auto rise=rising(m,0),shift=rising(C,-1);std::vector<M> poly(m+1);
    for(int k=0;k<=std::min(A,B);++k){std::vector<M> w(k+1);
        for(int t=0;t<=std::min(C,k);++t){
            M coef=mul(c.choose(C,t),mul(c.choose(A-t,k-t),mul(c.choose(B-t,k-t),c.fac[k-t],p),p),p);
            for(int j=0;j<=t;++j)w[j]=add(w[j],mul(coef,shift[t][j],p),p);
        }
        for(int i=0;i<=k;++i)for(int j=0;j<=m-k;++j){M z=mul(w[i],rise[m-k][j],p);poly[i+j]=k%2?sub(poly[i+j],z,p):add(poly[i+j],z,p);}
    }
    std::vector<M> out(n);for(int j=0;j<=m;++j)if(closed+j>0)out[n-closed-j]=mul(poly[j],c.fac[bothfree],p);
    return out;
}
// Full profile of exact counts of locations with |p_i-i|=1.
inline std::vector<std::uint32_t> count_unit_displacement_permutations(int n){
    using namespace counting_detail;constexpr M p=1000000007;
    if(n<0||n>4000)throw std::invalid_argument("unit displacement count size");
    expectation_detail::PrimeBinomial c(n,p);std::vector<M> rook(n+1),ans(n+1);
    for(int i=0;i<=n/2;++i)for(int j=0;j<=n/2;++j)rook[i+j]=add(rook[i+j],mul(c.choose(n-i,i),c.choose(n-j,j),p),p);
    for(int k=0;k<=n;++k)for(int j=k;j<=n;++j){M z=mul(c.choose(j,k),mul(rook[j],c.fac[n-j],p),p);ans[k]=(j-k)%2?sub(ans[k],z,p):add(ans[k],z,p);}
    return ans;
}
}
