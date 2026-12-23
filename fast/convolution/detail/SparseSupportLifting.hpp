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
inline S dense_max_size(){const Poly empty; return empty.max_size();}

template<class E> inline E node(U e) {
    static const auto powers=[] {
        std::array<E,64> v{}; v[0]=E::root();
        for(S i=1;i<v.size();++i) v[i]=v[i-1]*v[i-1];
        return v;
    }();
    E r(1);
    while(e) { r*=powers[std::countr_zero(e)]; e&=e-1; }
    return r;
}

template<class E,class Term>
std::pair<std::vector<E>,std::vector<E>> generating(const std::vector<Term>& xs,S l,S r) {
    using Poly=std::vector<E>;
    // numerator / denominator = sum c_i / (1 - root^i X).
    if(r-l==1) return {{E(xs[l].coefficient)}, {E(1),-node<E>(xs[l].exponent)}};
    const S m=l+(r-l)/2;
    auto [al,bl]=generating<E>(xs,l,m);
    auto [ar,br]=generating<E>(xs,m,r);
    Poly a=mul(al,br),b=mul(ar,bl);
    for(S i=0;i<a.size();++i) a[i]+=b[i]; // both lengths are r-l
    return {std::move(a),mul(bl,br)};
}

template<class E,class Term>
std::vector<E> moments(const std::vector<Term>& xs,S n) {
    using Poly=std::vector<E>;
    auto [a,b]=generating<E>(xs,0,xs.size());
    Poly f=mul(a,inv_series(b,n)); f.resize(n);
    return f;
}

// Monic product tree for P=prod(X-r_i), shared by numerator and P' evaluation.
template<class E> struct BasicTree {
    using Poly=std::vector<E>;
    static constexpr S leaf=16;
    struct Block { S l,r,left=0,right=0; Poly p; };
    const Poly& roots;
    std::vector<Block> blocks;
    explicit BasicTree(const Poly& rs) : roots(rs) { build(0,rs.size()); }
    S build(S l,S r) {
        const S at=blocks.size();
        blocks.push_back({l,r,0,0,{}});
        if(r-l<=leaf) {
            Poly p{E(1)};
            for(S i=l;i<r;++i) p=mul(p,Poly{-roots[i],E(1)});
            blocks[at].p=std::move(p);
        } else {
            const S m=l+(r-l)/2;
            const S a=build(l,m), b=build(m,r);
            blocks[at].left=a; blocks[at].right=b;
            blocks[at].p=mul(blocks[a].p,blocks[b].p);
        }
        return at;
    }
    // h are the first d Laurent coefficients of a proper fraction with
    // denominator the node polynomial P: f/P = x^-1 sum h[j] x^-j.
    // For a child with complement B, discard the polynomial part of
    // (f/P)*B. Its first d-deg(B) negative coefficients are exactly the
    // middle product (h * reverse(B))[deg(B)..d). This lets both children
    // share the two forward transforms; only one reciprocal per tree is needed.
    void moments_down(S at,const Poly& h,const Poly& k,Poly& vals,Poly& deriv) const {
        const auto& a=blocks[at];
        const S n=a.r-a.l;
        if(n<=leaf) {
            for(S i=a.l;i<a.r;++i) {
                // P/(x-r_i), in descending coefficient order (synthetic division).
                E z(1),v=h[n-1],w=k[n-1];
                for(S j=n-1;j>0;--j) {
                    z=a.p[j]+roots[i]*z; v+=h[j-1]*z; w+=k[j-1]*z;
                }
                vals[i]=v; deriv[i]=w;
            }
            return;
        }
        const S kids[2]={a.left,a.right};
        if(n<=96) {
            for(unsigned side=0;side<2;++side) {
                const auto& b=blocks[kids[side^1]].p; const S bd=b.size()-1,d=n-bd;
                Poly v(d),w(d);
                for(S j=0;j<d;++j) for(S i=0;i<b.size();++i) {
                    v[j]+=h[j+i]*b[i]; w[j]+=k[j+i]*b[i];
                }
                moments_down(kids[side],v,w,vals,deriv);
            }
            return;
        }
        const S N=std::bit_ceil(n);
        Poly H=h,K=k; H.resize(N); K.resize(N);
        using sparse_proth_detail::ntt_unordered;
        ntt_unordered(H,false); ntt_unordered(K,false);
        for(unsigned side=0;side<2;++side) {
            const auto& b=blocks[kids[side^1]].p; const S bd=b.size()-1;
            Poly v(b.rbegin(),b.rend()); v.resize(N); ntt_unordered(v,false);
            Poly w(N);
            for(S i=0;i<N;++i) {w[i]=v[i]*K[i];v[i]*=H[i];}
            ntt_unordered(v,true); ntt_unordered(w,true);
            // Since N>=n, wraparound from the ordinary product can only
            // affect indices below bd; the middle interval is unchanged.
            Poly vh(v.begin()+bd,v.begin()+n), wh(w.begin()+bd,w.begin()+n);
            moments_down(kids[side],vh,wh,vals,deriv);
        }
    }
    // h is already the moment vector of the requested coefficients.
    void from_moments(const Poly& h,Poly& vals,Poly& deriv) const {
        const auto& p=blocks.front().p; const S n=p.size()-1;
        Poly reversed(p.rbegin(),p.rend()), rd(n);
        for(S j=0;j<n;++j) rd[j]=E(U(n-j))*reversed[j];
        Poly k=mul(rd,inv_series(reversed,n)); k.resize(n);
        moments_down(0,h,k,vals,deriv);
    }

};

template<class E,class Term>
std::vector<Term> interpolate_over(const std::vector<Term>& a,const std::vector<Term>& b,
                              const std::vector<U>& support) {
    using Poly=std::vector<E>;
    const S n=support.size();
    Poly c=moments<E>(a,n), v=moments<E>(b,n);
    for(S i=0;i<n;++i) c[i]*=v[i]; // (A*B)(g^i)
    for(S i=0;i<n;++i) v[i]=node<E>(support[i]);
    BasicTree<E> tree(v);
    Poly den(n);
    // The numerator's Laurent moments are c itself, so it needn't be formed.
    Poly out_vals(n); tree.from_moments(c,out_vals,den); c.swap(out_vals);
    // Each desired coefficient is q(r_i) / P'(r_i); use one field inverse.
    Poly prefix(n);
    E product(1);
    for(S i=0;i<n;++i) { prefix[i]=product; product*=den[i]; }
    E inv=product.inv();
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

// Select the smaller exact field only when all candidate nodes remain
// distinct and the output coefficients cannot vanish or wrap in it.
template<class Term>
std::vector<Term> interpolate(const std::vector<Term>& a,const std::vector<Term>& b,
                              const std::vector<U>& support) {
    using Word=sparse_proth_detail::Word;
    if (!support.empty() && support.back()-support.front()<Word::P-1 &&
        std::max({support.size(),a.size(),b.size()})<(W(1)<<30)) {
        W sa=0,sb=0;
        for(const auto& t:a)sa+=t.coefficient;
        for(const auto& t:b)sb+=t.coefficient;
        if(sa*sb<Word::P) return interpolate_over<Word>(a,b,support);
    }
    return interpolate_over<F>(a,b,support);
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

template<class Term,class Convolve>
std::vector<Term> dense(const std::vector<Term>& a,const std::vector<Term>& b,Convolve& convolve) {
    if(W(a.back().exponent)+b.back().exponent+1<=(S(1)<<23)){
        std::vector<U> x(S(a.back().exponent)+1), y(S(b.back().exponent)+1);
        for(auto t:a)x[S(t.exponent)]=t.coefficient;
        for(auto t:b)y[S(t.exponent)]=t.coefficient;
        const auto p=convolve(x,y);std::vector<Term> z;
        for(S i=0;i<p.size();++i)if(p[i])z.push_back({U(i),p[i]});
        return z;
    }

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
                  const std::vector<U>& support,Convolve&& convolve,std::vector<Term>& z) {
    const S k=support.size();
    if(k<512 || k>(S(1)<<20)) return false;
    std::vector<unsigned char> phase(k,0);
    S missing=k;
    std::vector<S> widths;
    // A few unresolved exponents do not require a full product tree. For
    // a *known* output index e a single two-pointer intersection computes
    // sum_i A[i] B[e-i] exactly; budget the combined scans by O(T).
    const auto cheap_tail=[&] {
        return k>=1024 && (missing<=16 || W(missing)*(a.size()+W(b.size()))<=12*W(k));
    };
    // A cyclic power-of-two transform needs no zero padding or division.
    // Admit it only when its singleton coverage pays for the extra sketch;
    // never replace the six original certification attempts with a weaker one.
    if constexpr(requires{convolve.cyclic(std::declval<const std::vector<U>&>(),std::declval<const std::vector<U>&>());}){
        if(k>=2048){
            const S m=std::bit_ceil(2*k);
            std::vector<unsigned char> count(m,0);
            for(U e:support){auto& c=count[e&(m-1)];if(c<2)++c;}
            S solved=0;
            for(U e:support)solved+=count[e&(m-1)]==1;
            if(8*solved>=7*k){
                for(S i=0;i<k;++i)if(count[support[i]&(m-1)]==1)phase[i]=1;
                widths.push_back(m);missing-=solved;
            }
        }
    }
    for(S scale:{S(1),S(5),S(9),S(3),S(13),S(7)}) {
        if(!missing || cheap_tail())break;
        const S m=(k+k*scale/8+11*scale)|S(1);
        if(2*m-1>(S(1)<<23)) continue;
        const U reciprocal=U(((W(1)<<64)+m-1)/m);
        const auto bucket=[&](U e){const U r=e-U(W(e)*reciprocal>>64)*m;return r<m?r:r+m;};
        std::vector<unsigned char> count(m,0);
        for(S i=0;i<k;++i) if(!phase[i]) {
            auto& x=count[bucket(support[i])]; if(x<2) ++x;
        }
        const S before=missing;
        for(S i=0;i<k;++i) if(!phase[i] && count[bucket(support[i])]==1) {
            phase[i]=static_cast<unsigned char>(widths.size()+1); --missing;
        }
        if(before!=missing) widths.push_back(m);
    }
    if(missing && !cheap_tail()) return false;
    std::vector<U> values(k);
    for(S j=0;j<widths.size();++j) {
        const S m=widths[j];
        const bool power=std::has_single_bit(m);
        const U reciprocal=power?0:U(((W(1)<<64)+m-1)/m);
        const auto bucket=[&](U e){if(power)return e&(m-1);const U r=e-U(W(e)*reciprocal>>64)*m;return r<m?r:r+m;};
        std::vector<U> x(m),y(m);
        for(const auto t:a) x[bucket(t.exponent)]+=t.coefficient;
        for(const auto t:b) y[bucket(t.exponent)]+=t.coefficient;
        std::vector<U> v;
        if constexpr(requires{convolve.cyclic(x,y);}){
            if(power)v=convolve.cyclic(x,y);else v=convolve(x,y);
        }else v=convolve(x,y);
        for(S i=m;i<v.size();++i) v[i-m]+=v[i];
        for(S i=0;i<k;++i) if(phase[i]<j+1) v[bucket(support[i])]-=values[i];
        for(S i=0;i<k;++i) if(phase[i]==j+1) values[i]=v[bucket(support[i])];
    }
    if(missing) for(S id=0;id<k;++id)if(!phase[id]){
        const U e=support[id];
        S i=0,j=b.size();
        while(i<a.size()&&j){
            const U t=a[i].exponent+b[j-1].exponent;
            if(t<e)++i;
            else if(t>e)--j;
            else { values[id]+=a[i].coefficient*b[j-1].coefficient; ++i;--j; }
        }
    }
    z.clear();
    for(S i=0;i<k;++i) if(values[i]) z.push_back({support[i],values[i]});
    return true;
}

// Preconditions: sorted positive inputs, no duplicates, exponent sum and total mass fit U.
// Intermediate cardinality may exceed the actual output by up to a factor of two.
template<class Term,class Convolve>
bool solve(const std::vector<Term>& a,const std::vector<Term>& b,S cap,
           std::vector<Term>& z,unsigned& interpolations,unsigned& buckets,Convolve&& convolve) {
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
        if(W(high)+1<=4*bound && W(high)+1<=dense_max_size()) {
            z=dense(a,b,convolve); if(z.size()<=cap) return true; z.clear(); return false;
        }
        const auto x=shifted(a,h), y=shifted(b,h);
        const U mx=x.back().exponent+y.back().exponent;
        const W k=std::max(W(x.size())+y.size()-1,W(prev.size()));
        if(W(mx)+1<=4*k && W(mx)+1<=dense_max_size()) prev=dense(x,y,convolve);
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
