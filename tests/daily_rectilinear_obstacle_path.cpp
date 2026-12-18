#include "../daily/geometry/RectilinearObstaclePath.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;
using Walls=std::vector<RectilinearObstacle>;
using U=std::uint64_t;

static bool blocked(const Walls& walls,IntPoint doubled) {
    for (const auto a:walls)
        if (2*a.low.x<doubled.x && doubled.x<2*a.high.x &&
            2*a.low.y<doubled.y && doubled.y<2*a.high.y) return true;
    return false;
}

static std::optional<U> oracle(IntPoint start,IntPoint goal,const Walls& walls) {
    constexpr int k=9,n=2*k+1;
    const auto id=[](IntPoint p){return (p.x+k)*n+p.y+k;};
    if (blocked(walls,{2*start.x,2*start.y}) || blocked(walls,{2*goal.x,2*goal.y})) return std::nullopt;
    std::array<int,n*n> d;
    d.fill(-1);
    d[id(start)]=0;
    std::vector<IntPoint> queue{start};
    constexpr IntPoint offs[]{ {1,0},{-1,0},{0,1},{0,-1} };
    for (std::size_t i=0;i<queue.size();++i) {
        const auto v=queue[i];
        if (v==goal) return d[id(v)];
        for (const auto a:offs) {
            const IntPoint p{v.x+a.x,v.y+a.y};
            if (p.x < -k || p.x > k || p.y < -k || p.y > k) continue;
            if (d[id(p)]>=0 || blocked(walls,{p.x+v.x,p.y+v.y}) ||
                blocked(walls,{2*p.x,2*p.y})) continue;
            d[id(p)]=d[id(v)]+1;
            queue.push_back(p);
        }
    }
    return std::nullopt;
}

static void verify(IntPoint a,IntPoint b,const Walls& w,std::optional<U> expected) {
    const auto v=shortest_rectilinear_obstacle_path(a,b,w);
    assert(v.has_value()==expected.has_value());
    if (!v) return;
    const auto& p=v->points;
    assert(!p.empty() && p.front()==a && p.back()==b && v->length==expected);
    U sum=0;
    for (const auto c:p) assert(!blocked(w,{2*c.x,2*c.y}));
    for (std::size_t i=1;i<p.size();++i) {
        const auto l=p[i-1],r=p[i];
        assert((l.x==r.x)!=(l.y==r.y));
        sum+=std::max(l.x,r.x)-std::min(l.x,r.x)+std::max(l.y,r.y)-std::min(l.y,r.y);
        for (const auto box:w) {
            if (l.y==r.y && box.low.y<l.y && l.y<box.high.y)
                assert(std::max(std::min(l.x,r.x),box.low.x)>=std::min(std::max(l.x,r.x),box.high.x));
            if (l.x==r.x && box.low.x<l.x && l.x<box.high.x)
                assert(std::max(std::min(l.y,r.y),box.low.y)>=std::min(std::max(l.y,r.y),box.high.y));
        }
        if (i>=2) assert((p[i-2].x==l.x)!=(l.x==r.x));
    }
    assert(sum==v->length);
}

int main() {
    verify({0,0},{0,0},{},0);
    verify({0,0},{5,6},{},11);
    verify({0,0},{4,0},{ { {1,-1},{3,1} } },6);
    verify({0,0},{4,0},{ { {1,-1},{3,0} }, { {1,0},{3,1} } },4);
    verify({2,0},{2,0},{ { {1,-1},{3,1} } },std::nullopt);
    const Walls closed{ { {-3,-3},{3,-1} }, { {-3,1},{3,3} },
                        { {-3,-2},{-1,2} }, { {1,-2},{3,2} } };
    verify({0,0},{4,0},closed,std::nullopt);
    verify({-1000000000,0},{1000000000,0},
        { { {-1000000000,-1000000000},{1000000000,1000000000} } },4000000000ULL);

    std::mt19937 rng(58042);
    for (int t=0;t<15700;++t) {
        const auto rand=[](auto& g) -> IntPoint {return {int(g()%13)-6,int(g()%13)-6};};
        Walls w(rng()%14);
        for (auto& r:w) {
            const auto p=rand(rng),q=rand(rng);
            r={ {std::min(p.x,q.x),std::min(p.y,q.y)}, {std::max(p.x,q.x),std::max(p.y,q.y)} };
        }
        const auto a=rand(rng),b=rand(rng);
        verify(a,b,w,oracle(a,b,w));
    }
    bool caught=false;
    try { (void)shortest_rectilinear_obstacle_path({0,0},{3,4},{},8); }
    catch (const std::length_error&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void)shortest_rectilinear_obstacle_path({0,0},{3,4},Walls{ { {1,1},{0,2} } }); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);
    Walls copies(125000, { {1,-1},{3,1} });
    verify({0,0},{4,0},copies,6);
}
