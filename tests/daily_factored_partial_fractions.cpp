#include "../daily/fps/FactoredPartialFractions.hpp"
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using namespace eez::daily::fps998;
using Plan=FactoredPartialFractionPlan;

// Oracle uses only direct coefficient multiplication and addition, never CRT or division.
static Series slow(const Series& a,const Series& b) {
    if (a.empty() || b.empty()) return {};
    Series c(a.size()+b.size()-1);
    for (usize i=0;i<a.size();++i) for (usize j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];
    c.trim();return c;
}
static Series power(Series a,usize k) {
    Series ans{1};while(k--) ans=slow(ans,a);return ans;
}
template<class E,class Fn> static void throws(Fn fn) {
    try { fn(); } catch(const E&) {return;} assert(false);
}
static void small() {
    std::mt19937 rng(123875);
    for (int rep=0;rep<420;++rep) {
        usize k=1+rng()%5;
        std::vector<Plan::Factor> factors;
        std::vector<Series> bases;
        unsigned root=0;
        for (usize i=0;i<k;++i) {
            Series b{1+rng()%17};
            for (usize j=0,d=1+rng()%3;j<d;++j) b=slow(b,Series{-mint(root+i),1});
            root+=4;
            // Factors are pairwise coprime, but may have repeated roots themselves.
            bases.push_back(b); if (rep%2) b.resize(b.size()+2);
            factors.push_back({b,1+rng()%5});
        }
        Plan plan(factors); Series den{1};
        for (usize i=0;i<k;++i) den=slow(den,power(bases[i],factors[i].order));
        assert(plan.denominator()==den);
        for (int take=0;take<3;++take) {
            Series whole;
            for (usize j=0,n=rng()%6;j<n;++j) whole.push_back(rng()%11);
            whole.trim();
            auto p=slow(whole,den);
            std::vector<std::vector<Series>> expect(k);
            for (usize i=0;i<k;++i) {
                Series co{1};
                for (usize v=0;v<k;++v) if (v!=i) co=slow(co,power(bases[v],factors[v].order));
                expect[i].resize(factors[i].order);
                for (usize j=factors[i].order;j>0;--j) {
                    Series a(bases[i].size()-1);
                    if (take) for (auto& x:a) x=mint(int(rng()%11)-5);
                    a.trim(); expect[i][j-1]=a;
                    p+=slow(a,co);
                    co=slow(co,bases[i]);
                }
            }
            p.resize(p.size()+2);
            auto z=plan.decompose(p);
            assert(z.polynomial==whole && z.numerators==expect);
        }
    }
}
int main() {
    small();
    std::vector<Plan::Factor> fs;
    Plan id(fs); assert(id.denominator()==Series{1});
    assert(id.decompose({3,0}).polynomial==Series{3} && id.decompose({}).numerators.empty());
    for (auto f:std::vector<Plan::Factor>{{{},1},{{8,0},2},{{1,2},0}}) {
        fs={f};throws<std::invalid_argument>([&]{Plan x(fs);});
    }
    fs={{{1,1},2},{{1,2,1},3}};throws<std::invalid_argument>([&]{Plan x(fs);});
    fs={{{0,1},std::numeric_limits<usize>::max()}};throws<std::length_error>([&]{Plan x(fs);});
    fs={{{1,0,1},3},{{0,1},2}};  // from the guide; bases need not be linear
    auto z=Plan(fs).decompose({0,0,1});
    assert(z.numerators[0][2]==Series{1} && z.numerators[1][0].empty());
    // 1 / product (x-i): residue 1/(i! (-1)^(n-1-i) (n-1-i)!).
    constexpr usize n=4096;
    fs.clear(); std::vector<mint> fact(n,1);
    for (usize i=0;i<n;++i) {fs.push_back({{-mint(i),1},1}); if(i)fact[i]=fact[i-1]*i;}
    auto a=Plan(fs).decompose({1});
    for (usize i=0;i<n;++i) {
        mint sign=(n-1-i)%2 ? -1 : 1;
        assert(a.numerators[i][0].size()==1);
        assert(a.numerators[i][0][0]*fact[i]*fact[n-1-i]==sign);
    }
    std::cout<<"1260 literal partial fractions; 4096 simple residues; empty/noncoprime/order guards OK\n";
}
