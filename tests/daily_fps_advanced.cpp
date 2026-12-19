#include "../daily/fps/MultivariateSeries.hpp"
#include "../daily/fps/DifferentialSeries.hpp"
#include "../daily/fps/SeriesComposition.hpp"
#include "../daily/fps/PolynomialTools.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
using P=Series;
static std::mt19937 rng(10345);
static P gen(usize n) {
    P a(n);
    for (auto& x:a) x=rng()%23;
    return a;
}
static P naive(const P& a,const P& b,usize n) {
    P c(n);
    for (usize i=0; i<a.size() && i<n; ++i)
        for (usize j=0; j<b.size() && i+j<n; ++j) c[i+j]+=a[i]*b[j];
    return c;
}
static void substitution() {
    assert(compose({},{},0).empty());
    assert(revert({0},1)==P{0});
    assert(middle_product({1,2,3},{4,5})==P({14,23}));
    assert(compose({1,2,3},{},4)==P({1,0,0,0}));
    for (usize n:{1,2,3,5,7,8,13,16,17,31,32,33,45,70,128,131,192}) {
        auto g=gen(n+1),f=gen(n+3),w=gen(n);
        g[0]=0;
        g[1]=7;
        P p{1},c(n),d(n);
        for (usize i=0; i<n; ++i) {
            c+=p*f[i];
            for (usize j=0; j<p.size(); ++j) d[i]+=p[j]*w[j];
            p=naive(p,g,n);
        }
        assert(c==compose(f,g,n));
        assert(d==power_projection(g,w,n));
        assert(d==power_coefficients(g,w.rev(),n-1));
        auto h=revert(g,n);
        assert(compose(h,g,n)==P({0,1}).pre(n));
        assert(compose(g,h,n)==P({0,1}).pre(n));
    }
    P cat{0,1};
    for (usize i=2; i<=65; ++i) {
        mint v=0;
        for (usize j=1; j<i; ++j) v+=cat[j]*cat[i-j];
        cat.push_back(v);
        assert(lagrange_inversion({0,1},P{1,-1}.inv(i),i)==v);
    }
    assert(revert({0,1,-1},66)==cat);
}
static void polynomials() {
    for (int t=0; t<90; ++t) {
        auto a=gen(rng()%52),b=gen(rng()%44);
        auto [g,x,y]=extgcd(a,b);
        auto z=x*a+y*b;
        z.trim();
        assert(g==z);
        if (!g.empty()) assert(g.back()==1 && (a%g).empty() && (b%g).empty());
        b.push_back(1);
        auto inv=inv_mod(a,b);
        if (inv) assert((a*(*inv))%b==P{1}%b);
        else assert(gcd(a,b).size()>1);
        int k=rng()%20;
        P r=P{1}%b;
        for (int i=0; i<k; ++i) r=(r*a)%b;
        assert(r==pow_mod(a,k,b));
        b[0]=5;
        usize start=rng()%200;
        auto window=rational_window(a,b,start,50);
        auto expected=a.div(b,start+50);
        assert(window==(expected>>start));
        auto sums=power_sums(a,32);
        for (int i=0; i<=32; ++i) {
            mint s=0;
            for (auto e:a) s+=e.pow(i);
            assert(s==sums[i]);
        }
    }
    assert(!inv_mod({1,1},{1,2,1}));
    assert(rational_window({1},{1,0,-1},~std::uint64_t(0),4)==P({0,1,0,1}));
    std::vector<Fraction> terms;
    P expected(75);
    for (int i=0; i<43; ++i) {
        auto p=gen(3),q=gen(4);
        q[0]=3;
        terms.emplace_back(p,q);
        expected+=p.div(q,75);
    }
    auto [a,b]=sum_rational(terms);
    assert(a.div(b,75)==expected);
}
static void equations() {
    for (usize n:{1,2,3,15,17,50,104,190}) {
        auto f=gen(n);
        f[0]=0;
        auto [s,c]=sincos(f,n);
        assert(naive(s,s,n)+naive(c,c,n)==P{1}.pre(n));
        assert(arcsine(s,n)==f);
        assert(arctangent(tangent(f,n),n)==f);
        assert(riccati({1},{},{1},0,n)==tangent({0,1},n));
        auto a=gen(n),b=gen(n);
        auto y=riccati(a,b,c,7,n);
        assert(y[0]==7);
        assert(y.diff()==a.pre(n-1)+naive(b,y,n-1)+naive(c,naive(y,y,n-1),n-1));
        auto z=solve_ode([](const P& u,usize m) {
            auto e=u.exp(m);
            return std::pair{e,e};
        },0,n);
        assert(z==-P({1,-1}).log(n));
    }
}
static void boxes() {
    for (const std::vector<usize>& dims:std::vector<std::vector<usize>>{{},{1},{2,2},{3,4,5},{7,1,3,2},{4,2,2,2,3}}) {
        MultivariateSeries box(dims);
        auto a=gen(box.size()),b=gen(box.size());
        a[0]=1;
        b[0]=0;
        auto multiply=[&](const P& x,const P& y) {
            P z(box.size());
            for (usize i=0; i<z.size(); ++i) for (usize j=0; j<z.size(); ++j) {
                bool ok=true;
                usize u=i,v=j;
                for (auto it=dims.rbegin(); it!=dims.rend(); ++it) {
                    if (u%*it+v%*it>=*it) ok=false;
                    u/=*it;
                    v/=*it;
                }
                if (ok) z[i+j]+=x[i]*y[j];
            }
            return z;
        };
        P p=P{1}.pre(a.size()),r=p;
        assert(box.mul(a,b)==multiply(a,b));
        assert(multiply(a,box.inv(a))==p);
        assert(box.exp(box.log(a))==a);
        for (usize i=1; i<=20; ++i) {
            p=multiply(p,b)/mint(i);
            r+=p;
        }
        assert(box.exp(b)==r);
        assert(box.pow(b,3)==multiply(b,multiply(b,b)));
    }
}
static P slow_gcd(P a,P b) {
    a.trim();
    b.trim();
    while (!b.empty()) {
        const auto z=b.back().inv();
        while (a.size()>=b.size()) {
            const usize k=a.size()-b.size();
            const mint t=a.back()*z;
            for (usize i=0; i<b.size(); ++i) a[i+k]-=t*b[i];
            a.trim();
        }
        a.swap(b);
    }
    if (!a.empty()) a/=a.back();
    return a;
}
static void check_euclid(const P& a,const P& b) {
    auto [g,x,y]=extgcd(a,b);
    auto e=a*x+b*y;
    e.trim();
    assert(e==g && g==slow_gcd(a,b) && g==gcd(a,b));
}
static void congruences() {
    check_euclid({},{});
    check_euclid({},{0,2,0});
    for (int i=0; i<85; ++i) {
        P d=gen(1+rng()%32);
        auto a=gen(51+rng()%310)*d;
        auto b=gen(i%2 ? a.size() : 1+rng()%310)*d;
        check_euclid(a,b);
        check_euclid(b,a);
    }
    P a{1},b{0,1};
    for (usize i=0; i<1200; ++i) {
        auto c=(b<<1)+a;
        a=std::move(b);
        b=std::move(c);
    }
    check_euclid(a,b);
    auto inv=inv_mod(a,b);
    assert(inv && (a*(*inv))%b==P{1});
    auto z=solve_congruence({0,2},{0,6},{0,0,4});
    assert(z && z->residue==P{3} && z->modulus==P({0,1}));
    assert(!solve_congruence({0,1},{1},{0,0,1}));
    assert(!solve_congruence({},{1},{1,1}));
    std::vector<PolynomialCongruence> c{{{1,2},{0,0,1}},{{1},{0,1}},{{4},{2,-2}}};
    auto r=polynomial_crt(c);
    assert(r && r->residue==P({1,2,1}) && r->modulus==P({0,0,-1,1}));
    c[1].residue={2};
    assert(!polynomial_crt(c));
    assert(polynomial_crt({})->modulus==P{1});
    auto f=gen(750);
    f.trim();
    c.clear();
    for (int i=0; i<20; ++i) {
        auto m=gen(72)*P{1,2,3};
        c.push_back({f%m,m});
    }
    r=polynomial_crt(c);
    assert(r && r->residue==f && r->modulus.back()==1);
    for (auto& q:c) assert((r->modulus%q.modulus).empty());
}
int main() {
    congruences();
    boxes();
    equations();
    substitution();
    polynomials();
}
