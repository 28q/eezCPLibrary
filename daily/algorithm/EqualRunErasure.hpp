#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualRunErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct EqualRunErasureMove { std::size_t l, r; }; // erase all still-live original positions in [l,r)
struct EqualRunErasurePlan {
    std::size_t minimum = 0;
    std::vector<std::size_t> kept; // original positions spelling the target, in order
    std::vector<EqualRunErasureMove> moves;
};

namespace equal_run_erasure_detail {
using U = std::size_t;
using C = std::uint32_t;
inline constexpr C inf = std::numeric_limits<C>::max();
inline U cells(U rows, U stride) {
    if (rows > std::vector<C>{}.max_size()/stride) throw std::length_error("equal-run erasure DP");
    return rows*stride;
}
template<bool plan, class P, class Q, class Eq>
std::optional<EqualRunErasurePlan> solve(const P& p, const Q& q, Eq& eq) {
    const U original=p.size(), m=q.size();
    if (m>original) return std::nullopt;
    if (original>=inf) throw std::length_error("equal-run erasure sequence");
    U matched=0;
    for (U i=0;i<original && matched<m;++i) if (eq(p[i],q[matched])) ++matched;
    if (matched!=m) return std::nullopt; // survivors must be a subsequence
    EqualRunErasurePlan out;
    if (original==m) {
        if constexpr (plan) { out.kept.resize(m); std::iota(out.kept.begin(),out.kept.end(),U{0}); }
        return out;
    }

    // With an empty target and one or two equivalence classes, the remaining
    // runs alternate. Erase odd-indexed runs, then all of the first class.
    if (!m) {
        U runs=1, second=0;
        bool binary=true;
        for (U i=1;i<original;++i) if (!eq(p[i-1],p[i])) {
            ++runs;
            if (runs==2) second=i;
            else if (!eq(p[i],p[(runs&1)?0:second])) { binary=false; break; }
        }
        if (binary) {
            out.minimum=runs/2+1;
            if constexpr (plan) {
                out.moves.reserve(out.minimum);
                U start=0;
                bool erase=false;
                for (U i=1;i<=original;++i) if (i==original || !eq(p[i-1],p[i])) {
                    if (erase) out.moves.push_back({start,i});
                    start=i; erase=!erase;
                }
                out.moves.push_back({0,original});
            }
            return out;
        }
    }

    // For empty targets only: adjacent equivalent copies may be erased together without loss.
    std::vector<U> run;
    if (!m) for (U i=0;i<original;++i)
        if (!i || !eq(p[i-1],p[i])) run.push_back(i);
    const U n=m?original:run.size(), R=n-m, stride=R+1;
    auto pos=[&](U i)->U { return m?i:(i==n?original:run[i]); };
    std::vector<C> clear(cells(n+1,stride));
    auto d=[&](U l,U r)->C& { return clear[l*stride+(r-l)]; };
    for (U len=1;len<=R;++len) for (U l=0;l<=n-len;++l) {
        const U r=l+len;
        C ans=1+d(l+1,r);
        for (U k=l+1;k<r;++k)
            if (eq(p[pos(l)],p[pos(k)])) ans=std::min(ans,d(l+1,k)+d(k,r));
        d(l,r)=ans;
    }

    // After t kept items, x erased items mean that exactly t+x input items were consumed.
    U last=0;
    std::vector<C> prev_choice;
    if (m) {
        if constexpr (plan) prev_choice.resize(cells(m,stride));
        std::vector<C> old(stride,inf), next(stride,inf); old[0]=0;
        for (U t=0;t<m;++t) {
            std::fill(next.begin(),next.end(),inf);
            for (U y=0;y<=R;++y) if (eq(p[t+y],q[t])) {
                for (U x=0;x<=y;++x) if (old[x]!=inf) {
                    const C cost=old[x]+d(t+x,t+y);
                    if (cost<next[y]) {
                        next[y]=cost;
                        if constexpr (plan) prev_choice[t*stride+y]=static_cast<C>(x);
                    }
                }
            }
            old.swap(next);
        }
        C best=inf;
        for (U y=0;y<=R;++y) if (old[y]!=inf) {
            const C cost=old[y]+d(m+y,n);
            if (cost<best) { best=cost; last=y; }
        }
        out.minimum=best;
    } else out.minimum=d(0,n);

    if constexpr (plan) {
        out.kept.resize(m);
        for (U t=m;t>0;--t) {
            out.kept[t-1]=(t-1)+last;
            last=prev_choice[(t-1)*stride+last];
        }
        struct Task { U l,r,head; }; // surviving positions from head through l merge at l's erasure
        std::vector<Task> stack;
        auto gap=[&](U l,U r) {
            if (l<r) stack.push_back({l,r,l});
            while (!stack.empty()) {
                const auto [a,b,head]=stack.back(); stack.pop_back();
                if (d(a,b)==1+d(a+1,b)) {
                    out.moves.push_back({pos(head),pos(a+1)});
                    if (a+1<b) stack.push_back({a+1,b,a+1});
                } else {
                    U k=a+1;
                    while (k<b && (!eq(p[pos(a)],p[pos(k)]) || d(a+1,k)+d(k,b)!=d(a,b))) ++k;
                    if (k==b) throw std::logic_error("equal-run erasure reconstruction");
                    stack.push_back({k,b,head}); // prefix joins k after its separating gap is gone
                    if (a+1<k) stack.push_back({a+1,k,a+1});
                }
            }
        };
        U left=0;
        for (U keep:out.kept) { gap(left,keep); left=keep+1; }
        gap(left,n);
    }
    return out;
}
} // namespace equal_run_erasure_detail

// A move erases any nonempty equal-valued consecutive block (not necessarily a maximal run).
// nullopt iff q is not a subsequence of p. Eq must be an equivalence relation.
template<class P,class Q,class Eq=std::equal_to<>>
std::optional<std::size_t> minimum_equal_run_erasures(const P& p,const Q& q,Eq eq={}) {
    const auto x=equal_run_erasure_detail::solve<false>(p,q,eq);
    if (!x) return std::nullopt;
    return x->minimum;
}
template<class P,class Q,class Eq=std::equal_to<>>
std::optional<EqualRunErasurePlan> equal_run_erasure_plan(const P& p,const Q& q,Eq eq={}) {
    return equal_run_erasure_detail::solve<true>(p,q,eq);
}

} // namespace eez::daily
