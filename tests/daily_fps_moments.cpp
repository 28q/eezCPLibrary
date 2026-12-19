#include "../daily/fps/GeometricMoments.hpp"
#include "../daily/fps/ProductTree.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
using U=std::uint64_t;
using P=Series;
static std::mt19937 rng(4101);
static void moments() {
    for (int it=0; it<110; ++it) {
        const int count=rng()%40,d=rng()%95;
        mint r=it%4==0 ? 0 : it%4==1 ? 1 : rng();
        mint a=rng(),b=it%7==0 ? 0 : rng();
        P f(d+1),expected(d+1);
        for (auto& x:f) x=rng();
        GeometricPolynomialSum plan(f,r,a,b);
        auto g=sum_translates(f,count,r,b);
        mint sum=0,partial=0,z=1;
        for (int i=0; i<count; ++i,z*=r) {
            auto x=a+b*i;
            mint term=z*f.eval(x);
            sum+=term;
            if (i>=count/2) partial+=term;
            mint t=z;
            for (int k=0; k<=d; ++k,t*=x) expected[k]+=t;
        }
        assert(geometric_moments(count,d,r,a,b)==expected);
        assert(g.eval(a)==sum && plan.prefix(count)==sum);
        assert(plan.sum(count/2,count)==partial);
        if (b!=0 || r!=1) {
            auto h=antidifference(f,b,r);
            auto residual=h.shift(b)*r-h-f;
            residual.trim();
            assert(residual.empty());
        }
    }
    const U last=~U(0);
    auto m=geometric_moments(last,2);
    mint n=last;
    assert(m[0]==n && m[1]*2==n*(n-1) && m[2]*6==n*(n-1)*(2*n-1));
    assert(geometric_moments(998244353,31)==P(32));
    assert(GeometricPolynomialSum({1,2},0,3,0).prefix(last)==7);
    assert(GeometricPolynomialSum({},1).sum(4,8)==0);
    try { antidifference({1},0,1); assert(false); } catch (const std::invalid_argument&) {}
}

static P product(const P& a,const P& b,usize len) {
    P z(len);
    for (usize i=0; i<a.size() && i<len; ++i)
        for (usize j=0; j<b.size() && i+j<len; ++j) z[i+j]+=a[i]*b[j];
    return z;
}
static void products() {
    for (int it=0; it<125; ++it) {
        usize count=rng()%21,len=rng()%106;
        std::vector<P> factors(count);
        for (auto& f:factors) {
            f.resize(1+rng()%13);
            for (auto& x:f) x=rng()%13;
        }
        if (it%5==0 && count) factors[0].clear();
        if (it%9==0 && count) factors.back()={0};
        ProductTree plan(factors,len);
        P reward(rng()%135);
        for (auto& x:reward) x=rng();
        auto grad=plan.pullback(reward);
        auto degree=rng()%120;
        auto except=plan.except_coefficient(degree);
        for (usize i=0; i<=count; ++i) {
            auto u=P{1}.pre(len);
            for (usize j=0; j<count; ++j) if (j!=i) u=product(u,factors[j],len);
            if (i==count) {
                assert(plan.product().pre(len)==u);
                break;
            }
            assert(except[i]==u.coeff(degree));
            usize size=std::min(len,std::max(usize(1),factors[i].size()));
            assert(grad[i].size()==size);
            for (usize j=0; j<size; ++j) {
                mint expected=0;
                for (usize k=j; k<len; ++k) expected+=reward.coeff(k)*u[k-j];
                assert(expected==grad[i][j]);
            }
        }
    }
}
int main() {
    moments();
    products();
}
