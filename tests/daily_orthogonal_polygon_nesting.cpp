#include "../daily/geometry/OrthogonalPolygonNesting.hpp"
#include "../daily/geometry/SimplePolygon.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;
using Ring=std::vector<IntPoint>;
using Rings=std::vector<Ring>;
using Id=std::size_t;

static Ring rect(I x,I y,I X,I Y) { return { {x,y}, {X,y}, {X,Y}, {x,Y} }; }

static void verify(const Rings& rings) {
    const auto ans=orthogonal_polygon_nesting(rings);
    assert(ans.rings.size()==rings.size());
    std::vector<U> a;
    for (const auto& p : rings) {
        const auto v=signed_area_twice(p);
        a.push_back(v<0 ? -v : v);
    }
    std::vector<std::optional<Id>> parent(rings.size());
    auto exclusive=a;
    for (Id i=0; i<rings.size(); ++i) {
        for (Id j=0;j<rings.size();++j) if (i!=j) {
            const auto q=polygon_location(rings[j],rings[i].front());
            assert(q!=PolygonLocation::boundary);
            if (q==PolygonLocation::inside && (!parent[i] || a[j]<a[*parent[i]])) parent[i]=j;
        }
        assert(ans.rings[i].parent==parent[i]);
        if (parent[i]) exclusive[*parent[i]]-=a[i];
    }
    U fill=0;
    for (Id i=0; i<rings.size(); ++i) {
        Id depth=0;
        for (auto q=parent[i];q;q=parent[*q]) ++depth;
        assert(ans.rings[i].depth==depth && ans.rings[i].area_twice==a[i]);
        assert(ans.rings[i].exclusive_area_twice==exclusive[i]);
        if (depth%2==0) fill+=exclusive[i];
    }
    assert(ans.odd_even_area_twice==fill);
}

int main() {
    verify({});
    verify({rect(-1000000000,-1000000000,1000000000,1000000000),
            rect(-999999999,-999999999,999999999,999999999),rect(0,0,1,1)});
    const Ring u{ {0,0}, {12,0}, {12,12}, {8,12}, {8,4}, {4,4}, {4,12}, {0,12} };
    const Rings knot{rect(-1,-1,13,13), u, rect(1,5,3,11), rect(9,5,11,11), rect(5,5,7,11),
                     rect(1,13+1,3,16), rect(1,17,3,19), rect(14,0,16,12)};
    verify(knot);

    std::mt19937 rng(54661);
    for (int t=0; t<4900; ++t) {
        Rings p;
        for (int j=0; j<1+int(rng()%5); ++j) {
            for (auto a : knot) {
                if (rng()%4 == 0) continue;
                for (auto& v : a) {
                    if (t%3==0) std::swap(v.x,v.y);
                    if (t%5==0) v.x=-v.x;
                    v.x += 30*j;
                    v.y += 10*(t%7);
                }
                if (rng()%2) std::reverse(a.begin(),a.end());
                std::rotate(a.begin(),a.begin()+rng()%a.size(),a.end());
                p.push_back(std::move(a));
            }
        }
        const auto emit=[&](auto&& self,I x,I y,I X,I Y,int depth) -> void {
            if (depth<0 || X-x<3 || Y-y<3) return;
            if (rng()%4) p.push_back(rect(x,y,X,Y));
            if (rng()%2) {
                const auto mid=(x+X)/2;
                self(self,x+1,y+1,mid-1,Y-1,depth-1);
                self(self,mid+1,y+1,X-1,Y-1,depth-1);
            } else {
                const auto mid=(y+Y)/2;
                self(self,x+1,y+1,X-1,mid-1,depth-1);
                self(self,x+1,mid+1,X-1,Y-1,depth-1);
            }
        };
        emit(emit,300,300,500,500,4);
        std::shuffle(p.begin(),p.end(),rng);
        verify(p);
    }

    bool threw=false;
    try { (void)orthogonal_polygon_nesting(Rings{ { {0,0},{3,0},{3,1},{0,2} } }); }
    catch (const std::invalid_argument&) { threw=true; }
    assert(threw);

    Rings deep;
    constexpr Id n=90000;
    for (I i=1;i<=I(n);++i) deep.push_back(rect(-i,-i,i,i));
    const auto ans=orthogonal_polygon_nesting(deep);
    U fill=0;
    for (Id i=0;i<n;++i) {
        const auto& r=ans.rings[i];
        assert(r.depth==n-1-i);
        if (i+1<n) assert(r.parent==i+1); else assert(!r.parent);
        const U a=8*U(i+1)*U(i+1)-8*U(i)*U(i);
        assert(r.exclusive_area_twice==a);
        if (r.depth%2==0) fill+=a;
    }
    assert(ans.odd_even_area_twice==fill);
}
