#include "../daily/tree/ForestListEdgeColoring.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace eez::daily;
using Color=std::int64_t;

static void verify(int n,const std::vector<std::pair<int,int>>& edges,
                   const std::vector<std::vector<Color>>& allowed,const std::vector<Color>& actual) {
    assert(actual.size()==edges.size());
    std::vector<std::set<Color>> used(n);
    for(std::size_t e=0;e<edges.size();++e) {
        const auto [u,v]=edges[e];
        const auto c=actual[e];
        assert(std::find(allowed[e].begin(),allowed[e].end(),c)!=allowed[e].end());
        assert(used[u].insert(c).second && used[v].insert(c).second);
    }
}
int main() {
    std::mt19937 gen(358972);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<4600;++it) {
        const int n=r(12);
        std::vector<std::pair<int,int>> edges;
        for(int i=1;i<n;++i) if(r(4)) {
            int p=r(i);
            if(r(2)) edges.emplace_back(i,p);else edges.emplace_back(p,i);
        }
        std::shuffle(edges.begin(),edges.end(),gen);
        std::vector<std::vector<Color>> allowed(edges.size());
        for(auto& list:allowed)
            for(int i=(it%3 == 0?1:0)+r(5);i>0;--i) list.push_back(r(6)-3);
        std::vector<std::set<Color>> used(n);
        const auto brute=[&](auto self,std::size_t e)->bool {
            if(e==edges.size()) return true;
            const auto [u,v]=edges[e];
            for(Color c:allowed[e]) if(!used[u].contains(c) && !used[v].contains(c)) {
                used[u].insert(c);used[v].insert(c);
                if(self(self,e+1)) return true;
                used[u].erase(c);used[v].erase(c);
            }
            return false;
        };
        const auto x=color_forest_edges_from_lists(n,edges,allowed);
        assert(bool(x)==brute(brute,0));
        if(x) verify(n,edges,allowed,*x);
    }
    // Freeing the parent color may require a chain of several alternating exchanges.
    const std::vector<std::pair<int,int>> alternating{ {0,1}, {1,2}, {1,3}, {1,4} };
    const std::vector<std::vector<Color>> choice{ {0}, {0,1}, {1,2}, {2,3} };
    const auto x=color_forest_edges_from_lists(5,alternating,choice);
    assert((x==std::vector<Color>{0,1,2,3}));
    const auto low=std::numeric_limits<Color>::min(),high=std::numeric_limits<Color>::max();
    constexpr int n=100000;
    std::vector<std::pair<int,int>> path;
    std::vector<std::vector<Color>> two(n-1,{low,high});
    for(int u=0;u+1<n;++u) path.emplace_back(u,u+1);
    const auto p=color_forest_edges_from_lists(n,path,two);
    assert(p);
    verify(n,path,two,*p);
    const std::vector<std::pair<int,int>> loop{{0,0}};
    const std::vector<std::vector<Color>> singleton{{0}};
    try {(void)color_forest_edges_from_lists(1,loop,singleton);assert(false);}
    catch(const std::invalid_argument&) {}
}
