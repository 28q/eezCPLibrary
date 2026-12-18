#include "../daily/math/RationalReconstruction.hpp"
#include "../daily/math/QuotientIntervals.hpp"
#include "../daily/linear-algebra/SparseMatrix.hpp"
#include "../daily/fps/PolynomialPseudoDivision.hpp"
#include "../daily/fps/PolynomialResultant.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

void fractions() {
    for(I m=1;m<=75;++m) for(I A=0;A<=8;++A) for(I B=1;B<=9;++B) if(2*A*B<m) {
        for(I r=0;r<m;++r) {
            auto x=reconstruct_rational(r,m,A,B);
            bool found=false;
            for(I a=-A;a<=A;++a) for(I b=1;b<=B;++b)
                if(std::gcd(a,b)==1&&(a-r*b)%m==0) {
                    assert(!found);
                    found=true;
                    assert(x&&x->numerator==a&&x->denominator==U(b));
                }
            assert(x.has_value()==found);
        }
    }
    constexpr U m=std::numeric_limits<I>::max(), b=2'000'000'001;
    auto inv=modular_inverse(I(b),I(m));
    assert(inv);
    auto x=reconstruct_rational(m-U(*inv),m,2,b);
    assert(x&&x->numerator==-1&&x->denominator==b);
    auto y=reconstruct_rational(m-1,m,1,1);
    assert(y&&y->numerator==-1&&y->denominator==1);
    assert(!reconstruct_rational(1,m,0,m));
    assert(reconstruct_rational(0,1,0,1)->numerator==0);
}

void quotients(std::mt19937_64& rng) {
    auto check=[](U n,U a,U b,bool enumerate){
        std::vector<QuotientInterval> f,r;
        for_each_quotient_interval(n,a,b,[&](auto s){f.push_back(s);});
        for_each_quotient_interval(n,a,b,[&](auto s){r.push_back(s);},true);
        assert(f.size()==r.size());
        std::reverse(r.begin(),r.end());
        if(a>b) { assert(f.empty()); return; }
        assert(!f.empty()&&f.front().first==a&&f.back().last==b);
        for (std::size_t i=0;i<f.size();++i) {
            const auto [u,v,q]=f[i];
            assert(u<=v&&q==n/u&&q==n/v);
            assert(r[i].first==u&&r[i].last==v&&r[i].quotient==q);
            if(i) assert(f[i-1].last+1==u&&f[i-1].quotient>q);
            if(enumerate) for(U j=u;;++j){assert(n/j==q);if(j==v)break;}
        }
    };
    for(U t=0;t<2500;++t) check(rng()%4000,1+rng()%120,1+rng()%140,true);
    const U max=std::numeric_limits<U>::max();
    check(max,1,3000,true);check(max,max-3000,max,true);check(0,1,max,false);
    check(max-1,max-20,max,true);check(max,16777216,16779022,true);
}

struct Cell {
    std::array<int,4> e;
    explicit Cell(int x):e{x,0,0,x}{}
    explicit Cell(std::array<int,4> a):e(a){}
    friend bool operator==(const Cell&,const Cell&)=default;
};
Cell add(Cell a,Cell b) {
    for(unsigned i=0;i<4;++i) a.e[i]=(a.e[i]+b.e[i])%7;
    return a;
}
Cell mul(Cell a,Cell b) {
    std::array<int,4> t{};
    for(unsigned i=0;i<2;++i) for(unsigned j=0;j<2;++j)
        for(unsigned k=0;k<2;++k) t[2*i+j]=(t[2*i+j]+a.e[2*i+k]*b.e[2*k+j])%7;
    return Cell(t);
}
void sparse(std::mt19937_64& rng) {
    const auto gen=[&] {return Cell{{int(rng()%7),int(rng()%7),int(rng()%7),int(rng()%7)}};};
    for(unsigned t=0;t<1200;++t) {
        const unsigned n=rng()%12,m=rng()%12;
        std::vector<SparseMatrix<Cell>::Entry> e;
        std::vector<Cell> a(n*m,Cell{0}),x(n,Cell{0}),y(m,Cell{0});
        for(unsigned k=0;n&&m&&k<50;++k){
            unsigned i=rng()%n,j=rng()%m;
            auto v=gen(); e.push_back({i,j,v}); a[i*m+j]=add(a[i*m+j],v);
        }
        for(auto& v:x)v=gen();
        for(auto& v:y)v=gen();
        SparseMatrix<Cell> s(n,m,e,add);
        auto trans=s.transpose();
        assert(trans.rows()==m&&trans.cols()==n&&s.stored()==trans.stored());
        std::vector<Cell> l(m,Cell{0}),r(n,Cell{0}),rev(m,Cell{0});
        for(unsigned i=0;i<n;++i) for(unsigned j=0;j<m;++j){
            l[j]=add(l[j],mul(x[i],a[i*m+j]));
            r[i]=add(r[i],mul(a[i*m+j],y[j]));
            rev[j]=add(rev[j],mul(a[i*m+j],x[i]));
        }
        assert(s.multiply(y,Cell{0},add,mul)==r);
        assert(s.left_multiply(x,Cell{0},add,mul)==l);
        assert(trans.multiply(x,Cell{0},add,mul)==rev);
    }
}
template<class T>
void trim(std::vector<T>& a) {while(!a.empty()&&a.back()==T{0}) a.pop_back();}

void pseudo(std::mt19937_64& rng) {
    using Z=ModInt<8>;
    for(unsigned t=0;t<2500;++t){
        std::vector<Z> a(rng()%35),b(1+rng()%35);
        for(auto& v:a)v=rng()%8;
        for(auto& v:b)v=rng()%8;
        trim(a);trim(b);
        if(b.empty()) b={2};
        auto p=polynomial_pseudo_divide(a,b,Z{0},Z{1});
        assert(p.remainder.size()<b.size());
        const auto k=a.size()>=b.size() ? a.size()-b.size()+1 : 0;
        assert(p.scale==b.back().pow(k));
        auto check=p.remainder;
        if(!p.quotient.empty()){
            check.resize(p.quotient.size()+b.size()-1);
            for(unsigned i=0;i<p.quotient.size();++i) for(unsigned j=0;j<b.size();++j)
                check[i+j]+=p.quotient[i]*b[j];
        }
        for(auto& v:a)v*=p.scale;
        trim(a);trim(check);assert(a==check);
    }
}

using F=ModInt<101>;
F brute_res(const std::vector<F>& a,const std::vector<F>& b) {
    if(a.empty()||b.empty()) return 0;
    const auto m=a.size()-1,n=b.size()-1,d=m+n;
    std::vector<F> mat(d*d,0);
    for(std::size_t i=0;i<n;++i)
        for(std::size_t j=0;j<=m;++j) mat[i*d+i+j]=a[m-j];
    for(std::size_t i=0;i<m;++i)
        for(std::size_t j=0;j<=n;++j) mat[(i+n)*d+i+j]=b[n-j];
    std::vector<std::size_t> p(d);
    std::iota(p.begin(),p.end(),0);
    F det=0;
    do {
        F term=1;unsigned parity=0;
        for(std::size_t i=0;i<d;++i){
            term*=mat[i*d+p[i]];
            for(std::size_t j=0;j<i;++j) parity^=p[j]>p[i];
            if(term==F{0}) break;
        }
        det+=parity ? -term : term;
    } while(std::next_permutation(p.begin(),p.end()));
    return det;
}
void resultant(std::mt19937_64& rng) {
    for(unsigned t=0;t<2000;++t) {
        std::vector<F> a(rng()%5),b(rng()%5);
        for(auto& v:a) v=rng()%8;
        for(auto& v:b) v=rng()%8;
        trim(a);trim(b);
        assert(polynomial_resultant(a,b,F{0},F{1},[](F x){return x.inv();})==brute_res(a,b));
    }
    assert(polynomial_resultant(std::vector<F>{-7,1},std::vector<F>{-7,1},F{0},F{1},
                               [](F x){return x.inv();})==F{0});
}
int main() {
    std::mt19937_64 rng(20020261219ULL);
    fractions();quotients(rng);sparse(rng);pseudo(rng);resultant(rng);
}
