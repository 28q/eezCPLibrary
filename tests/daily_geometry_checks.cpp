#include "../daily/geometry/ConvexHull.hpp"
#include "../daily/geometry/MinimumAreaEnclosingRectangle.hpp"
#include "../daily/geometry/PolygonSimplicity.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using namespace eez::daily;
using namespace eez::daily::planar;

static bool near(long double x,long double y,long double eps=1e-10L) {
    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});
}

static bool box_hit(IntPoint a,IntPoint b,IntPoint c,IntPoint d){
    for(int axis: {0,1}) {
        auto coord=[&](IntPoint q){return axis==0?q.x:q.y;};
        if(std::max(std::min(coord(a),coord(b)),std::min(coord(c),coord(d)))>
           std::min(std::max(coord(a),coord(b)),std::max(coord(c),coord(d))))return false;
    }
    return true;
}
static bool touching(IntPoint a,IntPoint b,IntPoint c,IntPoint d){
    auto side=[](IntPoint p,IntPoint q,IntPoint t) {
        auto x=(p.x-t.x)*(q.y-t.y)-(p.y-t.y)*(q.x-t.x);
        return (x>0)-(x<0);
    };
    return box_hit(a,b,c,d)&&side(a,b,c)*side(a,b,d)<=0&&side(c,d,a)*side(c,d,b)<=0;
}
static void simplicity(std::mt19937& rng){
    for(int z=0;z<5000;++z){
        std::vector<IntPoint> p;
        int n=2+rng()%9;
        for(int i=0;i<n;++i)p.push_back({i,-1-static_cast<int>(rng()%10)});
        for(int i=n;i--;)p.push_back({i,1+static_cast<int>(rng()%10)});
        bool ref=true;
        if(z%3==0){
            std::shuffle(p.begin(),p.end(),rng);
            for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){
                auto a=p[i],b=p[(i+1)%p.size()],c=p[j],d=p[(j+1)%p.size()];
                if(j!=i+1 && !(i==0 && j==p.size()-1)) {if(touching(a,b,c,d))ref=false;}
                else {
                    auto shared=j==i+1?b:a;
                    auto u=j==i+1?a:b, v=j==i+1?d:c;
                    IntPoint x{u.x-shared.x,u.y-shared.y}, y{v.x-shared.x,v.y-shared.y};
                    if(x.x*y.y==x.y*y.x && x.x*y.x+x.y*y.y>0)ref=false;
                }
            }
        }
        assert((polygon_simplicity(p).kind==PolygonSimplicityKind::simple)==ref);
    }
    const std::vector<IntPoint> cross_shape{{-1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000},
        {-1'000'000'000,1'000'000'000},{1'000'000'000,-1'000'000'000}};
    auto hit=polygon_simplicity(cross_shape);
    assert(hit.kind==PolygonSimplicityKind::edge_conflict && hit.first==0 && hit.second==2);
    const std::vector<IntPoint> flat{{0,0},{1,0},{2,0}};
    assert(polygon_simplicity(flat).kind==PolygonSimplicityKind::edge_conflict);
    const std::vector<IntPoint> dup{{0,0},{1,0},{1,0},{0,1}};
    assert(polygon_simplicity(dup).kind==PolygonSimplicityKind::zero_edge);
}

static void rectangle(std::mt19937& rng){
    for(int z=0;z<6400;++z){
        std::vector<IntPoint> x(rng()%105);
        for(auto& p:x)p={static_cast<int>(rng()%4001)-2000,static_cast<int>(rng()%4001)-2000};
        auto c=convex_hull(x);
        if(!c.empty())std::rotate(c.begin(),c.begin()+rng()%c.size(),c.end());
        auto got=minimum_area_enclosing_rectangle(c);
        if(c.empty()){assert(!got);continue;}
        if(c.size()<=2){assert(got&&got->area==0);continue;}
        long double best=std::numeric_limits<long double>::infinity();
        for(std::size_t k=0;k<c.size();++k){
            const auto a=c[k],b=c[(k+1)%c.size()];
            auto dx=b.x-a.x,dy=b.y-a.y;
            std::int64_t down=0,up=0,across=0;
            for(auto q:x){
                auto v=dx*(q.x-a.x)+dy*(q.y-a.y),w=dx*(q.y-a.y)-dy*(q.x-a.x);
                down=std::min(down,v);up=std::max(up,v);across=std::max(across,w);
            }
            best=std::min(best,static_cast<long double>(up-down)*across/(dx*dx+dy*dy));
        }
        assert(got && near(got->area,best));
        auto p=got->corners;
        for(int i=0;i<4;++i)for(auto q:x){
            auto d=p[(i+1)%4]-p[i];
            assert(cross(d,Point(q.x,q.y)-p[i])>=-1e-5L);
        }
    }
    const std::vector<IntPoint> diamond{{0,-1'000'000'000},{1'000'000'000,0},{0,1'000'000'000},{-1'000'000'000,0}};
    assert(near(minimum_area_enclosing_rectangle(diamond)->area,2e18L));
}

int main(){
    std::mt19937 rng(104551);
    simplicity(rng);rectangle(rng);
}
