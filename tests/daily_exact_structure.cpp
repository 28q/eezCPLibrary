#include "../daily/linear-algebra/TridiagonalSystem.hpp"
#include "../daily/linear-algebra/SmithNormalForm.hpp"
#include "../daily/fps/ConsecutiveSampleShift.hpp"
#include "../daily/fps/DividedPowerSeries.hpp"
#include "../daily/fps/PrimeFieldPolynomialRoots.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::daily;
template<class T> using Mat=std::vector<std::vector<T>>;

template<class T>
T brute_det(const Mat<T>& a) {
    const auto n=a.size();
    std::vector<std::size_t> p(n);
    std::iota(p.begin(),p.end(),0);
    T ans=0;
    do{
        T v=1;unsigned odd=0;
        for(std::size_t i=0;i<n;++i){
            v=v*a[i][p[i]];
            for(std::size_t j=0;j<i;++j)odd^=p[j]>p[i];
        }
        if(odd)ans-=v;else ans+=v;
    }while(std::next_permutation(p.begin(),p.end()));
    return ans;
}
void tridiagonal(std::mt19937_64& rng) {
    using F=ModInt<7>;
    for(unsigned t=0;t<2400;++t){
        const auto n=rng()%8, z=n?n-1:0;
        std::vector<F> l(z),d(n),u(z);
        Mat<F> a(n,std::vector<F>(n,0));
        for(std::size_t i=0;i<n;++i){
            d[i]=a[i][i]=rng()%7;
            if(i+1<n){l[i]=a[i+1][i]=rng()%7;u[i]=a[i][i+1]=rng()%7;}
        }
        const TridiagonalSystem<F> s(l,d,u,0,1,[](F v){return v.inv();});
        const F det=brute_det(a);
        assert(s.determinant()==det&&s.singular()==(det==F{0}));
        for(int x=0;x<3;++x){
            std::vector<F> b(n);
            for(auto& v:b)v=rng()%7;
            auto y=s.solve(b);
            assert(bool(y)==(det!=F{0}));
            if(y)for(std::size_t i=0;i<n;++i){
                F z0=d[i]*(*y)[i];
                if(i)z0+=l[i-1]*(*y)[i-1];
                if(i+1<n)z0+=u[i]*(*y)[i+1];
                assert(z0==b[i]);
            }
        }
    }
    const std::size_t n=200'000;
    std::vector<F> l(n-1,1),u(n-1,1),d(n,0), b(n,1);
    const auto f=TridiagonalSystem<F>(l,d,u,0,1,[](F c){return c.inv();});
    assert(!f.singular()&&f.solve(b)->size()==n);
}
using Big=std::int64_t;
Big magnitude(const Big& a){return a<0?Big(-a):a;}
Big gcd(Big a,Big b){
    a=magnitude(a);b=magnitude(b);
    while(b!=0){const Big r=a%b;a=b;b=r;}
    return a;
}
Mat<Big> multiply_matrix(const Mat<Big>& a,const Mat<Big>& b,std::size_t n,std::size_t m,std::size_t p){
    Mat<Big> c(n,std::vector<Big>(p));
    for(std::size_t i=0;i<n;++i)
        for(std::size_t j=0;j<m;++j)
            for(std::size_t k=0;k<p;++k)c[i][k]+=a[i][j]*b[j][k];
    return c;
}
void check_smith(const Mat<Big>& a,std::size_t n,std::size_t m) {
    auto s=smith_normal_form(a,m,true);
    assert(s.diagonal==smith_normal_form(a,m).diagonal);
    assert(magnitude(brute_det(*s.left))==1&&magnitude(brute_det(*s.right))==1);
    auto b=multiply_matrix(multiply_matrix(*s.left,a,n,n,m),*s.right,n,m,m);
    for(std::size_t i=0;i<n;++i)
        for(std::size_t j=0;j<m;++j)
            assert(b[i][j]==(i==j?s.diagonal[i]:Big{0}));
    Big prod=1;
    for(unsigned k=1;k<=std::min(n,m);++k){
        assert(s.diagonal[k-1]>=0);
        if(k>1){
            if(s.diagonal[k-2]==0)assert(s.diagonal[k-1]==0);
            else assert(s.diagonal[k-1]%s.diagonal[k-2]==0);
        }
        prod*=s.diagonal[k-1];
        Big want=0;
        for(unsigned x=0;x<(1u<<n);++x)if(std::popcount(x)==int(k))
            for(unsigned y=0;y<(1u<<m);++y)if(std::popcount(y)==int(k)){
                Mat<Big> sub;
                for(std::size_t i=0;i<n;++i)if((x>>i)&1){
                    auto& z=sub.emplace_back();
                    for(std::size_t j=0;j<m;++j)if((y>>j)&1)z.push_back(a[i][j]);
                }
                want=gcd(want,brute_det(sub));
            }
        assert(prod==want);
    }
}
void smith(std::mt19937_64& rng){
    for(unsigned t=0;t<1200;++t){
        const auto n=rng()%5,m=rng()%5;
        Mat<Big> a(n,std::vector<Big>(m));
        for(auto& row:a)for(auto& x:row)x=int(rng()%11)-5;
        if(n&&m&&t%13==0)for(auto& row:a)row=a[0];
        check_smith(a,n,m);
    }
    const Big big=Big{1}<<12;
    Mat<Big> a;
    a.push_back({big,big+1,2*big});
    a.push_back({-big,big-3,5*big});
    check_smith(a,2,3);
}

template<class F>
std::vector<F> conv(const std::vector<F>& a,const std::vector<F>& b){
    if(a.empty()||b.empty())return {};
    std::vector<F> c(a.size()+b.size()-1);
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];
    while(!c.empty()&&c.back()==F{0})c.pop_back();
    return c;
}
void samples(std::mt19937_64& rng) {
    using F=ModInt<7>;
    for(unsigned t=0;t<3000;++t){
        const auto n=rng()%8,m=rng()%35;
        std::vector<F> poly(n),y(n);
        for(auto& v:poly)v=rng()%7;
        const auto eval=[&](F x){
            F p=0;
            for(auto i=n;i-- >0;)p=p*x+poly[i];
            return p;
        };
        for(std::size_t i=0;i<n;++i)y[i]=eval(F{i});
        const F c{rng()%7};
        const auto actual=consecutive_sample_shift<F>(y,c,m,0,1,conv<F>,[](F x){return x.inv();});
        assert(actual.size()==m);
        for(std::size_t i=0;i<m;++i)assert(actual[i]==eval(c+F{i}));
    }
}
void divided(std::mt19937_64& rng) {
    using F=ModInt<8>;
    for(unsigned t=0;t<450;++t){
        const auto n=t%9;
        std::vector<F> a(n,0);
        for(auto& v:a)v=rng()%8;
        if(n)a[0]=0;
        const auto exp=divided_power_exp<F>(a,n,0,1);
        for(std::size_t j=0;j<n;++j){
            F want=0;
            std::vector<unsigned> sizes;
            const auto walk=[&](auto self,unsigned i)->void{
                if(i==j){
                    F w=1;
                    for(auto count:sizes)w*=a[count];
                    want+=w;return;
                }
                for(std::size_t k=0;k<sizes.size();++k){
                    ++sizes[k];self(self,i+1);--sizes[k];
                }
                sizes.push_back(1);self(self,i+1);sizes.pop_back();
            };
            walk(walk,0);
            assert(exp[j]==want);
        }
        if(n)a[0]=F{1+2*(rng()%4)};
        auto b=divided_power_inverse<F>(a,n,0,1,[](F x){return x.inv();});
        auto prod=divided_power_product<F>(a,b,n,0,1);
        for(std::size_t i=0;i<n;++i){
            F got=0;
            for(unsigned mask=0;mask<(1u<<i);++mask){
                const auto c=std::popcount(mask);
                got+=a[c]*b[i-c];
            }
            assert(prod[i]==got&&got==F{int(i==0)});
        }
    }
}
template<std::uint32_t p>
void roots(std::mt19937_64& rng) {
    using F=ModInt<p>;
    for(unsigned t=0;t<1200;++t){
        std::vector<F> f(1+rng()%25);
        for(auto& v:f)v=rng()%p;
        if(f.back()==F{0})f.back()=1;
        std::vector<std::uint32_t> expect;
        for(std::uint32_t x=0;x<p;++x){
            F val=0;
            for(auto j=f.size();j-- >0;)val=val*F{x}+f[j];
            if(val==F{0})expect.push_back(x);
        }
        assert(prime_field_polynomial_roots<p>(f,rng)==expect);
    }
}
int main(){
    std::mt19937_64 rng(50061219);
    tridiagonal(rng);smith(rng);samples(rng);divided(rng);roots<2>(rng);roots<7>(rng);roots<101>(rng);
    constexpr std::uint32_t p=998244353;
    using F=ModInt<p>;
    std::vector<F> f{1};
    for(unsigned i=0;i<100;++i)f=conv(f,std::vector<F>{-F{i%31},1});
    auto ans=prime_field_polynomial_roots<p>(f,rng);
    assert(ans.size()==31);
    for(unsigned i=0;i<ans.size();++i)assert(ans[i]==i);
}
