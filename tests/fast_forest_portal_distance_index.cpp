#include "../fast/graph/ForestPortalDistanceIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

using namespace eez::fast;

namespace {

using Dist=ForestPortalDistanceIndex::Distance;
using Result=ForestPortalDistanceIndex::Result;
constexpr Dist infinite=Dist{1}<<120;
constexpr auto max_weight=std::numeric_limits<std::uint64_t>::max();

std::vector<Result> brute(int n,const std::vector<ForestPortalEdge>& edges,
                          const std::vector<int>& disabled) {
    std::vector<bool> blocked(n);
    for (int v:disabled) blocked[v]=true;
    std::vector<Dist> d(static_cast<std::size_t>(n)*n,infinite);
    const auto at=[&](int u,int v)->Dist& {return d[static_cast<std::size_t>(u)*n+v];};
    for (int u=0;u<n;++u) if (!blocked[u]) at(u,u)=0;
    for (auto [u,v,w]:edges) if (!blocked[u]&&!blocked[v])
        at(u,v)=at(v,u)=std::min(at(u,v),Dist(w));
    for (int t=0;t<n;++t) for (int u=0;u<n;++u) for (int v=0;v<n;++v)
        at(u,v)=std::min(at(u,v),at(u,t)+at(t,v));
    std::vector<Result> out;
    for (auto x:d) out.push_back(x==infinite?std::nullopt:Result{x});
    return out;
}

template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}

std::size_t check(int n,const std::vector<ForestPortalEdge>& edges,
                  const std::vector<int>& portals,const std::vector<std::vector<int>>& masks) {
    const ForestPortalDistanceIndex x(n,edges,portals);
    assert(x.size()==n&&x.portal_count()==portals.size());
    const auto no_mask=brute(n,edges,{});
    std::vector<ForestPortalQuery> all;
    for (int u=0;u<n;++u) for (int v=0;v<n;++v) {
        assert(x.distance(u,v)==no_mask[static_cast<std::size_t>(u)*n+v]);
        all.push_back({u,v});
    }
    assert(x.distances_avoiding(all,{})==no_mask);
    for (const auto& disabled:masks) assert(x.distances_avoiding(all,disabled)==brute(n,edges,disabled));
    return all.size()*(masks.size()+2);
}

void boundaries() {
    const ForestPortalDistanceIndex empty(0,{},{},{0});
    assert(empty.size()==0&&empty.portal_count()==0);
    assert(empty.distances_avoiding({},{}).empty());
    throws<std::out_of_range>([&]{(void)empty.distance(0,0);});
    const std::vector<ForestPortalEdge> edges{
        {0,1,max_weight},{1,2,max_weight},{2,3,42},{2,2,0}
    };
    const std::vector<int> portals{2};
    const ForestPortalDistanceIndex wide(5,edges,portals);
    const Dist d=2*Dist(max_weight)+42;
    assert(wide.distance(0,3)==d&&d>max_weight);
    assert(wide.distance(0,1)==max_weight);
    assert(!wide.distance(0,4)&&wide.distance(4,4)==0);
    const ForestPortalQuery queries[]{ {0,3},{0,1},{2,2},{1,2},{4,4},{0,0} };
    const int blocked[]{2,2};
    assert((wide.distances_avoiding(queries,blocked)==
        std::vector<Result>{std::nullopt,Result{max_weight},std::nullopt,std::nullopt,Result{0},Result{0}}));
    const ForestPortalQuery bad_q[]{ {0,5} };
    const int bad_portal[]{5},ordinary_vertex[]{1};
    const ForestPortalEdge bad_edge[]{ {0,5,7} };
    throws<std::out_of_range>([&]{(void)wide.distance(-1,0);});
    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(bad_q,blocked);});
    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(bad_q,{});});
    throws<std::out_of_range>([&]{(void)wide.distances_avoiding(queries,bad_portal);});
    throws<std::invalid_argument>([&]{(void)wide.distances_avoiding(queries,ordinary_vertex);});
    throws<std::out_of_range>([&]{const ForestPortalDistanceIndex x(5,bad_edge,portals);});
    throws<std::out_of_range>([&]{const ForestPortalDistanceIndex x(5,edges,bad_portal);});
    throws<std::invalid_argument>([&]{const ForestPortalDistanceIndex x(5,edges,blocked);});
    throws<std::invalid_argument>([]{const ForestPortalDistanceIndex x(-1,{},{});});
    throws<std::length_error>([]{const ForestPortalDistanceIndex x(std::numeric_limits<int>::max(),{},{});});
    throws<std::length_error>([&]{const ForestPortalDistanceIndex x(5,edges,portals,{10});});
    const ForestPortalDistanceIndex exact_size(5,edges,portals,{11});
    assert(exact_size.distance(0,3)==d);

    // Parallel portal edges/attachment edges and disconnected forest components.
    const std::vector<ForestPortalEdge> mult{
        {0,1,50},{2,3,5},{0,4,6},{1,4,100},{1,4,1},{3,5,1},
        {4,5,15},{5,4,3},{5,4,21},{4,4,100}
    };
    const ForestPortalDistanceIndex a(7,mult,std::vector<int>{4,5});
    assert(a.distance(0,3)==10&&a.distance(1,3)==5&&a.distance(4,5)==3);
    assert(!a.distance(6,0));
    (void)check(7,mult,{4,5},{{4},{5},{4,5},{5,4,5}});
    const ForestPortalEdge cyclic[]{ {0,1,1},{1,2,2},{2,0,3} },
                           duplicate[]{ {0,1,1},{1,0,7} };
    throws<std::invalid_argument>([&]{const ForestPortalDistanceIndex x(3,cyclic,{});});
    throws<std::invalid_argument>([&]{const ForestPortalDistanceIndex x(2,duplicate,{});});
    const int all_p[]{0,1,2};
    const ForestPortalDistanceIndex all(3,cyclic,all_p);
    assert(all.distance(0,2)==3);
    (void)check(3,{std::begin(cyclic),std::end(cyclic)},{0,1,2},{{0,1},{1,2},{0,1,2}});
}

std::size_t wide_path() {
    constexpr int n=121000;
    // Portal-to-portal unit edges span a long chain of enormous weights.
    const std::vector<int> portals{0,30000,60000,90000,120000};
    std::vector<ForestPortalEdge> e;
    for (int u=1;u<n;++u) e.push_back({u-1,u,max_weight});
    for (std::size_t i=1;i<portals.size();++i) e.push_back({portals[i-1],portals[i],1});
    const ForestPortalDistanceIndex g(n,e,portals);
    assert(g.distance(0,120000)==4);
    assert(g.distance(0,n-1)==Dist(4)+Dist(n-1-120000)*max_weight);
    assert(g.distance(1,2)==max_weight);
    const ForestPortalQuery q[]{{0,120000},{120001,120999},{120001,30001},{1,2},{1,60001},{5,5}};
    const auto a=g.distances_avoiding(q,portals);
    assert(!a[0]&&a[1]==Dist(998)*max_weight&&!a[2]&&a[3]==max_weight&&!a[4]&&a[5]==0);
    const int block[]{60000};
    assert(!g.distances_avoiding(q,block)[0]); // The removed hub is the only vertex crossing the split.
    std::mt19937_64 rng(222110);
    std::size_t count=0;
    for (int i=0;i<5500;++i) {
        int u=static_cast<int>(rng()%n),v=static_cast<int>(rng()%n);
        if (u>v) std::swap(u,v);
        auto best=Dist(v-u)*max_weight;
        for (std::size_t j=0;j<portals.size();++j) for (std::size_t k=0;k<portals.size();++k) {
            const auto legs=std::abs(u-portals[j])+std::abs(v-portals[k]);
            const auto transfers=j>k?j-k:k-j;
            best=std::min(best,Dist(legs)*max_weight+transfers);
        }
        assert(g.distance(u,v)==best);
        ++count;
    }
    return count;
}

} // namespace

int main() {
    boundaries();
    std::size_t checks=wide_path();
    std::mt19937_64 rng(222122);
    for (int rep=0;rep<2500;++rep) {
        const int n=1+static_cast<int>(rng()%15);
        std::vector<int> tree,portal;
        for (int i=0;i<n;++i) (rng()%4==0?portal:tree).push_back(i);
        if (rep%15==0) {portal.insert(portal.end(),tree.begin(),tree.end());tree.clear();}
        if (rep%12==0) {tree.insert(tree.end(),portal.begin(),portal.end());portal.clear();}
        std::shuffle(portal.begin(),portal.end(),rng);
        std::vector<bool> is_portal(n);
        for (int v:portal) is_portal[v]=true;
        std::vector<ForestPortalEdge> e;
        auto weight=[&]() -> std::uint64_t {
            switch (rng()%5) {
            case 0: return 0;
            case 1: return max_weight;
            case 2: return rng();
            default:return rng()%10;
            }
        };
        for (std::size_t i=1;i<tree.size();++i)
            if (rng()%4) e.push_back({tree[i],tree[rng()%i],weight()});
        for (int u=0;u<n;++u) {
            if (rng()%3==0) e.push_back({u,u,weight()});
            for (int v=u+1;v<n;++v) if ((is_portal[u]||is_portal[v])&&rng()%3) {
                e.push_back({u,v,weight()});
                if (rng()%8==0) e.push_back({v,u,weight()});
            }
        }
        std::vector<std::vector<int>> masks{portal};
        for (int z=0;z<4;++z) {
            std::vector<int> mask;
            for (int p:portal) if (rng()%2) mask.push_back(p);
            if (z==1&&!mask.empty()) mask.push_back(mask.back());
            masks.push_back(std::move(mask));
        }
        checks+=check(n,e,portal,masks);
    }
    std::cout<<checks<<" exact near-tree distances with and without portal exclusions\n";
}
