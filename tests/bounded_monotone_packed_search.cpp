#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

using I=__int128_t;
using Z=std::uint32_t;
using V=std::vector<Z>;
constexpr Z inf=std::numeric_limits<Z>::max();

int main() {
    std::mt19937_64 g(0xF715C26B71772D55ULL);
    std::size_t coefficients=0;
#if defined(__SSE2__)
    namespace ps = eez::fast::bounded_monotone_min_plus_detail::packed_search;
    const auto no_bound=[](int){return std::pair{false,inf};};
    for(int trial=0;trial<2560;++trial){
        const int n=16+g()%193,m=16+g()%211;
        V a(n),b(m),expected(n+m-1,inf);
        const Z width=trial%2?16000:17;
        for(Z& x:a)x=Z(g()%width);
        for(Z& x:b)x=Z(g()%width);
        for(int i=0;i<n;++i)for(int j=0;j<m;++j)
            expected[i+j]=std::min(expected[i+j],Z(a[i]+b[j]));
        V rb(b.rbegin(),b.rend());
        const auto mixed=[&](int k){
            if((k+trial)%9<=1)return std::pair{true,expected[k]};
            if((k+trial)%5==0){const int i=std::max(0,k-m+1);return std::pair{false,Z(a[i]+b[k-i])};}
            return std::pair{false,inf};
        };
        if(std::max(n,m)>8*std::min(n,m)){
            assert(ps::product(a,rb,no_bound,16).empty());
            continue;
        }
        assert(ps::product(a,rb,no_bound,16)==expected);
        assert(ps::product(a,rb,mixed,16)==expected);
        if(trial%160==0){
            const auto known=[&](int k){return std::pair{true,expected[k]};};
            assert(ps::product(a,rb,known,16).empty());
            V wide=a;wide[0]=32767;
            assert(ps::product(wide,rb,no_bound,16).empty());
            assert(ps::product(a,rb,no_bound).empty());
        }
        coefficients+=2*expected.size();
    }
    assert(ps::product(V(8193,0),V(200000,0),no_bound).empty());
#endif
    std::vector<std::int64_t>a(8671),b(10219);
    constexpr auto high=std::numeric_limits<std::int64_t>::max()-1'000'000;
    for(std::size_t i=0;i<a.size();++i)a[i]=(i?a[i-1]:high)+4+std::int64_t(g()%3);
    for(std::size_t i=0;i<b.size();++i)b[i]=(i?b[i-1]:high)+4+std::int64_t(g()%3);
    const auto c=eez::fast::bounded_monotone_min_plus(a,b);
    const int n=int(a.size()),m=int(b.size()),L=n+m-1;
    for(int q=0;q<375;++q){
        const int k=int(std::int64_t(q)*(L-1)/374);
        I best=I(1)<<100;
        const int l=std::max(0,k-m+1),r=std::min(k+1,n);
        for(int i=l;i<r;++i)best=std::min(best,I(a[i])+b[k-i]);
        assert(c[k]==best && c[k]>std::numeric_limits<std::int64_t>::max());
    }
    std::cout<<coefficients<<" exact packed and 375 signed-wide public coefficients\n";
}
