#include "../daily/tree/DynamicTreeRadiusCount.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(832977);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<2200;++it) {
        const int n=1+r(44);
        std::vector<std::pair<int,int>> edges;
        std::vector<std::vector<int>> g(n);
        for(int i=1;i<n;++i) if(r(5)) {
            int p=r(i);
            edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);
        }
        std::vector<bool> active(n);
        DynamicTreeRadiusCount index(n,edges);
        assert(!index.kth_distance(0,0));
        for(int j=0;j<44;++j) {
            const int i=r(n);
            const bool on=r(2);
            assert(index.set_active(i,on)==(active[i]!=on));
            active[i]=on;
            assert(index.active(i)==on);
            for(int t=0;t<3;++t) {
                const int s=r(n);
                std::vector<int> dist(n,-1),q{s},available;dist[s]=0;
                for(std::size_t p=0;p<q.size();++p) {
                    const int u=q[p];
                    if(active[u]) available.push_back(dist[u]);
                    for(int v:g[u]) if(dist[v]<0) {dist[v]=dist[u]+1;q.push_back(v);}
                }
                std::sort(available.begin(),available.end());
                const int low=r(n+4)-2,high=r(n+4)-1;
                const auto k=static_cast<std::size_t>(r(n+1));
                const auto count=std::count_if(available.begin(),available.end(),[&](int d){return d<=high;});
                const auto band=std::count_if(available.begin(),available.end(),[&](int d){return low<=d && d<=high;});
                assert(index.count_within(s,high)==count);
                assert(index.count_between(s,low,high)==band);
                assert(index.kth_distance(s,k)==(k<available.size()?std::optional<int>{available[k]}:std::nullopt));
            }
        }
    }
    constexpr int n=125000;
    std::vector<std::pair<int,int>> line;
    for(int i=0;i+1<n;++i) line.emplace_back(i,i+1);
    DynamicTreeRadiusCount tree(n,line);
    for(int i=0;i<n;++i) tree.set_active(i);
    assert(tree.count_within(0,100)==101);
    assert(tree.count_between(n-1,99,100)==2);
    assert(tree.count_between(0,std::numeric_limits<int>::min(),std::numeric_limits<int>::max())==n);
    assert(tree.kth_distance(0,n-1)==n-1);
    tree.set_active(0,false);
    assert(tree.kth_distance(0,0)==1);
    assert(!tree.kth_distance(0,n-1));
}
