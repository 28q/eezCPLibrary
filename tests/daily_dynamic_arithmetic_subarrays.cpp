#include "../daily/data-structure/DynamicArithmeticSubarrays.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>

using eez::daily::DynamicArithmeticSubarrays;
using S=std::int64_t;
using U=std::uint64_t;
constexpr S low=std::numeric_limits<S>::min(),high=std::numeric_limits<S>::max();
std::mt19937_64 rng(896463);
int pick(int n) { return static_cast<int>(rng()%n); }

// Two-word signed subtraction independent of the header's sign/magnitude representation.
std::pair<int,U> wide_subtract(S x,S y) {
    const U a=x,b=y;
    return {int(y<0)-int(x<0)-int(a<b),a-b};
}
DynamicArithmeticSubarrays::Stats brute(const std::vector<S>& a,std::size_t l,std::size_t r) {
    DynamicArithmeticSubarrays::Stats result;
    std::size_t best=0;
    for (auto i=l;i<r;++i) {
        auto j=i+1;
        ++result.count;
        if (j<r) {
            const auto d=wide_subtract(a[j],a[i]);
            for (;j<r && wide_subtract(a[j],a[j-1])==d;++j) ++result.count;
        }
        if (j-i>best) {
            best=j-i;
            result.longest=std::pair{i,j};
        }
    }
    return result;
}
void random_cases() {
    for(int t=0;t<680;++t) {
        const int n=pick(155);
        auto value=[&]() -> S {
            int z=pick(20);
            if(z==0) return low;
            if(z==1) return high;
            if(z<=5) return static_cast<S>(rng());
            return z-10;
        };
        std::vector<S> a(n);
        for(int i=0;i<n;++i) a[i]=t%4==0?S(i)*2-20:t%4==1?0:value();
        DynamicArithmeticSubarrays ds(a);
        for(int q=0;q<510;++q) {
            if(q%3==0 && n) {
                int i=pick(n);
                ds.set(i,a[i]=value());
                assert(ds.get(i)==a[i]);
            }
            int l=pick(n+1),r=pick(n+1);
            if(l>r) std::swap(l,r);
            assert(ds.query(l,r)==brute(a,l,r));
            if(q%50==0) assert(ds.all()==brute(a,0,n));
        }
    }
}
void exhaustive() {
    const std::vector<S> options{low,-1,0,1,high};
    for(int c=0;c<3125;++c) {
        int x=c;
        std::vector<S> a(5);
        for(auto& y:a) { y=options[x%5]; x/=5; }
        DynamicArithmeticSubarrays ds(a);
        for(int l=0;l<=5;++l) for(int r=l;r<=5;++r) assert(ds.query(l,r)==brute(a,l,r));
    }
}
void edge() {
    std::vector<S> a{low,0,low,0};
    DynamicArithmeticSubarrays d(a);
    assert((d.all()==DynamicArithmeticSubarrays::Stats{7,std::pair<std::size_t,std::size_t>{0,2}}));
    a={low,-1,high-1};
    DynamicArithmeticSubarrays huge(a);
    assert((huge.all()==DynamicArithmeticSubarrays::Stats{6,std::pair<std::size_t,std::size_t>{0,3}}));
    a={high,0,-high};
    DynamicArithmeticSubarrays below(a);
    assert((below.all()==DynamicArithmeticSubarrays::Stats{6,std::pair<std::size_t,std::size_t>{0,3}}));
    a.assign(220000,0);
    for(std::size_t i=0;i<a.size();++i) a[i]=-3*static_cast<S>(i);
    DynamicArithmeticSubarrays big(a);
    const U n=a.size();
    assert(big.all().count==n*(n+1)/2);
    big.set(n/2,low);
    assert(big.all().longest && big.all().longest->first==0 && big.all().longest->second==n/2);
    assert(big.query(n/2-1,n/2+2).count==5);
    big.set(n/2,a[n/2]);
    assert(big.all().count==n*(n+1)/2);
}
void published_samples() {
    // Static whole-array projections of AtCoder ABC369 C.
    const std::vector<S> x{3,6,9,3},y{1,1,1,1,1},z{87,42,64,86,72,58,44,30};
    assert(DynamicArithmeticSubarrays(x).all().count==8);
    assert(DynamicArithmeticSubarrays(y).all().count==15);
    assert(DynamicArithmeticSubarrays(z).all().count==22);
}
int main(){ random_cases(); exhaustive(); edge(); published_samples(); }
