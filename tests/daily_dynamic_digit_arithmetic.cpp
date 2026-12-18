#include "../daily/data-structure/DynamicDigitArithmetic.hpp"

#include <algorithm>
#include <compare>
#include <cassert>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using D = eez::daily::DynamicDigitArithmetic;
using U = D::Word;
using Op = D::Operation;
constexpr auto top = std::numeric_limits<U>::max();

static std::pair<U,bool> step(U a,U b,U radix,Op op,bool in) {
    if (op == Op::subtract) {
        b += in;
        if (a >= b) return {a-b,false};
        return {radix-(b-a),true};
    }
    const auto sum = a+b, digit = sum+in;
    if (sum<a || digit<sum || digit>=radix) return {digit-radix,true};
    return {digit,false};
}
static void check(const D& d,const std::vector<U>& a,const std::vector<U>& b,std::size_t l,
                  std::size_t r,bool all) {
    for (auto mode : {Op::add,Op::subtract}) {
        const auto base = d.radix();
        for (bool incoming : {false,true}) {
            D::Slice s;
            s.outgoing=incoming;
            for (auto i=l;i<r;++i) {
                const auto [x,out] = step(a[i],b[i],base,mode,s.outgoing);
                const auto lo = s.digit_sum.lo+x;
                s.digit_sum.hi += lo<s.digit_sum.lo;
                s.digit_sum.lo = lo;
                s.nonzero += x!=0;
                s.outgoing = out;
            }
            assert(d.summarize(l,r,mode,incoming)==s);
        }
        D::Slice whole,expected;
        std::vector<std::size_t> pos;
        for (std::size_t i=0;i<a.size();++i) {
            const auto [x,out] = step(a[i],b[i],base,mode,whole.outgoing);
            whole.outgoing=out;
            const auto sum=whole.digit_sum.lo+x;
            whole.digit_sum.hi += sum<whole.digit_sum.lo;
            whole.digit_sum.lo=sum;
            whole.nonzero += x!=0;
            if (i>=l && i<r) {
                if (all || i==l) assert(d.digit(i,mode)==x);
                if (x) pos.push_back(i);
                const auto t=expected.digit_sum.lo+x;
                expected.digit_sum.hi += t<expected.digit_sum.lo;
                expected.digit_sum.lo=t;
                expected.outgoing=out;
                expected.nonzero += x!=0;
            } else if (l==r && i+1==l) expected.outgoing=out;
        }
        assert(d.total(mode)==whole && d.result_slice(l,r,mode)==expected);
        for (std::size_t k=0;k<pos.size();++k)
            if (all || k==pos.size()/2) assert(d.kth_nonzero(l,r,k,mode)==pos[k]);
        assert(!d.kth_nonzero(l,r,pos.size(),mode));
    }
    const auto compare = std::lexicographical_compare_three_way(a.rbegin(),a.rend(),b.rbegin(),b.rend());
    assert(compare == d.compare());
}

int main() {
    check(D(2,{},{}),{},{},0,0,true);
    bool bad=false;
    try { (void)D(1,{},{}); } catch (const std::invalid_argument&) { bad=true; }
    assert(bad);
    bad=false;
    try { (void)D(2,std::vector<U>{2},std::vector<U>{1}); }
    catch (const std::out_of_range&) { bad=true; }
    assert(bad);
    for (unsigned x=0;x<64;++x) for (unsigned y=0;y<64;++y) {
        std::vector<U> a(6),b(6);
        for (unsigned i=0;i<6;++i) { a[i]=(x>>i)&1; b[i]=(y>>i)&1; }
        D d(2,a,b);
        for (std::size_t l=0;l<=6;++l) for (auto r=l;r<=6;++r) check(d,a,b,l,r,true);
    }
    std::mt19937_64 rng(47018);
    const U radices[]{2,3,10,17,97,1000000007ULL,(U{1}<<63),top-1,top};
    for (int t=0;t<360;++t) {
        const auto base=radices[t%9],n=1+rng()%100;
        std::vector<U> a(n),b(n);
        for (auto& x:a) x=rng()%base;
        for (auto& x:b) x=rng()%base;
        D d(base,a,b);
        for (int j=0;j<125;++j) {
            const auto i=rng()%n;
            if (j%3==0) d.set_left(i,a[i]=rng()%base);
            if (j%3==1) d.set_right(i,b[i]=rng()%base);
            if (j%3==2) d.set(i,a[i]=rng()%base,b[i]=rng()%base);
            auto l=rng()%(n+1),r=rng()%(n+1);
            if (r<l) std::swap(l,r);
            check(d,a,b,l,r,j%31==0);
        }
    }
    D sample(2,std::vector<U>(5,0),std::vector<U>(5,1));
    sample.set_left(0,1);
    assert(sample.total().outgoing && sample.digit(1)==0);
    sample.set_right(2,0);
    assert(!sample.total().outgoing);
    constexpr std::size_t n=120000;
    D big(10,std::vector<U>(n,9),std::vector<U>(n,0));
    big.set_right(0,1);
    assert(big.total().nonzero==0 && big.total().outgoing);
    assert(big.digit(n-1)==0 && big.compare()==std::strong_ordering::greater);
    big.set_left(n/2,7);
    assert(big.digit(n/2)==8 && big.digit(n-1)==9 && big.kth_nonzero(0,n,0)==n/2);
    D wide(top,std::vector<U>(1500,top-1),std::vector<U>(1500,0));
    assert(wide.total().digit_sum.decimal()=="27670116110564327421000");
}
