#include "../fast/geometry/RectangleIntersectionComponents.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using I = std::int64_t;
using Rect = eez::daily::IntersectionRectangle;
using Mode = eez::daily::RectangleIntersectionMode;
using Backend = eez::fast::RectangleComponentsBackend;
using eez::fast::rectangle_intersection_components;

static bool intersects(Rect a, Rect b, Mode mode) {
    const auto l=std::max(a.xl,b.xl), r=std::min(a.xr,b.xr);
    const auto d=std::max(a.yl,b.yl), u=std::min(a.yr,b.yr);
    return mode==Mode::closed ? l<=r && d<=u : l<r && d<u;
}

static std::vector<int> brute(const std::vector<Rect>& p, Mode mode) {
    std::vector<int> id(p.size(),-1), queue;
    for (int i=0; i<int(p.size()); ++i) if (id[i]<0) {
        id[i]=i; queue.assign(1,i);
        for (std::size_t k=0; k<queue.size(); ++k) {
            for (int v=0; v<int(p.size()); ++v) if (id[v]<0 && intersects(p[queue[k]],p[v],mode)) {
                id[v]=i; queue.push_back(v);
            }
        }
    }
    return id;
}

static void check(const std::vector<Rect>& p, Mode mode, Backend backend,
                  std::size_t budget, const std::vector<int>& expected) {
    auto got=rectangle_intersection_components(p,mode,backend,budget);
    assert(got.component_of==expected);
    assert(got.forest_edges.size()+got.component_count==p.size());
    std::vector<std::vector<int>> forest(p.size());
    for (auto [a,b]:got.forest_edges) {
        assert(0<=a && a<b && b<int(p.size()) && intersects(p[a],p[b],mode));
        forest[a].push_back(b);forest[b].push_back(a);
    }
    std::vector<int> labels(p.size(),-1);
    std::vector<std::pair<int,int>> stack;
    for (int i=0; i<int(p.size()); ++i) if(labels[i]<0) {
        labels[i]=i;stack.emplace_back(i,-1);
        while(!stack.empty()) {
            auto [u,parent]=stack.back();stack.pop_back();
            for(int v:forest[u]) if(v!=parent) {
                assert(labels[v]<0); labels[v]=i; stack.emplace_back(v,u);
            }
        }
    }
    assert(labels==expected);
}

int main() {
    constexpr I low=std::numeric_limits<I>::min(), high=std::numeric_limits<I>::max();
    for (const auto& p : std::vector<std::vector<Rect>>{
        {}, {{0,0,0,0}}, {{low,high,low,high}, {high,high,-2,10}, {low,1,high,high}},
        {{0,3,0,9},{2,5,0,9},{4,7,0,9},{6,8,4,5}},
        {{0,2,0,3},{2,4,3,5},{2,2,0,4}},
        {{0,1,0,1},{1,2,0,1},{2,3,0,1}}
    }) for (auto mode : {Mode::closed,Mode::positive_area}) {
        const auto want=brute(p,mode);
        for (auto b : {Backend::report_pairs,Backend::interval_tree,Backend::automatic})
            check(p,mode,b,1,want);
    }
    std::mt19937_64 rng(9990187251ULL);
    for (int trial=0; trial<4500; ++trial) {
        const int n=int(rng()%39);
        std::vector<Rect> p;
        auto pos=[&]()->I {
            if (trial%13==0 && rng()%3==0) return rng()%2 ? low : high;
            return I(rng()%37)-19;
        };
        for (int i=0; i<n; ++i) {
            auto x=pos(),X=pos(),y=pos(),Y=pos();
            p.push_back({std::min(x,X),std::max(x,X),std::min(y,Y),std::max(y,Y)});
        }
        for (auto mode:{Mode::closed,Mode::positive_area}) {
            const auto w=brute(p,mode);
            check(p,mode,Backend::report_pairs,1,w);
            check(p,mode,Backend::interval_tree,1,w);
            check(p,mode,Backend::automatic,std::size_t(1+rng()%11),w);
        }
    }
    {
        constexpr int groups=3, k=12000;
        std::vector<Rect> p;
        for(int g=0;g<groups;++g) {
            const I s=I(4*k)*g;
            for (int i=0;i<k;++i) p.push_back({s,s+2*k,2*i,2*i+1});
            for (int i=0;i<k;++i) p.push_back({s+2*i,s+2*i+1,0,2*k});
        }
        auto a=rectangle_intersection_components(p,Mode::positive_area,Backend::automatic,5);
        assert(a.backend==Backend::interval_tree && a.component_count==groups);
        assert(a.forest_edges.size()==p.size()-groups);
        for(int g=0;g<groups;++g) for(int i=0;i<2*k;++i)
            assert(a.component_of[2*k*g+i]==2*k*g);
        for(auto [u,v]:a.forest_edges)assert(intersects(p[u],p[v],Mode::positive_area));
    }
    bool invalid=false;
    try {
        const std::vector<Rect> p{{0,-1,0,0}};
        (void)rectangle_intersection_components(p,Mode::positive_area);
    } catch (const std::invalid_argument&) { invalid=true; }
    assert(invalid);
    std::cout << "27,036 independent component/witness verification runs + 72,000-rectangle dense stress\n";
}
