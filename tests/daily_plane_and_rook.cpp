#include "../daily/geometry/GeometricMedian.hpp"
#include "../daily/geometry/PolylineSimplification.hpp"
#include "../daily/geometry/ParallelogramCount.hpp"
#include "../daily/geometry/RectangleOverlapCount.hpp"
#include "../daily/geometry/RookGridShortestPaths.hpp"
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

static long double segment_distance_independent(Point q,Point a,Point b){
    auto x=b.real()-a.real(), y=b.imag()-a.imag();
    auto u=q.real()-a.real(), v=q.imag()-a.imag();
    auto proj=x*u+y*v, d2=x*x+y*y;
    if(proj<=0)return std::hypot(u,v);
    if(proj>=d2)return std::hypot(u-x,v-y);
    return std::abs(x*v-y*u)/std::sqrt(d2);
}
static void polyline(std::mt19937& rng){
    for(int z=0;z<3600;++z){
        std::vector<Point> p(rng()%100);
        for(auto& q:p)q=Point(static_cast<int>(rng()%91)-45,static_cast<int>(rng()%91)-45);
        auto tol=(rng()%301)/4.L;
        auto r=simplify_polyline(p,tol);
        if(p.empty()){assert(r.indices.empty());continue;}
        assert(r.indices.front()==0&&r.indices.back()==p.size()-1);
        long double e=0;
        for(std::size_t j=1;j<r.indices.size();++j){
            auto l=r.indices[j-1],h=r.indices[j];
            assert(l<h);
            for(auto i=l+1;i<h;++i)e=std::max(e,segment_distance_independent(p[i],p[l],p[h]));
        }
        assert(e<=tol+1e-10L&&near(e,r.deviation_bound));
    }
    std::vector<Point> zig{{0,0},{1,2},{2,0},{3,2},{4,0}};
    assert(simplify_polyline(zig,0).indices.size()==5);
    assert(simplify_polyline(zig,2).indices.size()==2);
}

static long double objective(const std::vector<WeightedPlanarPoint>& a,Point q){
    long double r=0;
    for(auto [p,w]:a)r+=w*std::abs(p-q);
    return r;
}
static void median(std::mt19937& rng){
    for(int z=0;z<2000;++z){
        std::vector<WeightedPlanarPoint> p(1+rng()%19);
        for(auto& x:p)x={Point(static_cast<int>(rng()%51)-25,0),static_cast<int>(rng()%20)+0.L};
        auto r=geometric_median(p,1e-7L,160);
        auto best=objective(p,p.front().point);
        for(auto x:p)best=std::min(best,objective(p,x.point));
        assert(near(objective(p,r.point),r.objective));
        assert(r.objective>=best-1e-10L && r.objective-best<=r.gap_upper_estimate+1e-8L);
        if(r.converged)assert(r.objective-best<1.001e-7L);
    }
    for(int z=0;z<90;++z){
        std::vector<WeightedPlanarPoint> p(5+rng()%9);
        for(auto& x:p)x={Point(static_cast<int>(rng()%51)-25,static_cast<int>(rng()%51)-25),
                         static_cast<int>(rng()%9)+1.L};
        const auto y_at=[&](long double x){
            long double lo=-25,hi=25;
            for(int i=0;i<72;++i){
                auto a=(2*lo+hi)/3,b=(lo+2*hi)/3;
                if(objective(p,{x,a})<objective(p,{x,b}))hi=b;else lo=a;
            }
            return objective(p,{x,(lo+hi)/2});
        };
        long double lo=-25,hi=25;
        for(int i=0;i<72;++i){
            auto a=(2*lo+hi)/3,b=(lo+2*hi)/3;
            if(y_at(a)<y_at(b))hi=b;else lo=a;
        }
        auto best=y_at((lo+hi)/2);
        auto r=geometric_median(p,1e-8L,512);
        assert(r.objective>=best-1e-8L && r.objective-best<=r.gap_upper_estimate+1e-8L);
    }
    // Weighted center at a sampled site, plus a zero budget proof of nonconvergence.
    auto r=geometric_median(std::vector<WeightedPlanarPoint>{{{0,0},9},{{5,0},1},{{0,3},2}},1e-7L,512);
    assert(std::abs(r.point)<1e-7L && near(r.objective,11,1e-8L));
    auto init=geometric_median(std::vector<WeightedPlanarPoint>{{{0,0},2},{{8,0},1}},1e-15L,0);
    assert(!init.converged && init.iterations==0);
}

static void parallelograms(std::mt19937& rng){
    for(int z=0;z<3300;++z){
        std::vector<IntPoint> p(rng()%18);
        for(auto& q:p)q={static_cast<int>(rng()%9)-4,static_cast<int>(rng()%9)-4};
        auto dedup=p;
        std::sort(dedup.begin(),dedup.end());
        dedup.erase(std::unique(dedup.begin(),dedup.end()),dedup.end());
        auto has_shape=[](IntPoint a,IntPoint b,IntPoint c,IntPoint d){
            return a.x+c.x==b.x+d.x&&a.y+c.y==b.y+d.y&&cross(a,b,d)!=0;
        };
        std::uint64_t ref=0;
        const auto n=dedup.size();
        for(std::size_t i=0;i<n;++i)for(std::size_t j=i+1;j<n;++j)
            for(std::size_t k=j+1;k<n;++k)for(std::size_t l=k+1;l<n;++l){
                auto a=dedup[i],b=dedup[j],c=dedup[k],d=dedup[l];
                ref+=has_shape(a,b,c,d)||has_shape(a,c,b,d)||has_shape(a,b,d,c);
            }
        assert(count_nondegenerate_parallelograms(p)==ref);
    }
    const std::vector<IntPoint> wide={{-1'000'000'000,-1'000'000'000},{-1'000'000'000,1'000'000'000},
      {1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000}};
    assert(count_nondegenerate_parallelograms(wide)==1);
}
static void overlaps(std::mt19937& rng){
    constexpr auto lo=std::numeric_limits<std::int64_t>::min(), hi=std::numeric_limits<std::int64_t>::max();
    for(int z=0;z<5400;++z){
        std::vector<OverlapRectangle> p(rng()%58);
        const auto coord=[&]()->std::int64_t{
            auto t=rng()%29;
            if(t==0)return lo;
            if(t==1)return hi;
            return static_cast<int>(t)/2-7;
        };
        for(auto& v:p){
            auto x=coord(),y=coord(),u=coord(),w=coord();
            v={std::min(x,u),std::max(x,u),std::min(y,w),std::max(y,w)};
        }
        std::uint64_t total=0;
        std::vector<std::uint64_t> deg(p.size());
        for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){
            auto a=p[i],b=p[j];
            if(std::max(a.xl,b.xl)<std::min(a.xr,b.xr)&&std::max(a.yl,b.yl)<std::min(a.yr,b.yr)){
                ++total;++deg[i];++deg[j];
            }
        }
        auto ref=rectangle_overlap_count(p);
        assert(ref.pairs==total&&ref.by_rectangle==deg);
    }
    std::vector<OverlapRectangle> many(140'000,{lo,hi,lo,hi});
    auto q=rectangle_overlap_count(many);
    assert(q.pairs==UINT64_C(140000)*139999/2 && q.by_rectangle.front()==139'999 &&
           q.by_rectangle.back()==139'999);
}

static void rook(std::mt19937& rng){
    for(int z=0;z<3700;++z){
        int h=1+rng()%9,w=1+rng()%9,sr=rng()%h,sc=rng()%w;
        std::vector<std::vector<bool>> free(h,std::vector<bool>(w));
        auto obstacle=rng()%6;
        for(int r=0;r<h;++r)for(int c=0;c<w;++c)free[r][c]=rng()%7>=obstacle;
        free[sr][sc]=true;
        RookGridShortestPaths d(free,sr,sc);
        std::vector<int> expect(h*w,-1),q{sr*w+sc};
        expect[q[0]]=0;
        for(std::size_t i=0;i<q.size();++i){
            int u=q[i],r=u/w,c=u%w;
            for(auto [dr,dc]:{std::pair{1,0},std::pair{-1,0},std::pair{0,1},std::pair{0,-1}}){
                for(int x=r+dr,y=c+dc;0<=x&&x<h&&0<=y&&y<w&&free[x][y];x+=dr,y+=dc){
                    auto v=x*w+y;
                    if(expect[v]<0){expect[v]=expect[u]+1;q.push_back(v);}
                }
            }
        }
        for(int r=0;r<h;++r)for(int c=0;c<w;++c){
            auto path=d.path(r,c);
            auto e=expect[r*w+c];
            assert(d.distance(r,c)==e);
            if(e<0){assert(path.empty());continue;}
            assert(path.size()==std::size_t(e+1));
            assert((path.front()==RookGridShortestPaths::Cell(sr,sc)));
            assert((path.back()==RookGridShortestPaths::Cell(r,c)));
            for(std::size_t i=1;i<path.size();++i){
                auto [x,y]=path[i-1];auto [u,v]=path[i];
                assert((x==u)!=(y==v));
                if(x==u)for(auto j=std::min(y,v);j<=std::max(y,v);++j)assert(free[x][j]);
                else for(auto j=std::min(x,u);j<=std::max(x,u);++j)assert(free[j][y]);
            }
        }
    }
    const std::vector<std::vector<bool>> free(650,std::vector<bool>(750,true));
    RookGridShortestPaths d(free,0,0);
    assert(d.distance(0,740)==1 && d.distance(630,0)==1 && d.distance(650-1,750-1)==2);
}
int main(){
    std::mt19937 rng(242641);
    polyline(rng);median(rng);parallelograms(rng);overlaps(rng);rook(rng);
}
