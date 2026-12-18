#include "../daily/fps/RationalFunctionCoefficient.hpp"
#include "../daily/convolution/DirichletSeries.hpp"
#include "../daily/math/LinearDiophantineBox.hpp"
#include "../daily/convolution/BinomialTransform.hpp"
#include "../daily/fps/SquarefreePolynomial.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;

template<class T>
std::vector<T> convolution(const std::vector<T>& a,const std::vector<T>& b){
    const T zero{0};
    if(a.empty()||b.empty()) return {};
    std::vector<T> c(a.size()+b.size()-1,zero);
    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)
        c[i+j]=c[i+j]+a[i]*b[j];
    while(!c.empty()&&c.back()==zero)c.pop_back();
    return c;
}

void coefficient(std::mt19937_64& rng){
    using Z=ModInt<8>;
    for(int tt=0;tt<1600;++tt){
        std::vector<Z> p(rng()%28),q(1+rng()%16);
        const auto n=rng()%180;
        for(auto& x:p)x=rng()%8;
        for(auto& x:q)x=rng()%8;
        q[0]=1+2*(rng()%4);
        std::vector<Z> series(n+1);
        for(std::size_t i=0;i<=n;++i){
            auto v=i<p.size()?p[i]:Z{0};
            for(std::size_t j=1;j<=i&&j<q.size();++j)v-=q[j]*series[i-j];
            series[i]=v*q[0].inv();
        }
        assert(rational_function_coefficient(p,q,n,Z{0},convolution<Z>,[](Z x){return x.inv();})==series[n]);
    }
    const std::vector<Z> p{1}, q{1,-1};
    assert(rational_function_coefficient(p,q,std::numeric_limits<std::uint64_t>::max(),
                                         Z{0},convolution<Z>,[](Z x){return x.inv();})==Z{1});
}
struct Matrix {
    int a,b,c;
    explicit Matrix(int x):a(x),b(0),c(x){}
    Matrix(int a_,int b_,int c_):a(a_),b(b_),c(c_){}
    friend bool operator==(const Matrix&,const Matrix&)=default;
};
Matrix operator+(Matrix a,Matrix b){return {(a.a+b.a)%7,(a.b+b.b)%7,(a.c+b.c)%7};}
Matrix operator-(Matrix a,Matrix b){return {(a.a-b.a+7)%7,(a.b-b.b+7)%7,(a.c-b.c+7)%7};}
Matrix operator*(Matrix a,Matrix b){return {a.a*b.a%7,(a.a*b.b+a.b*b.c)%7,a.c*b.c%7};}
void dirichlet(std::mt19937_64& rng){
    for(int tt=0;tt<650;++tt){
        std::size_t n=1+rng()%160;
        std::vector<Matrix> a(n+1,Matrix{0});
        a[1]=Matrix(1,1,1);
        for(std::size_t i=2;i<=n;++i)a[i]=Matrix(int(rng()%7),int(rng()%7),int(rng()%7));
        auto b=dirichlet_inverse<Matrix>(a,Matrix{0},[](Matrix e){return Matrix(e.a,6,e.c);});
        auto c=dirichlet_product<Matrix>(a,b,Matrix{0},
            [](auto x,auto y){return x+y;},[](auto x,auto y){return x*y;});
        for(std::size_t i=1;i<=n;++i){
            Matrix x{0},y{0};
            for(std::size_t j=1;j<=i;++j)if(i%j==0){
                x=x+a[j]*b[i/j];y=y+b[j]*a[i/j];
            }
            assert(x==Matrix{int(i==1)}&&c[i]==x&&y==x);
        }
    }
}

void diophantine(std::mt19937_64& rng){
    auto small=[&]{return I(rng()%19)-9;};
    for(unsigned t=0;t<9000;++t){
        I a=small(),b=small(),c=small()*5,lx=small(),rx=small(),ly=small(),ry=small();
        if(t%2){if(lx>rx)std::swap(lx,rx);if(ly>ry)std::swap(ly,ry);}
        std::vector<std::pair<I,I>> ans;
        for(I x=lx;x<=rx;++x)for(I y=ly;y<=ry;++y)if(a*x+b*y==c) ans.emplace_back(x,y);
        LinearDiophantineBox box(a,b,c,lx,rx,ly,ry);
        assert(box.count()==ans.size()&&!box.kth(ans.size()));
        for(std::size_t i=0;i<ans.size();++i)assert(box.kth(i)==ans[i]);
    }
    constexpr I u=1'000'000'000;
    LinearDiophantineBox degen(0,0,0,-u,u,-u,u);
    assert(degen.count()==std::uint64_t(2*u+1)*(2*u+1));
    assert(degen.kth(0)==std::make_pair(-u,-u)&&degen.kth(degen.count()-1)==std::make_pair(u,u));
    for(I s:{-1,1})for(I t:{-1,1}) {
        LinearDiophantineBox end(s*u,t*u,2*u*u,-u,u,-u,u);
        assert(end.count()==1&&end.kth(0)==std::make_pair(s*u,t*u));
    }
}

void binomial(std::mt19937_64& rng) {
    using Z=ModInt<1009>;
    for(int tt=0;tt<1500;++tt){
        const auto n=rng()%80;
        std::vector<Z> a(n);
        for(auto& x:a)x=rng();
        std::vector<Z> row(n,0),ref(n,0);
        if(n)row[0]=1;
        for(std::size_t i=0;i<n;++i){
            for(auto j=i;j>0;--j)row[j]+=row[j-1];
            for(std::size_t j=0;j<=i;++j)ref[i]+=row[j]*a[j];
        }
        auto b=binomial_transform<Z>(a,0,1,convolution<Z>,[](Z x){return x.inv();});
        assert(b==ref);
        assert(binomial_transform<Z>(b,0,1,convolution<Z>,[](Z x){return x.inv();},true)==a);
    }
}

struct F4{
    unsigned v;
    explicit F4(unsigned a):v(a){}
    friend bool operator==(F4,F4)=default;
};
F4 operator+(F4 x,F4 y){return F4(x.v^y.v);}
F4 operator-(F4 x,F4 y){return x+y;}
F4 operator*(F4 x,F4 y){
    unsigned z=0;
    for(auto a=x.v,b=y.v;b;b>>=1){
        if(b&1)z^=a;
        a<<=1;if(a&4)a^=7;
    }
    return F4(z);
}
void squarefree(std::mt19937_64& rng){
    const auto f4_inv=[](F4 x){return x*x;};
    for(unsigned t=0;t<2500;++t){
        const F4 unit(1+rng()%3);
        std::vector<F4> f{unit};
        std::vector<std::vector<F4>> expected(18);
        for(unsigned a=0;a<4;++a){
            const auto mult=rng()%18;
            const std::vector<F4> shape{F4(a),F4(1)};
            for(unsigned i=0;i<mult;++i)f=convolution(f,shape);
            if (!mult) continue;
            if(expected[mult].empty())expected[mult]={F4(1)};
            expected[mult]=convolution(expected[mult],shape);
        }
        auto q=squarefree_polynomial(f,2,F4(0),F4(1),f4_inv,[](F4 x){return x*x;});
        assert(q.leading==unit);
        std::vector<F4> built{q.leading};
        for(const auto& [g,m]:q.factors){
            assert(m<expected.size()&&expected[m]==g);
            expected[m].clear();
            for(std::size_t i=0;i<m;++i)built=convolution(built,g);
        }
        assert(std::all_of(expected.begin(),expected.end(),[](const auto& x){return x.empty();}));
        assert(built==f);
    }
    using F=ModInt<3>;
    const std::vector<F> irreducible{1,0,1},linear{2,1};
    std::vector<F> f{2};
    for(int i=0;i<9;++i)f=convolution(f,irreducible);
    for(int i=0;i<9;++i)f=convolution(f,linear);
    auto q=squarefree_polynomial(f,3,F{0},F{1},[](F x){return x.inv();},[](F x){return x;});
    assert(q.leading==F{2}&&q.factors.size()==1&&q.factors[0].second==9);
    assert(q.factors[0].first==convolution(irreducible,linear));
}
int main(){
    std::mt19937_64 rng(612190031);
    coefficient(rng);dirichlet(rng);diophantine(rng);binomial(rng);squarefree(rng);
}
