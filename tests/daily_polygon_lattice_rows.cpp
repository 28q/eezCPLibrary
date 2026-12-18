#include "../daily/geometry/PolygonLatticeRows.hpp"
#include "../daily/geometry/SimplePolygon.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using Id=std::size_t;
using Ring=std::vector<IntPoint>;
using Rings=std::vector<Ring>;
using Rows=std::vector<I>;

static Ring rect(I l,I b,I r,I t) {return { {l,b},{r,b},{r,t},{l,t} };}

static PolygonLatticeRow brute(const Rings& rings,I y) {
    PolygonLatticeRow got;
    if (rings.empty()) return got;
    auto l=std::numeric_limits<I>::max(),r=std::numeric_limits<I>::min();
    for (const auto& ring:rings) for (const auto p:ring) {
        l=std::min(l,p.x); r=std::max(r,p.x);
    }
    for (I x=l;x<=r;++x) {
        bool inside=false,boundary=false;
        for (const auto& ring:rings) {
            const auto t=polygon_location(ring,{x,y});
            if (t==PolygonLocation::boundary) boundary=true;
            else if (t==PolygonLocation::inside) inside=!inside;
        }
        if (inside || boundary) {
            ++got.count;
            if (!got.intervals.empty() && got.intervals.back().second==x-1)
                got.intervals.back().second=x;
            else got.intervals.emplace_back(x,x);
        }
    }
    return got;
}
static void verify(const Rings& rings,const Rows& rows) {
    const auto got=polygon_lattice_rows(rings,rows);
    assert(got.size()==rows.size());
    for (Id i=0;i<rows.size();++i) {
        const auto expected=brute(rings,rows[i]);
        assert(got[i].intervals==expected.intervals && got[i].count==expected.count);
    }
}

int main() {
    verify({}, {0,5,0,-2});
    verify({rect(0,0,6,6),rect(1,1,5,5)}, {2,0,6,7,-1,2,1,5});
    verify({ {{-5,-5},{6,-3},{-2,5}} }, {-7,-2,-1,0,1,2,3,4,5,6,-5,-1});
    verify({rect(-9,-9,9,9), {{-7,-3},{-2,-6},{5,-2},{3,6},{-3,7}} },
           {-9,-8,-6,-5,-3,-2,-1,0,1,2,3,4,5,6,7,9,12});
    const Ring u{ {0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12} };
    verify({u,rect(1,5,3,8),rect(9,5,11,9),rect(5,5,7,10)}, {2,4,5,6,8,9,10,12,99});
    constexpr I b=1000000000;
    const Rows extremes{std::numeric_limits<I>::min(),-b,0,b,std::numeric_limits<I>::max(),0};
    const auto wide=polygon_lattice_rows(Rings{rect(-b,-b,b,b)},extremes);
    assert(!wide.front().count && !wide[4].count);
    for (Id i:{1U,2U,3U,5U}) assert(wide[i].count==2*b+1 && wide[i].intervals.size()==1);

    std::mt19937 rng(76281);
    for (int t=0;t<6500;++t) {
        Rings q;
        if (t%3==0) {
            for (auto p:Rings{rect(-1,-1,13,13),u,rect(1,5,3,10),rect(9,5,11,10),rect(5,5,7,11)})
                if (rng()%4) q.push_back(std::move(p));
        } else {
            Ring p;
            const auto n=3+int(rng()%8);
            for (int x=0;x<n;++x) p.push_back({x,-2-int(rng()%8)});
            for (int x=n;x-- >0;) p.push_back({x,2+int(rng()%8)});
            q.push_back(std::move(p));
            if (n>3 && rng()%2) q.push_back(rect(1,-1,2,1));
        }
        if (t%4==0) for (auto& p:q) for (auto& a:p) a={a.x-a.y-11,a.x+a.y-5};
        for (auto& p:q) {
            if (rng()%2) std::reverse(p.begin(),p.end());
            std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        }
        std::shuffle(q.begin(),q.end(),rng);
        Rows rows(rng()%20+1);
        for (auto& y:rows) y=int(rng()%43)-21;
        verify(q,rows);
    }

    Rings nested;
    for (I i=1;i<=20000;++i) nested.push_back(rect(-i,-i,i,i));
    const auto row=polygon_lattice_rows(nested,Rows{0,0,20000,20001});
    assert(row[0].count==40000 && row[0].intervals.size()==2 && row[1].intervals==row[0].intervals);
    assert(row[2].count==40001 && row[3].count==0);
}
