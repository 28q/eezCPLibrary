#include "../daily/linear-algebra/PowerMomentInverse.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>

using eez::daily::PowerMomentInverse;

template<class F> std::vector<F> project(const std::vector<F>& x,const std::vector<F>& w) {
    const auto n=x.size();
    std::vector<F> result(n);
    for(std::size_t i=0;i<n;++i) {
        F a=w[i];
        for(auto& m:result) { m=m+a; a=a*x[i]; }
    }
    return result;
}
template<class F> void check(const std::vector<F>& xs,std::mt19937& rng,int count) {
    const auto n=xs.size();
    PowerMomentInverse<F> plan(xs);
    assert(plan.size()==n&&plan.annihilator().size()==n+1&&plan.annihilator().back()==F{1});
    for(F x:xs) {
        F y{},power{1};
        for(auto c:plan.annihilator()) { y+=c*power; power*=x; }
        assert(y==F{});
    }
    for(int t=0;t<count;++t) {
        std::vector<F> original(n),arbitrary(n);
        for(auto& w:original) w=rng();
        for(auto& m:arbitrary) m=rng();
        assert(plan.solve(project(xs,original))==original);
        assert(project(xs,plan.solve(arbitrary))==arbitrary);
    }
}

template<int P> void exhaustive(std::mt19937& rng) {
    using F=eez::daily::ModInt<P>;
    for(unsigned mask=0;mask<(1u<<P);++mask) {
        std::vector<F> xs;
        for(int j=0;j<P;++j) if(mask>>j&1) xs.emplace_back(j);
        std::shuffle(xs.begin(),xs.end(),rng);
        check(xs,rng,3);
    }
}

struct Counted {
    using F=eez::daily::ModInt<17>;
    F value;
    static inline unsigned divisions=0;
    Counted(int x=0):value(x){}
    explicit Counted(F y):value(y){}
    friend bool operator==(Counted,Counted)=default;
    friend Counted operator+(Counted a,Counted b) {return Counted(a.value+b.value);}
    friend Counted operator-(Counted a,Counted b) {return Counted(a.value-b.value);}
    friend Counted operator*(Counted a,Counted b) {return Counted(a.value*b.value);}
    friend Counted operator/(Counted a,Counted b) {++divisions;return Counted(a.value/b.value);}
};

int main() {
    std::mt19937 rng(19549);
    exhaustive<2>(rng); exhaustive<3>(rng); exhaustive<5>(rng); exhaustive<7>(rng);
    using F=eez::daily::ModInt<998244353>;
    for(int t=0;t<1300;++t) {
        std::vector<int> points(98);
        std::iota(points.begin(),points.end(),-20);
        std::shuffle(points.begin(),points.end(),rng);
        std::vector<F> field_points(points.begin(),points.begin()+rng()%points.size());
        check(field_points,rng,2);
    }
    std::vector<F> large(1300);
    for(std::size_t i=0;i<large.size();++i) large[i]=i;
    check(large,rng,1);
    std::vector<Counted> points{0,3,7,10};
    const PowerMomentInverse<Counted> counted(points);
    assert(Counted::divisions==1);
    std::vector<Counted> original{8,0,4,7};
    assert(counted.solve(project(points,original))==original&&Counted::divisions==1);
    try { (void)counted.solve({}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { PowerMomentInverse<Counted> repeated(std::vector<Counted>{1,3,1}); assert(false); }
    catch(const std::invalid_argument&) {}
}
