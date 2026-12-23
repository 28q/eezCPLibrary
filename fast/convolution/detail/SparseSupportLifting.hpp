#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/SparseSupportLifting.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/SparseSupportLifting.hpp.html
// Deterministic output-sensitive multiplication; BFN, SODA 2022, sections 3.1 and 3.3.
#include "SparseProthPolynomial.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace eez::fast::sparse_lift_detail {
using sparse_proth_detail::F;
using sparse_proth_detail::Poly;
using sparse_proth_detail::mul;
using sparse_proth_detail::rem;
using sparse_proth_detail::inv_series;
using S = std::size_t;
using U = std::uint64_t;
using W = __uint128_t;

inline F node(U e) {
    static const auto powers=[] {
        std::array<F,64> v{}; v[0]=F::root();
        for(S i=1;i<v.size();++i) v[i]=v[i-1]*v[i-1];
        return v;
    }();
    F r(1);
    while(e) { r*=powers[std::countr_zero(e)]; e&=e-1; }
    return r;
}

template<class Term>
std::pair<Poly,Poly> generating(const std::vector<Term>& xs,S l,S r) {
    // numerator / denominator = sum c_i / (1 - root^i X).
    if(r-l==1) return {{F(xs[l].coefficient)}, {F(1),-node(xs[l].exponent)}};
    const S m=l+(r-l)/2;
    auto [al,bl]=generating(xs,l,m);
    auto [ar,br]=generating(xs,m,r);
    Poly a=mul(al,br),b=mul(ar,bl);
    for(S i=0;i<a.size();++i) a[i]+=b[i]; // both lengths are r-l
    return {std::move(a),mul(bl,br)};
}

template<class Term>
Poly moments(const std::vector<Term>& xs,S n) {
    auto [a,b]=generating(xs,0,xs.size());
    Poly f=mul(a,inv_series(b,n)); f.resize(n);
    return f;
}

// Monic product tree for P=prod(X-r_i), shared by numerator and P' evaluation.
struct Tree {
    static constexpr S leaf=16;
    struct Block { S l,r,left=0,right=0; Poly p; };
    const Poly& roots;
    std::vector<Block> blocks;
    explicit Tree(const Poly& rs) : roots(rs) { build(0,rs.size()); }
    S build(S l,S r) {
        const S at=blocks.size();
        blocks.push_back({l,r,0,0,{}});
        if(r-l<=leaf) {
            Poly p{F(1)};
            for(S i=l;i<r;++i) p=mul(p,Poly{-roots[i],F(1)});
            blocks[at].p=std::move(p);
        } else {
            const S m=l+(r-l)/2;
            const S a=build(l,m), b=build(m,r);
            blocks[at].left=a; blocks[at].right=b;
            blocks[at].p=mul(blocks[a].p,blocks[b].p);
        }
        return at;
    }
    static F horner(const Poly& p,F x) {
        F v(0);
        for(S i=p.size();i-->0;) v=v*x+p[i];
        return v;
    }
    void eval(S at,const Poly& f,const Poly& d,Poly& vals,Poly& deriv) const {
        const auto& b=blocks[at];
        if(b.r-b.l<=leaf) {
            for(S i=b.l;i<b.r;++i) { vals[i]=horner(f,roots[i]); deriv[i]=horner(d,roots[i]); }
        } else {
            for(S j:{b.left,b.right}) eval(j,rem(f,blocks[j].p),rem(d,blocks[j].p),vals,deriv);
        }
    }
};

template<class Term>
std::vector<Term> interpolate(const std::vector<Term>& a,const std::vector<Term>& b,
                              const std::vector<U>& support) {
    const S n=support.size();
    Poly c=moments(a,n), v=moments(b,n);
    for(S i=0;i<n;++i) c[i]*=v[i]; // (A*B)(g^i)
    for(S i=0;i<n;++i) v[i]=node(support[i]);
    Tree tree(v);
    const auto& p=tree.blocks.front().p;
    Poly q=mul(c,Poly(p.rbegin(),p.rend())); q.resize(n);
    std::reverse(q.begin(),q.end());
    Poly d(n); for(S i=1;i<=n;++i) d[i-1]=F(U(i))*p[i];
    Poly den(n);
    tree.eval(0,q,d,c,den);
    // Each desired coefficient is q(r_i) / P'(r_i); use one field inverse.
    Poly prefix(n);
    F product(1);
    for(S i=0;i<n;++i) { prefix[i]=product; product*=den[i]; }
    F inv=product.inv();
    for(S i=n;i-->0;) {
        c[i]*=inv*prefix[i]; inv*=den[i];
    }
    std::vector<Term> out;
    for(S i=0;i<n;++i) if(c[i].v) {
        // Nonnegative coefficients sum to at most UINT64_MAX < P.
        if(c[i].v>std::numeric_limits<U>::max()) throw std::logic_error("sparse support lift coefficient");
        out.push_back({support[i],U(c[i].v)});
    }
    return out;
}

template<class Term>
std::vector<Term> shifted(const std::vector<Term>& a,unsigned h) {
    std::vector<Term> v; v.reserve(a.size());
    for(auto x:a) {
        x.exponent>>=h;
        if(!v.empty() && v.back().exponent==x.exponent) v.back().coefficient+=x.coefficient;
        else v.push_back(x);
    }
    return v;
}

template<class Term>
std::vector<Term> dense(const std::vector<Term>& a,const std::vector<Term>& b) {
    Poly x(S(a.back().exponent)+1),y(S(b.back().exponent)+1);
    for(auto t:a) x[S(t.exponent)]=F(t.coefficient);
    for(auto t:b) y[S(t.exponent)]=F(t.coefficient);
    auto p=mul(x,y);
    std::vector<Term> z;
    for(S i=0;i<p.size();++i) if(p[i].v) z.push_back({U(i),U(p[i].v)});
    return z;
}

// Stream sorted pair sums, taking O(rows + output size) rather than O(pairs) space.
template<class Term>
bool enumerate(const std::vector<Term>& a,const std::vector<Term>& b,S cap,std::vector<Term>& z) {
    if(a.size()>b.size()) return enumerate(b,a,cap,z);
    struct Pair { U key; S i,j; bool operator<(const Pair& o)const {return key>o.key;} };
    std::priority_queue<Pair> heap;
    for(S i=0;i<a.size();++i) heap.push({a[i].exponent+b[0].exponent,i,0});
    z.clear();
    while(!heap.empty()) {
        auto [key,i,j]=heap.top(); heap.pop();
        const U c=a[i].coefficient*b[j].coefficient;
        if(!z.empty() && key==z.back().exponent) z.back().coefficient+=c;
        else {
            if(z.size()==cap) { z.clear(); return false; }
            z.push_back({key,c});
        }
        if(++j<b.size()) heap.push({a[i].exponent+b[j].exponent,i,j});
    }
    return true;
}

// A known candidate set permits exact, deterministic isolation. Before doing
// any transforms, assign every candidate to a bucket in which it is the only
// still unknown exponent. If the fixed set of widths cannot certify complete
// recovery, abandon the plan and use Vandermonde interpolation. No random hash
// assumptions, fingerprint acceptance, or unbounded retry.
template<class Term,class Convolve>
bool bucket_level(const std::vector<Term>& a,const std::vector<Term>& b,
                  const std::vector<U>& support,Convolve convolve,std::vector<Term>& z) {
    const S k=support.size();
    if(k<512 || k>(S(1)<<20)) return false;
    std::vector<unsigned char> phase(k,0);
    S missing=k;
    std::vector<S> widths;
    for(S scale:{S(1),S(5),S(9),S(3),S(13),S(7)}) {
        const S m=(k+k*scale/8+11*scale)|S(1);
        if(2*m-1>(S(1)<<23)) continue;
        std::vector<unsigned char> count(m,0);
        for(S i=0;i<k;++i) if(!phase[i]) {
            auto& x=count[support[i]%m]; if(x<2) ++x;
        }
        const S before=missing;
        for(S i=0;i<k;++i) if(!phase[i] && count[support[i]%m]==1) {
            phase[i]=static_cast<unsigned char>(widths.size()+1); --missing;
        }
        if(before!=missing) widths.push_back(m);
        if(!missing) break;
    }
    if(missing) return false;
    std::vector<U> values(k);
    for(S j=0;j<widths.size();++j) {
        const S m=widths[j];
        std::vector<U> x(m),y(m);
        for(const auto t:a) x[t.exponent%m]+=t.coefficient;
        for(const auto t:b) y[t.exponent%m]+=t.coefficient;
        auto v=convolve(x,y);
        for(S i=m;i<v.size();++i) v[i-m]+=v[i];
        for(S i=0;i<k;++i) if(phase[i]<j+1) v[support[i]%m]-=values[i];
        for(S i=0;i<k;++i) if(phase[i]==j+1) values[i]=v[support[i]%m];
    }
    z.clear();
    for(S i=0;i<k;++i) if(values[i]) z.push_back({support[i],values[i]});
    return true;
}

// Preconditions: sorted positive inputs, no duplicates, exponent sum and total mass fit U.
// Intermediate cardinality may exceed the actual output by up to a factor of two.
template<class Term,class Convolve>
bool solve(const std::vector<Term>& a,const std::vector<Term>& b,S cap,
           std::vector<Term>& z,unsigned& interpolations,unsigned& buckets,Convolve convolve) {
    const U high=a.back().exponent+b.back().exponent;
    const W pairs=W(a.size())*b.size();
    const W initial=W(a.size())+b.size()-1;
    // Each positive level sum s is floor(e/2^h) or floor(e/2^h)-1
    // for some true output exponent e, hence at most 2T, NOT necessarily T.
    std::vector<Term> prev{{0,1}};
    for(unsigned remaining=std::max(1u,unsigned(std::bit_width(high)));remaining;--remaining) {
        const unsigned h=remaining-1;
        const W bound=std::max(initial,W(prev.size()));
        if(pairs<=8*bound) return enumerate(a,b,cap,z);
        if(W(high)+1<=4*bound && W(high)+1<=Poly{}.max_size()) {
            z=dense(a,b); if(z.size()<=cap) return true; z.clear(); return false;
        }
        const auto x=shifted(a,h), y=shifted(b,h);
        const U mx=x.back().exponent+y.back().exponent;
        const W k=std::max(W(x.size())+y.size()-1,W(prev.size()));
        if(W(mx)+1<=4*k && W(mx)+1<=Poly{}.max_size()) prev=dense(x,y);
        else if(W(x.size())*y.size()<=8*k) {
            enumerate(x,y,std::numeric_limits<S>::max(),prev);
        } else {
            std::vector<U> candidates;
            for(const auto t:prev) {
                // The last candidate of a parent can also be the first of the next.
                for(unsigned j=0;j<3;++j) {
                    const W e=2*W(t.exponent)+j;
                    if(e<=mx && (candidates.empty() || candidates.back()!=U(e))) candidates.push_back(U(e));
                }
            }
            if(bucket_level(x,y,candidates,convolve,prev)) ++buckets;
            else { prev=interpolate(x,y,candidates); ++interpolations; }
        }
        if(W(prev.size())>2*W(cap)) { z.clear(); return false; }
    }
    if(prev.size()>cap) { z.clear(); return false; }
    z=std::move(prev); return true;
}
} // namespace eez::fast::sparse_lift_detail
