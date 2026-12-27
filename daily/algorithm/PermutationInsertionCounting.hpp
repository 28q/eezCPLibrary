// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInsertionCounting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInsertionCounting.hpp
#pragma once
#include "PermutationOrderExpectation.hpp"
#include <array>
#include <string>
namespace eez::daily::arrangement {
// Entry n counts arrays obtained from [0,1] by inserting the current inversion count.
inline std::vector<std::uint32_t> inversion_count_insertion_profile(int n,std::uint32_t mod=998244353){
    using namespace counting_detail;require_mod(mod);
    if(n<2||n>10000000)throw std::invalid_argument("inversion insertion length");
    std::vector<M> out(n+1);M B=0,E=0,T=0;
    for(int m=2;m<=n;++m){
        out[m]=add(add(B,E,mod),M(U(m-1)%mod),mod);
        M bonus=M((U(m-2)*U(m+1)/2)%mod);
        M bn=add(sub(mul(m,add(B,E,mod),mod),T,mod),bonus,mod);
        M en=add(E,B,mod),tn=add(T,en,mod);B=bn;E=en;T=tn;
    }
    return out;
}
// After k complete forward bubble sweeps, partial code -1 denotes unknown.
inline std::uint32_t count_bubble_preimages_from_partial_inversion_code(
        const std::vector<int>& code,int k,std::uint32_t mod=998244353){
    using namespace counting_detail;require_mod(mod);int n=detail::size(code.size());
    if(k<0)throw std::invalid_argument("negative sweep count");
    k=std::min(k,n);M ways=1%mod;
    for(int j=0;j<n;++j){
        int x=j<k?-1:code[j-k];
        if(x< -1)return 0;
        int choices=x==-1?j+1:(x==0?k+1:(x<=j-k?1:0));
        ways=mul(ways,choices,mod);
    }
    for(int i=n-k;i<n;++i)if(code[i]!=0&&code[i]!=-1)return 0;
    return ways;
}
// overlap[i-1] = number of entries <i among first i entries; all are specified.
inline std::uint32_t count_diagonal_prefix_square_overlaps(const std::vector<int>& overlap,
        std::uint32_t mod=998244353){
    using namespace counting_detail;require_mod(mod);int n=detail::size(overlap.size()),last=0,open=0;M ans=1%mod;
    for(int i=1;i<=n;++i){
        int x=overlap[i-1];if(x<0||x>i)return 0;
        int d=x-last;U w=0;if(d==0)w=1;else if(d==1)w=2*U(open)+1;else if(d==2)w=U(open)*open;else return 0;
        ans=mul(ans,w,mod);last=x;open=i-x;
    }
    return open?0:ans;
}
inline std::vector<std::uint32_t> simple_interval_free_permutation_counts(int n,std::uint32_t mod){
    using namespace counting_detail;require_mod(mod);if(n<1||n>600)throw std::invalid_argument("simple permutation cubic limit");
    auto f=factorials(n,mod);std::vector<M> indecomp(n+1),simple(n+1);
    std::vector<std::vector<M>> coeff(n+1,std::vector<M>(n+1));coeff[0][0]=1%mod;
    for(int i=1;i<=n;++i){
        indecomp[i]=f[i];for(int j=1;j<i;++j)indecomp[i]=sub(indecomp[i],mul(indecomp[j],f[i-j],mod),mod);
        for(int k=1;k<=i;++k)for(int j=1;j+k<=i+1;++j)coeff[i][k]=add(coeff[i][k],mul(f[j],coeff[i-j][k-1],mod),mod);
        if(i<=2)simple[i]=f[i];
        else if(i>=4){
            M value=sub(add(indecomp[i],indecomp[i],mod),f[i],mod);
            for(int k=4;k<i;++k)value=sub(value,mul(simple[k],coeff[i][k],mod),mod);
            simple[i]=value;
        }
    }
    return simple;
}
// Number of distinct rearrangements with each next value at least current-D.
inline std::uint32_t count_bounded_adjacent_drop_rearrangements(std::vector<int> a,int d){
    using namespace counting_detail;constexpr M p=998244353;int n=detail::size(a.size());
    if(d<0||n>=int(p)||n>3000000)throw std::invalid_argument("bounded-drop count input");
    std::sort(a.begin(),a.end());expectation_detail::PrimeBinomial c(n,p);M ans=1;int hi=n;
    for(int i=n-1;i>=0;--i){
        while(hi>i+1&&std::int64_t(a[hi-1])-a[i]>d)--hi;
        ans=mul(ans,hi-i,p);
    }
    for(int i=0,j;i<n;i=j){for(j=i+1;j<n&&a[j]==a[i];++j){}ans=mul(ans,c.ifac[j-i],p);}
    return ans;
}
// Random bijection and order between the 1-positions of two binary words.
inline std::uint32_t count_ordered_one_position_swap_matchings(const std::string& a,const std::string& b){
    using namespace counting_detail;constexpr M p=998244353;
    if(a.size()!=b.size()||a.size()>20000)throw std::invalid_argument("binary matching lengths");
    int c=0,l=0,r=0;for(std::size_t i=0;i<a.size();++i){
        if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw std::invalid_argument("binary word");
        if(a[i]=='1'&&b[i]=='1')++c;else if(a[i]=='1')++l;else if(b[i]=='1')++r;
    }
    if(l!=r)return 0;
    int d=l,k=c+d;expectation_detail::PrimeBinomial comb(k,p);
    if(!d)return mul(comb.fac[k],comb.fac[k],p);
    std::vector<M> s(d+1);s[0]=1;M sum=0;
    for(int m=1;m<=k;++m){
        for(int j=std::min(m,d);j>=1;--j)s[j]=add(s[j-1],mul(j,s[j],p),p);
        s[0]=0;if(m>=d)sum=add(sum,mul(s[d],comb.ifac[m],p),p);
    }
    return mul(sum,mul(comb.fac[k],mul(comb.fac[c],mul(comb.fac[d],comb.fac[d],p),p),p),p);
}
inline std::uint32_t sum_squared_inversions_over_partial_completions(const std::vector<int>& a){
    using namespace counting_detail;constexpr M p=998244353;int n=detail::size(a.size());
    if(n>5000)throw std::length_error("quadratic inversion moment limit");
    std::vector<char> seen(n);std::vector<int> missing;int m=0;M F=0;
    for(int i=0;i<n;++i){
        if(a[i]==-1){++m;continue;}
        if(a[i]<0||a[i]>=n||seen[a[i]])throw std::invalid_argument("partial permutation");
        seen[a[i]]=1;for(int j=0;j<i;++j)if(a[j]>a[i])F=add(F,1,p);
    }
    for(int x=0;x<n;++x)if(!seen[x])missing.push_back(x);
    if(!m)return mul(F,F,p);
    expectation_detail::PrimeBinomial comb(m,p);
    M inv2=(p+1)/2,inv4=mul(inv2,inv2,p),inv72=M(wide_pow(72,p-2,p));
    M EJ=mul(U(m)*(m-1),inv4,p),EJ2=add(mul(EJ,EJ,p),mul(mul(U(m)*(m-1),2*m+5,p),inv72,p),p);
    std::vector<int> h(m);int fixed=0,j=0;
    for(int v=0;v<n;++v){if(seen[v])++fixed;else h[j++]=fixed;}
    M T=0,H2=0,rows2=0,cols2=0,JHsum=0;std::vector<M> cols(m);int row=0;
    M base=m>=2?mul(U(m-1)*(m-2),inv4,p):0;
    for(int x:a){
        if(x!=-1){for(int v=0;v<m;++v)h[v]+=x>missing[v]?1:-1;continue;}
        M rowsum=0;
        for(int v=0;v<m;++v){
            M z=M(h[v]);rowsum=add(rowsum,z,p);cols[v]=add(cols[v],z,p);H2=add(H2,mul(z,z,p),p);
            if(m>=2){
                M conditional=add(base,mul(U(row)*(m-1-v)+U(m-1-row)*v,comb.inv[m-1],p),p);
                JHsum=add(JHsum,mul(z,conditional,p),p);
            }
        }
        T=add(T,rowsum,p);rows2=add(rows2,mul(rowsum,rowsum,p),p);++row;
    }
    for(M z:cols)cols2=add(cols2,mul(z,z,p),p);
    M EH=mul(T,comb.inv[m],p),EH2=mul(H2,comb.inv[m],p);
    if(m>=2){M cross=add(sub(sub(mul(T,T,p),rows2,p),cols2,p),H2,p);
        EH2=add(EH2,mul(cross,mul(comb.inv[m],comb.inv[m-1],p),p),p);}
    M EJH=mul(JHsum,comb.inv[m],p);
    M ans=add(add(mul(F,F,p),EJ2,p),EH2,p);
    ans=add(ans,mul(2,add(mul(F,add(EJ,EH,p),p),EJH,p),p),p);
    return mul(ans,comb.fac[m],p);
}
}
