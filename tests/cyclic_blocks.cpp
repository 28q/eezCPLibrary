#include "../fast/linear-algebra/CyclicBlocks.hpp"
#include <cassert>
#include <cstdlib>
#include <random>

template<int p> struct Field {
    int x;
    Field(int v=0):x((v%p+p)%p){}
    Field operator+(Field y) const { return x+y.x; }
    Field operator-(Field y) const { return x-y.x; }
    Field operator*(Field y) const { return x*y.x; }
    bool operator==(Field y) const { return x==y.x; }
    Field inv() const {
        for(int y=1;y<p;++y) if(x*y%p==1)return y;
        std::abort();
    }
};
template<class F>
auto mul(const std::vector<std::vector<F>>& a,const std::vector<std::vector<F>>& b) {
    std::vector<std::vector<F>> ret(a.size(),std::vector<F>(a.size()));
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<a.size();++j)
        for(std::size_t k=0;k<a.size();++k)ret[i][j]=ret[i][j]+a[i][k]*b[k][j];
    return ret;
}
template<int p>
void check(typename eez::fast::CyclicBlocks<Field<p>>::Matrix a, std::uint64_t k) {
    using F=Field<p>;
    using Plan=eez::fast::CyclicBlocks<F>;
    using M=typename Plan::Matrix;
    using V=typename Plan::Vector;
    Plan plan(a);
    int n=int(a.size()), offset=0;
    M id(n,V(n)),b=id;
    for(int i=0;i<n;++i)id[i][i]=1;
    assert(mul(plan.basis(),plan.inverse_basis())==id);
    for(const auto& f:plan.blocks()) {
        int d=int(f.size())-1;
        assert(d>0&&d+offset<=n&&f.back()==F(1));
        for(int i=0;i+1<d;++i)b[offset+i+1][offset+i]=1;
        for(int j=0;j<d;++j)b[offset+j][offset+d-1]=F(0)-f[j];
        offset+=d;
    }
    assert(offset==n&&mul(a,plan.basis())==mul(plan.basis(),b));
    M pow=id, cur=a;
    for(auto e=k;e;e>>=1,cur=mul(cur,cur))if(e&1)pow=mul(pow,cur);
    assert(plan.power(k)==pow);
    V v(n), want(n);
    for(int i=0;i<n;++i)v[i]=i*i+1;
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)want[i]=want[i]+pow[i][j]*v[j];
    assert(plan.apply(k,v)==want);
    auto f=plan.minimal_polynomial();
    assert(!f.empty()&&f.back()==F(1));
    M h(n,V(n)), zero=h;
    for(auto it=f.rbegin();it!=f.rend();++it) {
        h=mul(h,a);
        for(int i=0;i<n;++i)h[i][i]=h[i][i]+*it;
    }
    assert(h==zero);
}
template<int p>
void run(std::mt19937_64& rng) {
    using F=Field<p>;
    using Plan=eez::fast::CyclicBlocks<F>;
    for(int t=0;t<400;++t) {
        int n=rng()%11;
        typename Plan::Matrix a(n,typename Plan::Vector(n));
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)
            if(t%3==0||i<j)a[i][j]=F(rng()%p);
        check<p>(a,t%11==0?UINT64_MAX:t%5==0?0:rng());
    }
    for(int n=0;n<=20;++n) {
        typename Plan::Matrix a(n,typename Plan::Vector(n));
        for(int i=0;i+1<n;++i)a[i][i+1]=1;
        check<p>(a,n/2);
        auto f=Plan(a).minimal_polynomial();
        assert((f.size()==std::size_t(n+1)&&f.back()==F(1)));
        for(int i=0;i<n;++i)assert(f[i]==F(0));
    }
}
int main() {
    std::mt19937_64 rng(611167);
    run<2>(rng);run<3>(rng);run<7>(rng);
    using Plan=eez::fast::CyclicBlocks<Field<2>>;
    bool threw=false;
    try { Plan p(Plan::Matrix{ {1,0} }); } catch(const std::invalid_argument&) { threw=true; }
    assert(threw);
    threw=false;
    try { Plan(Plan::Matrix{}).apply(1,{0}); } catch(const std::invalid_argument&) { threw=true; }
    assert(threw);
}
