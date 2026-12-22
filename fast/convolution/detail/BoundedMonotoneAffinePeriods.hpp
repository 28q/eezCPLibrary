#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp.html

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <utility>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::affine_periods {
using I=__int128_t;
using u64=std::uint64_t;
using Span=std::span<const std::int64_t>;
inline constexpr I inf=I(1)<<110;

struct Period { int step; I rise; };

// A d-period of the 2*cap prefix also leaves its shortest p-period block
// invariant under cycle shift d: x[i+d]==x[i] for all i<p. Therefore gcd(p,d)
// would itself be a prefix period, so p divides d. If the repeating
// p-pattern fails later, every candidate d<=cap fails.
inline Period detect(Span x,int cap) {
    const int n=int(x.size()),len=n-1, sample=int(std::min<std::int64_t>(len,2LL*cap));
    if(sample<=0)return {n,0};
    const auto value=[&](int i){return u64(x[i+1])-u64(x[i]);};
    // A short prefix of the differences must reappear at the true period.
    // Reject generic inputs without allocation when no shift can match.
    constexpr int probe=8;
    if(std::int64_t(cap)+probe<=len) {
        std::array<u64,probe> initial{};
        for(int i=0;i<probe;++i)initial[i]=value(i);
        bool possible=false;
        for(int d=1;d<=cap && !possible;++d) {
            int i=0;
            while(i<probe && initial[i]==value(i+d))++i;
            possible=i==probe;
        }
        if(!possible)return {n,0};
    }
    std::vector<int> pi(sample);
    for(int i=1;i<sample;++i) {
        const u64 v=value(i);
        int j=pi[i-1];
        while(j && v!=value(j))j=pi[j-1];
        pi[i]=j+int(v==value(j));
    }
    const int p=sample-pi.back();
    if(p>cap)return {n,0};
    for(int i=sample;i<len;++i)
        if(value(i)!=value(i-p))return {n,0};
    return {p,I(x[p])-x[0]};
}

enum class Middle { none, cyclic, sliding };
struct Plan { Period a,b; int modulus; Middle method; u64 work; };
inline Plan plan(Span a,Span b,u64 budget,int cap) {
    const int n=int(a.size()),m=int(b.size());
    if(!n || !m || n>m)return {};
    const auto pa=detect(a,cap),pb=detect(b,cap);
    const int p=pa.step,q=pb.step,mid=m-n-1;
    if(p==n && q==m)return {};
    const auto prefix=2*u64(p)*std::min(q,n);
    if(prefix>budget)return {};
    Plan out{pa,pb,0,Middle::none,prefix};
    if(mid<=0)return out;
    const int g=std::gcd(p,q);
    const bool covered_common=p<n && q<m && pa.rise*q==pb.rise*p && u64(p/g)*q<=u64(n);
    const int mod=covered_common?g:q;
    const auto cyclic=q<m?u64(std::min(n,mod))*mod:std::numeric_limits<u64>::max();
    const auto sliding=p<n?u64(p)*mid+2*u64(m):std::numeric_limits<u64>::max();
    if(std::min(cyclic,sliding)>budget-prefix)return {};
    if(cyclic<=sliding) {
        out.modulus=mod;out.method=Middle::cyclic;out.work+=cyclic;
    } else {
        out.method=Middle::sliding;out.work+=sliding;
    }
    return out;
}

inline void prefix(Span a,Span b,Period p,Period q,std::span<I> z,bool rev) {
    const int n=int(a.size()),m=int(b.size()),l=int(z.size());
    // Every prefix diagonal k<n is unbounded above in each operand.
    // An index >= its step can be reduced once with the known rise;
    // either the remaining pair lies in the base rectangle or one term
    // of this recurrence is tight.
    const auto ax=[&](int i){return a[rev?n-1-i:i];};
    const auto bx=[&](int i){return b[rev?m-1-i:i];};
    const auto y=[&](int k)->I&{return z[rev?l-1-k:k];};
    if(rev){p.rise=-p.rise;q.rise=-q.rise;}
    for(int k=0;k<n;++k)y(k)=inf;
    for(int i=0;i<p.step;++i) {
        const auto v=I(ax(i));
        const int stop=std::min(q.step,n-i);
        for(int j=0;j<stop;++j)y(i+j)=std::min(y(i+j),v+bx(j));
    }
    for(int k=std::min(p.step,q.step);k<n;++k) {
        I best=y(k);
        if(k>=p.step)best=std::min(best,y(k-p.step)+p.rise);
        if(k>=q.step)best=std::min(best,y(k-q.step)+q.rise);
        y(k)=best;
    }
}

inline std::vector<I> sliding_residue(std::span<const I> x,int p,int w) {
    const int m=int(x.size());
    std::vector<I> low(m);
    std::vector<int> que((m-1)/p+1);
    const auto memory=std::int64_t(p)*w;
    for(int r=0;r<p;++r) {
        int head=0,tail=0;
        for(std::int64_t j=r;j<m;j+=p) {
            while(head!=tail && que[head]<=j-memory)++head;
            while(head!=tail && x[que[tail-1]]>=x[std::size_t(j)])--tail;
            que[tail++]=int(j);
            low[std::size_t(j)]=x[que[head]];
        }
    }
    return low;
}

// Nondecreasing signed-64 inputs and <=INT_MAX output length, as already
// enforced by the public wrapper. There is no infinity input or output.
inline std::vector<I> product(Span a,Span b,u64 budget,int cap=4096) {
    if(a.size()>b.size())std::swap(a,b);
    const int n=int(a.size()),m=int(b.size());
    const auto pl=plan(a,b,budget,cap);
    if(!pl.a.step)return {};
    std::vector<I> z(n+(m-1));
    prefix(a,b,pl.a,pl.b,z,false);
    prefix(a,b,pl.a,pl.b,z,true);
    if(pl.method==Middle::cyclic) {
        // In the middle all A positions are feasible. Remove the longer
        // operand's slope with exact integer scaling, then compress A phases
        // and perform one cyclic min-plus of the now-periodic B phases.
        const int q=pl.b.step,d=pl.modulus;
        const I rise=pl.b.rise;
        std::vector<I> aa(d,inf),bb(d,inf),c(d,inf);
        const int asize=d<q?pl.a.step:n;
        for(int i=0;i<asize;++i)aa[i%d]=std::min(aa[i%d],I(a[i])*q-I(i)*rise);
        for(int i=0;i<q;++i)bb[i%d]=std::min(bb[i%d],I(b[i])*q-I(i)*rise);
        for(int i=0;i<std::min(n,d);++i) {
            int k=i;
            for(int j=0;j<d;++j) {
                c[k]=std::min(c[k],aa[i]+bb[j]);
                if(++k==d)k=0;
            }
        }
        for(int k=n;k<m-1;++k)z[k]=(c[k%d]+I(k)*rise)/q;
    } else if(pl.method==Middle::sliding) {
        // Instead remove the smaller operand's slope. A phase r contributes
        // A[r]+the sliding minimum of the same residue of transformed B;
        // the phase window lengths differ by at most one.
        const int p=pl.a.step,small=n/p,extra=n%p;
        const I rise=pl.a.rise;
        std::vector<I> aphase(p),transformed(m);
        for(int i=0;i<p;++i)aphase[i]=I(a[i])*p-I(i)*rise;
        for(int j=0;j<m;++j)transformed[j]=I(b[j])*p-I(j)*rise;
        const auto low=sliding_residue(transformed,p,small);
        const auto high=extra?sliding_residue(transformed,p,small+1):std::vector<I>{};
        for(int k=n;k<m-1;++k) {
            I v=inf;
            for(int i=0;i<extra;++i)v=std::min(v,aphase[i]+high[k-i]);
            for(int i=extra;i<p;++i)v=std::min(v,aphase[i]+low[k-i]);
            z[k]=(v+I(k)*rise)/p;
        }
    }
    return z;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::affine_periods
