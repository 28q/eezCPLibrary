#include "../daily/convolution/SubsetIntersectionHistogram.hpp"
#include "../daily/convolution/WalshHadamard.hpp"
#include "../daily/dp/DigitSumIndex.hpp"
#include "../daily/linear-algebra/BinaryQuadraticSpectrum.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/SymmetricPolynomialIdentities.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::size_t;
using R=ModInt<8>;
using F=ModInt<101>;

struct Matrix {
    std::array<R,4> a{};
    explicit Matrix(int k=0):a{R(k),R(0),R(0),R(k)} {}
    friend bool operator==(const Matrix&,const Matrix&)=default;
    Matrix& operator+=(const Matrix& y) { for(I i=0;i<4;++i) a[i]+=y.a[i];return *this; }
    friend Matrix operator+(Matrix x,const Matrix& y) { return x+=y; }
    friend Matrix operator-(Matrix x,const Matrix& y) { for(I i=0;i<4;++i) x.a[i]-=y.a[i];return x; }
    friend Matrix operator*(const Matrix& x,const Matrix& y) {
        Matrix r;
        for(I i=0;i<2;++i) for(I j=0;j<2;++j) for(I k=0;k<2;++k)
            r.a[2*i+j]+=x.a[2*i+k]*y.a[2*k+j];
        return r;
    }
};

unsigned digit_sum(U x,unsigned b) {
    unsigned s=0;
    while(x) { s+=static_cast<unsigned>(x%b);x/=b; }
    return s;
}

template<class T>
void symmetric_test(const std::vector<T>& roots,I n) {
    std::vector<T> elem(n+1),complete(n+1),p(n);
    elem[0]=complete[0]=T(1);
    for(const auto x:roots) {
        auto pow=x;
        for(I i=1;i<=n;++i) {
            p[i-1]+=pow;
            pow*=x;
        }
        for(auto i=n;i>0;--i) elem[i]+=x*elem[i-1];
        for(I i=1;i<=n;++i) complete[i]+=x*complete[i-1];
    }
    assert(power_sums_from_elementary<T>(elem,n)==p);
    assert(complete_symmetric_from_elementary<T>(elem,n)==complete);
    if constexpr(std::is_same_v<T,F>) assert(elementary_from_power_sums<T>(p)==elem);
}

int main() {
    constexpr auto max=std::numeric_limits<U>::max();
    std::mt19937_64 rng(918342);
    for(int t=0;t<650;++t) {
        const unsigned n=rng()%13;
        const U size=U{1}<<n;
        const U linear=rng()&(size-1);
        const bool constant=(rng()&1)!=0;
        std::vector<U> upper(n);
        for(unsigned i=0;i<n;++i) upper[i]=(rng()&(size-1))&~((U{1}<<(i+1))-1);
        const BinaryQuadraticSpectrum quad(upper,linear,constant);
        std::vector<long long> want(size);
        for(U x=0;x<size;++x) {
            auto v=static_cast<unsigned>(constant)+std::popcount(x&linear);
            for(unsigned i=0;i<n;++i) if((x>>i)&1) v+=std::popcount(x&upper[i]);
            want[x]=(v&1)?-1:1;
        }
        walsh_hadamard(want);
        for(U f=0;f<size;++f) {
            const auto got=quad.walsh(f);
            assert(got.sign*(1LL<<got.exponent)==want[f]);
            const auto hist=quad.counts(f);
            assert(!hist[0].two_to_64 && !hist[1].two_to_64 && hist[0].value+hist[1].value==size);
            assert(static_cast<long long>(hist[0].value)-static_cast<long long>(hist[1].value)==want[f]);
        }
    }
    {
        std::vector<U> rows(64);
        assert(BinaryQuadraticSpectrum(rows).counts()[0].two_to_64);
        assert(BinaryQuadraticSpectrum(rows,0,true).counts()[1].two_to_64);
        const auto balance=BinaryQuadraticSpectrum(rows,U{1}<<63).counts();
        assert(balance[0].value==(U{1}<<63) && balance[1].value==(U{1}<<63));
        for(unsigned i=0;i<64;i+=2) rows[i]=U{1}<<(i+1);
        const BinaryQuadraticSpectrum q(rows);
        for(int i=0;i<4000;++i) {
            const auto f=rng();
            const auto b=q.walsh(f);
            const int sign=std::popcount((f>>1)&f&0x5555555555555555ULL)%2?-1:1;
            assert(b.sign==sign && b.exponent==32);
        }
    }

    for(int t=0;t<1100;++t) {
        const U upper=rng()%18000;
        const unsigned base=2+rng()%35,sum=rng()%70;
        const DigitSumIndex idx(upper,base,sum);
        std::vector<U> want;
        for(U i=0;i<=upper;++i) if(digit_sum(i,base)==sum) want.push_back(i);
        assert(idx.count()==want.size());
        for(I i=0;i<want.size();++i) {
            assert(idx.kth(i)==want[i]);
            assert(idx.rank(want[i])==i);
        }
        assert(!idx.kth(want.size()) && !idx.rank(upper+1));
    }
    {
        std::vector<U> choose(65);choose[0]=1;
        for(I i=1;i<=64;++i) for(auto j=i;j>0;--j) choose[j]+=choose[j-1];
        for(unsigned s=0;s<=64;++s) {
            const DigitSumIndex idx(max,2,s);
            assert(idx.count()==choose[s]);
            const U first=s==64?max:(U{1}<<s)-1;
            const U last=s==0?0:max^((U{1}<<(64-s))-1);
            assert(idx.kth(0)==first && idx.kth(choose[s]-1)==last);
            assert(idx.rank(first)==0 && idx.rank(last)==choose[s]-1);
        }
        for(unsigned base=2;base<=36;++base) for(int t=0;t<10;++t) {
            const auto x=rng();const auto s=digit_sum(x,base);
            const DigitSumIndex idx(max,base,s);
            const auto k=idx.rank(x);
            assert(k && idx.kth(*k)==x);
        }
    }

    for(int t=0;t<310;++t) {
        const I n=I{1}<<(rng()%9);
        std::vector<Matrix> a(n),b(n);
        for(auto& x:a) for(auto& r:x.a) r=R(rng());
        for(auto& x:b) for(auto& r:x.a) r=R(rng());
        for(const bool by_union:{false,true}) {
            std::vector<Matrix> want(std::countr_zero(n)+1);
            for(I i=0;i<n;++i) for(I j=0;j<n;++j) want[std::popcount(by_union?i|j:i&j)]+=a[i]*b[j];
            assert(subset_intersection_histogram(a,b,by_union)==want);
        }
    }
    {
        constexpr unsigned d=18;
        std::vector<U> a(I{1}<<d,1),choose(d+1);
        choose[0]=1;
        for(unsigned i=1;i<=d;++i) for(auto j=i;j>0;--j) choose[j]+=choose[j-1];
        const auto i=subset_intersection_histogram(a,a),u=subset_intersection_histogram(a,a,true);
        U pow=1;
        for(unsigned k=0;k<=d;++k) {
            assert(u[k]==i[d-k] && u[k]==choose[k]*pow);
            pow*=3;
        }
    }

    for(int t=0;t<1600;++t) {
        const I n=rng()%45,m=rng()%30;
        std::vector<F> roots(m);
        std::vector<R> r(m);
        for(I i=0;i<m;++i) { const auto x=rng();roots[i]=F(x);r[i]=R(x); }
        symmetric_test(roots,n);symmetric_test(r,n);
    }
    bool rejected=false;
    try { (void)elementary_from_power_sums<R>(std::vector<R>{1,1}); }
    catch(const std::domain_error&) { rejected=true; }
    assert(rejected);
}
