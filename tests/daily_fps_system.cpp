#include "../daily/fps/ImplicitSystem.hpp"
#include <cassert>
#include <random>
using namespace eez::daily::fps998;
using J=SeriesJet;
using P=Series;

template<class F> void invalid(F f) {
    try { f(); } catch (const std::logic_error&) { return; }
    assert(false);
}
static P product(const P& a,const P& b,usize n) {
    P r(n);
    for (usize i=0; i<a.size() && i<n; ++i)
        for (usize j=0; j<b.size() && i+j<n; ++j) r[i+j]+=a[i]*b[j];
    return r;
}
static void jets() {
    constexpr usize n=101;
    P a(n),b(n),c(n);
    std::mt19937 rng(104399);
    for (usize i=1; i<n; ++i) { a[i]=rng(); b[i]=rng(); c[i]=rng(); }
    auto j=J::seed(a,{b,c});
    auto g=(j.exp()+2*j.pow(3))/(1+j);
    auto e=a.exp(n),den=(P{1}+a).inv(n),a2=product(a,a,n);
    auto val=product(e+product(a,a2,n)*2,den,n);
    auto slope=product(e+a2*6-val,den,n);
    assert(g.value()==val);
    assert(g.partial(0)==product(slope,b,n));
    assert(g.partial(1)==product(slope,c,n));
    assert(j.exp().log().partial(0)==b);
    assert(j.pow(0).partial(1)==P(n));
    assert((1/(1-j)).value()==(P{1}-a).inv(n));
    auto [v,jac]=series_jacobian([](const J& x,const JetVector& y) {
        return JetVector{y[0]*y[1]+x,y[0].pow(2),x+3};
    },{a,b},n);
    assert(v[0]==product(a,b,n)+P({0,1}));
    assert(jac[0][0]==b && jac[0][1]==a && jac[1][0]==a*2);
    assert(jac[2][0]==P(n) && jac[2][1]==P(n));
    invalid([&]{ (void)(j+J::variable(a,n)); });
    invalid([&]{ (void)(j*J::constant(a,7)); });
    invalid([&]{ (void)J::variable(a,3,1,1); });
}
static void implicit() {
    auto pair=[](const J& x,const JetVector& y) {
        return JetVector{y[1]-1-x*y[0]*y[1], y[0]-2-x*y[1].pow(2)};
    };
    auto cat=[](const J& x,const J& y){ return y-1-x*y*y; };
    auto rooted=[](const J& x,const J& y){ return y-x*y.exp(); };
    for (usize n:{0,1,2,3,7,9,32,67,127,256,257}) {
        auto s=implicit_system(pair,{2,1},n);
        P a(n),b(n),c(n);
        if (n) { a[0]=2;b[0]=c[0]=1; }
        for (usize i=1; i<n; ++i)
            for (usize j=0; j<i; ++j) {
                a[i]+=b[j]*b[i-1-j];
                b[i]+=a[j]*b[i-1-j];
                c[i]+=c[j]*c[i-1-j];
            }
        assert(s[0]==a && s[1]==b);
        assert(implicit_series(cat,1,n)==c);
        auto tree=implicit_series(rooted,0,n);
        mint fact=1;
        for (usize i=1; i<n; ++i) {
            fact*=i;
            assert(tree[i]*fact==mint(i).pow(i-1));
        }
    }
    invalid([&]{ implicit_series(cat,0,1); });
    invalid([&]{ implicit_series([](const J&,const J& y){return y*y;},0,5); });
    invalid([&]{ implicit_system([](const J& x,const JetVector&){return JetVector{x};},{0,1},4); });
}
static void ode() {
    auto harmonic=[](const J&,const JetVector& y){ return JetVector{y[1],-y[0]}; };
    auto nonlinear=[](const J& x,const JetVector& y) {
        return JetVector{y[0]*y[1]+x,y[0].pow(2)+y[1].pow(2)+1};
    };
    for (usize n:{0,1,2,3,9,64,83,175}) {
        auto z=ode_system(harmonic,{0,1},n);
        auto [s,c]=sincos({0,1},n);
        assert(z[0]==s && z[1]==c);
        auto y=ode_system(nonlinear,{2,1},n);
        assert(ode_auto([](const J&,const J& u){return u.exp();},0,n)==-P({1,-1}).log(n));
        if (n) {
            assert(y[0][0]==2 && y[1][0]==1);
            assert(y[0].diff()==product(y[0],y[1],n-1)+P({0,1}).pre(n-1));
            assert(y[1].diff()==product(y[0],y[0],n-1)+product(y[1],y[1],n-1)+P{1}.pre(n-1));
        }
    }
    invalid([]{ linear_ode_system({},{{1}},{2},3); });
}
int main() {
    jets();
    implicit();
    ode();
}
