#include "../daily/geometry/BinaryGridRectangles.hpp"
#include "../daily/geometry/GridDistanceTransform.hpp"
#include "../daily/geometry/LatticePolygon.hpp"
#include "../daily/geometry/ManhattanNearest.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <random>
#include <stdexcept>
#include <tuple>
#include <vector>

using namespace eez::daily;
using I = std::int64_t;
using U = std::uint64_t;

static std::vector<IntPoint> box(I l, I b, I r, I t) {
    return {{l,b},{r,b},{r,t},{l,t}};
}

static void polygon_test(std::mt19937& rng) {
    for (int rep = 0; rep < 1700; ++rep) {
        I w = 8+rng()%14, h = 8+rng()%14;
        I notch_w = 1+rng()%(w-1), notch_h = 1+rng()%(h-1);
        std::vector<IntPoint> p = {{0,0},{w,0},{w,h-notch_h},{w-notch_w,h-notch_h},
                                   {w-notch_w,h},{0,h}};
        std::vector<std::vector<IntPoint>> holes;
        if (w-notch_w >= 4 && h-notch_h >= 4) holes.push_back(box(1,1,3,3));
        if (w-notch_w >= 7 && h-notch_h >= 4 && rng()%2) holes.push_back(box(4,1,6,3));
        if (rng()%2) std::reverse(p.begin(), p.end());
        for (auto& q : holes) if (rng()%2) std::reverse(q.begin(), q.end());
        auto q = lattice_polygon_counts(p,holes);
        U in = 0,border = 0;
        // Closed membership in the axis-aligned L region and its rectangular holes.
        for (I y = 0; y <= h; ++y) for (I x = 0; x <= w; ++x) {
            if (x > w-notch_w && y > h-notch_h) continue;
            bool inside_hole = false, on_hole = false;
            for (const auto& g : holes) {
                I lx=g[0].x, rx=g[2].x, by=g[0].y, ty=g[2].y;
                for (auto z : g) {
                    lx=std::min(lx,z.x);rx=std::max(rx,z.x);
                    by=std::min(by,z.y);ty=std::max(ty,z.y);
                }
                bool closed=lx<=x&&x<=rx&&by<=y&&y<=ty;
                bool open=lx<x&&x<rx&&by<y&&y<ty;
                inside_hole |= open;
                on_hole |= closed&&!open;
            }
            if (inside_hole) continue;
            bool on_outer = x==0 || x==w || y==0 || y==h ||
                            (x==w-notch_w&&y>=h-notch_h) ||
                            (y==h-notch_h&&x>=w-notch_w);
            if (on_outer || on_hole) ++border;
            else ++in;
        }
        assert(q.area_twice == U(2*(w*h-notch_w*notch_h))-8*holes.size());
        assert(q.interior==in && q.boundary==border);
    }
    const I lim = 1'000'000'000;
    auto r = lattice_polygon_counts(box(-lim,-lim,lim,lim));
    assert(r.area_twice==8'000'000'000'000'000'000ULL);
    assert(r.boundary==8'000'000'000ULL);
    assert(r.interior==3'999'999'996'000'000'001ULL);
    auto t = lattice_polygon_counts(std::vector<IntPoint>{{0,0},{1,0},{0,1}});
    assert(t.area_twice == 1 && t.boundary == 3 && t.interior == 0);
}

static void nearest_test(std::mt19937& rng) {
    for (int rep=0;rep<2400;++rep) {
        std::vector<IntPoint> sites(rng()%26), queries(rng()%31);
        auto xy = [&] {
            const int f = rng()%11;
            return f == 0 ? I(-1'000'000'000) : f == 1 ? I(1'000'000'000) : I(rng()%15)-7;
        };
        for (auto& p : sites) p = {xy(),xy()};
        for (auto& p : queries) p = {xy(),xy()};
        auto d = manhattan_nearest(sites,queries);
        for (std::size_t i=0;i<queries.size();++i) {
            if (sites.empty()) { assert(!d[i]); continue; }
            std::pair<I,std::size_t> expect{std::numeric_limits<I>::max(),0};
            for (std::size_t j=0;j<sites.size();++j) {
                I dis = std::llabs(queries[i].x-sites[j].x)+std::llabs(queries[i].y-sites[j].y);
                expect = std::min(expect,std::pair{dis,j});
            }
            assert(d[i] && d[i]->distance==expect.first && d[i]->id==expect.second);
        }
    }
    std::vector<IntPoint> line, shifted;
    for (I i=0;i<100'000;++i) {
        line.push_back({2*i,0});
        shifted.push_back({2*i+1,1});
    }
    auto ans=manhattan_nearest(line,shifted);
    for (std::size_t i=0;i<ans.size();++i)
        assert(ans[i] && ans[i]->id==i && ans[i]->distance==2);
}

static void grid_test(std::mt19937& rng) {
    for (int rep=0;rep<2500;++rep) {
        int n=rng()%8,m=rng()%8;
        std::vector<std::vector<bool>> v(n,std::vector<bool>(m));
        const auto density=rng()%9;
        for (auto& row:v) for (int j=0;j<m;++j) row[j]=(rng()%9<density);
        auto g=grid_euclidean_distance_transform(v);
        for (int i=0;i<n;++i) for (int j=0;j<m;++j) {
            const auto& r=g[i][j];
            std::tuple<I,I,I> best{std::numeric_limits<I>::max(),-1,-1};
            for (int x=0;x<n;++x) for (int y=0;y<m;++y) if(v[x][y])
                best=std::min(best,std::tuple<I,I,I>{(i-x)*(i-x)+(j-y)*(j-y),x,y});
            if (std::get<1>(best)<0) best={-1,-1,-1};
            assert((best==std::tuple{r.distance_squared,r.row,r.column}));
        }
        U cnt=0,area=0;
        for (int top=0;top<n;++top) for (int bot=top+1;bot<=n;++bot)
            for (int l=0;l<m;++l) for (int r=l+1;r<=m;++r) {
                bool yes=true;
                for (int i=top;i<bot;++i) for (int j=l;j<r;++j) yes &= v[i][j];
                if (yes) { ++cnt; area=std::max(area,U((bot-top)*(r-l))); }
            }
        const auto s=binary_grid_rectangles(v);
        assert(s.count==cnt && s.max_area==area);
        assert((s.bottom-s.top)*(s.right-s.left)==area);
        for (auto i=s.top;i<s.bottom;++i) for (auto j=s.left;j<s.right;++j) assert(v[i][j]);
    }
    const int n=800,m=1100;
    std::vector<std::vector<bool>> v(n,std::vector<bool>(m,true));
    auto a=binary_grid_rectangles(v);
    assert(a.count==U(n)*(n+1)/2*(U(m)*(m+1)/2) && a.max_area==U(n*m));
    v.assign(n,std::vector<bool>(m));v[0][0]=true;v[n-1][m-1]=true;
    auto d=grid_euclidean_distance_transform(v);
    for (int i=0;i<n;++i) for (int j=0;j<m;++j) {
        I p = i*i+j*j, q=(n-1-i)*(n-1-i)+(m-1-j)*(m-1-j);
        assert(d[i][j].distance_squared==std::min(p,q));
        assert(d[i][j].row==(p<=q?0:n-1));
    }
    const std::vector<std::vector<bool>> bad={{false},{}};
    try { (void)binary_grid_rectangles(bad); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)grid_euclidean_distance_transform(bad); assert(false); }
    catch (const std::invalid_argument&) {}
}

int main() {
    std::mt19937 rng(8724516);
    polygon_test(rng);
    nearest_test(rng);
    grid_test(rng);
}
