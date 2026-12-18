#include "../daily/data-structure/RangeBitwiseStatistics.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using U = std::uint64_t;
constexpr auto high = std::numeric_limits<U>::max();
template<unsigned W>
static void check(const eez::daily::RangeBitwiseStatistics<W>& d,const std::vector<U>& a,
                  std::size_t l,std::size_t r,bool all) {
    typename eez::daily::RangeBitwiseStatistics<W>::Statistics want;
    std::array<std::vector<std::size_t>,W> yes,no;
    std::array<std::uint32_t,4> sum{};
    for (auto i=l;i<r;++i) {
        U carry = a[i];
        for (auto& chunk : sum) {
            U next = U(chunk)+std::uint32_t(carry);
            chunk = std::uint32_t(next);
            carry = (carry>>32)+(next>>32);
        }
        assert(!carry);
        want.bit_and &= a[i];
        want.bit_or |= a[i];
        for (unsigned b=0;b<W;++b) {
            if ((a[i]>>b)&1) { ++want.ones[b]; yes[b].push_back(i); }
            else no[b].push_back(i);
        }
    }
    want.sum = {(U(sum[3])<<32)|sum[2],(U(sum[1])<<32)|sum[0]};
    assert(d.query(l,r) == want);
    for (unsigned b=0;b<W;++b) {
        if (!all && b%7 != 0) continue;
        assert(d.count_bit(l,r,b) == yes[b].size());
        assert(d.count_bit(l,r,b,false) == no[b].size());
        for (bool v : {false,true}) {
            const auto& set = v ? yes[b] : no[b];
            assert(!d.kth_bit(l,r,b,set.size(),v));
            if (all) {
                for (std::size_t k=0;k<set.size();++k) assert(d.kth_bit(l,r,b,k,v)==set[k]);
            } else if (!set.empty()) assert(d.kth_bit(l,r,b,set.size()/2,v)==set[set.size()/2]);
        }
    }
}
template<unsigned W>
static void random_cases(unsigned seed) {
    using Index = eez::daily::RangeBitwiseStatistics<W>;
    std::mt19937_64 rng(seed);
    for (int t=0;t<215;++t) {
        const auto n = 1+rng()%91;
        std::vector<U> a(n);
        for (auto& x : a) x = rng()&Index::mask;
        Index d(a);
        for (int i=0;i<170;++i) {
            auto l = rng()%(n+1),r=rng()%(n+1);
            if (l>r) std::swap(l,r);
            const auto x = rng()&Index::mask,y=rng()&Index::mask;
            const auto op = rng()%5;
            if (op==0) d.range_and(l,r,x);
            if (op==1) d.range_or(l,r,x);
            if (op==2) d.range_xor(l,r,x);
            if (op==3) d.assign(l,r,x);
            if (op==4) d.transform(l,r,x,y);
            for (auto j=l;j<r;++j) {
                if (op==0) a[j]&=x;
                if (op==1) a[j]|=x;
                if (op==2) a[j]^=x;
                if (op==3) a[j]=x;
                if (op==4) a[j]=(a[j]&x)^y;
            }
            l=rng()%(n+1);r=rng()%(n+1);
            if(l>r) std::swap(l,r);
            check(d,a,l,r,i%97==0);
        }
    }
}
int main() {
    using eez::daily::RangeBitwiseStatistics;
    const RangeBitwiseStatistics<1> empty({});
    check(empty,{},0,0,true);
    bool bad = false;
    try { (void)RangeBitwiseStatistics<4>(std::vector<U>{16}); } catch (const std::out_of_range&) { bad=true; }
    assert(bad);
    bad = false;
    try { (void)empty.count_bit(0,0,1); } catch (const std::out_of_range&) { bad=true; }
    assert(bad);

    for (int code=0;code<256;++code) {
        std::vector<U> a(4);
        int x=code;
        for(auto& v:a){v=x%4;x/=4;}
        for(U keep=0;keep<4;++keep) for(U flip=0;flip<4;++flip) {
            RangeBitwiseStatistics<2> d(a);
            auto b=a;
            d.transform(0,3,keep,flip);
            for(int i=0;i<3;++i) b[i]=(b[i]&keep)^flip;
            d.transform(1,4,flip,keep);
            for(int i=1;i<4;++i) b[i]=(b[i]&flip)^keep;
            for(std::size_t l=0;l<=4;++l) for(auto r=l;r<=4;++r) check(d,b,l,r,true);
        }
    }
    random_cases<1>(28372);
    random_cases<13>(5722);
    random_cases<64>(4664);

    using Index = RangeBitwiseStatistics<>;
    Index first(std::vector<U>{4,10,3,13,7});
    assert(first.query(1,4).sum.lo == 26);
    first.range_xor(0,3,3);
    assert(first.query(1,4).sum.lo == 22 && first.query(2,3).sum.lo == 0);
    first.range_xor(1,5,5);
    assert(first.query(0,5).sum.lo == 34);
    first.range_xor(0,2,10);
    assert(first.query(1,3).sum.lo == 11);
    Index second(std::vector<U>{4,7,4,0,7,3});
    second.range_xor(1,3,8);
    assert(second.query(0,5).sum.lo == 38);
    second.range_xor(2,5,1);
    second.range_xor(3,5,6);
    assert(second.query(1,3).sum.lo == 28);

    constexpr std::size_t n=100000;
    RangeBitwiseStatistics<20> large(std::vector<U>(n,0));
    large.assign(0,n,1025);
    large.range_or(10,n-10,2);
    large.range_xor(110,140,1);
    assert(large.count_bit(0,n,1)==n-20 && large.count_bit(0,n,0)==n-30);
    assert(large.kth_bit(0,n,0,110)==140 && large.kth_bit(0,n,1,0,false)==0);
    Index wide(std::vector<U>(1500,high));
    assert(wide.query(0,1500).sum.decimal()=="27670116110564327422500");
}
