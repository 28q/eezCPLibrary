#include "../daily/fps/PointPlan.hpp"
#include "../daily/fps/HomogeneousTransform.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
template<class Op> void invalid(Op op) {
    try { op(); assert(false); } catch (const std::invalid_argument&) {}
}
int main() {
    std::mt19937 rng(773);
    for (usize n:{0,1,2,7,32,33,69,160,283}) {
        Series x(n),y(n),w(n),f(n);
        for (usize j=0; j<n; ++j) {
            x[j]=j*2;
            y[j]=j*2+1;
            w[j]=rng();
            f[j]=rng();
        }
        PointPlan a(x),b(y);
        Series moments(n+29),values(n),rhs(n);
        for (usize i=0; i<n; ++i) {
            values[i]=f.eval(x[i]);
            mint v=w[i];
            for (auto& s:moments) { s+=v; v*=x[i]; }
            for (usize j=0; j<n; ++j) rhs[i]+=w[j]*(x[i]-y[j]).inv();
        }
        assert(multipoint_eval(f,x)==values && interpolate(x,values)==f);
        assert(a.transpose(w,n+29)==moments);
        assert(a.transpose(w,0).empty());
        assert(a.interpolate_transpose(moments.pre(n))==w);
        assert(a.cauchy_apply(b,w)==rhs);
        assert(a.cauchy_solve(b,rhs)==w);
        auto p=from_roots(x);
        assert(p.size()==n+1 && p.back()==1 && a.evaluate(p)==Series(n));
        if (n) {
            invalid([&]{ a.cauchy_apply(a,w); });
            invalid([&]{ a.cauchy_solve(a,w); });
        }
    }
    PointPlan rep({1,2,1});
    assert(rep.transpose({1,2,3},4)==Series({6,8,12,20}));
    invalid([&]{ rep.interpolate_transpose({1,2,3}); });
    invalid([&]{ rep.transpose({},0); });
    invalid([&]{ rep.cauchy_solve(PointPlan({4}),{0}); });
    assert(PointPlan({3}).cauchy_apply(PointPlan({1,1}),{2,4})==Series{3});
    for (int t=0; t<100; ++t) {
        Series f(t);
        for (auto& e:f) e=rng();
        if (t%4==2) f.back()=0;
        HomogeneousTransform h{rng(),rng(),t%2 ? rng() : 0,t%3 ? rng() : 0};
        if (t%5==1) h.a=h.b=0;
        Series g=h(f);
        assert(g.size()==f.size());
        for (mint z:{0,1,2,15}) {
            mint s=0;
            for (usize i=0; i<f.size(); ++i)
                s+=f[i]*(h.a*z+h.b).pow(i)*(h.c*z+h.d).pow(f.size()-1-i);
            assert(s==g.eval(z));
        }
        assert(h.pow(0)(f)==f && h.pow(3)(f)==h(h(g)));
    }
}
