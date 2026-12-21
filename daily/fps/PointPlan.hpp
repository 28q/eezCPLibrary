#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PointPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PointPlan.hpp.html
#include "FPS.hpp"
#include "PolynomialPointTree.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// V[i,j] = x[i]^j. One product tree supports V, V^T and both inverse maps.
class PointPlan {
    PolynomialPointTree<mint,decltype(&ntt998::convolution)> tree;

    static Series divide(Series f,const Series& g) {
        Series pref(g.size()+1,1);
        for (usize i=0; i<g.size(); ++i) pref[i+1]=pref[i]*g[i];
        if (!pref.back().val()) throw std::invalid_argument("singular point system");
        mint z=pref.back().inv();
        for (usize i=g.size(); i--;) {
            f[i]*=pref[i]*z;
            z*=g[i];
        }
        return f;
    }
public:
    explicit PointPlan(const Series& x) : tree(x,0,1,ntt998::convolution) {}
    usize size() const { return tree.size(); }
    Series product() const { return tree.product(); }
    Series evaluate(const Series& f) const { return tree.evaluate(f); }
    Series interpolate(const Series& y) const {
        return tree.interpolate(y,[](mint t){ return t.inv(); });
    }
    Series transpose(const Series& w,usize n) const {
        // sum w_i/(1-x_i t) = rev(weighted_sum) / rev(product).
        if (w.size()!=size()) throw std::invalid_argument("wrong number of weights");
        if (!n || !size()) return Series(n);
        return Series(tree.weighted_sum(w)).rev().div(product().rev(),n);
    }
    Series interpolate_transpose(const Series& w) const {
        if (w.size()!=size()) throw std::invalid_argument("wrong number of moments");
        if (!size()) return {};
        auto p=product();
        // [t^k] h(t) = sum_i w_i p_{k+i+1}. Then h(x_j) is the
        // pairing with p(X)/(X-x_j), before scaling by p'(x_j).
        auto h=p.rev().mul(w,size()).rev();
        return divide(evaluate(h),evaluate(p.diff()));
    }

    // C[i,j] = 1 / (x[i]-y[j]), with x the points of this plan.
    Series cauchy_apply(const PointPlan& y,const Series& w) const {
        return divide(evaluate(y.tree.weighted_sum(w)),evaluate(y.product()));
    }
    Series cauchy_solve(const PointPlan& y,const Series& rhs) const {
        if (size()!=y.size() || size()!=rhs.size())
            throw std::invalid_argument("expected square Cauchy system");
        auto q=y.product(),values=evaluate(q);
        for (usize i=0; i<size(); ++i) {
            if (!values[i].val()) throw std::invalid_argument("coincident Cauchy points");
            values[i]*=rhs[i];
        }
        // Interpolate the numerator of sum_j w_j/(X-y_j), then take residues.
        auto p=interpolate(values);
        return divide(y.evaluate(p),y.evaluate(q.diff()));
    }
};

inline Series multipoint_eval(const Series& f,const Series& x) {
    return PointPlan(x).evaluate(f);
}
inline Series interpolate(const Series& x,const Series& y) {
    return PointPlan(x).interpolate(y);
}
inline Series from_roots(const Series& x) { return PointPlan(x).product(); }
} // namespace eez::daily::fps998
