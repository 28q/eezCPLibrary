#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

namespace d = eez::fast::bounded_monotone_min_plus_detail;
namespace p = d::paper_minplus;
using S = std::vector<std::int64_t>;
using std::uint64_t;

template<class T, class Sequence>
std::vector<T> oracle(const Sequence& a, const Sequence& b) {
    if (a.empty() || b.empty()) return {};
    std::vector<T> z(a.size()+b.size()-1, std::numeric_limits<T>::max());
    for (std::size_t i=0; i<a.size(); ++i)
        for (std::size_t j=0; j<b.size(); ++j)
            z[i+j] = std::min(z[i+j], T(T(a[i])+T(b[j])));
    return z;
}

// Count the complete signed interval independently of the implementation's
// cyclic-window NTT and formula for whole periods; identify segment starts
// directly on each diagonal rather than from the OR-of-boundaries identity.
__uint128_t score_oracle(const p::Vec& a,const p::Vec& b,const p::Vec& prev,
                         int q,int width) {
    __uint128_t sum=0;
    for(int k=0;k<int(prev.size());++k) {
        const int lo=std::max(0,k-(int(b.size())-1)),hi=std::min(int(a.size())-1,k);
        for(int i=lo;i<=hi;++i) {
            const int j=k-i;
            if(i!=lo && a[i]/width==a[i-1]/width && b[j]/width==b[j+1]/width)continue;
            for(int t=0;t<3;++t) for(int r=-4*width;r<=4*width;++r) {
                const __int128 value=__int128(a[i])+b[j]-2*__int128(prev[k])-t-r;
                if(value%q==0)++sum;
            }
        }
    }
    return sum;
}

template<class Fn,class Expected>
void watchdog(const Fn& f,const Expected& expected) {
    d::TreeBudget big{UINT64_MAX};
    assert(f(&big)==expected);
    const auto used=UINT64_MAX-big.remaining;
    assert(used>0);
    d::TreeBudget enough{used};
    assert(f(&enough)==expected && enough.remaining==0);
    for(const uint64_t smaller:{uint64_t(0),used/2,used-1}) {
        d::TreeBudget tiny{smaller};
        bool aborted=false;
        try { (void)f(&tiny); } catch(const d::TreeBudgetExceeded&) { aborted=true; }
        assert(aborted);
    }
}

int main() {
    using eez::fast::bounded_monotone_min_plus;
    using eez::fast::bounded_monotone_min_plus_paper;
    using I=__int128_t;
    constexpr auto mn=std::numeric_limits<std::int64_t>::min();
    constexpr auto mx=std::numeric_limits<std::int64_t>::max();
    std::mt19937_64 rng(0xd6c96ab745f034d6ULL);
    std::size_t pairs=0;
    const auto verify=[&](const S& a,const S& b) {
        const auto want=oracle<I>(a,b);
        assert(bounded_monotone_min_plus(a,b)==want);
        assert(bounded_monotone_min_plus_paper(a,b)==want);
        ++pairs;
    };
    verify({},{});verify({2,1},{});verify({}, {2,1});
    verify({mx},{mx});verify({mn},{mn});verify({mn,0,mx},{mn,mn+2,mx});
    for(bool swap:{false,true}) {
        const S a{1,3,2},b{0};
        bool caught=false;
        try { (void)(swap?bounded_monotone_min_plus_paper(a,b):bounded_monotone_min_plus_paper(b,a)); }
        catch (const std::invalid_argument&) {caught=true;}
        assert(caught);
    }
    {
        // Drive the ordinary API dispatcher through its watchdog end to end.
        bool used=false;
        S a(513),b(577); std::mt19937_64 z(59);
        for(std::size_t i=1;i<a.size();++i) a[i]=a[i-1]+1+z()%101;
        for(std::size_t j=1;j<b.size();++j) b[j]=b[j-1]+1+z()%113;
        assert(d::dispatch(a,b,0,&used)==oracle<I>(a,b) && used);
    }
    {
        for(const uint64_t q: {uint64_t(1),uint64_t(2),uint64_t(3),uint64_t(127),
                              uint64_t(128),UINT64_MAX-1,UINT64_MAX}) {
            const p::Reducer div(q);
            for(int i=0;i<1000;++i) {
                const auto x=i==0?UINT64_MAX:rng();
                assert(div.rem(x)==x%q);
            }
        }
        S a(1409),b(1281);
        for(auto* v:{&a,&b})for(std::size_t i=0;i<v->size();++i)
            (*v)[i]=std::int64_t(2*i+rng()%3+(i>=7*v->size()/8?v->size():0));
        assert(p::prefer_tiled_strips(a,b,std::max(uint64_t(a.back()-a.front()),
                                                  uint64_t(b.back()-b.front()))));
        verify(a,b);
    }
    // Exhaust all monotone inputs of length <=4 over {0,1,2,3}.
    std::vector<S> list; S scratch;
    const auto gen=[&](auto&& self,int lo)->void {
        list.push_back(scratch);
        if(scratch.size()==4)return;
        for(int x=lo;x<4;++x) {
            scratch.push_back(x);self(self,x);scratch.pop_back();
        }
    };
    gen(gen,0);
    for(const auto& a:list) for(const auto& b:list) verify(a,b);
    for(int it=0;it<90;++it) {
        S a(13+rng()%71),b(8+rng()%73);
        for(std::size_t i=1;i<a.size();++i)a[i]=a[i-1]+std::int64_t(rng()%9);
        for(std::size_t j=1;j<b.size();++j)b[j]=b[j-1]+std::int64_t(rng()%11);
        const auto ax=it%3==0?mn:(it%3==1?mx-a.back():std::int64_t(-23));
        const auto by=it%2==0?mn:mx-b.back();
        for(auto& x:a)x+=ax;
        for(auto& x:b)x+=by;
        verify(a,b);
        if(it<8) {
            p::Statistics st;
            assert(p::solve(a,b,p::Plan::force_selected,&st)==oracle<I>(a,b));
        }
    }
    {
        // Directly force each residue-correction path even when the public
        // shortcut on repeated values would solve the whole input sooner.
        const p::Vec a{0,0,1,6,6,9,12,15,17,17,18,22,31,31,47,63,67};
        const p::Vec b{0,0,2,3,7,8,12,12,16,17,28,30,31,45};
        auto x=a,y=b;for(auto& v:x)v/=2;for(auto& v:y)v/=2;
        const auto prior=oracle<uint64_t>(x,y),want=oracle<uint64_t>(a,b);
        const p::Partitions parts(a,b,4);
        for(const int q:{1,2,3,4,5,7,11,12,17,25,31,49,67}) {
            p::Statistics st;
            assert(p::refine(a,b,prior,parts,4,q,UINT64_MAX,st)==want);
            assert(st.nodes!=0);
            auto arbitrary=prior;
            for(std::size_t k=0;k<arbitrary.size();++k)arbitrary[k]=(rng()%59);
            for(int width:{1,2,4,16})
                assert(p::modulus_score(a,b,arbitrary,q,width)==score_oracle(a,b,arbitrary,q,width));
        }
    }
    {
        // At this span, the selected modulus requires >=2 small-prime factors.
        // Use a short fixture with very large gaps to test the internal
        // construction directly, independently of the cheaper public direct gate.
        p::Vec a(23),b(29);for(auto&x:a)x=rng()%(1U<<23);for(auto&x:b)x=rng()%(1U<<23);
        std::sort(a.begin(),a.end()); std::sort(b.begin(),b.end());a[0]=b[0]=0;b.back()=1U<<23;
        auto x=a,y=b;for(auto&z:x)z/=2;for(auto&z:y)z/=2;
        const auto prev=oracle<uint64_t>(x,y),want=oracle<uint64_t>(a,b);
        p::Statistics st;
        const uint64_t v=b.back(),D=p::root_scale(v),R=p::prime_scale(v);
        const auto q=p::good_modulus(a,b,prev,D,v,st);
        assert(st.candidates_scored>=2*p::small_primes(unsigned(R)).size() && q>D/(2*R) && q<=D);
        const auto z=p::solve_normalized(a,b,p::Plan::force_selected,st);
        assert(z==want && st.selected_levels>1);
    }
    {
        std::vector<std::uint32_t> a(475),b(323);
        for(auto&x:a)x=1+std::uint32_t(rng()%192);
        for(auto&x:b)x=1+std::uint32_t(rng()%236);
        auto rb=b;std::reverse(rb.begin(),rb.end());
        const auto c=oracle<std::uint32_t>(a,b);
        watchdog([&](auto* q){return d::pruned(a,rb,false,false,q);},c);
#if defined(__SSE2__)
        const auto init=[](int){return std::pair{false,~std::uint32_t(0)};};
        watchdog([&](auto* q){return d::packed_search::product(a,rb,init,32,q);},c);
#endif
        S x(481),y(363);
        for(std::size_t i=1;i<x.size();++i)x[i]=x[i-1]+std::int64_t(rng()%4)+(i%2?10:0);
        for(std::size_t i=1;i<y.size();++i)y[i]=y[i-1]+std::int64_t(rng()%5)+(i%2?11:0);
        watchdog([&](auto* q){return d::parity_band::product(x,y,32,q);},oracle<I>(x,y));
        a.resize(1003);b.resize(976);
        for(std::size_t i=0;i<a.size();++i)a[i]=std::uint32_t(rng()%15)+(i%5<2?0:150);
        for(std::size_t i=0;i<b.size();++i)b[i]=std::uint32_t(rng()%17)+(i%5==0?0:140);
        watchdog([&](auto* q){return d::periodic_product(a,b,q);},oracle<std::uint32_t>(a,b));
    }
    std::cout<<"public exact cases "<<pairs<<", composite selection, score, refinement and watchdog checks passed\n";
}
