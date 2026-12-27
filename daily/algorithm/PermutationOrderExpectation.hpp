// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderExpectation.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderExpectation.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include <string>
namespace eez::daily::arrangement {
namespace expectation_detail {
using namespace counting_detail;
struct PrimeBinomial {
    M mod; std::vector<M> fac,ifac,inv;
    PrimeBinomial(int n,M p):mod(p),fac(n+1,1),ifac(n+1,1),inv(n+1) {
        if (n>=int(p)) throw std::invalid_argument("factorial field pole");
        if(n)inv[1]=1;
        for(int i=2;i<=n;++i)inv[i]=M(p-mul(p/i,inv[p%i],p));
        for(int i=1;i<=n;++i){fac[i]=mul(fac[i-1],i,p);ifac[i]=mul(ifac[i-1],inv[i],p);}
    }
    M choose(int n,int k)const{return k<0||k>n?0:mul(fac[n],mul(ifac[k],ifac[n-k],mod),mod);}
    M signed_residue(std::int64_t x)const{return M((x%mod+mod)%mod);}
};
}
// At fixed index k, sum minimum signed inversions over all permutations,
// separately for each absolute value at k. Labels of absolute values are 1..N.
inline std::vector<std::uint32_t> sum_min_signed_inversions_by_fixed_label(int n,int k) {
    using namespace counting_detail; constexpr M p=998244353;
    if(n<=0||n>=int(p)||n>3000000||k<0||k>=n)throw std::invalid_argument("signed permutation size/index");
    expectation_detail::PrimeBinomial c(n,p);
    std::vector<M> h(n+1),a(n+1),b(n+1),ans(n);
    M E=0,S=0;
    const int L=k,R=n-1-k;const M delta=c.signed_residue(L-R);
    for(int m=0;m<n;++m){
        h[m+1]=mul(sub(M(m),E,p),(p+1)/2,p);
        if(m+1==n)break;
        M probden=mul(c.ifac[n-1],mul(c.fac[m],c.fac[n-1-m],p),p);
        auto prob=[&](int l){return mul(mul(c.choose(L,l),c.choose(R,m-l),p),probden,p);};
        M invrem=c.inv[n-1-m],p0=m%2?0:prob(m/2);
        M en=add(add(mul(E,sub(1,invrem,p),p),mul(mul(delta,S,p),invrem,p),p),p0,p);
        if(!(m%2)) S=add(S,mul(mul(delta,p0,p),invrem,p),p);
        else {
            int half=(m-1)/2;
            M forward=mul(prob(half),c.signed_residue(L-half),p);
            M backward=mul(prob(half+1),c.signed_residue(R-half),p);
            S=add(S,mul(sub(forward,backward,p),invrem,p),p);
        }
        E=en;
    }
    for(int v=1;v<=n;++v){M f=M((U(v-1)*U(v-1)/4)%p);a[v]=mul(f,c.inv[v],p);if(v>1)b[v]=mul(sub(f,h[v],p),c.inv[v-1],p);}
    M pref=0,suff=0;for(int v=2;v<=n;++v)suff=add(suff,b[v],p);
    for(int v=1;v<=n;++v){ans[v-1]=mul(c.fac[n-1],add(add(pref,h[v],p),suff,p),p);pref=add(pref,a[v],p);if(v<n)suff=sub(suff,b[v+1],p);}
    return ans;
}

// Uniform random order of affine operations; division is field division.
inline std::uint32_t expected_uniform_affine_operation_order(std::int64_t x,
        const std::vector<std::pair<char,std::int64_t>>& operations) {
    using namespace counting_detail;constexpr M p=1000000007;
    if(operations.size()>10000)throw std::length_error("quadratic affine expectation limit");
    M shift=0;std::vector<M> scale;
    for(auto [op,y]:operations) {
        M z=M((y%p+p)%p);
        if(op=='+')shift=add(shift,z,p);
        else if(op=='-')shift=sub(shift,z,p);
        else if(op=='x'||op=='*')scale.push_back(z);
        else if(op=='/'){if(!z)throw std::invalid_argument("division by zero in field");scale.push_back(M(wide_pow(z,p-2,p)));}
        else throw std::invalid_argument("affine operation symbol");
    }
    int m=int(scale.size());std::vector<M> e(m+1);e[0]=1;
    int count=0;
    for(M z:scale){++count;for(int j=count;j>0;--j)e[j]=add(e[j],mul(z,e[j-1],p),p);}
    expectation_detail::PrimeBinomial c(m+1,p);M coef=0;
    for(int s=0;s<=m;++s)coef=add(coef,mul(e[s],mul(c.ifac[m],mul(c.fac[s],c.fac[m-s],p),p),p),p);
    coef=mul(coef,c.inv[m+1],p);
    return add(mul(c.signed_residue(x),e[m],p),mul(shift,coef,p),p);
}

inline std::uint32_t count_permutations_with_record_position_lists(int n,
        const std::vector<int>& prefix,const std::vector<int>& suffix) {
    using namespace counting_detail;constexpr M p=1000000007;
    if(n<=0||n>3000000)return 0;
    if(prefix.empty()||suffix.empty()||prefix.front()!=0||suffix.back()!=n-1||prefix.back()!=suffix.front())return 0;
    auto valid=[&](const auto& v){for(std::size_t i=0;i<v.size();++i)if(v[i]<0||v[i]>=n||(i&&v[i-1]>=v[i]))return false;return true;};
    if(!valid(prefix)||!valid(suffix))return 0;
    int peak=prefix.back();expectation_detail::PrimeBinomial c(n,p);M ans=c.choose(n-1,peak);
    std::vector<char> rec(n);
    for(int i:prefix)rec[i]=1;
    for(int i:suffix)rec[i]=1;
    for(int i=0;i<peak;++i)if(!rec[i])ans=mul(ans,i,p);
    for(int i=n-1;i>peak;--i)if(!rec[i])ans=mul(ans,n-1-i,p);
    return ans;
}
struct DfsBinaryInversionSummary {std::uint32_t zeros{},ones{},inversions{};};
// Every edge appends its bit then recursively expands its destination;
// repeated vertex visits are intentionally not suppressed.
inline std::vector<DfsBinaryInversionSummary> unfolded_dag_binary_inversions(
        const std::vector<std::vector<std::pair<int,int>>>& edges,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(edges.size());
    std::vector<std::vector<int>> prev(n);std::vector<int> deg(n),q;
    for(int i=0;i<n;++i){
        deg[i]=detail::size(edges[i].size());
        if(!deg[i])q.push_back(i);
        for(auto [v,w]:edges[i]){if(v<0||v>=n||w<0||w>1)throw std::invalid_argument("binary DAG edge");prev[v].push_back(i);}
    }
    std::vector<DfsBinaryInversionSummary> out(n);
    auto join=[&](DfsBinaryInversionSummary& x,DfsBinaryInversionSummary y){
        x.inversions=add(add(x.inversions,y.inversions,mod),mul(x.ones,y.zeros,mod),mod);
        x.zeros=add(x.zeros,y.zeros,mod);x.ones=add(x.ones,y.ones,mod);
    };
    for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto [v,w]:edges[u]){
        join(out[u],{M(!w)%mod,M(w)%mod,0});join(out[u],out[v]);
    }for(int v:prev[u])if(!--deg[v])q.push_back(v);}
    if(int(q.size())!=n)throw std::invalid_argument("graph is not acyclic");
    return out;
}
}
