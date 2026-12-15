#include "../daily/convolution/RelaxedConvolution.hpp"
#include "../daily/convolution/ntt998.hpp"

#include <array>
#include <cassert>
#include <cstdint>
#include <random>

using eez::daily::RelaxedConvolution;
namespace ntt=eez::daily::ntt998;
using Mint=ntt::mint;

struct Matrix {
    using W=std::uint64_t;
    std::array<W,4> a{};
    friend Matrix operator+(Matrix x,Matrix y) {
        for (int i=0;i<4;++i) x.a[i]+=y.a[i];
        return x;
    }
    friend Matrix operator*(Matrix x,Matrix y) {
        return Matrix{{x.a[0]*y.a[0]+x.a[1]*y.a[2],x.a[0]*y.a[1]+x.a[1]*y.a[3],
                       x.a[2]*y.a[0]+x.a[3]*y.a[2],x.a[2]*y.a[1]+x.a[3]*y.a[3]}};
    }
    friend bool operator==(Matrix,Matrix)=default;
};
template<class T> static std::vector<T> slow(std::span<const T> a,std::span<const T> b) {
    std::vector<T> x(a.size()+b.size()-1);
    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)
        x[i+j]=x[i+j]+a[i]*b[j];
    return x;
}
int main() {
    std::mt19937 rng(804791);
    for(int n:{0,1,2,31,32,63,64,65,127,128,129,255,256,257,511,512,513,1000}) {
        int calls=0;
        RelaxedConvolution online(Mint{},[&](std::span<const Mint> a,std::span<const Mint> b) {
            assert(a.size()==b.size() && a.size()>=64);
            ++calls; return ntt::convolution(a,b);
        });
        std::vector<Mint> a,b;
        Mint prev=0;
        for(int i=0;i<n;++i) {
            a.emplace_back(prev*Mint(rng())+Mint(rng()));
            b.emplace_back(prev+Mint(rng()));
            Mint x=0;
            for(int j=0;j<=i;++j) x+=a[j]*b[i-j];
            prev=online.push(a.back(),b.back());
            assert(prev==x && online.size()==std::size_t(i+1));
        }
        assert((calls>0)==(n>=128));
    }
    int matrix_calls=0;
    RelaxedConvolution matrix(Matrix{},[&](std::span<const Matrix> a,std::span<const Matrix> b) {
        ++matrix_calls;
        return slow(a,b);
    });
    std::vector<Matrix> a,b;
    for(int t=0;t<520;++t) {
        Matrix x,y;
        for(auto& v:x.a) v=rng()%31;
        for(auto& v:y.a) v=rng()%77;
        a.push_back(x); b.push_back(y);
        Matrix c{};
        for(int j=0;j<=t;++j) c=c+a[j]*b[t-j];
        assert(matrix.push(x,y)==c);
    }
    assert(matrix_calls>=9);

    // FPS exp, coefficient n of g is fed back after c_(n-1) is known.
    const std::size_t n=32771;
    std::vector<Mint> f(n),g(n),derivative(n-1),inv(n);
    for(std::size_t i=1;i<n;++i) {
        f[i]=rng();
        derivative[i-1]=Mint(i)*f[i];
        inv[i]=Mint(i).inv();
    }
    g[0]=1;
    RelaxedConvolution exp(Mint{},ntt::convolution);
    for(std::size_t i=1;i<n;++i) g[i]=exp.push(derivative[i-1],g[i-1])*inv[i];
    auto product=ntt::convolution(derivative,g);
    for(std::size_t i=1;i<n;++i) assert(Mint(i)*g[i]==product[i-1]);

    RelaxedConvolution bad(Mint{},[](std::span<const Mint>,std::span<const Mint>) {
        return std::vector<Mint>{};
    });
    bool rejected=false;
    try { for(int i=0;i<128;++i) bad.push(1,1); }
    catch(const std::length_error&) { rejected=true; }
    assert(rejected);
}
