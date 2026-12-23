#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneModulusScore.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html
#include "BoundedMonotonePaperCounts.hpp"
#include <array>
#include <bit>
#include <cstdint>
#include <stdexcept>
#include <vector>
#include <utility>

namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus {
namespace score_detail {
using coefficient_detail::Size;
using coefficient_detail::U32;
using coefficient_detail::U64;
using W = __uint128_t;

struct Data {
    U64 q,rem;
    Size n,m,out;
    U64 starts;
    W base;
    std::vector<U64> a,b,l;
    std::vector<char> fa,fb;
    std::vector<Size> b_ends;
    // [0,q) residues: overflow-free even for q=UINT64_MAX.
    static U64 addmod(U64 x,U64 y,U64 q) { return x>=q-y ? x-(q-y) : x+y; }
    static U64 submod(U64 x,U64 y,U64 q) { return x>=y ? x-y : q-(y-x); }
    Data(const std::vector<U64>& A,const std::vector<U64>& B,const std::vector<U64>& prev,
         U64 modulus,U64 bucket) :
        q(modulus), rem(0), n(A.size()), m(B.size()), out(prev.size()), starts(0),base(0),
        a(n),b(m),l(out),fa(n),fb(m) {
        if(!q || !bucket || !n || !m || n>Size(INT32_MAX) ||
           m>Size(INT32_MAX)-n+1 || out!=n+m-1)
            throw std::invalid_argument("modulus_score shape/parameters");
        U64 ac=0,bc=0;
        for(Size i=0;i<n;++i){a[i]=A[i]%q;fa[i]=(i==0 || A[i]/bucket!=A[i-1]/bucket);ac+=fa[i];}
        for(Size j=0;j<m;++j){b[j]=B[j]%q;fb[j]=(j+1==m || B[j]/bucket!=B[j+1]/bucket);
            bc+=fb[j]; if(fb[j])b_ends.push_back(j);}
        starts=U64(n)*m-(U64(n)-ac)*(U64(m)-bc);
        const W radius=W(4)*bucket, window=2*radius+1;
        rem=U64(window%q);
        base=W(3)*starts*(window/q);
        const U64 rad=U64(radius%q);
        for(Size k=0;k<out;++k) l[k]=submod(U64((W(2)*prev[k])%q),rad,q);
    }
    // Each of the three targets is shifted by c. One extra count for every
    // residue in [L+c,L+c+rem) (circularly); whole periods are already in base.
    U64 direct() const {
        U64 res=0;
        auto add=[&](Size i,Size j){
            U64 x=submod(addmod(a[i],b[j],q),l[i+j],q);
            for(int c=0;c<3;++c){res+=x<rem; x=x ? x-1 : q-1;}
        };
        for(Size i=0;i<n;++i) {
            if(fa[i]){for(Size j=0;j<m;++j)add(i,j);}
            else for(Size j:b_ends)add(i,j);
        }
        return res;
    }
};

inline U64 flat_remainder(const Data& v) {
    using K=coefficient_detail::F998;
    const Size q=Size(v.q),s=2*q-1,t=std::bit_ceil(s*v.out);
    if(!v.rem)return 0;
    const bool subtract=v.starts!=U64(v.n)*v.m;
    K::Plan plan(t);
    std::vector<U32> x(t),y(t),all;
    for(Size i=0;i<v.n;++i)x[s*i+v.a[i]]=1;
    for(Size j=0;j<v.m;++j)y[s*j+v.b[j]]=1;
    plan.product(x,y);
    all=std::move(x);
    if(subtract) {
        x.assign(t,0);std::fill(y.begin(),y.end(),0);
        for(Size i=0;i<v.n;++i)if(!v.fa[i])x[s*i+v.a[i]]=1;
        for(Size j=0;j<v.m;++j)if(!v.fb[j])y[s*j+v.b[j]]=1;
        plan.product(x,y);
    }
    U64 ret=0;
    std::vector<U32> pref(q+1);
    for(Size k=0;k<v.out;++k) {
        const Size off=k*s;
        for(Size e=0;e<q;++e) {
            U32 f=all[off+e]-(subtract?x[off+e]:0);
            if(e+q<s)f+=all[off+e+q]-(subtract?x[off+e+q]:0);
            pref[e+1]=pref[e]+f;
        }
        Size L=Size(v.l[k]);
        for(int c=0;c<3;++c) {
            const Size u=L+Size(v.rem);
            ret+=u<=q ? pref[u]-pref[L] : pref[q]-pref[L]+pref[u-q];
            if(++L==q)L=0;
        }
    }
    return ret;
}

// At a value-axis root y, weight[y,L] is the sum of inverse-DFT factors
// y^(-e) over e with e mod q in the three requested intervals starting at
// L,L+1,L+2. This folds the residue axis without requiring a q-th root.
template<class K,class F> U64 streamed_remainder(const Data& v) {
    if(!v.rem)return 0;
    const bool subtract=v.starts!=U64(v.n)*v.m;
    const Size q=Size(v.q), d=std::bit_ceil(2*q-1), mask=d-1;
    const Size z=std::bit_ceil(v.out);
    typename K::Plan plan(z);
    std::vector<F> tw(d),x(z),y(z),all(subtract?v.out:0),acc(v.out),pref(q+1),weights(q);
    const F root=K::root(d);
    tw[0]=1;
    for(Size j=1;j<d;++j)tw[j]=K::mul(tw[j-1],root);
    for(Size h=0;h<d;++h) {
        for(Size i=0;i<v.n;++i)x[i]=tw[(h*v.a[i])&mask];
        std::fill(x.begin()+v.n,x.end(),F(0));
        for(Size j=0;j<v.m;++j)y[j]=tw[(h*v.b[j])&mask];
        std::fill(y.begin()+v.m,y.end(),F(0));
        plan.product(x,y);
        if(subtract){
            std::copy_n(x.begin(),v.out,all.begin());
            for(Size i=0;i<v.n;++i)x[i]=v.fa[i]?F(0):tw[(h*v.a[i])&mask];
            std::fill(x.begin()+v.n,x.end(),F(0));
            for(Size j=0;j<v.m;++j)y[j]=v.fb[j]?F(0):tw[(h*v.b[j])&mask];
            std::fill(y.begin()+v.m,y.end(),F(0));
            plan.product(x,y);
        }
        for(Size e=0;e<q;++e){
            F u=tw[(U64(0)-U64(h)*e)&mask];
            if(e+q<2*q-1)u=K::add(u,tw[(U64(0)-U64(h)*(e+q))&mask]);
            pref[e+1]=K::add(pref[e],u);
        }
        auto window=[&](Size L){
            const Size u=L+Size(v.rem);
            return u<=q ? K::sub(pref[u],pref[L]) : K::add(K::sub(pref[q],pref[L]),pref[u-q]);
        };
        F p0=window(0), p1=window(1%q);
        for(Size L=0;L<q;++L){const F p2=window((L+2)%q);
            weights[L]=K::add(K::add(p0,p1),p2);p0=p1;p1=p2;}
        for(Size k=0;k<v.out;++k)
            acc[k]=K::add(acc[k],K::mul(subtract?K::sub(all[k],x[k]):x[k],weights[Size(v.l[k])]));
    }
    const F scale=K::inverse_size(d);
    U64 answer=0;
    for(F s:acc)answer+=U64(K::mul(s,scale));
    return answer;
}
} // namespace score_detail

// Sum of the congruent-start proxy Y over c=0,1,2 at one dyadic bucket b:
// for every maximal diagonal run of constant (A[i]/b,B[k-i]/b) with start i,
// count all integers r in [-4b,4b] satisfying A[i]+B[k-i] == 2*prev[k]+c+r (mod Q).
// O~((n+m)*Q) time; O(n+m+Q) space. Each output's remainder count under the
// field is at most 3*min(n,m); complete periods and the grand total use 128 bits.
inline __uint128_t modulus_score(const std::vector<std::uint64_t>& A,
        const std::vector<std::uint64_t>& B,const std::vector<std::uint64_t>& previous,
        std::uint64_t Q,std::uint64_t b) {
    using namespace score_detail;
    const Data s(A,B,previous,Q,b);
    if(!s.rem)return s.base;
    if(W(s.starts)<=W(24)*s.out*Q) return s.base+s.direct();
    // Here 24*out*Q < n*m, hence 2Q << out and the axis roots always exist.
    const U64 flat_limit=std::min<U64>(U64(1)<<20,std::max<U64>(8192,U64(32)*s.out));
    if(2*Q-1<=flat_limit/s.out)return s.base+flat_remainder(s);
    if(s.out<=(Size(1)<<23))return s.base+streamed_remainder<coefficient_detail::F998,U32>(s);
    return s.base+streamed_remainder<coefficient_detail::FGold,U64>(s);
}

// Sum modulus_score over buckets 1,2,...,d. Along a diagonal, a pair is
// a segment start at scale 2^s iff at least one adjacent floor changes:
// exactly s < max(bit_width(A[i]^A[i-1]), bit_width(B[j]^B[j+1])).
// The endpoint is always active. Tabulate the contribution for this prefix
// of scales and the pair's residue, then visit each active pair only once.
inline __uint128_t modulus_score_all(const std::vector<std::uint64_t>& A,
        const std::vector<std::uint64_t>& B,const std::vector<std::uint64_t>& prev,
        std::uint64_t q,std::uint64_t d) {
    using namespace score_detail;
    const Size n=A.size(),m=B.size(),out=prev.size();
    if(!std::has_single_bit(d)||!q||!n||!m||out!=n+m-1)throw std::invalid_argument("modulus_score_all shape");
    const unsigned levels=unsigned(std::bit_width(d));
    const auto standard=[&] {
        W x=0; for(unsigned s=0;s<levels;++s)x+=modulus_score(A,B,prev,q,U64(1)<<s); return x;
    };
    // Cap exact visits by O~((n+m)*q) and table space by O(n+m+q).
    if(W(q)*3*(levels+1)>std::max<W>(4096,W(8)*out+q) ||
       W(q)*3*(levels+1)>W(1)<<22)return standard();
    std::vector<unsigned char> ha(n),hb(m);
    std::array<U64,66> ca{},cb{};
    for(Size i=0;i<n;++i){ha[i]=i?std::min<unsigned>(levels,std::bit_width(A[i]^A[i-1])):levels;++ca[ha[i]];}
    for(Size j=0;j<m;++j){hb[j]=j+1<m?std::min<unsigned>(levels,std::bit_width(B[j]^B[j+1])):levels;++cb[hb[j]];}
    const U64 pairs=U64(n)*m-ca[0]*cb[0];
    if(W(pairs)>W(64)*q*out*std::bit_width(out))return standard();
    const Size stride=3*Size(q);
    std::vector<U32> lut(stride*(levels+1));
    U64 na=n-ca[0],nb=m-cb[0]; W base=0;
    for(unsigned s=0;s<levels;++s) {
        const W radius=W(4)<<s,window=2*radius+1;
        const U64 starts=U64(n)*m-(n-na)*(m-nb);
        base+=W(3)*starts*(window/q);
        const U64 rem=U64(window%q),rad=U64(radius%q);
        U32* row=lut.data()+(s+1)*stride;
        for(Size e=0;e<q;++e){
            U64 x=(e+rad)%q;
            unsigned h=0;
            for(unsigned t=0;t<3;++t){h+=x<rem;x=x?x-1:q-1;}
            row[e]=row[e+q]=row[e+2*q]=lut[s*stride+e]+h;
        }
        na-=ca[s+1];nb-=cb[s+1];
    }
    if(q==1)return base;
    std::vector<U32> b(m),l(out),col(m);
    std::vector<Size> active;
    for(Size j=0;j<m;++j){b[j]=U32(B[j]%q);if(hb[j])active.push_back(j);}
    for(Size k=0;k<out;++k)l[k]=U32(q-U64((W(2)*prev[k])%q));
    for(unsigned h=0;h<=levels;++h)if(ca[h]){
        for(Size j=0;j<m;++j)col[j]=U32(stride*std::max<unsigned>(h,hb[j]))+b[j];
        for(Size i=0;i<n;++i)if(ha[i]==h){
            const U32 a=U32(A[i]%q); const U32* t=lut.data()+a;
            U64 sum=0;const U32* ls=l.data()+i;
            if(h || active.size()>m/4)
                for(Size j=0;j<m;++j)sum+=t[col[j]+ls[j]];
            else for(Size j:active)sum+=t[col[j]+ls[j]];
            base+=sum;
        }
    }
    return base;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus
