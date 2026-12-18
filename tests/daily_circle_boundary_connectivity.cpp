#include "../daily/geometry/CircleBoundaryConnectivity.hpp"
#include <cassert>
#include <cmath>
#include <random>

using namespace eez::daily;
using Id=std::size_t;
using Circles=std::vector<IntegerBoundaryCircle>;

static long double dist(IntPoint a,IntPoint b) {
    return std::hypot(static_cast<long double>(a.x-b.x),static_cast<long double>(a.y-b.y));
}
static bool hit(IntegerBoundaryCircle a,IntegerBoundaryCircle b) {
    const auto d=dist(a.center,b.center);
    const auto x=static_cast<long double>(a.radius),y=static_cast<long double>(b.radius);
    return std::abs(x-y)<=d+1e-10L && d<=x+y+1e-10L;
}
static bool on(IntegerBoundaryCircle a,IntPoint p) {
    return std::abs(dist(a.center,p)-a.radius)<1e-10L;
}

static void verify(const Circles& p,std::mt19937& rng) {
    const CircleBoundaryConnectivity index(p);
    const auto n=p.size();
    assert(index.size()==n);
    std::vector<Id> group(n,n);
    Id components=0;
    for (Id i=0;i<n;++i) if (group[i]==n) {
        ++components;
        group[i]=i;
        std::vector<Id> q{i};
        for (Id j=0;j<q.size();++j)
            for (Id k=0;k<n;++k) if (group[k]==n && hit(p[q[j]],p[k])) {
                group[k]=i;
                q.push_back(k);
            }
    }
    assert(index.component_count()==components);
    for (Id i=0;i<n;++i) {
        assert(index.representative(i)==group[i]);
        for (Id j=0;j<n;++j) {
            const bool conn=group[i]==group[j];
            assert(index.connected(i,j)==conn);
            const auto path=index.route(i,j);
            assert(path.has_value()==conn);
            if (path) {
                assert(path->front()==i && path->back()==j);
                std::vector<bool> seen(n);
                for (const auto k:*path) {assert(k<n && !seen[k]);seen[k]=true;}
                for (Id k=1;k<path->size();++k) assert(hit(p[(*path)[k-1]],p[(*path)[k]]));
            }
        }
    }
    const auto endpoint=[&]() -> IntPoint {
        if (!p.empty() && rng()%2) {
            const auto c=p[rng()%n];
            return {c.center.x+(std::int64_t)c.radius,c.center.y};
        }
        return {int(rng()%31)-15,int(rng()%31)-15};
    };
    for (int t=0;t<6;++t) {
        const auto a=endpoint(),b=endpoint();
        Id ia=0,ib=0;
        while (ia<n && !on(p[ia],a)) ++ia;
        while (ib<n && !on(p[ib],b)) ++ib;
        assert(index.containing_circle(a)==(ia==n ? std::nullopt : std::optional(ia)));
        const bool conn=ia<n && ib<n && group[ia]==group[ib];
        assert(index.connected(a,b)==conn);
        const auto path=index.route(a,b);
        assert(path.has_value()==conn);
        if (path) assert(path->front()==ia && path->back()==ib);
    }
}

int main() {
    const CircleBoundaryConnectivity sample1(Circles{{ {0,0},2 },{ {2,0},2 },{ {2,3},1 },{ {-3,3},3 }});
    assert(sample1.connected(IntPoint{0,-2},IntPoint{3,3}));
    const CircleBoundaryConnectivity sample2(Circles{{ {0,0},1 },{ {0,0},2 },{ {0,0},3 }});
    assert(!sample2.connected(IntPoint{0,1},IntPoint{0,3}));
    constexpr auto max=std::numeric_limits<std::uint32_t>::max();
    const CircleBoundaryConnectivity wide(Circles{
        { {-1000000000,-1000000000},max },{ {1000000000,1000000000},max },{ {0,0},0 }
    });
    assert(wide.connected(0,1) && !wide.connected(0,2) && wide.component_count()==2);
    const CircleBoundaryConnectivity exact(Circles{{ {-1000000000,0},2000000000 },{ {1000000000,0},0 }});
    assert(exact.connected(0,1) && exact.containing_circle({1000000000,0})==0);

    std::mt19937 rng(74259);
    verify({},rng);
    verify({ { {0,0},0 },{ {1,0},1 },{ {0,0},0 },{ {0,0},1 } },rng);
    for (int t=0;t<14200;++t) {
        Circles p(rng()%24);
        for (auto& c:p) c={ {int(rng()%45)-22,int(rng()%45)-22},static_cast<std::uint32_t>(rng()%20) };
        verify(p,rng);
    }
    Circles sparse;
    for (int i=0;i<100000;++i) sparse.push_back({ {i*100,-1},2 });
    const CircleBoundaryConnectivity index(sparse);
    assert(index.component_count()==sparse.size() && !index.connected(0,sparse.size()-1));
}
