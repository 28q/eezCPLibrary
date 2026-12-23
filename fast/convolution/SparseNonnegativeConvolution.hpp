#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/SparseNonnegativeConvolution.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/SparseNonnegativeConvolution.hpp.html
#include "Convolution64.hpp"
#include "detail/SparseSupportLifting.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>
#if defined(__AVX2__)
#include <immintrin.h>
#endif

namespace eez::fast {

struct SparseNonnegativeTerm {
    std::uint64_t exponent, coefficient;
    bool operator==(const SparseNonnegativeTerm&) const = default;
};

enum class SparseNonnegativeMethod { automatic, direct, dense, folded, deterministic };
enum class SparseNonnegativeStatus { exact, output_limit, work_limit };

struct SparseNonnegativeOptions {
    std::size_t max_output = 1'000'000;
    std::size_t max_pair_products = 1'000'000;
    std::size_t max_dense_span = std::size_t(1) << 21;
    std::size_t max_transform = std::size_t(1) << 21;
    unsigned max_folds = 16;
    std::uint64_t seed = 0xe7a12d6b9514f983ULL;
    SparseNonnegativeMethod method = SparseNonnegativeMethod::automatic;
};

struct SparseNonnegativeResult {
    SparseNonnegativeStatus status = SparseNonnegativeStatus::exact;
    SparseNonnegativeMethod method = SparseNonnegativeMethod::automatic;
    std::vector<SparseNonnegativeTerm> terms;
    unsigned folds = 0;
    std::size_t largest_transform = 0;
    unsigned support_interpolations = 0, support_bucket_levels = 0, support_moment_sketches = 0;
};

namespace sparse_nonnegative_detail {
using U = std::uint64_t;
using W = __uint128_t;
using F = std::uint32_t;
using S = std::size_t;
using Term = SparseNonnegativeTerm;
using Method = SparseNonnegativeMethod;
using Status = SparseNonnegativeStatus;
using Options = SparseNonnegativeOptions;
using Result = SparseNonnegativeResult;
constexpr U umax = std::numeric_limits<U>::max();
constexpr W wmax = W(-1);

inline bool by_exponent(const Term& a, const Term& b) {
    return a.exponent < b.exponent;
}

inline std::vector<Term> normalized(std::span<const Term> xs, U& sum, U& peak) {
    std::vector<Term> a;
    a.reserve(xs.size());
    sum = peak = 0;
    for (const auto x : xs) if (x.coefficient) {
        if (x.coefficient > umax - sum) throw std::overflow_error("sparse convolution input mass");
        sum += x.coefficient;
        a.push_back(x);
    }
    if (!std::is_sorted(a.begin(), a.end(), by_exponent))
        std::sort(a.begin(), a.end(), by_exponent);
    S n = 0;
    for (const auto x : a) {
        if (n && a[n - 1].exponent == x.exponent) a[n - 1].coefficient += x.coefficient;
        else a[n++] = x;
    }
    a.resize(n);
    for (const auto x : a) peak = std::max(peak, x.coefficient);
    return a;
}

inline Status direct(const std::vector<Term>& a, const std::vector<Term>& b,
                     const Options& cfg, std::vector<Term>& ans) {
    const W work = W(a.size()) * b.size();
    if (work > cfg.max_pair_products) return Status::work_limit;
    ans.reserve(static_cast<S>(work));
    for (const auto x : a) for (const auto y : b)
        ans.push_back({x.exponent + y.exponent, x.coefficient * y.coefficient});
    if (std::min(a.size(), b.size()) == 1) return Status::exact;
    if (!std::is_sorted(ans.begin(), ans.end(), by_exponent))
        std::sort(ans.begin(), ans.end(), by_exponent);
    S n = 0;
    for (const auto x : ans) {
        if (n && ans[n - 1].exponent == x.exponent) ans[n - 1].coefficient += x.coefficient;
        else ans[n++] = x;
    }
    ans.resize(n);
    return n <= cfg.max_output ? Status::exact : Status::output_limit;
}

// Intervals row_i + [min(col),max(col)] are disjoint iff every adjacent
// row gap exceeds the full column span. In that case all |A|*|B| terms
// are distinct and can be emitted in order without a sort or heap.
inline bool separated_rows(const std::vector<Term>& rows,const std::vector<Term>& cols){
    const U span=cols.back().exponent-cols.front().exponent;
    for(S i=1;i<rows.size();++i)
        if(rows[i].exponent-rows[i-1].exponent<=span)return false;
    return true;
}

enum class DirectShape { ordered, square, shared_support };

inline W triangular_work(S n) { return W(n)*(W(n)+1)/2; }

inline DirectShape direct_shape(const std::vector<Term>& a,const std::vector<Term>& b) {
    if(a.size()!=b.size())return DirectShape::ordered;
    auto shape=DirectShape::square;
    for(S i=0;i<a.size();++i){
        if(a[i].exponent!=b[i].exponent)return DirectShape::ordered;
        if(a[i].coefficient!=b[i].coefficient)shape=DirectShape::shared_support;
    }
    return shape;
}

inline Status direct_triangle(const std::vector<Term>& a,const std::vector<Term>& b,
                              const Options& cfg,std::vector<Term>& ans,DirectShape shape) {
    ans.reserve(static_cast<S>(triangular_work(a.size())));
    if(shape==DirectShape::square){
        // Both oriented off-diagonal products coincide. Their combined
        // coefficient is bounded by the already checked total product mass.
        for(S i=0;i<a.size();++i){
            const auto x=a[i];
            ans.push_back({x.exponent+x.exponent,x.coefficient*x.coefficient});
            for(S j=i+1;j<a.size();++j){
                const auto y=a[j];
                const U c=x.coefficient*y.coefficient;
                ans.push_back({x.exponent+y.exponent,c+c});
            }
        }
    }else if(shape==DirectShape::shared_support){
        // a_i b_j + a_j b_i uses one multiplication after diagonals.
        // The intermediate product is at most (sum a)(sum b), and it
        // is at least diag[i]+diag[j] because all weights are positive.
        std::vector<U> diag(a.size());
        for(S i=0;i<a.size();++i)diag[i]=a[i].coefficient*b[i].coefficient;
        for(S i=0;i<a.size();++i){
            const auto x=a[i];
            const U bi=b[i].coefficient;
            ans.push_back({x.exponent+x.exponent,diag[i]});
            for(S j=i+1;j<a.size();++j){
                const auto y=a[j];
                const U c=(x.coefficient+y.coefficient)*(bi+b[j].coefficient)-diag[i]-diag[j];
                ans.push_back({x.exponent+y.exponent,c});
            }
        }
    }
    if (!std::is_sorted(ans.begin(), ans.end(), by_exponent))
        std::sort(ans.begin(), ans.end(), by_exponent);
    S n = 0;
    for (const auto x : ans) {
        if (n && ans[n - 1].exponent == x.exponent) ans[n - 1].coefficient += x.coefficient;
        else ans[n++] = x;
    }
    ans.resize(n);
    return n <= cfg.max_output ? Status::exact : Status::output_limit;
}

inline bool try_direct_triangle(const std::vector<Term>& a,const std::vector<Term>& b,
                                const Options& cfg,Result& result) {
    if(a.size()!=b.size()||a.size()<2||triangular_work(a.size())>cfg.max_pair_products)return false;
    const auto shape=direct_shape(a,b);
    if(shape==DirectShape::ordered)return false;
    result.method=Method::direct;
    result.status=direct_triangle(a,b,cfg,result.terms,shape);
    return true;
}

struct Plan {
    U radix = 0;
    U packed_stride = 1, low_step = 1;
    S a = 0, b = 0;
    [[nodiscard]] S size() const { return a ? a + b - 1 : 0; }
    [[nodiscard]] S pack(U x) const {
        return radix ? static_cast<S>((x / radix) * packed_stride + (x % radix) / low_step)
                     : static_cast<S>(x);
    }
    [[nodiscard]] U unpack(S x) const {
        return radix ? static_cast<U>(x / packed_stride) * radix + (x % packed_stride) * low_step
                     : static_cast<U>(x);
    }
};

inline Plan dense_plan(const std::vector<Term>& a, const std::vector<Term>& b, S limit) {
    Plan best;
    const U ar = a.back().exponent, br = b.back().exponent;
    if (W(ar) + br + 1 <= limit)
        return {0, 1, 1, static_cast<S>(ar + 1), static_cast<S>(br + 1)};
    // A few long-gap distances/suffix starts as candidate radices. Decoding
    // is injective only when the combined low digit stays below the radix.
    if (!limit) return best;
    std::array<U,16> candidates{};
    S count = 0;
    for (const auto* xs : {&a, &b}) {
        std::array<std::pair<U,U>,4> gaps{};
        for (S i = 1; i < xs->size(); ++i) {
            const U x = (*xs)[i].exponent, gap = x - (*xs)[i - 1].exponent;
            if (gap <= gaps.back().first) continue;
            gaps.back() = {gap, x};
            for (S j = gaps.size() - 1; j && gaps[j] > gaps[j - 1]; --j)
                std::swap(gaps[j], gaps[j - 1]);
        }
        for (const auto& [gap,x] : gaps) {
            candidates[count++] = gap;
            candidates[count++] = x;
        }
    }
    std::sort(candidates.begin(), candidates.end());
    for (S c = 0; c < candidates.size(); ++c) {
        const U radix = candidates[c];
        if (radix < 2 || (c && radix == candidates[c - 1])) continue;
        const W rows = W(ar / radix) + br / radix + 1;
        if (rows > limit) continue;
        U lo_a = 0, lo_b = 0, low_step = 0;
        const auto inspect = [&](const std::vector<Term>& xs, U& hi) {
            for (const auto x : xs) {
                const U lo = x.exponent % radix;
                hi = std::max(hi,lo);
                if (low_step != 1) low_step = std::gcd(low_step,lo);
            }
        };
        inspect(a,lo_a); inspect(b,lo_b);
        if (!low_step) low_step=1;
        const W lo_sum = W(lo_a) + lo_b;
        if (lo_sum >= radix) continue;
        const W stride = lo_sum/low_step+1;
        if (stride > limit / rows) continue;
        Plan p{radix, static_cast<U>(stride), low_step, 0, 0};
        for (const auto x : a) p.a = std::max(p.a, p.pack(x.exponent) + 1);
        for (const auto x : b) p.b = std::max(p.b, p.pack(x.exponent) + 1);
        if (!best.a || p.size() < best.size()) best = p;
    }
    return best;
}


// Every digit is validated on both input supports. The high digit is
// multiplied by the entire packed *output* span of the remaining digits.
// This preserves integer sums exactly, not just residues of these sums.
struct MixedPlan {
    struct Digit { U radix=0; S stride=0; };
    static constexpr unsigned max_splits=3;
    std::array<Digit,max_splits> digits{};
    unsigned depth=0;
    U low_step=1;
    S a=0,b=0;
    [[nodiscard]] S size()const{return a?a+b-1:0;}
    [[nodiscard]] S pack(U x)const{
        S packed=0;
        for(unsigned i=0;i<depth;++i){
            const auto [radix,stride]=digits[i];
            packed+=static_cast<S>(x/radix)*stride;
            x%=radix;
        }
        return packed+static_cast<S>(x/low_step);
    }
    [[nodiscard]] U unpack(S x)const{
        std::array<S,max_splits> quotient{};
        for(unsigned i=0;i<depth;++i){
            quotient[i]=x/digits[i].stride;
            x%=digits[i].stride;
        }
        U exponent=static_cast<U>(x)*low_step;
        for(unsigned i=depth;i-->0;)exponent+=static_cast<U>(quotient[i])*digits[i].radix;
        // Only nonzero packed output indices are decoded; each is a sum
        // of two input exponents, whose maximum was checked on entry.
        return exponent;
    }
};

struct GapPattern {
    U gap=0,first=0,last=0,positions=0,period=0;
};

inline void mixed_gap_patterns(std::span<const U> x,std::span<GapPattern,4> rows){
    for(S i=1;i<x.size();++i){
        const U y=x[i],d=y-x[i-1];
        auto it=rows.begin();
        while(it!=rows.end()&&it->gap>d)++it;
        if(it==rows.end())continue;
        if(it->gap==d){
            if(it->period!=1)it->period=std::gcd(it->period,y-it->last);
            if(it->positions!=1)it->positions=std::gcd(it->positions,y);
            it->last=y;
        }else{
            for(auto j=rows.end()-1;j!=it;--j)*j=*(j-1);
            *it={d,y,y,y,0};
        }
    }
}

inline MixedPlan mixed_plan_search(std::span<const U> a,std::span<const U> b,S limit,
                                   unsigned splits,S& budget){
    const W units=W(a.size())+b.size();
    if(units-1>limit||units>budget)return {};
    budget-=static_cast<S>(units);
    const U ar=a.back(),br=b.back();
    U step=0;
    for(U x:a){step=std::gcd(step,x);if(step==1)break;}
    if(step!=1)for(U x:b){step=std::gcd(step,x);if(step==1)break;}
    if(!step)step=1;
    if(W(ar/step)+br/step+1<=limit){
        MixedPlan p;
        p.low_step=step;p.a=static_cast<S>(ar/step+1);p.b=static_cast<S>(br/step+1);
        return p;
    }
    if(!splits)return {};

    std::array<GapPattern,8> patterns{};
    mixed_gap_patterns(a,std::span<GapPattern,4>(patterns.data(),4));
    mixed_gap_patterns(b,std::span<GapPattern,4>(patterns.data()+4,4));
    std::sort(patterns.begin(),patterns.end(),[](const auto& x,const auto& y){return x.gap>y.gap;});
    std::array<U,32> tries{};
    S count=0;
    for(const auto& p:patterns) for(U q:{p.period,p.first,p.positions,p.gap}){
        if(q<2||q>std::max(ar,br))continue;
        if(std::find(tries.begin(),tries.begin()+static_cast<std::ptrdiff_t>(count),q)
           ==tries.begin()+static_cast<std::ptrdiff_t>(count))tries[count++]=q;
    }
    std::vector<U> lo_a,lo_b;
    for(S at=0;at<count;++at){
        const U radix=tries[at],ah=ar/radix,bh=br/radix;
        const W rows=W(ah)+bh+1;
        if(rows>limit||units>budget)continue;
        budget-=static_cast<S>(units);
        const S lowlimit=limit/static_cast<S>(rows);
        if(lo_a.capacity()<a.size())lo_a.reserve(a.size());
        if(lo_b.capacity()<b.size())lo_b.reserve(b.size());
        lo_a.clear();lo_b.clear();
        U max_a=0,max_b=0;
        bool carry=false;
        for(S i=0;i<a.size()||i<b.size();++i){
            if(i<a.size()){
                const U q=a[i]%radix;
                lo_a.push_back(q);max_a=std::max(max_a,q);
            }
            if(i<b.size()){
                const U q=b[i]%radix;
                lo_b.push_back(q);max_b=std::max(max_b,q);
            }
            if(max_a>=radix-max_b){carry=true;break;}
        }
        if(carry)continue;
        const auto unique=[](std::vector<U>& x){
            std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());
        };
        unique(lo_a);unique(lo_b);
        auto p=mixed_plan_search(lo_a,lo_b,lowlimit,splits-1,budget);
        if(!p.a)continue;
        const S stride=p.size();
        for(unsigned i=p.depth;i>0;--i)p.digits[i]=p.digits[i-1];
        p.digits[0]={radix,stride};++p.depth;
        p.a+=static_cast<S>(ah)*stride;p.b+=static_cast<S>(bh)*stride;
        return p;
    }
    return {};
}

inline MixedPlan mixed_dense_plan(const std::vector<Term>& a,const std::vector<Term>& b,S limit){
    if(W(a.size())+b.size()-1>limit)return {};
    const W units=W(a.size())+b.size();
    S budget=static_cast<S>(std::min<W>(std::numeric_limits<S>::max(),32*units));
    std::vector<U> x,y;
    x.reserve(a.size());y.reserve(b.size());
    for(const auto t:a)x.push_back(t.exponent);
    for(const auto t:b)y.push_back(t.exponent);
    return mixed_plan_search(x,y,limit,MixedPlan::max_splits,budget);
}

template<U P, U G>
std::vector<U> dense_one(std::span<const U> a, std::span<const U> b) {
    const S out = a.size() + b.size() - 1, n = std::bit_ceil(out);
    const auto r = convolution64_detail::roots<P,G>(n);
    std::vector<F> x(n), y(n);
    for (S i = 0; i < a.size(); ++i) x[i] = static_cast<F>(a[i]);
    for (S i = 0; i < b.size(); ++i) y[i] = static_cast<F>(b[i]);
    convolution64_detail::forward<P>(x,r);
    convolution64_detail::forward<P>(y,r);
    for (S i = 0; i < n; ++i) x[i] = static_cast<F>(U(x[i]) * y[i] % P);
    convolution64_detail::inverse<P>(x,r);
    return std::vector<U>(x.begin(), x.begin() + static_cast<std::ptrdiff_t>(out));
}

// Defined with the vector kernels below; reuse the same checked CRT for a
// single verified packed product requested by the ordinary dispatcher.
inline std::vector<U> lift_dense_numbers(const std::vector<U>&, const std::vector<U>&,W);

template<class Packing>
inline Status dense(const std::vector<Term>& a, const std::vector<Term>& b,
                    const Packing& p, W coefficient_bound, S limit, std::vector<Term>& ans) {
    std::vector<U> x(p.a), y(p.b);
    for (const auto u : a) x[p.pack(u.exponent)] = u.coefficient;
    for (const auto u : b) y[p.pack(u.exponent)] = u.coefficient;
    constexpr U mod = 998244353;
    // Bound on each coefficient, not on the total mass.
    const auto conv = x.size()+y.size()>=2048 ? lift_dense_numbers(x,y,coefficient_bound)
                    : coefficient_bound < mod ? dense_one<mod,3>(x,y) : convolution_wrap_u64(x,y);
    for (S i = 0; i < conv.size(); ++i) if (conv[i]) {
        if (ans.size() == limit) return Status::output_limit;
        ans.push_back({p.unpack(i), conv[i]});
    }
    return Status::exact;
}

// A dense local span does not require the offsets of different clusters to
// share any radix or cadence. Translate, multiply, and merge each tile pair.
struct Tile {
    S first,last,span;
    U origin,mass,peak,factor;
};
struct TiledPlan {
    std::vector<Tile> a,b;
    S n=0,slots=0;
    unsigned moduli=0;
    U step=1;
};

inline std::vector<Tile> make_tiles(const std::vector<Term>& a,S width,U step) {
    std::vector<Tile> out;
    for(S i=0;i<a.size();) {
        const U origin=a[i].exponent;
        S j=i+1;
        U mass=a[i].coefficient,peak=mass,factor=mass;
        S span=1;
        while(j<a.size()) {
            const U delta=a[j].exponent-origin;
            const U k=step==1 ? delta : delta/step;
            if(k>=width || (step!=1 && k*step!=delta))break;
            span=static_cast<S>(k+1);
            mass+=a[j].coefficient;
            if(factor!=1)factor=std::gcd(factor,a[j].coefficient);
            peak=std::max(peak,a[j++].coefficient);
        }
        out.push_back({i,j,span,origin,mass/factor,peak/factor,factor});
        i=j;
    }
    return out;
}

inline TiledPlan tiled_plan_with_step(const std::vector<Term>& a,const std::vector<Term>& b,
                                      const Options& opts,S dense_limit,U step) {
    constexpr U p0=convolution64_detail::p0,p1=convolution64_detail::p1;
    const W pairs=W(a.size())*b.size();
    const S cap=std::min({S(2048),dense_limit,opts.max_transform});
    const S slots_cap=static_cast<S>(std::min(W(1'250'000),W(opts.max_output)*3));
    TiledPlan best;
    const W lower=W(a.size())+b.size()-1;
    if(cap<32 || pairs<=opts.max_pair_products || slots_cap<64 || lower>slots_cap) return best;
    // The maximal width minimizes the number of tiles (greedy interval
    // coverage). Reject uniformly sparse data without building trial vectors.
    const auto fewest=[&](const std::vector<Term>& x) {
        S count=0;
        for(S i=0;i<x.size();) {
            ++count;
            const U origin=x[i++].exponent;
            while(i<x.size()) {
                const U delta=x[i].exponent-origin;
                const U k=step==1 ? delta : delta/step;
                if(k>=cap || (step!=1 && k*step!=delta))break;
                ++i;
            }
        }
        return count;
    };
    const W least_pairs=W(fewest(a))*fewest(b);
    if(least_pairs>slots_cap || pairs/least_pairs<32) return best;
    const S nl=static_cast<S>(lower);
    W best_cost=std::min(W(25'000'000),W(128)*nl*std::bit_width(nl))+1;
    const auto stats=[](const std::vector<Tile>& ts) {
        std::array<U,3> r{};
        for(const auto& t:ts) {
            r[0]=std::max(r[0],U(t.span));r[1]=std::max(r[1],t.mass);r[2]=std::max(r[2],t.peak);
        }
        return r;
    };
    for(S width=16;width<=cap;width*=2) {
        auto x=make_tiles(a,width,step), y=make_tiles(b,width,step);
        const W m=W(x.size())*y.size();
        if(m>slots_cap || pairs/m<32) continue;
        const auto t=stats(x),u=stats(y);
        const S span=static_cast<S>(t[0]+u[0]-1),n=std::bit_ceil(span);
        if(n<8 || n>cap || m>slots_cap/span) continue;
        const W bound=std::min(W(t[1])*u[2],W(t[2])*u[1]);
        const unsigned fields=bound<p0 ? 1 : bound<W(p0)*p1 ? 2 : 3;
        const W cost=(m+W(x.size())+y.size())*n*(std::bit_width(n)-1)*fields;
        if(cost>=best_cost) continue;
        best_cost=cost; best={std::move(x),std::move(y),n,static_cast<S>(m*span),fields,step};
    }
    return best;
}

inline std::array<U,4> common_local_gaps(const std::vector<Term>& x) {
    struct Item { U gap=0; S votes=0; };
    std::array<Item,4> cand{};
    for(S i=1;i<x.size();++i) {
        const U d=x[i].exponent-x[i-1].exponent;
        if(d<=1)continue;
        auto j=std::find_if(cand.begin(),cand.end(),[&](Item t){return t.votes&&t.gap==d;});
        if(j!=cand.end()){++j->votes;continue;}
        j=std::find_if(cand.begin(),cand.end(),[](Item t){return !t.votes;});
        if(j!=cand.end())*j={d,1};
        else for(auto& t:cand)--t.votes;
    }
    for(auto& t:cand) if(!t.votes)t.gap=0;
    for(auto& t:cand)t.votes=0;
    for(S i=1;i<x.size();++i){
        const U d=x[i].exponent-x[i-1].exponent;
        for(auto& t:cand)if(t.gap==d)++t.votes;
    }
    std::sort(cand.begin(),cand.end(),[](Item x,Item y){return x.votes>y.votes;});
    std::array<U,4> ans{};
    for(S i=0;i<cand.size();++i)if(cand[i].votes>=std::max(S(4),x.size()/16))ans[i]=cand[i].gap;
    return ans;
}
inline TiledPlan tiled_plan(const std::vector<Term>& a,const std::vector<Term>& b,
                            const Options& opts,S dense_limit) {
    if(auto p=tiled_plan_with_step(a,b,opts,dense_limit,1);p.n)return p;
    if(std::min(a.size(),b.size())<32 || std::min(dense_limit,opts.max_transform)<32
       || W(a.size())+b.size()-1>W(opts.max_output)*3)return {};
    const auto xa=common_local_gaps(a),xb=common_local_gaps(b);
    std::array<U,24> ds{};
    S cnt=0;
    const auto take=[&](U d){
        if(d>1&&std::find(ds.begin(),ds.begin()+static_cast<std::ptrdiff_t>(cnt),d)
           ==ds.begin()+static_cast<std::ptrdiff_t>(cnt))ds[cnt++]=d;
    };
    for(U u:xa)take(u);
    for(U v:xb)take(v);
    for(U u:xa)if(u)for(U v:xb)if(v)take(std::gcd(u,v));
    const auto fits=[](const std::vector<Term>& x,U d) {
        S count=0;
        for(S i=1;i<x.size();++i)count+=(x[i].exponent-x[i-1].exponent)%d==0;
        return count>=x.size()/2;
    };
    unsigned tried=0;
    for(S i=0;i<cnt&&tried<4;++i) {
        const U d=ds[i];
        if(!fits(a,d)||!fits(b,d))continue;
        ++tried;
        if(auto p=tiled_plan_with_step(a,b,opts,dense_limit,d);p.n)return p;
    }
    return {};
}

template<U P,U G> struct TileField {
    std::vector<F> roots;
    std::vector<std::vector<F>> sa,sb;
    void build(const std::vector<Term>& a,const std::vector<Term>& b,const TiledPlan& p) {
        roots=convolution64_detail::roots<P,G>(p.n);
        const auto take=[&](const std::vector<Term>& x,const std::vector<Tile>& ts) {
            std::vector<std::vector<F>> out;
            out.reserve(ts.size());
            for(const auto& t:ts) {
                auto& v=out.emplace_back(p.n);
                for(S i=t.first;i<t.last;++i) {
                    const U delta=x[i].exponent-t.origin;
                    const U c=t.factor==1 ? x[i].coefficient : x[i].coefficient/t.factor;
                    v[p.step==1 ? delta : delta/p.step]=static_cast<F>(c%P);
                }
                convolution64_detail::forward<P>(v,roots);
            }
            return out;
        };
        sa=take(a,p.a);
        sb=take(b,p.b);
    }
    void product(S i,S j,std::vector<F>& out)const {
        const auto& x=sa[i];const auto& y=sb[j];
        for(S k=0;k<out.size();++k)out[k]=static_cast<F>(U(x[k])*y[k]%P);
        convolution64_detail::inverse<P>(out,roots);
    }
};

struct TileProfiles {
    std::vector<Tile> reps;
    std::vector<S> id;
};
inline TileProfiles tile_profiles(const std::vector<Term>& a,const std::vector<Tile>& ts) {
    TileProfiles r;
    r.id.resize(ts.size());
    std::iota(r.id.begin(),r.id.end(),S(0));
    const auto cmp=[&](const Tile& x,const Tile& y){
        if(x.last-x.first!=y.last-y.first)return x.last-x.first<y.last-y.first?-1:1;
        if(x.span!=y.span)return x.span<y.span?-1:1;
        for(S i=0;i<x.last-x.first;++i){
            const U u=a[x.first+i].exponent-x.origin,v=a[y.first+i].exponent-y.origin;
            if(u!=v)return u<v?-1:1;
            const U c=x.factor==1?a[x.first+i].coefficient:a[x.first+i].coefficient/x.factor;
            const U d=y.factor==1?a[y.first+i].coefficient:a[y.first+i].coefficient/y.factor;
            if(c!=d)return c<d?-1:1;
        }
        return 0;
    };
    // Look for repetitions before doing any complete lexicographic sort.
    bool promising=false;
    if(ts.size()>=4&&ts.size()<=4096){
        const S step=std::max(S(1),ts.size()/16);
        for(S i=0;i<ts.size()&&!promising;i+=step)
            for(S j=0;j<i;j+=step)if(cmp(ts[i],ts[j])==0){promising=true;break;}
    }
    if(!promising){r.reps=ts;return r;}
    std::vector<S> order=r.id;
    std::sort(order.begin(),order.end(),[&](S x,S y){return cmp(ts[x],ts[y])<0;});
    for(S i:order){
        if(r.reps.empty()||cmp(r.reps.back(),ts[i]))r.reps.push_back(ts[i]);
        r.id[i]=r.reps.size()-1;
    }
    return r;
}

inline Status tiled(const std::vector<Term>& a,const std::vector<Term>& b,
                    const TiledPlan& p,S limit,std::vector<Term>& ans) {
    using namespace convolution64_detail;
    constexpr U inv0=power<p1>(p0,p1-2),inv01=power<p2>(p01%p2,p2-2);
    auto pa=tile_profiles(a,p.a),pb=tile_profiles(b,p.b);
    TiledPlan spectral{std::move(pa.reps),std::move(pb.reps),p.n,0,p.moduli,p.step};
    TileField<p0,3> a0;TileField<p1,11> a1;TileField<p2,3> a2;
    a0.build(a,b,spectral);
    if(p.moduli>=2)a1.build(a,b,spectral);
    if(p.moduli>=3)a2.build(a,b,spectral);
    std::vector<F> r0(p.n),r1(p.n),r2(p.n);
    const S signatures=spectral.a.size()*spectral.b.size();
    const bool cache=signatures<=p.a.size()*p.b.size()/4 && signatures<=(S(1)<<18)/p.n;
    std::vector<std::vector<U>> products(cache?signatures:0);
    std::vector<U> scratch(p.n);
    struct Pair {U origin; S i,j;};
    std::vector<Pair> ps;
    ps.reserve(p.a.size()*p.b.size());
    for(S i=0;i<p.a.size();++i)for(S j=0;j<p.b.size();++j)
        ps.push_back({p.a[i].origin+p.b[j].origin,i,j});
    std::sort(ps.begin(),ps.end(),[](const Pair& x,const Pair& y){return x.origin<y.origin;});
    const auto span=[&](const Pair& x){return p.a[x.i].span+p.b[x.j].span-1;};
    bool disjoint=true;
    for(S i=1;i<ps.size();++i)
        if(W(ps[i].origin-ps[i-1].origin)<=W(span(ps[i-1])-1)*p.step){disjoint=false;break;}
    ans.reserve(disjoint ? std::min(p.slots,limit) : p.slots);
    for(const auto [origin,i,j]:ps) {
        const S ai=pa.id[i],bj=pb.id[j],key=ai*spectral.b.size()+bj;
        const S end=p.a[i].span+p.b[j].span-1;
        const auto eval=[&](std::vector<U>& out){
            a0.product(ai,bj,r0);
            if(p.moduli>=2)a1.product(ai,bj,r1);
            if(p.moduli>=3)a2.product(ai,bj,r2);
            for(S k=0;k<end;++k){
                U val=r0[k];
                if(p.moduli>=2)val+=p0*((r1[k]+p1-val%p1)*inv0%p1);
                if(p.moduli>=3){
                    const U d=(r2[k]+p2-val%p2)*inv01%p2;
                    val=static_cast<U>(W(val)+W(p01)*d);
                }
                out[k]=val;
            }
        };
        const U* out=nullptr;
        if(cache){
            auto& entry=products[key];
            if(entry.empty()){entry.resize(end);eval(entry);}
            out=entry.data();
        }else{eval(scratch);out=scratch.data();}
        const U scale=p.a[i].factor*p.b[j].factor;
        for(S k=0;k<end;++k) if(const U val=out[k]) {
            if(disjoint && ans.size()==limit)return Status::output_limit;
            ans.push_back({origin+U(k)*p.step,val*scale});
        }
    }
    if(disjoint)return Status::exact;
    std::sort(ans.begin(),ans.end(),by_exponent);
    S n=0;
    for(const auto t:ans) {
        if(n && ans[n-1].exponent==t.exponent)ans[n-1].coefficient+=t.coefficient;
        else ans[n++]=t;
    }
    ans.resize(n);
    return n<=limit ? Status::exact : Status::output_limit;
}

// Interleaved arithmetic ladders can have different residues and create
// carries. Split by verified residues, not by adjacent runs; each pair
// is still a linear convolution translated by its original two origins.
struct LadderPlan {
    std::vector<Term> a,b;
    TiledPlan tiles;
};
inline std::array<U,7> ladder_periods(const std::vector<Term>& x) {
    std::array<U,7> out{};
    if(x.size()<128)return out;
    for(S lag=2;lag<=8;++lag){
        const S stride=(x.size()-lag)/64;
        U candidate=0;unsigned votes=0,same=0;
        for(S i=0;i<64;++i){
            const S j=i*stride;
            const U d=x[j+lag].exponent-x[j].exponent;
            if(!votes){candidate=d;votes=1;}
            else if(d==candidate)++votes;
            else --votes;
        }
        for(S i=0;i<64;++i){
            const S j=i*stride;
            same+=x[j+lag].exponent-x[j].exponent==candidate;
        }
        if(same>32&&candidate>1)out[lag-2]=candidate;
    }
    return out;
}
inline LadderPlan ladder_plan(const std::vector<Term>& a,const std::vector<Term>& b,const Options& opts,S limit) {
    constexpr S groups_cap=8;
    if(std::min(a.size(),b.size())<2048)return {};
    const S slots_cap=static_cast<S>(std::min(W(1'250'000),W(opts.max_output)*3));
    const S length_cap=std::min(limit,opts.max_transform);
    if(W(a.size())+b.size()-1>slots_cap || length_cap<std::min(a.size(),b.size())/groups_cap)return {};
    const auto pa=ladder_periods(a),pb=ladder_periods(b);
    std::array<U,14> steps{};
    S nsteps=0;
    const auto add=[&](U d){
        if(!d)return;
        for(S i=0;i<nsteps;++i)if(steps[i]==d)return;
        if(nsteps==steps.size())return;
        S j=nsteps++;
        while(j&&steps[j-1]>d){steps[j]=steps[j-1];--j;}
        steps[j]=d;
    };
    for(U d:pa)add(d);
    for(U d:pb)add(d);
    // Prefer smaller verified periods: larger multiples need more groups.
    for(S i=0;i<std::min(S(4),nsteps);++i){
        const U d=steps[i];
        struct Lane {
            U residue=0, origin=0, high=0, mass=0, peak=0, factor=0;
            S size=0;
        };
        struct Side { std::array<Lane,groups_cap> lanes{}; S count=0,span=0; U mass=0,peak=0; };
        const auto inspect=[&](const std::vector<Term>& xs){
            Side z;
            for(auto t:xs){
                const U r=t.exponent%d;
                S j=0;while(j<z.count&&z.lanes[j].residue!=r)++j;
                if(j==z.count){
                    if(j==z.lanes.size())return Side{};
                    ++z.count;z.lanes[j].residue=r;z.lanes[j].origin=t.exponent;
                }
                auto& lane=z.lanes[j];
                ++lane.size;
                lane.high=t.exponent;
                lane.mass+=t.coefficient;lane.peak=std::max(lane.peak,t.coefficient);
                if(lane.factor!=1)lane.factor=std::gcd(lane.factor,t.coefficient);
            }
            for(S j=0;j<z.count;++j){
                const auto& lane=z.lanes[j];
                const U width=(lane.high-lane.origin)/d;
                if(width>=length_cap)return Side{};
                z.span=std::max(z.span,static_cast<S>(width+1));
                z.mass=std::max(z.mass,lane.mass/lane.factor);
                z.peak=std::max(z.peak,lane.peak/lane.factor);
            }
            return z;
        };
        const auto x=inspect(a),y=inspect(b);
        const S ca=x.count,cb=y.count;
        if(!ca||!cb||(ca==1&&cb==1))continue;
        const S span=x.span+y.span-1,n=std::bit_ceil(span);
        if(n>length_cap||ca*cb>slots_cap/span)continue;
        const W input=W(a.size())+b.size();
        const W bound=std::min(W(x.mass)*y.peak,W(y.mass)*x.peak);
        using namespace convolution64_detail;
        const unsigned fields=bound<p0?1:bound<W(p0)*p1?2:3;
        const W work=(ca+cb+ca*cb)*W(n)*std::bit_width(n)*fields;
        if(work>std::min(W(36'000'000),128*input*std::bit_width(static_cast<S>(input))))continue;
        LadderPlan p;p.tiles.step=d;
        const auto build=[&](const std::vector<Term>& xs,const Side& z,
                             std::vector<Term>& packed,std::vector<Tile>& tiles){
            std::array<S,groups_cap> position{};
            packed.resize(xs.size());
            S start=0;
            for(S j=0;j<z.count;++j){
                const auto& u=z.lanes[j];
                const auto width=static_cast<S>((u.high-u.origin)/d+1);
                position[j]=start;
                tiles.push_back({start,start+u.size,width,u.origin,u.mass/u.factor,u.peak/u.factor,u.factor});
                start+=u.size;
            }
            for(auto t:xs){
                const U r=t.exponent%d;
                S j=0;while(z.lanes[j].residue!=r)++j;
                packed[position[j]++]=t;
            }
        };
        build(a,x,p.a,p.tiles.a);build(b,y,p.b,p.tiles.b);
        p.tiles.n=n;p.tiles.slots=ca*cb*span;p.tiles.moduli=fields;
        return p;
    }
    return {};
}

// A bounded number of wide outliers can spoil every whole-input packing.
// Find one dense progression on each side, then handle their complement by
// positive direct products. A failed probe does not change the fold schedule.
constexpr S core_outliers=8;
struct CoreWindow { U lo=0, hi=0; S kept=0; };
using CoreWindows=std::array<CoreWindow,core_outliers+1>;
inline CoreWindows core_windows(const std::vector<Term>& a,U step) {
    CoreWindows result{};
    U residue=0;
    const auto mod=[step](U e){return step==1?0:e%step;};
    if(step!=1){
        S votes=0;
        for(auto t:a){
            const U r=mod(t.exponent);
            if(!votes){residue=r;votes=1;}
            else if(r==residue)++votes;
            else --votes;
        }
    }
    std::array<U,core_outliers+1> first{},last{};
    S matching=0;
    for(auto t:a) if(mod(t.exponent)==residue){
        if(matching<first.size())first[matching]=t.exponent;
        ++matching;
    }
    const S missed=a.size()-matching;
    if(missed>core_outliers || matching<=core_outliers) return result;
    S count=0;
    for(auto it=a.rbegin();it!=a.rend()&&count<last.size();++it)
        if(mod(it->exponent)==residue)last[count++]=it->exponent;
    for(S k=0;k<=core_outliers-missed;++k){
        for(S l=0;l<=k;++l){
            auto& z=result[missed+k];
            const U lo=first[l],hi=last[k-l];
            if(!z.kept || hi-lo<z.hi-z.lo) z={lo,hi,matching-k};
        }
    }
    return result;
}
struct CorePlan { CoreWindow a,b; U step=1; S cross=0; W cost=0; };
inline CorePlan outlier_plan(const std::vector<Term>& a,const std::vector<Term>& b,const Options& opts,S span_limit) {
    if(std::min(a.size(),b.size())<2048||opts.max_pair_products<std::min(a.size(),b.size()))return {};
    const W input=W(a.size())+b.size(),pairs=W(a.size())*b.size();
    const W budget=std::min(W(opts.max_pair_products),input*4);
    const S width_cap=std::min(span_limit,opts.max_transform);
    // A core always contains at least this many distinct quotient positions.
    if(!width_cap || W(a.size()-core_outliers)+b.size()-core_outliers-1>width_cap)return {};
    CorePlan best;
    const auto probe=[&](U step){
        const auto x=core_windows(a,step),y=core_windows(b,step);
        for(const auto u:x)if(u.kept)for(const auto v:y)if(v.kept){
            const W cross=pairs-W(u.kept)*v.kept;
            const W width=W((u.hi-u.lo)/step)+(v.hi-v.lo)/step+1;
            if(!cross || cross>budget || width>width_cap || width>input*8)continue;
            const S n=std::bit_ceil(static_cast<S>(width));
            if(n>opts.max_transform)continue;
            const W score=W(n)*std::bit_width(n)+cross*std::bit_width(static_cast<S>(cross));
            if(!best.a.kept||score<best.cost)best={u,v,step,static_cast<S>(cross),score};
        }
    };
    probe(1);
    if(best.a.kept)return best;
    const auto x=common_local_gaps(a),y=common_local_gaps(b);
    std::array<U,24> candidates{};
    S count=0;
    const auto take=[&](U d){
        if(d<=1)return;
        for(S i=0;i<count;++i)if(candidates[i]==d)return;
        candidates[count++]=d;
    };
    for(U d:x)take(d);
    for(U d:y)take(d);
    for(U d:x)if(d)for(U e:y)if(e)take(std::gcd(d,e));
    for(S i=0;i<count && i<4;++i)probe(candidates[i]);
    return best;
}
inline Status outlier_dense(const std::vector<Term>& a,const std::vector<Term>& b,
                            const CorePlan& p,S limit,std::vector<Term>& out) {
    std::vector<Term> x,y,a_out,b_out;
    x.reserve(p.a.kept);y.reserve(p.b.kept);
    U sx=0,sy=0,mx=0,my=0,gx=0,gy=0;
    const auto split=[&](const std::vector<Term>& src,CoreWindow w,std::vector<Term>& in,
                         std::vector<Term>& rest,U& sum,U& peak,U& factor){
        for(auto t:src){
            if(t.exponent>=w.lo&&t.exponent<=w.hi&&(t.exponent-w.lo)%p.step==0){
                in.push_back({(t.exponent-w.lo)/p.step,t.coefficient});
                sum+=t.coefficient;peak=std::max(peak,t.coefficient);
                if(factor!=1)factor=std::gcd(factor,t.coefficient);
            }else rest.push_back(t);
        }
        if(factor!=1){
            for(auto& t:in)t.coefficient/=factor;
            sum/=factor;peak/=factor;
        }
    };
    split(a,p.a,x,a_out,sx,mx,gx);split(b,p.b,y,b_out,sy,my,gy);
    const Plan dense_p{0,1,1,static_cast<S>(x.back().exponent+1),static_cast<S>(y.back().exponent+1)};
    std::vector<Term> main;
    if(dense(x,y,dense_p,std::min(W(mx)*sy,W(my)*sx),limit,main)==Status::output_limit)
        return Status::output_limit;
    const U ab=p.a.lo+p.b.lo;
    for(auto& t:main){t.exponent=ab+t.exponent*p.step;t.coefficient*=gx*gy;}
    std::vector<Term> extra;
    extra.reserve(p.cross);
    for(auto t:a_out)for(auto u:b)extra.push_back({t.exponent+u.exponent,t.coefficient*u.coefficient});
    for(auto t:b_out)for(auto u:x)
        extra.push_back({t.exponent+p.a.lo+u.exponent*p.step,t.coefficient*(u.coefficient*gx)});
    std::sort(extra.begin(),extra.end(),by_exponent);
    out.reserve(main.size()+std::min(extra.size(),limit-main.size()));
    S j=0,k=0;
    const auto emit=[&](Term t){
        if(!out.empty()&&out.back().exponent==t.exponent){out.back().coefficient+=t.coefficient;return true;}
        if(out.size()==limit)return false;
        out.push_back(t);
        return true;
    };
    while(j<main.size()||k<extra.size()){
        const Term t=k==extra.size()||(j<main.size()&&main[j].exponent<extra[k].exponent)
           ? main[j++] : extra[k++];
        if(!emit(t))return Status::output_limit;
    }
    return Status::exact;
}

// Identical weighted short blocks can be factored into a shared local
// polynomial and a polynomial of their origins. Combine repeated sums of
// origins before expanding the shared local product.
struct FactoredTiles {
    std::vector<Term> origins, shape;
    U mass=0,peak=0;
};
inline FactoredTiles factor_tiles(const std::vector<Term>& xs,S width) {
    const auto tiles=make_tiles(xs,width,1);
    if(tiles.size()<4 || tiles.size()>4096)return {};
    const auto& first=tiles.front();
    if(first.last-first.first<8)return {};
    FactoredTiles result;
    result.shape.reserve(first.last-first.first);
    result.origins.reserve(tiles.size());
    result.mass=first.mass;result.peak=first.peak;
    for(S i=first.first;i<first.last;++i)
        result.shape.push_back({xs[i].exponent-first.origin,xs[i].coefficient/first.factor});
    for(const auto& t:tiles) {
        if(t.last-t.first!=result.shape.size()||t.span!=first.span)return {};
        for(S i=0;i<result.shape.size();++i) {
            const auto x=xs[t.first+i];
            if(x.exponent-t.origin!=result.shape[i].exponent ||
               x.coefficient/t.factor!=result.shape[i].coefficient)return {};
        }
        result.origins.push_back({t.origin,t.factor});
    }
    return result;
}
inline bool factored_origin_product(const std::vector<Term>& a,const std::vector<Term>& b,
                                    const Options& opts,S dense_limit,Result& result) {
    const S cap=std::min(dense_limit,opts.max_transform);
    if(std::min(a.size(),b.size())<2048 || cap<64 || !opts.max_pair_products)return false;
    const S width=std::min(S(1024),std::bit_floor(cap)/2);
    const auto x=factor_tiles(a,width);
    if(x.origins.empty())return false;
    const auto y=factor_tiles(b,width);
    if(y.origins.empty())return false;
    const W origin_pairs=W(x.origins.size())*y.origins.size();
    if(origin_pairs>std::min(opts.max_pair_products,S(500'000)))return false;
    if(origin_pairs>16384) {
        const auto xp=ladder_periods(x.origins),yp=ladder_periods(y.origins);
        bool repeat=false;
        for(U d:xp)if(d&&std::find(yp.begin(),yp.end(),d)!=yp.end())repeat=true;
        if(!repeat)return false;
    }
    std::vector<Term> high,low;
    const auto commit=[&](Status status) {
        result.method=Method::dense;
        result.status=status;
        return true;
    };
    const auto hs=direct(x.origins,y.origins,opts,high);
    if(hs==Status::output_limit)return commit(hs);
    if(hs!=Status::exact)return false;
    const Plan p{0,1,1,static_cast<S>(x.shape.back().exponent+1),static_cast<S>(y.shape.back().exponent+1)};
    if(dense(x.shape,y.shape,p,std::min(W(x.mass)*y.peak,W(y.mass)*x.peak),opts.max_output,low)==Status::output_limit)
        return commit(Status::output_limit);
    const W raw=W(high.size())*low.size();
    const U wide=low.back().exponent;
    bool separated=true;
    for(S i=1;i<high.size();++i)
        if(high[i].exponent-high[i-1].exponent<=wide){separated=false;break;}
    if(separated&&raw>opts.max_output)return commit(Status::output_limit);
    if(raw>std::min(W(1'250'000),W(opts.max_output)*3))return false;
    std::vector<Term> out;
    out.reserve(static_cast<S>(raw));
    for(auto h:high)for(auto l:low)out.push_back({h.exponent+l.exponent,h.coefficient*l.coefficient});
    if(!separated){
        std::sort(out.begin(),out.end(),by_exponent);
        S k=0;
        for(auto t:out) {
            if(k&&out[k-1].exponent==t.exponent)out[k-1].coefficient+=t.coefficient;
            else out[k++]=t;
        }
        out.resize(k);
        if(k>opts.max_output)return commit(Status::output_limit);
    }
    result.terms=std::move(out);
    return commit(Status::exact);
}

inline U next_seed(U& state) {
    U x = (state += 0x9e3779b97f4a7c15ULL);
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

inline bool small_prime(S x) {
    if (x < 2 || !(x & 1)) return x == 2;
    for (S p = 3; p*p <= x; p += 2) if (x % p == 0) return false;
    return true;
}
inline S prime_bucket(S len, U& seed) {
    const S lower = len / 3, upper = len / 2;
    for (int i = 0; i < 64; ++i) {
        const S m = (lower + next_seed(seed) % (upper - lower)) | 1;
        if (m <= upper && small_prime(m)) return m;
    }
    for (S m = upper; m > lower; --m) if (small_prime(m)) return m;
    return 0;
}


#if defined(__AVX2__)
// Twiddles use Shoup's fixed-multiplier reduction with ordinary residues.
// Only the arbitrary spectral products use Montgomery multiplication. Inverse
// scaling multiplies by R/n once, compensating their R^-1.
template<U P> struct FoldAvx2 {
    static_assert(P < (U(1)<<31));
    static constexpr U rmod = (U(1)<<32)%P;
    static constexpr F inv = [] {
        F x=1;
        for(int i=0;i<5;++i) x*=F(2)-F(P)*x;
        return F(0)-x;
    }();
    using V=__m256i;
    static V pvec() { return _mm256_set1_epi32(static_cast<int>(P)); }
    static V load(const F* p) { return _mm256_loadu_si256(reinterpret_cast<const __m256i_u*>(p)); }
    static void put(F* p,V a) { _mm256_storeu_si256(reinterpret_cast<__m256i_u*>(p),a); }
    static V red(V a) { return _mm256_min_epu32(a,_mm256_sub_epi32(a,pvec())); }
    static V add(V a,V b) { return red(_mm256_add_epi32(a,b)); }
    static V sub(V a,V b) {
        const V d=_mm256_sub_epi32(a,b);
        return _mm256_min_epu32(d,_mm256_add_epi32(d,pvec()));
    }
    static V low_reduce(V z) {
        const V mu=_mm256_set1_epi32(std::bit_cast<std::int32_t>(inv));
        const V n=_mm256_mullo_epi32(z,mu);
        return _mm256_srli_epi64(_mm256_add_epi64(z,_mm256_mul_epu32(n,pvec())),32);
    }
    static V mul(V a,V b) {
        const V x=low_reduce(_mm256_mul_epu32(a,b));
        const V y=low_reduce(_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(b,32)));
        return red(_mm256_or_si256(x,_mm256_slli_epi64(y,32)));
    }
    static constexpr F quote(F w) { return static_cast<F>((U(w)<<32)/P); }
    static V mul_const(V a,V w,V ws) {
        const V xe=_mm256_srli_epi64(_mm256_mul_epu32(a,ws),32);
        const V xo=_mm256_mul_epu32(_mm256_srli_epi64(a,32),_mm256_srli_epi64(ws,32));
        const V q=_mm256_blend_epi32(xe,xo,0xaa);
        return red(_mm256_sub_epi32(_mm256_mullo_epi32(a,w),_mm256_mullo_epi32(q,pvec())));
    }
    static int si(F a) { return std::bit_cast<std::int32_t>(a); }
    static V tiny_roots2(const std::vector<F>& tw,F one) {
        const int k=si(one), w=si(tw[3]);
        return _mm256_setr_epi32(k,k,k,w,k,k,k,w);
    }
    static V tiny_roots4(const std::vector<F>& tw,F one) {
        const int k=si(one);
        return _mm256_setr_epi32(k,k,k,k,k,si(tw[5]),si(tw[6]),si(tw[7]));
    }
    static V stage1(V v) {
        const V w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(2,3,0,1));
        return _mm256_blend_epi32(add(v,w),sub(w,v),0xaa);
    }
    static void forward(std::vector<F>& a,const std::vector<F>& tw,const std::vector<F>& tq) {
        const S n=a.size();
        for(S k=n/2;k>=8;k/=2) for(S i=0;i<n;i+=2*k) for(S j=0;j<k;j+=8) {
            const V u=load(a.data()+i+j),v=load(a.data()+i+j+k);
            put(a.data()+i+j,add(u,v));
            put(a.data()+i+j+k,mul_const(sub(u,v),load(tw.data()+k+j),load(tq.data()+k+j)));
        }
        const V w4=tiny_roots4(tw,1),q4=tiny_roots4(tq,quote(1));
        const V w2=tiny_roots2(tw,1),q2=tiny_roots2(tq,quote(1));
        for(S i=0;i<n;i+=8) {
            V v=load(a.data()+i),w=_mm256_permute2x128_si256(v,v,1);
            v=_mm256_blend_epi32(add(v,w),mul_const(sub(w,v),w4,q4),0xf0);
            w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(1,0,3,2));
            v=_mm256_blend_epi32(add(v,w),mul_const(sub(w,v),w2,q2),0xcc);
            put(a.data()+i,stage1(v));
        }
    }
    static void inverse_scaled(std::vector<F>& a,const std::vector<F>& tw,const std::vector<F>& tq) {
        const S n=a.size();
        const V w4=tiny_roots4(tw,1),q4=tiny_roots4(tq,quote(1));
        const V w2=tiny_roots2(tw,1),q2=tiny_roots2(tq,quote(1));
        for(S i=0;i<n;i+=8) {
            V v=mul_const(stage1(load(a.data()+i)),w2,q2);
            V w=_mm256_shuffle_epi32(v,_MM_SHUFFLE(1,0,3,2));
            v=mul_const(_mm256_blend_epi32(add(v,w),sub(w,v),0xcc),w4,q4);
            w=_mm256_permute2x128_si256(v,v,1);
            put(a.data()+i,_mm256_blend_epi32(add(v,w),sub(w,v),0xf0));
        }
        for(S k=8;k<n/2;k*=2) for(S i=0;i<n;i+=2*k) for(S j=0;j<k;j+=8) {
            const V u=load(a.data()+i+j),v=mul_const(load(a.data()+i+j+k),load(tw.data()+k+j),load(tq.data()+k+j));
            put(a.data()+i+j,add(u,v));
            put(a.data()+i+j+k,sub(u,v));
        }
        const F k=static_cast<F>(U(convolution64_detail::power<P>(n,P-2))*rmod%P);
        const V scale=_mm256_set1_epi32(si(k)), scaling_q=_mm256_set1_epi32(si(quote(k)));
        for(S j=0;j<n/2;j+=8) {
            const V u=load(a.data()+j),v=mul_const(load(a.data()+j+n/2),load(tw.data()+n/2+j),load(tq.data()+n/2+j));
            put(a.data()+j,mul_const(add(u,v),scale,scaling_q));
            put(a.data()+j+n/2,mul_const(sub(u,v),scale,scaling_q));
        }
    }
};
#endif

// Numeric product for certified support lifting. Each bin is a sum of
// nonnegative weights, hence its coefficient is bounded by both peak(A)*sum(B)
// and peak(B)*sum(A), also for cyclic convolution. Select the *least* number
// of primes whose product strictly exceeds that bound. This is exact CRT, not
// a probabilistic equality check. All arrays below are local to one solve.
template<U P,U G> struct LiftField {
    std::vector<F> roots{0,1};
#if defined(__AVX2__)
    std::vector<F> inverse{0,1},quot{0,FoldAvx2<P>::quote(1)},iquot=quot;
#endif
    void ensure(S n) {
        if(n<=roots.size())return;
        const S old=roots.size();
        roots.resize(n);
#if defined(__AVX2__)
        inverse.resize(n);quot.resize(n);iquot.resize(n);
#endif
        for(S k=old;k<n;k*=2){
            const U w=convolution64_detail::power<P>(G,(P-1)/(2*k));
            roots[k]=1;
            for(S j=1;j<k;++j) roots[k+j]=F(U(roots[k+j-1])*w%P);
#if defined(__AVX2__)
            inverse[k]=1;
            for(S j=1;j<k;++j) inverse[k+j]=F(P-roots[2*k-j]);
            for(S j=k;j<2*k;++j){
                quot[j]=FoldAvx2<P>::quote(roots[j]);
                iquot[j]=FoldAvx2<P>::quote(inverse[j]);
            }
#endif
        }
    }
    std::vector<F> product(std::span<const U> a,std::span<const U> b,S n,S out) {
        ensure(n);
        std::vector<F> x(n),y(n);
        for(S i=0;i<a.size();++i)x[i]=F(a[i]%P);
        for(S i=0;i<b.size();++i)y[i]=F(b[i]%P);
#if defined(__AVX2__)
        if(n>=16){
            using V=FoldAvx2<P>;
            V::forward(x,roots,quot); V::forward(y,roots,quot);
            for(S j=0;j<n;j+=8)V::put(x.data()+j,V::mul(V::load(x.data()+j),V::load(y.data()+j)));
            V::inverse_scaled(x,inverse,iquot);
        }else
#endif
        {
            convolution64_detail::forward<P>(x,roots);convolution64_detail::forward<P>(y,roots);
            for(S i=0;i<n;++i)x[i]=F(U(x[i])*y[i]%P);
            convolution64_detail::inverse<P>(x,roots);
        }
        x.resize(out);return x;
    }
};
struct LiftConvolve {
    using C=std::vector<U>;
    LiftField<convolution64_detail::p0,3> f0;
    LiftField<convolution64_detail::p1,11> f1;
    LiftField<convolution64_detail::p2,3> f2;
    C run(const C& a,const C& b,S n,S out){
        const auto bounds=[](const C& v){
            U mass=0,peak=0;for(U x:v){mass+=x;peak=std::max(peak,x);}
            return std::pair{mass,peak};
        };
        const auto [sa,ma]=bounds(a);const auto [sb,mb]=bounds(b);
        return known(a,b,n,out,std::min(W(sa)*mb,W(sb)*ma));
    }
    C known(const C& a,const C& b,S n,S out,W bound){
        using namespace convolution64_detail;
        C res;
        {
            const auto u=f0.product(a,b,n,out);
            res.assign(u.begin(),u.end());
        }
        if(bound<p0)return res;
        // Keep repeated small plans, not three sets of large twiddle tables.
        if(n>(S(1)<<19))f0={};
        constexpr U inv0=power<p1>(p0,p1-2),inv01=power<p2>(p01%p2,p2-2);
        {
            const auto v=f1.product(a,b,n,out);
            for(S i=0;i<out;++i)res[i]+=p0*((v[i]+p1-res[i]%p1)*inv0%p1);
        }
        if(bound<p01)return res;
        if(n>(S(1)<<19))f1={};
        const auto w=f2.product(a,b,n,out);
        for(S i=0;i<out;++i)res[i]+=p01*((w[i]+p2-res[i]%p2)*inv01%p2);
        return res;
    }
    C operator()(const C& a,const C& b){
        const S out=a.size()+b.size()-1;
        return run(a,b,std::bit_ceil(out),out);
    }
    C cyclic(const C& a,const C& b){return run(a,b,a.size(),a.size());}
};

inline std::vector<U> lift_dense_numbers(const std::vector<U>& a,const std::vector<U>& b,W bound){
    LiftConvolve conv;
    const S out=a.size()+b.size()-1;
    return conv.known(a,b,std::bit_ceil(out),out,bound);
}

struct FoldBuckets {
    // For nonpowers of two, ceil(2^64/m) gives the true quotient or
    // one too large. An unsigned underflow exposes the second case.
    S m;
    U multiplier;
    explicit FoldBuckets(S m_) : m(m_), multiplier(std::has_single_bit(m) ? 0 :
        static_cast<U>(((W(1)<<64)+m-1)/m)) {}
    [[nodiscard]] F operator()(U x) const {
        if (!multiplier) return static_cast<F>(x&(m-1));
        const U q=static_cast<U>(W(x)*multiplier>>64);
        const U r=x-q*m;
        return static_cast<F>(r<m ? r : r+m);
    }
};
struct FoldLayout {
    std::vector<F> a,b,old;
    S m,n;
};
inline std::vector<F> bucket_ids(const std::vector<Term>& a,const FoldBuckets& h) {
    std::vector<F> r;
    r.reserve(a.size());
    for (const auto t:a) r.push_back(h(t.exponent));
    return r;
}

using Moments = std::array<std::vector<F>,3>;
template<U P,U G>
Moments fold_field(const std::vector<Term>& a, const std::vector<Term>& b,
                   const std::vector<Term>& recovered, const FoldLayout& layout, bool square, bool second_only) {
    const S m=layout.m,n=layout.n;
    auto r = convolution64_detail::roots<P,G>(n);
#if defined(__AVX2__)
    using Vec=FoldAvx2<P>;
    std::vector<F> rq(n);
    for(S i=0;i<n;++i) rq[i]=Vec::quote(r[i]);
#endif
    Moments out;
    std::array<std::vector<F>,6> w;
    const auto plus = [](F& x,U y) { const U z = x + y; x = static_cast<F>(z >= P ? z - P : z); };
    const auto minus = [](F& x,U y) { x = static_cast<F>(x >= y ? x-y : x + P-y); };
    const auto load = [&](const std::vector<Term>& xs,const std::vector<F>& ids,S i) {
        for (S d = 0; d < 3; ++d) w[i+d].resize(n);
        for (S k=0;k<xs.size();++k) {
            const auto x=xs[k];
            const S h=ids[k];
            const U z = x.exponent % P, c = x.coefficient % P, q = c*z % P;
            plus(w[i][h],c); plus(w[i+1][h],q); plus(w[i+2][h],q*z % P);
        }
        for (S d = 0; d < 3; ++d) {
#if defined(__AVX2__)
            Vec::forward(w[i+d],r,rq);
#else
            convolution64_detail::forward<P>(w[i+d],r);
#endif
        }
    };
    load(a,layout.a,0);
    if (!square) load(b,layout.b,3);
#if defined(__AVX2__)
    // All forward transforms are now complete. At each stage the inverse
    // twiddle at j>0 is -root[k-j]; complement the swapped pair in place.
    for(S k=2;k<n;k*=2) {
        for(S j=1;j<k/2;++j) {
            const F x=r[k+j],y=r[2*k-j];
            r[k+j]=static_cast<F>(P-y);
            r[2*k-j]=static_cast<F>(P-x);
        }
        r[k+k/2]=static_cast<F>(P-r[k+k/2]);
    }
    for(S i=0;i<n;++i) rq[i]=Vec::quote(r[i]);
#endif
    const S j=square ? 0 : 3;
    std::vector<F> v(n);
    for (int d = second_only ? 2 : 0; d < 3; ++d) {
#if defined(__AVX2__)
        for(S i=0;i<n;i+=8) {
            const auto x0=Vec::load(w[0].data()+i),y0=Vec::load(w[j].data()+i);
            if(d==0) Vec::put(v.data()+i,Vec::mul(x0,y0));
            if(d==1) {
                const auto x1=Vec::load(w[1].data()+i),y1=Vec::load(w[j+1].data()+i);
                Vec::put(v.data()+i,Vec::add(Vec::mul(x0,y1),Vec::mul(x1,y0)));
            }
            if(d==2) {
                const auto x1=Vec::load(w[1].data()+i),y1=Vec::load(w[j+1].data()+i);
                const auto x2=Vec::load(w[2].data()+i),y2=Vec::load(w[j+2].data()+i);
                const auto t=Vec::mul(x1,y1);
                Vec::put(v.data()+i,Vec::add(Vec::add(t,t),Vec::add(Vec::mul(x0,y2),Vec::mul(x2,y0))));
            }
        }
        Vec::inverse_scaled(v,r,rq);
#else
        if (d == 0) for (S i = 0; i < n; ++i) v[i] = static_cast<F>(U(w[0][i])*w[j][i] % P);
        if (d == 1) for (S i = 0; i < n; ++i) v[i] = static_cast<F>((U(w[0][i])*w[j+1][i] + U(w[1][i])*w[j][i]) % P);
        if (d == 2) for (S i = 0; i < n; ++i)
            v[i] = static_cast<F>((U(w[0][i])*w[j+2][i] + 2*U(w[1][i])*w[j+1][i] + U(w[2][i])*w[j][i]) % P);
        convolution64_detail::inverse<P>(v,r);
#endif
        auto& res = out[d];
        res.resize(m);
        for (S k = 0; k < m; ++k) {
            res[k] = v[k];
            if (m<n && k+1<m) plus(res[k],v[m+k]);
        }
    }
    for (S k=0;k<recovered.size();++k) {
        const auto x=recovered[k];
        const S h=layout.old[k];
        const U z = x.exponent % P, c = x.coefficient % P, q = c*z % P;
        if (!second_only) { minus(out[0][h],c); minus(out[1][h],q); }
        minus(out[2][h],q*z % P);
    }
    return out;
}

using FoldRun = Moments(*)(const std::vector<Term>&, const std::vector<Term>&,
                            const std::vector<Term>&, const FoldLayout&, bool, bool);
struct Field {
    U p;
    FoldRun run;
    U reciprocal=static_cast<U>(((W(1)<<64)+p-1)/p);
    U r64=static_cast<U>((W(1)<<64)%p);
    [[nodiscard]] U reduce(U x)const{
        const U q=static_cast<U>(W(x)*reciprocal>>64);
        const U r=x-q*p;
        return r<p?r:r+p;
    }
    [[nodiscard]] U reduce_w(W x)const{
        const U low=reduce(static_cast<U>(x)),high=static_cast<U>(x>>64);
        return high ? reduce(reduce(high)*r64+low) : low;
    }
};
constexpr std::array<Field,9> fields{{
    {998244353, fold_field<998244353,3>}, {2013265921, fold_field<2013265921,31>},
    {2113929217, fold_field<2113929217,5>}, {1811939329, fold_field<1811939329,13>},
    {1711276033, fold_field<1711276033,29>}, {1224736769, fold_field<1224736769,3>},
    {754974721, fold_field<754974721,11>}, {469762049, fold_field<469762049,3>},
    {167772161, fold_field<167772161,3>}
}};

inline U modpow(U x,U e,U p) {
    U r = 1;
    for (;e;e >>= 1) { if(e&1) r = r*x%p; x=x*x%p; }
    return r;
}
inline void lift_crt(W& x,W range,U residue,const Field& f,U inv,bool saturated) {
    const U old=f.reduce_w(x);
    const U digit=f.reduce((residue+f.p-old)*inv);
    // x<range and digit<p, so only the last, saturating field needs
    // the wide overflow division.
    if(saturated && W(digit)>(wmax-x)/range)
        throw std::logic_error("sparse convolution moment overflow");
    x+=range*digit;
}

inline U maximum_folded(const std::vector<Term>& a,const std::vector<F>& h,S m) {
    std::vector<U> v(m);
    U out = 0;
    for (S k=0;k<a.size();++k) {
        U& y=v[h[k]];
        y+=a[k].coefficient; out=std::max(out,y);
    }
    return out;
}
struct Round { S occupied=0, added=0; bool limit=false; };
inline Round fold_round(const std::vector<Term>& a, const std::vector<Term>& b, U sa,U sb,
                        S m,S n,U high,U& rem,S limit,std::vector<Term>& xs,bool square) {
    const U qmax=high/m;
    const FoldBuckets bucket(m);
    const FoldLayout layout{bucket_ids(a,bucket),square?std::vector<F>{}:bucket_ids(b,bucket),
                            bucket_ids(xs,bucket),m,n};
    const U am=maximum_folded(a,layout.a,m), bm=square ? am : maximum_folded(b,layout.b,m);
    const U cap = static_cast<U>(std::min({W(rem), W(am)*sb, W(bm)*sa}));
    W qcap = W(cap)*qmax;
    std::vector<W> mass(m), qu(m);
    std::vector<U> mean(m);
    std::vector<unsigned char> possible(m,1);
    std::vector<unsigned short> verified(m), needed(m);
    W range = 1;
    bool have_mass = cap == 0, have_qu = qcap == 0, centered=false;
    for (S fi=0; fi<fields.size(); ++fi) {
        const auto f=fields[fi];
        const auto v=f.run(a,b,xs,layout,square,centered);
        const U p=f.p;
        const auto bits=static_cast<unsigned short>(std::bit_width(p)-1);
        if (centered) {
            for (S i=0;i<m;++i) if (possible[i] && mass[i] && verified[i]<needed[i]) {
                const U z=f.reduce(i+f.reduce(f.reduce(mean[i])*m)),c=f.reduce(static_cast<U>(mass[i]));
                // Exact first moment is W*z. The centered second moment is
                // M2-W*z^2, whether or not W is invertible in this field.
                if(v[2][i]!=f.reduce(f.reduce(c*z)*z)) possible[i]=0;
                else verified[i]+=bits;
            }
        } else {
            const U im=modpow(m,p-2,p);
            const U ir=have_mass && have_qu ? 0 : modpow(f.reduce_w(range),p-2,p);
            const bool saturated=range>wmax/p;
            for (S i=0;i<m;++i) {
                if (!have_mass) lift_crt(mass[i],range,v[0][i],f,ir,saturated);
                if (!possible[i] || (have_mass && !mass[i])) continue;
                const U c=v[0][i], s=v[1][i], z=v[2][i];
                if(f.reduce(c*z)!=f.reduce(s*s)) { possible[i]=0; continue; }
                if (!have_qu) {
                    const U q=f.reduce((s+p-f.reduce(c*i))*im);
                    lift_crt(qu[i],range,q,f,ir,saturated);
                }
            }
            if(saturated) have_mass=have_qu=true;
            else {
                range*=p;
                if (range>cap) have_mass=true;
                if (have_mass && !have_qu) {
                    qcap=0;
                    for (S i=0;i<m;++i) if (possible[i]) qcap=std::max(qcap,mass[i]*qmax);
                }
                if (range>qcap) have_qu=true;
            }
            if (have_mass && have_qu) {
                centered=true;
                for (S i=0;i<m;++i) if (mass[i] && possible[i]) {
                    const W q=qu[i]/mass[i];
                    if (qu[i]%mass[i] || q>qmax) { possible[i]=0; continue; }
                    mean[i]=static_cast<U>(q);
                    const U radius=std::max(mean[i],qmax-mean[i]);
                    // Sum of weighted squared deviations in quotient indices
                    // is strictly below 2^needed (and zero if the radius is 0).
                    needed[i]=radius ? static_cast<unsigned short>(
                        std::bit_width(static_cast<U>(mass[i]))+2*std::bit_width(radius)) : 0;
                    // Earlier variance test equals W times the centered test
                    // after dividing out m^2, so it suffices if W is a unit.
                    for (S k=0;k<=fi;++k) if (mass[i]%fields[k].p)
                        verified[i]+=static_cast<unsigned short>(std::bit_width(fields[k].p)-1);
                }
            }
        }
        if (centered) {
            bool more=false;
            for (S i=0;i<m&&!more;++i) if (possible[i] && mass[i] && verified[i]<needed[i]) more=true;
            if (!more) break;
        }
    }
    if (!have_mass) throw std::logic_error("sparse convolution mass recovery");
    Round result;
    for (S i=0;i<m;++i) if (mass[i]) {
        ++result.occupied;
        if (!centered || !possible[i] || verified[i]<needed[i]) continue;
        const W e=W(mean[i])*m+i;
        if (e>high || mass[i]>rem) throw std::logic_error("sparse convolution invalid exact bucket");
        if (xs.size()==limit) { result.limit=true; return result; }
        const U c=static_cast<U>(mass[i]);
        xs.push_back({static_cast<U>(e),c});
        rem-=c; ++result.added;
    }
    return result;
}

// Reuse two earlier bucketings. Every live record is an exact residual
// zeroth/first moment and a collection of modular second moments; removing
// a proved term is exact in every table, even after the original fold.
struct RetainedFold {
    struct Guess{Term term{};bool incomplete=false;};
    struct PairGuess{Term term{};bool incomplete=false;Term other{};};
    S m=0,occupied=0,field_count=0,pair_fields=0;
    U upper=0,tail=0;
    unsigned verified_bits=0;
    bool unit=false;
    std::vector<U> diagonal;
    std::array<U,fields.size()> im2{},pair_inverse{};
    W pair_range=1;
    static constexpr F absent=std::numeric_limits<F>::max();
    std::vector<F> row_ids; // allocated only for sparse retained tables
    std::vector<U> mass, first64;
    std::vector<W> first128;
    std::array<std::vector<F>,fields.size()> second;
    std::vector<unsigned char> queued;

    [[nodiscard]] S row(S h)const{return row_ids.empty()?h:row_ids[h];}
    [[nodiscard]] W first(S i)const{return first128.empty()?W(first64[i]):first128[i];}

    // Off-diagonal contributions of a square come in equal pairs.
    // Outside a residue containing a diagonal exponent, all coefficients
    // are therefore even, also after subtracting whole recovered terms.
    [[nodiscard]] U atom_step(S h)const{
        return 1+(!diagonal.empty()&&!(diagonal[h>>6]>>(h&63)&1));
    }

    // All live flags are clear at the end of a completed pass. Never
    // compact a table while propagation is in progress.
    void compact(){
        if(occupied*2>=mass.size())return;
        if(row_ids.empty()){
            row_ids.resize(m);
            for(S i=0;i<m;++i)row_ids[i]=static_cast<F>(i);
        }
        std::vector<U> next_mass;next_mass.reserve(occupied);
        std::vector<U> next_first64;
        std::vector<W> next_first128;
        const bool narrow=first128.empty();
        if(narrow)next_first64.reserve(occupied);
        else next_first128.reserve(occupied);
        std::array<std::vector<F>,fields.size()> next_second;
        for(S j=0;j<field_count;++j)next_second[j].reserve(occupied);
        for(F& id:row_ids){
            if(id==absent)continue;
            const S i=id;
            if(!mass[i]){id=absent;continue;}
            id=static_cast<F>(next_mass.size());
            next_mass.push_back(mass[i]);
            if(narrow)next_first64.push_back(first64[i]);
            else next_first128.push_back(first128[i]);
            for(S j=0;j<field_count;++j)next_second[j].push_back(second[j][i]);
        }
        mass.swap(next_mass);first64.swap(next_first64);first128.swap(next_first128);
        second.swap(next_second);
        std::vector<unsigned char>(occupied).swap(queued);
    }

    // For unit inputs, a mass-two row is either one coefficient two
    // or two coefficients one. Write S=q1+q2, q0=floor(S/2), r=S%2.
    // The centered sum D=(q1-q0)^2+(q2-q0)^2 determines the two
    // quotients by (q1-q2)^2=2D-r^2. Since each q lies in [0,hi],
    // |q1-q2| <= min(S,2hi-S), giving an exact CRT upper bound.
    [[nodiscard]] static W unit_pair_bound(U sum,U hi){
        const U gap=std::min(sum,2*hi-sum);
        return (W(gap)*gap+(sum&1))/2;
    }

    template<bool Even> [[nodiscard]] PairGuess unit_pair(S i,S h,U sum,U hi,U atom)const{
        atom=Even?atom:1;
        const U gap=std::min(sum,2*hi-sum),r=sum&1;
        const W bound=unit_pair_bound(sum,hi);
        if(pair_range<=bound)return {{},true};
        const U mean=sum/2,e=mean*static_cast<U>(m)+h;
        if(!bound && !r)return {{e,2*atom},false};
        W d=0,range=1;
        for(S j=0;j<pair_fields&&range<=bound;++j){
            const auto& f=fields[j];
            const U z=f.reduce(e),base=f.reduce(z*f.reduce(2*z+2*m*r));
            const U second_j=Even&&atom==2?f.reduce(U(second[j][i])*((f.p+1)/2)):second[j][i];
            const U residue=f.reduce(f.reduce(second_j+f.p-base)*im2[j]);
            lift_crt(d,range,residue,f,pair_inverse[j],false);range*=f.p;
        }
        if(d>bound||2*d<r)throw std::logic_error("invalid sparse convolution pair moment");
        const W delta=2*d-r;
        U diff=0;
        if(delta){
            const U high=static_cast<U>(delta>>64);
            const unsigned bits=high?64+std::bit_width(high):std::bit_width(static_cast<U>(delta));
            diff=U(1)<<((bits+1)/2);
            for(;;){
                const U next=(diff+static_cast<U>(delta/diff))/2;
                if(next>=diff)break;
                diff=next;
            }
        }
        if(W(diff)*diff!=delta||diff>gap||((sum-diff)&1))
            throw std::logic_error("invalid sparse convolution unit pair");
        if(!diff)return {{e,2*atom},false};
        const U q0=(sum-diff)/2,q1=(sum+diff)/2;
        return {{q0*static_cast<U>(m)+h,atom},false,{q1*static_cast<U>(m)+h,atom}};
    }

    template<bool Even=false> [[nodiscard]] Guess guess(S h)const{
        const S i=row(h);
        if(i==absent)return {};
        const U c=mass[i];
        if(!c)return {};
        const W moment=first(i);
        const U hi=upper-(h>tail);
        if constexpr(Even){
            if(c<=2){
                const U atom=atom_step(h);
                if(c==atom){
                    if(moment>W(atom)*hi||(atom==2&&(moment&1)))
                        throw std::logic_error("invalid sparse convolution unit first moment");
                    const U q=static_cast<U>(moment)>>(atom==2);
                    return {{q*static_cast<U>(m)+h,atom},false};
                }
            }
        }else if(unit&&c==1){
            if(moment>hi)throw std::logic_error("invalid sparse convolution unit first moment");
            return {{static_cast<U>(moment)*static_cast<U>(m)+h,1},false};
        }
        const W mean=moment<=std::numeric_limits<U>::max()?W(static_cast<U>(moment)/c):moment/c;
        if(mean>hi||mean*c!=moment)return {};
        const U q=static_cast<U>(mean),e=q*static_cast<U>(m)+h;
        if(!q||q==hi)return {{e,c},false};
        // q_j^2 <= hi*q_j and sum c_j*q_j == c*q give
        // sum c_j*(q_j-q)^2 <= c*q*(hi-q), in quotient units.
        const unsigned needed=std::bit_width(c)+std::bit_width(q)+std::bit_width(hi-q);
        for(S j=0;j<field_count;++j){
            const auto& f=fields[j];
            const U z=f.reduce(e);
            if(second[j][i]!=f.reduce(f.reduce(f.reduce(c)*z)*z))return {};
        }
        if(verified_bits<needed)return {{},true};
        return {{e,c},false};
    }

    template<bool Even=false> [[nodiscard]] PairGuess guess_unit(S h,S i)const{
        const U atom=Even?atom_step(h):1;
        if(mass[i]!=2*atom){
            const auto g=guess<Even>(h);
            return {g.term,g.incomplete};
        }
        const U hi=upper-(h>tail);
        const W moment=first(i);
        if(moment>W(2*atom)*hi||(Even&&atom==2&&(moment&1)))
            throw std::logic_error("invalid sparse convolution unit pair first moment");
        return unit_pair<Even>(i,h,static_cast<U>(moment)>>(Even&&atom==2),hi,atom);
    }

    [[nodiscard]] S remove(Term t){
        const U q=t.exponent/m;
        const S h=t.exponent%m,i=row(h);
        const W value=W(t.coefficient)*q;
        if(i==absent||t.coefficient>mass[i]||value>first(i))
            throw std::logic_error("sparse convolution retained subtraction");
        if(first128.empty())first64[i]-=static_cast<U>(value);
        else first128[i]-=value;
        if(!(mass[i]-=t.coefficient)){
            if(first(i))throw std::logic_error("sparse convolution retained first moment");
            --occupied;return m;
        }
        for(S j=0;j<field_count;++j){
            const auto& f=fields[j];
            const U z=f.reduce(t.exponent),x=f.reduce(f.reduce(f.reduce(t.coefficient)*z)*z),y=second[j][i];
            second[j][i]=static_cast<F>(y>=x?y-x:y+f.p-x);
        }
        return h;
    }
};

// Each partial CRT representative is at most the actual moment. With a
// uint64 bound, the preceding CRT range fits until this row is recovered.
inline void lift_crt64(U& x,U range,U residue,const Field& f,U inv){
    const U old=f.reduce(x);
    x+=range*f.reduce((residue+f.p-old)*inv);
}

template<bool Even=false> inline RetainedFold build_retained_fold(const std::vector<Term>& a,const std::vector<Term>& b,
                                        U sa,U sb,S m,S n,U high,U rem,
                                        const std::vector<Term>& xs,bool square,
                                        std::vector<Term>* direct=nullptr,bool unit=false,bool complete=false){
    RetainedFold out;
    out.m=m;out.upper=high/m;out.tail=high%m;out.unit=unit;
    out.mass.resize(m);out.queued.resize(m);
    const FoldBuckets bucket(m);
    if constexpr(Even){
        out.diagonal.resize((m+63)/64);
        for(const auto t:a)if(t.coefficient&1){
            const S h=bucket(t.exponent*2);
            out.diagonal[h>>6]|=U(1)<<(h&63);
        }
    }
    const FoldLayout layout{bucket_ids(a,bucket),square?std::vector<F>{}:bucket_ids(b,bucket),
                            bucket_ids(xs,bucket),m,n};
    const U am=maximum_folded(a,layout.a,m),bm=square?am:maximum_folded(b,layout.b,m);
    const U cap=static_cast<U>(std::min({W(rem),W(am)*sb,W(bm)*sa}));
    W range=1,qcap=W(cap)*out.upper;
    unsigned completion_bits=0;
    const bool narrow=qcap<=std::numeric_limits<U>::max();
    if(narrow)out.first64.resize(m);
    else out.first128.resize(m);
    bool have_mass=cap==0,have_qu=qcap==0;
    for(S fi=0;fi<fields.size();++fi){
        const auto f=fields[fi];
        const U p=f.p;
        auto v=f.run(a,b,xs,layout,square,have_mass&&have_qu);
        out.second[fi]=std::move(v[2]);out.field_count=fi+1;
        out.verified_bits+=static_cast<unsigned>(std::bit_width(p)-1);
        if(unit&&out.pair_range<=wmax/p){
            const U im=modpow(m,p-2,p);
            out.im2[fi]=f.reduce(im*im);
            out.pair_inverse[fi]=modpow(f.reduce_w(out.pair_range),p-2,p);
            out.pair_range*=p;++out.pair_fields;
        }
        if(!have_mass||!have_qu){
            const U inv=modpow(f.reduce_w(range),p-2,p);
            const bool saturated=range>wmax/p;
            if(!have_mass)for(S i=0;i<m;++i)lift_crt64(out.mass[i],static_cast<U>(range),v[0][i],f,inv);
            if(!have_qu){
                const U im=modpow(m,p-2,p);
                const auto quotient=[&](S i){return f.reduce((v[1][i]+p-f.reduce(U(v[0][i])*i))*im);};
                if(narrow)for(S i=0;i<m;++i)lift_crt64(out.first64[i],static_cast<U>(range),quotient(i),f,inv);
                else for(S i=0;i<m;++i)lift_crt(out.first128[i],range,quotient(i),f,inv,saturated);
            }
            if(!saturated)range*=p;
            if(!have_mass&&(saturated||range>cap)){
                U largest=0;
                for(const U c:out.mass)if(c){
                    if(c>cap)throw std::logic_error("sparse convolution retained mass");
                    ++out.occupied;largest=std::max(largest,c);
                }
                qcap=W(largest)*out.upper;
                if(complete)completion_bits=std::bit_width(largest)+2*std::bit_width(out.upper);
                have_mass=true;
            }
            if(saturated||range>qcap)have_qu=true;
        }
        if(have_mass&&have_qu){
            // The unit-support replacement must dominate every singleton
            // peel of the original weighted sketch, not merely decisions at
            // build time. Residual bucket mass can only decrease.
            if(out.verified_bits<completion_bits)continue;
            bool more=false;
            if(direct)direct->clear();
            for(S i=0;i<m&&!more;++i)if(out.mass[i]){
                // Only singletons count for the virtual legacy schedule.
                const auto g=out.guess<Even>(i);
                more=g.incomplete;
                if(direct&&g.term.coefficient)direct->push_back(g.term);
                if constexpr(Even){
                    if(out.mass[i]<=4&&!g.term.coefficient){
                        const U atom=out.atom_step(i);
                        if(out.mass[i]==2*atom){
                            const U sum=static_cast<U>(out.first(i))>>(atom==2);
                            more|=out.pair_range<=RetainedFold::unit_pair_bound(sum,out.upper-(i>out.tail));
                        }
                    }
                }else if(unit&&out.mass[i]==2&&!g.term.coefficient){
                    more|=out.pair_range<=RetainedFold::unit_pair_bound(static_cast<U>(out.first(i)),
                                                                      out.upper-(i>out.tail));
                }
            }
            if(!more)break;
            if(direct&&fi+1==fields.size())
                throw std::logic_error("sparse convolution shadow certificate exhausted");
        }
    }
    if(!have_mass||!have_qu)throw std::logic_error("sparse convolution retained CRT exhausted");
    return out;
}

using PeelQueue=std::vector<std::pair<unsigned,F>>;

inline void enqueue_residual(RetainedFold& f,unsigned slot,S h,PeelQueue& queue){
    if(h==f.m)return;
    auto& flag=f.queued[f.row(h)];
    if(!flag){flag=1;queue.emplace_back(slot,static_cast<F>(h));}
}

template<bool Even=false> inline bool peel_retained(std::deque<RetainedFold>& tables,U& rem,S limit,std::vector<Term>& out,
                          const std::vector<Term>* initial=nullptr,PeelQueue queue={}){
    const auto accept=[&](Term t){
        if(out.size()==limit)return true;
        if(t.coefficient>rem)throw std::logic_error("sparse convolution retained total");
        rem-=t.coefficient;
        out.push_back(t);
        for(unsigned j=0;j<tables.size();++j){
            auto& f=tables[j];
            enqueue_residual(f,j,f.remove(t),queue);
        }
        return false;
    };
    const auto recover=[&](unsigned slot,S h){
        const auto& f=tables[slot];
        if(f.unit){
            const S i=f.row(h);
            if(i!=RetainedFold::absent&&f.mass[i]==2*(Even?f.atom_step(h):1)){
                const auto g=f.guess_unit<Even>(h,i);
                if(!g.term.coefficient)return false;
                if(limit-out.size()<S(1)+(g.other.coefficient!=0))return true;
                return accept(g.term)||(g.other.coefficient&&accept(g.other));
            }
        }
        const auto t=f.guess<Even>(h).term;
        return t.coefficient&&accept(t);
    };
    const auto slot=static_cast<unsigned>(tables.size()-1);
    if(initial){
        const auto& f=tables.back();
        for(const auto t:*initial){
            // This row was a singleton before subtracting the additional
            // known terms. Its only term is either unchanged or now absent.
            if(f.mass[f.row(t.exponent%f.m)]&&accept(t))return true;
        }
    }else{
        for(S i=0;i<tables.back().m&&rem;++i)if(recover(slot,i))return true;
    }
    while(!queue.empty()&&rem){
        const auto [j,h]=queue.back();queue.pop_back();
        auto& f=tables[j];
        f.queued[f.row(h)]=0;
        if(recover(j,h))return true;
    }
    return false;
}

// Try to recover the final exponents directly, not one binary digit at a time.
// A row is emitted only after the existing exact first/second-moment test;
// subtracting a recovered positive term is valid in every retained table.
// Accept only zero residual mass. Widths are fixed, pairwise coprime and O(T)
// by |A|+|B|-1 <= T. An adversary can defeat all three, so discard partial
// answers and retain the full proved support-lifting algorithm.
inline Status lift_moment_probe(const std::vector<Term>& a,const std::vector<Term>& b,
                                U sa,U sb,S limit,Result& result){
    const W lower=W(a.size())+b.size()-1;
    if(lower<4096 || lower>(1u<<17) || W(a.size())*b.size()<=16*lower)
        return Status::work_limit;
    const S n=std::bit_ceil(8*static_cast<S>(lower));
    const U high=a.back().exponent+b.back().exponent;
    if(high<n)return Status::work_limit;
    const bool square=a==b;
    std::deque<RetainedFold> tables;
    std::vector<Term> found;
    U rem=sa*sb;
    for(S m:{n/2-1,3*(n/8)-1,7*(n/16)-1}){
        ++result.support_moment_sketches;
        tables.push_back(build_retained_fold(a,b,sa,sb,m,n,high,rem,found,square,nullptr,false,true));
        if(tables.back().occupied>limit-found.size() || peel_retained(tables,rem,limit,found))
            return Status::output_limit;
        if(!rem){
            std::sort(found.begin(),found.end(),by_exponent);
            result.terms=std::move(found);return Status::exact;
        }
        // A completely packed first table with almost no decoded mass is
        // poor evidence for spending on two more fixed widths.
        if(tables.size()==1 && 100*tables.front().occupied>99*m && found.size()<m/32)break;
        tables.back().compact();
    }
    return Status::work_limit;
}

inline void sort_fold_tail(std::vector<Term>& xs,S before){
    if(xs.size()==before)return;
    const auto it=xs.begin()+static_cast<std::ptrdiff_t>(before);
    std::sort(it,xs.end(),by_exponent);
    if(before)std::inplace_merge(xs.begin(),it,xs.end(),by_exponent);
}

inline bool use_unit_pair_recovery(S na,S nb,U sa,U sb,S output_limit,bool square=false) {
    // A very redundant raw product rarely offers useful two-atom bins.
    // In a square, almost all distinct off-diagonal output weights start
    // at two, rather than one. This is just a route selection heuristic.
    return !square&&sa==na&&sb==nb&&W(na)*nb<=W(4)*output_limit;
}

inline Status folded(const std::vector<Term>& a,const std::vector<Term>& b,U sa,U sb,
                     const Options& cfg,Result& result,bool complete=false) {
    const S cap=std::bit_floor(std::min(cfg.max_transform,convolution64_detail::max_length));
    if (cap < 64) return Status::work_limit;
    const S lower=a.size()+b.size()-1;
    S len=std::max(S(64),std::bit_ceil(std::min(lower,cap/4)*4));
    U seed=cfg.seed, rem=sa*sb, shadow_rem=0;
    const U high=a.back().exponent+b.back().exponent;
    auto& xs=result.terms;
    xs.reserve(std::min(cfg.max_output,lower));
    const bool square=a==b;
    const bool eligible=use_unit_pair_recovery(a.size(),b.size(),sa,sb,cfg.max_output);
    const bool even_square=square&&eligible;
    unsigned stalled=0;
    std::deque<RetainedFold> tables;
    std::vector<Term> shadow, direct;
    bool have_shadow=false;
    S cells=0;
    for (unsigned r = 0; r < cfg.max_folds; ++r) {
        const S m=prime_bucket(len,seed);
        if (!m) break;
        ++result.folds;
        result.largest_transform=std::max(result.largest_transform,len);
        S legacy_added,legacy_buckets;
        if(m>=128&&m<=(S(1)<<18)&&cfg.max_folds>1){
            if(!have_shadow){
                std::sort(xs.begin(),xs.end(),by_exponent);
                shadow=xs;shadow_rem=rem;have_shadow=true;
            }
            constexpr S cell_limit=640*1024;
            while(!tables.empty()&&(tables.size()>=3||cells+m>cell_limit)){
                cells-=tables.front().m;tables.pop_front();
            }
            // Keep width and RNG progress identical to the original
            // fresh-isolation algorithm, including tight work budgets.
            // One transform sketch first classifies its virtual residual,
            // then becomes our true residual by subtracting extra terms.
            if(even_square)
                tables.push_back(build_retained_fold<true>(a,b,sa,sb,m,len,high,shadow_rem,shadow,
                                                           square,&direct,true,complete));
            else
                tables.push_back(build_retained_fold(a,b,sa,sb,m,len,high,shadow_rem,shadow,
                                                     square,&direct,eligible,complete));
            cells+=m;
            auto& f=tables.back();
            if(f.occupied>cfg.max_output-shadow.size())return Status::output_limit;
            legacy_added=direct.size();legacy_buckets=f.occupied-legacy_added;
            PeelQueue todo;
            const auto slot=static_cast<unsigned>(tables.size()-1);
            S j=0;
            for(const auto t:xs){
                if(j<shadow.size()&&shadow[j].exponent==t.exponent){
                    if(shadow[j].coefficient!=t.coefficient)
                        throw std::logic_error("sparse convolution shadow mass mismatch");
                    ++j;
                }else enqueue_residual(f,slot,f.remove(t),todo);
            }
            if(j!=shadow.size())throw std::logic_error("sparse convolution shadow membership");
            if(even_square){
                for(S h=0;h<m;++h)if(f.mass[h]==2*f.atom_step(h))enqueue_residual(f,slot,h,todo);
            }else if(eligible){
                for(S h=0;h<m;++h)if(f.mass[h]==2)enqueue_residual(f,slot,h,todo);
            }
            const S before=xs.size();
            if(f.occupied>cfg.max_output-before)return Status::output_limit;
            const bool exceeded=even_square?peel_retained<true>(tables,rem,cfg.max_output,xs,&direct,std::move(todo))
                                           :peel_retained(tables,rem,cfg.max_output,xs,&direct,std::move(todo));
            if(exceeded)return Status::output_limit;
            sort_fold_tail(xs,before);
            if(!rem)return Status::exact;
            for(auto& t:tables){
                if(t.occupied>cfg.max_output-xs.size())return Status::output_limit;
                t.compact();
            }
            const S shadow_before=shadow.size();
            for(const auto t:direct)shadow_rem-=t.coefficient;
            shadow.insert(shadow.end(),direct.begin(),direct.end());
            sort_fold_tail(shadow,shadow_before);
            if(!shadow_rem)throw std::logic_error("sparse convolution shadow incomplete");
        }else{
            tables.clear();cells=0;
            if(have_shadow){
                // Wide rounds use the original lower-memory workspace. Do
                // not advance their schedule using a different residual.
                xs.swap(shadow);std::vector<Term>().swap(shadow);
                std::vector<Term>().swap(direct);
                rem=shadow_rem;have_shadow=false;
            }
            const auto x=fold_round(a,b,sa,sb,m,len,high,rem,cfg.max_output,xs,square);
            if(x.limit||x.occupied-x.added>cfg.max_output-xs.size())return Status::output_limit;
            if(!rem){std::sort(xs.begin(),xs.end(),by_exponent);return Status::exact;}
            legacy_added=x.added;legacy_buckets=x.occupied-x.added;
        }
        stalled=legacy_added?0:stalled+1;
        if((legacy_buckets>m/2||stalled>=3)&&len<cap){
            len*=2;stalled=0;
        }else if(legacy_added>=legacy_buckets&&legacy_buckets<m/8&&len>64)len/=2;
    }
    return Status::work_limit;
}

struct WeightExceptions {
    U minimum=1;
    S count=0;
};

inline WeightExceptions weight_exceptions(const std::vector<Term>& x,U mass) {
    if(mass==x.size())return {};
    U minimum=x.front().coefficient;
    for(const auto t:x){
        minimum=std::min(minimum,t.coefficient);
        if(minimum==1)break;
    }
    return {minimum,static_cast<S>(std::count_if(x.begin(),x.end(),[&](Term t){
        return t.coefficient>minimum;
    }))};
}

inline bool folded_weight_exceptions(const std::vector<Term>& a,const std::vector<Term>& b,
                                     U sa,U sb,const Options& cfg,Result& result) {
    if(cfg.method!=Method::automatic||cfg.max_folds<=1||!cfg.max_pair_products||
       (sa==a.size()&&sb==b.size()))return false;
    const W pairs=W(a.size())*b.size();
    if(pairs>4*W(cfg.max_output))return false;
    const auto x=weight_exceptions(a,sa),y=weight_exceptions(b,sb);
    const W work=W(x.count)*b.size()+W(y.count)*a.size();
    if(!work||work>std::min({W(cfg.max_pair_products),W(65536),8*(W(a.size())+b.size()),pairs/32}))
        return false;
    const auto make_unit=[](const std::vector<Term>& v){
        std::vector<Term> u;
        u.reserve(v.size());
        for(const Term t:v)u.push_back({t.exponent,1});
        return u;
    };
    {
        const auto u=make_unit(a),v=make_unit(b);
        result.status=folded(u,v,static_cast<U>(u.size()),static_cast<U>(v.size()),cfg,result,true);
    }
    if(result.status!=Status::exact)return true;

    // All weights are positive: the unit product and the original have the
    // exact same support. Add nonnegative disjoint algebraic corrections.
    // Each addition is bounded by the caller-validated total output mass.
    for(auto& t:result.terms)t.coefficient*=x.minimum*y.minimum;
    const auto add=[&](U e,U c){
        const auto it=std::lower_bound(result.terms.begin(),result.terms.end(),Term{e,0},by_exponent);
        if(it==result.terms.end()||it->exponent!=e)
            throw std::logic_error("sparse convolution weighted exception absent");
        it->coefficient+=c;
    };
    for(const Term t:a)if(t.coefficient>x.minimum)
        for(const Term q:b)add(t.exponent+q.exponent,(t.coefficient-x.minimum)*q.coefficient);
    for(const Term t:b)if(t.coefficient>y.minimum){
        const U surplus=(t.coefficient-y.minimum)*x.minimum;
        for(const Term q:a)add(t.exponent+q.exponent,surplus);
    }
    return true;
}

} // namespace sparse_nonnegative_detail

// The sum of all products of positive coefficients, and the largest possible
// exponent, must each fit in uint64_t. Errors carry no partial answer.
inline SparseNonnegativeResult sparse_nonnegative_convolution(
        std::span<const SparseNonnegativeTerm> a,std::span<const SparseNonnegativeTerm> b,
        SparseNonnegativeOptions cfg) {
    using namespace sparse_nonnegative_detail;
    const auto zero=[](Term x){return x.coefficient==0;};
    if (std::all_of(a.begin(),a.end(),zero) || std::all_of(b.begin(),b.end(),zero)) return {};
    U sa=0,sb=0,ma=0,mb=0;
    auto x=normalized(a,sa,ma), y=normalized(b,sb,mb);
    if(W(sa)*sb>umax) throw std::overflow_error("sparse convolution total output mass");
    if(W(x.back().exponent)+y.back().exponent>umax) throw std::overflow_error("sparse convolution exponent");
    Result res;
    if(W(x.size())+y.size()-1>cfg.max_output) { res.status=Status::output_limit; return res; }
    const U s0=x.front().exponent,s1=y.front().exponent;
    U stride=0;
    for(auto& t:x){t.exponent-=s0;stride=std::gcd(stride,t.exponent);}
    for(auto& t:y){t.exponent-=s1;stride=std::gcd(stride,t.exponent);}
    if(!stride) stride=1;
    if(stride>1) {
        for(auto& t:x)t.exponent/=stride;
        for(auto& t:y)t.exponent/=stride;
    }
    const auto factor=[](std::vector<Term>& xs,U& sum,U& peak) {
        U h=0;
        for (const auto t:xs) { h=std::gcd(h,t.coefficient); if(h==1) break; }
        if(h>1) {
            for(auto& t:xs) t.coefficient/=h;
            sum/=h; peak/=h;
        }
        return h;
    };
    const U coefficient_step=factor(x,sa,ma)*factor(y,sb,mb);
    const W pairs=W(x.size())*y.size();
    if(std::min(x.size(),y.size())>1 && pairs>65536 &&
       (cfg.method==Method::deterministic || (cfg.method==Method::automatic && pairs>cfg.max_output))){
        const bool xy=separated_rows(x,y);
        if(xy || separated_rows(y,x)){
            res.method=cfg.method==Method::deterministic?Method::deterministic:Method::direct;
            if(pairs>cfg.max_output){res.status=Status::output_limit;return res;}
            const auto& rows=xy?x:y;const auto& cols=xy?y:x;
            res.terms.reserve(static_cast<S>(pairs));
            for(auto u:rows)for(auto v:cols)
                res.terms.push_back({(u.exponent+v.exponent)*stride+s0+s1,
                                     u.coefficient*v.coefficient*coefficient_step});
            return res;
        }
    }
    Plan p;MixedPlan mixed;TiledPlan tiles;LadderPlan ladder;CorePlan core;
    const S dense_limit=std::min(cfg.max_dense_span,convolution64_detail::max_length);
    if (cfg.method==Method::dense || (cfg.method==Method::automatic && (pairs>4096 || pairs>cfg.max_pair_products)))
        p=dense_plan(x,y,dense_limit);
    // Don't tax the established direct and one-/two-digit routes.
    if (!p.a && (cfg.method==Method::dense || (cfg.method==Method::automatic
                                              && pairs>cfg.max_pair_products && std::min(x.size(),y.size())>1)))
        mixed=mixed_dense_plan(x,y,dense_limit);
    if(!p.a && !mixed.a && cfg.method==Method::automatic && pairs>cfg.max_pair_products
       && std::min(x.size(),y.size())>1)
        tiles=tiled_plan(x,y,cfg,dense_limit);
    if(!p.a&&!mixed.a&&!tiles.n&&cfg.method==Method::automatic&&pairs>cfg.max_pair_products) {
        ladder=ladder_plan(x,y,cfg,dense_limit);
        if(!ladder.tiles.n)core=outlier_plan(x,y,cfg,dense_limit);
    }
    auto method=cfg.method;
    if(method==Method::automatic) {
        if(std::min(x.size(),y.size())==1 || (pairs<=cfg.max_pair_products && (pairs<=4096 || !p.a || pairs<=2*W(p.size()))))
            method=Method::direct;
        else if(p.a||mixed.a||tiles.n||ladder.tiles.n||core.a.kept) method=Method::dense;
        else method=Method::folded;
    }
    res.method=method;
    if(method==Method::deterministic) {
        // A representation is accepted only after *all* input coordinates
        // pass the no-carry checks. Limit packed span to O(|A|+|B|) <= O(T);
        // a fixed number of radix proposals, even if all are rejected.
        const W lower=W(x.size())+y.size()-1;
        const S limit=static_cast<S>(std::min<W>(8*lower,convolution64_detail::max_length));
        if(lower>=4096 && pairs>8*lower){
            p=dense_plan(x,y,limit);
            if(!p.a)mixed=mixed_dense_plan(x,y,limit);
        }
        const W bound=std::min(W(sa)*mb,W(sb)*ma);
        if(p.a)res.status=dense(x,y,p,bound,cfg.max_output,res.terms);
        else if(mixed.a)res.status=dense(x,y,mixed,bound,cfg.max_output,res.terms);
        else if((res.status=lift_moment_probe(x,y,sa,sb,cfg.max_output,res))==Status::work_limit) {
            LiftConvolve conv;
            res.status=sparse_lift_detail::solve(x,y,cfg.max_output,res.terms,res.support_interpolations,
                                                res.support_bucket_levels,conv)
                       ? Status::exact : Status::output_limit;
        }
    } else if(method==Method::direct) {
        // A single shift/scale always takes linear time, no pair-work throttle.
        if(std::min(x.size(),y.size())==1)
            cfg.max_pair_products=std::max(cfg.max_pair_products,std::max(x.size(),y.size()));
        if(!try_direct_triangle(x,y,cfg,res))
            res.status=direct(x,y,cfg,res.terms);
    } else if(method==Method::dense){
        const W bound=std::min(W(ma)*sb,W(mb)*sa);
        if(p.a)res.status=dense(x,y,p,bound,cfg.max_output,res.terms);
        else if(mixed.a)res.status=dense(x,y,mixed,bound,cfg.max_output,res.terms);
        else if(tiles.n)res.status=tiled(x,y,tiles,cfg.max_output,res.terms);
        else if(ladder.tiles.n)res.status=tiled(ladder.a,ladder.b,ladder.tiles,cfg.max_output,res.terms);
        else if(core.a.kept)res.status=outlier_dense(x,y,core,cfg.max_output,res.terms);
        else res.status=Status::work_limit;
    } else if (cfg.method!=Method::automatic ||
               (!factored_origin_product(x,y,cfg,dense_limit,res)&&!try_direct_triangle(x,y,cfg,res)&&
                !folded_weight_exceptions(x,y,sa,sb,cfg,res)))
        res.status=folded(x,y,sa,sb,cfg,res);
    if(res.status!=Status::exact) std::vector<Term>().swap(res.terms);
    else for(auto& t:res.terms) {
        t.exponent=t.exponent*stride+s0+s1;
        t.coefficient*=coefficient_step;
    }
    return res;
}
// Two arguments request the full product. Keep the original finite-budget
// dispatcher as a bounded probe (including its fast paths); if it cannot
// finish, compute the result with a deterministic output-sensitive bound.
// Passing an explicit Options object retains all legacy resource-limit semantics.
inline SparseNonnegativeResult sparse_nonnegative_convolution(
        std::span<const SparseNonnegativeTerm> a,std::span<const SparseNonnegativeTerm> b) {
    auto quick=sparse_nonnegative_convolution(a,b,SparseNonnegativeOptions{});
    if(quick.status==SparseNonnegativeStatus::exact) return quick;
    SparseNonnegativeOptions cfg;
    cfg.method=SparseNonnegativeMethod::deterministic;
    cfg.max_output=std::numeric_limits<std::size_t>::max();
    return sparse_nonnegative_convolution(a,b,cfg);
}
} // namespace eez::fast
