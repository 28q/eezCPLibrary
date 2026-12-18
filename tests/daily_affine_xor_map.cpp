#include "../daily/linear-algebra/AffineXorMap.hpp"
#include <cassert>
#include <limits>
#include <random>
#include <set>

using namespace eez::daily;
using U=std::uint64_t;
using V=std::vector<U>;

static U direct(const V& columns,U off,U x) {
    for (std::size_t i=0;i<columns.size();++i) if ((x>>i)&1) off^=columns[i];
    return off;
}

int main() {
    for (unsigned n=0;n<=3;++n) {
        const auto width=U{1}<<n,mask=width-1;
        const auto total=U{1}<<(n*(n+1));
        for (U spec=0;spec<total;++spec) {
            U bits=spec;
            V columns(n);
            for (auto& c:columns) { c=bits&mask;bits>>=n; }
            const U off=bits;
            const AffineXorMap map(columns,off);
            std::set<U> image;
            const auto k=spec%27;
            const auto iterate=map.power(k);
            for (U x=0;x<width;++x) {
                const auto y=direct(columns,off,x);
                image.insert(y);
                assert(map.apply(x)==y);
                U current=x;
                for (U i=0;i<k;++i) current=direct(columns,off,current);
                assert(iterate.apply(x)==current);
            }
            assert(map.rank()==static_cast<std::size_t>(std::bit_width(image.size())-1));
            const auto inv=map.inverse();
            assert(bool(inv)==(image.size()==width));
            if (inv) for (U x=0;x<width;++x) {
                assert(inv->apply(map.apply(x))==x);
                assert(map.apply(inv->apply(x))==x);
            }
        }
    }
    std::mt19937_64 rng(757821);
    for (unsigned z=0;z<500;++z) {
        const unsigned n=1+rng()%64;
        const U mask=n==64?~U{0}:(U{1}<<n)-1;
        auto c=AffineXorMap::identity(n).columns();
        for (unsigned q=0;q<3*n;++q) {
            const auto i=rng()%n,j=rng()%n;
            if (i!=j) c[i]^=c[j];
        }
        V b(n);
        for (auto& x:b) x=rng()&mask;
        const auto oa=rng()&mask,ob=rng()&mask;
        const AffineXorMap a(c,oa),d(b,ob);
        const auto inv=a.inverse();
        const auto compose=a.compose(d);
        assert(inv&&a.rank()==n);
        for (unsigned j=0;j<20;++j) {
            const U x=rng()&mask;
            assert(inv->apply(direct(c,oa,x))==x);
            assert(compose.apply(x)==direct(c,oa,direct(b,ob,x)));
        }
        c.front()=0;
        assert(!AffineXorMap(c,oa).inverse());
    }
    V rotated(64);
    for (unsigned i=0;i<64;++i) rotated[i]=std::rotl(U{1}<<i,1);
    const AffineXorMap rotor(rotated,1);
    for (U k:{U{0},U{1},U{64},U{65},(U{1}<<63),std::numeric_limits<U>::max()}) {
        const U periods=k/64,steps=k%64,x=rng();
        U expected=std::rotl(x,static_cast<int>(steps));
        if (periods%2) expected^=~U{0};
        for (U i=0;i<steps;++i) expected^=U{1}<<i;
        assert(rotor.power(k).apply(x)==expected);
    }
    try { (void)AffineXorMap({2});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)AffineXorMap::identity(65);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)AffineXorMap({1}).apply(2);assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)AffineXorMap({1}).compose(AffineXorMap({1,2}));assert(false); }
    catch (const std::invalid_argument&) {}
}
