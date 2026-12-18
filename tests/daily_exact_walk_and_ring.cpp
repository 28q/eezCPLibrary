#include "../daily/convolution/RingKaratsuba.hpp"
#include "../daily/linear-algebra/PowerOfTwoLinearSystem.hpp"
#include "../daily/math/DescentSetPermutationCount.hpp"
#include "../daily/math/IntervalWalkCount.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <set>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using F=ModInt<101>;

struct Matrix {
    std::array<F,4> a{};
    explicit Matrix(int x=0) : a{F(x),F(0),F(0),F(x)} {}
    friend bool operator==(const Matrix&,const Matrix&)=default;
    friend Matrix operator+(Matrix x,const Matrix& y) {
        for(std::size_t i=0;i<4;++i) x.a[i]+=y.a[i];
        return x;
    }
    friend Matrix operator-(Matrix x,const Matrix& y) {
        for(std::size_t i=0;i<4;++i) x.a[i]-=y.a[i];
        return x;
    }
    friend Matrix operator*(const Matrix& x,const Matrix& y) {
        Matrix out;
        for(std::size_t i=0;i<2;++i) for(std::size_t j=0;j<2;++j)
            for(std::size_t k=0;k<2;++k) out.a[i*2+j]+=x.a[i*2+k]*y.a[k*2+j];
        return out;
    }
};

int main() {
    std::vector<std::vector<F>> choose(202,std::vector<F>(202));
    for(std::size_t i=0;i<choose.size();++i) {
        choose[i][0]=1;
        for(std::size_t j=1;j<=i;++j) choose[i][j]=choose[i-1][j]+choose[i-1][j-1];
    }
    const auto binomial=[&](auto n,auto k){ return choose[n][k]; };
    for(int h=0;h<17;++h) for(int a=0;a<=h;++a) {
        std::vector<F> prev(h+1);
        prev[a]=1;
        for(int n=0;n<=125;++n) {
            std::vector<F> next(h+1);
            for(int b=0;b<=h;++b) {
                assert(interval_walk_count<F>(n,h,a,b,binomial)==prev[b]);
                if(b) next[b-1]+=prev[b];
                if(b<h) next[b+1]+=prev[b];
            }
            prev=std::move(next);
        }
    }
    assert(interval_walk_count<F>(10,1'000'000'000'000'000LL,10,12,binomial)==choose[10][6]);
    assert(interval_walk_count<F>(1'000'000'000'000'000LL,0,0,0,[](auto,auto){return F(1);})==F(0));
    for(std::size_t n=0;n<=9;++n) {
        std::vector<std::size_t> p(n);
        std::iota(p.begin(),p.end(),std::size_t{0});
        std::vector<unsigned> freq(std::size_t{1}<<(n?n-1:0));
        do {
            std::size_t s=0;
            for(std::size_t j=1;j<n;++j) if(p[j-1]>p[j]) s|=std::size_t{1}<<(j-1);
            ++freq[s];
        } while(std::next_permutation(p.begin(),p.end()));
        for(std::size_t s=0;s<freq.size();++s) {
            std::vector<std::size_t> d;
            for(std::size_t j=1;j<n;++j) if((s>>(j-1))&1) d.push_back(j);
            assert(descent_set_permutation_count<F>(n,d,binomial)==F(freq[s]));
            assert(descent_set_permutation_count<F>(n,d)==F(freq[s]));
        }
    }

    std::mt19937_64 rng(4119);
    for(int test=0;test<160;++test) {
        const auto n=rng()%220,m=rng()%220;
        std::vector<Matrix> a(n),b(m);
        for(auto* seq:{&a,&b}) for(auto& x:*seq) for(auto& u:x.a) u=F(rng()%101);
        std::vector<Matrix> want(n&&m?n+m-1:0);
        for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<m;++j)
            want[i+j]=want[i+j]+a[i]*b[j];
        assert(ring_karatsuba<Matrix>(a,b)==want);
    }
    {
        constexpr std::size_t n=50000,m=99;
        std::vector<F> a(n,F(1)),b(m,F(1));
        const auto got=ring_karatsuba<F>(a,b);
        for(std::size_t i=0;i<got.size();++i)
            assert(got[i]==F(std::min({n,m,i+1,got.size()-i})));
    }
    for(int rep=0;rep<1250;++rep) {
        const unsigned bits=rng()%5;
        const U mod=U{1}<<bits,mask=mod-1;
        const std::size_t rows=rng()%5, cols=rng()%4;
        std::vector<std::vector<U>> a(rows,std::vector<U>(cols));
        std::vector<U> b(rows);
        for(auto& row:a) for(auto& x:row) x=rng();
        for(auto& x:b) x=rng();
        const U num=U{1}<<(bits*cols);
        std::set<std::vector<U>> want;
        for(U id=0;id<num;++id) {
            std::vector<U> x(cols);
            for(std::size_t j=0;j<cols;++j) x[j]=(id>>(j*bits))&mask;
            bool ok=true;
            for(std::size_t i=0;i<rows;++i)
                ok&=(std::inner_product(a[i].begin(),a[i].end(),x.begin(),U{0})&mask)==(b[i]&mask);
            if(ok) want.insert(x);
        }
        const auto sol=power_of_two_linear_solve(bits,cols,a,b);
        assert(sol.has_value()==!want.empty());
        if(!sol) continue;
        std::set<std::vector<U>> got{sol->particular};
        for(const auto& [width,lg]:sol->kernel) {
            std::set<std::vector<U>> expanded;
            for(auto x:got) for(U t=0;t<(U{1}<<lg);++t) {
                assert(expanded.insert(x).second);
                for(std::size_t j=0;j<cols;++j) x[j]=(x[j]+width[j])&mask;
            }
            got=std::move(expanded);
        }
        assert(got==want);
    }
    for(int rep=0;rep<300;++rep) {
        constexpr std::size_t n=9;
        std::vector<std::vector<U>> a(n,std::vector<U>(n));
        std::vector<U> b(n),x(n);
        for(auto& row:a) for(auto& v:row) v=rng();
        for(auto& v:x) v=rng();
        for(std::size_t i=0;i<n;++i) b[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),U{0});
        const auto sol=power_of_two_linear_solve(64,n,a,b);
        assert(sol);
        for(std::size_t i=0;i<n;++i) {
            assert(std::inner_product(a[i].begin(),a[i].end(),sol->particular.begin(),U{0})==b[i]);
            for(const auto& [z,lg]:sol->kernel) {
                assert(std::inner_product(a[i].begin(),a[i].end(),z.begin(),U{0})==0);
                const auto w=std::find_if(z.begin(),z.end(),[&](U u){return (u<<(lg-1))!=0;});
                assert(w!=z.end());
            }
        }
    }
    const auto mixed=power_of_two_linear_solve(64,2,{{U{1}<<63,0}},{U{1}<<63});
    assert(mixed && mixed->particular[0]==1 && mixed->kernel.size()==2);
    assert(mixed->kernel[0].order_log2==63 && mixed->kernel[1].order_log2==64);
}
