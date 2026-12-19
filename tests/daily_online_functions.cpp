#include "../daily/fps/OnlineFunctions.hpp"
#include "../daily/fps/DifferentialSeries.hpp"
#include <cassert>
#include <random>
using namespace eez::daily::fps998;
using P=Series;
template<class F> static void invalid(F f) {
    try { f(); } catch (const std::logic_error&) { return; }
    assert(false);
}
int main() {
    std::mt19937 rng(62289);
    for (usize n:{1,2,3,16,64,129,257,1025,2051}) {
        P a(n),b(n);
        for (auto& x:a) x=rng();
        for (auto& x:b) x=rng();
        b[0]=1;
        a[0]=0;
        const auto square=b.mul(b,n);
        OnlineDivision div;
        OnlineLog log;
        OnlinePower pow(-7);
        OnlineSqrt root,negative(true);
        OnlineSinCos trig;
        P q,l,r,p,s,c;
        for (usize i=0; i<n; ++i) {
            q.push_back(div.push(a[i],b[i]));
            l.push_back(log.push(b[i]));
            p.push_back(pow.push(b[i]));
            r.push_back(root.push(square[i]));
            assert(negative.push(square[i])==-r[i]);
            auto [u,v]=trig.push(a[i]);
            s.push_back(u);
            c.push_back(v);
        }
        assert(q.mul(b,n)==a);
        assert(l==b.log(n));
        assert(p==b.pow(-7,n));
        assert(r.mul(r,n)==square);
        assert(sincos(a,n)==std::make_pair(s,c));
    }
    // Feedback: y=1/(1-xy) yields Catalan numbers.
    OnlineDivision cat;
    mint prev=cat.push(1,1);
    for (int t=1; t<1024; ++t) {
        mint next=cat.push(0,-prev);
        assert(next*(t+1)==prev*(4*t-2));
        prev=next;
    }
    invalid([]{ OnlineDivision{}.push(1,0); });
    invalid([]{ OnlineLog{}.push(0); });
    invalid([]{ OnlineSqrt{}.push(0); });
    invalid([]{ OnlineSqrt{}.push(3); });
    invalid([]{ OnlineSinCos{}.push(1); });
}
