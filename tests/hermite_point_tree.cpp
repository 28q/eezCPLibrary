#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>
#include "../daily/fps/HermitePointTree.hpp"
#include "../daily/convolution/ntt998.hpp"

using eez::daily::HermitePointTree;

template<int P>
struct F {
    int x;
    explicit F(int v):x((v%P+P)%P) {}
    friend F operator+(F a,F b){return F(a.x+b.x);}
    friend F operator-(F a,F b){return F(a.x-b.x);}
    friend F operator*(F a,F b){return F(a.x*b.x);}
    bool operator==(const F&)const=default;
    F inv() const {
        for(int i=1;i<P;++i) if(x*i%P==1) return F(i);
        throw std::invalid_argument("zero inverse");
    }
};

template<int P>
void trial(std::mt19937& rng) {
    using K=F<P>;
    const auto conv=[](std::span<const K> a,std::span<const K> b) {
        std::vector<K> c(a.size()+b.size()-1,K(0));
        for(std::size_t i=0;i<a.size();++i)
            for(std::size_t j=0;j<b.size();++j) c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    using Tree=HermitePointTree<K,decltype(conv)>;
    std::array<int,P> ids;
    for(int i=0;i<P;++i) ids[i]=i;
    for(int rep=0;rep<850;++rep) {
        std::shuffle(ids.begin(),ids.end(),rng);
        std::vector<typename Tree::Point> points;
        const int count=rng()%(P+1);
        for(int i=0;i<count;++i) points.push_back({K(ids[i]),1+rng()%35});
        const Tree tree(points,K(0),K(1),conv);
        std::vector<K> original(tree.total(),K(0));
        for(auto& x:original) x=K(rng()%P);
        auto long_poly=original;
        for(int i=0;i<int(rng()%15);++i) long_poly.emplace_back(rng()%P);
        const auto check=[&](const std::vector<K>& poly) {
            const auto actual=tree.evaluate(poly);
            for (std::size_t i=0;i<points.size();++i) {
                const auto [x,m]=points[i];
                std::vector<K> expected(m,K(0)), row(m,K(0));
                row[0]=K(1);
                for(const auto& coef:poly) {
                    for(std::size_t j=0;j<m;++j) expected[j]=expected[j]+coef*row[j];
                    for(std::size_t j=m;j-- > 1;) row[j]=x*row[j]+row[j-1];
                    row[0]=x*row[0];
                }
                for(std::size_t j=0;j<m;++j) assert(actual[tree.offsets()[i]+j]==expected[j]);
            }
            return actual;
        };
        const auto inverse=[](K x){return x.inv();};
        const auto jets=check(original);
        assert(tree.interpolate(jets,inverse)==original);
        (void)check(long_poly);
        auto arbitrary=jets;
        for(auto& x:arbitrary) x=K(rng()%P);
        assert(tree.evaluate(tree.interpolate(arbitrary,inverse))==arbitrary);
    }
    const typename Tree::Point duplicate[] = { {K(0),2}, {K(0),3} };
    const Tree bad(duplicate,K(0),K(1),conv);
    try { (void)bad.interpolate(std::vector<K>(5,K(0)),[](K x){return x.inv();}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)bad.interpolate({},[](K x){return x.inv();}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)Tree(duplicate,K(0),K(1),conv,4); assert(false); }
    catch(const std::length_error&) {}
    const typename Tree::Point zero[] = { {K(0),0} };
    try { (void)Tree(zero,K(0),K(1),conv); assert(false); }
    catch(const std::invalid_argument&) {}
    const auto broken=[](std::span<const K>,std::span<const K>){return std::vector<K>{};};
    using Broken=HermitePointTree<K,decltype(broken)>;
    const typename Broken::Point large[] = { {K(1),128} };
    try { (void)Broken(large,K(0),K(1),broken); assert(false); }
    catch(const std::length_error&) {}
}

int main() {
    std::mt19937 rng(218879);
    trial<2>(rng);
    trial<3>(rng);
    trial<5>(rng);
    using namespace eez::daily::ntt998;
    using Tree=HermitePointTree<mint,decltype(&convolution)>;
    std::vector<Tree::Point> points;
    // Severe unbalanced tree: two high-order jets plus many small leaves.
    points.push_back({7,35000});
    for(int i=0;i<1000;++i) points.push_back({i+200,std::size_t(1+rng()%5)});
    points.push_back({-8,23000});
    const Tree plan(points,0,1,convolution);
    std::vector<mint> p(plan.total());
    for(auto& x:p) x=rng()%998244353;
    const auto jets=plan.evaluate(p);
    assert(plan.interpolate(jets,[](mint x){return x.inv();})==p);
    // Multiplicities large enough to exercise the factorial-free and NTT paths.
    for(std::size_t i=0;i<points.size();++i) {
        mint a=0, da=0;
        for(std::size_t j=p.size();j-- > 0;) {da=da*points[i].x+a; a=a*points[i].x+p[j];}
        assert(jets[plan.offsets()[i]]==a);
        if(points[i].multiplicity>1) assert(jets[plan.offsets()[i]+1]==da);
    }
}
