#include "../daily/graph/OnlineIncrementalSCC.hpp"
#include <cassert>
#include <random>
#include <set>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    std::mt19937 rng(543182);
    assert(OnlineIncrementalSCC(0).component_order().empty());
    for(int trial=0;trial<4500;++trial) {
        const int n=1+rng()%31;
        OnlineIncrementalSCC a(n);
        std::vector<std::vector<int>> graph(n);
        std::vector<int> old(n);
        std::iota(old.begin(),old.end(),0);
        int old_count=n;
        for(int q=0;q<63;++q) {
            int u=rng()%n,v=rng()%n;
            if(trial%3==0 && q<47 && u>v)std::swap(u,v);
            graph[u].push_back(v);
            const int merged=a.insert(u,v);
            std::vector<std::vector<bool>> reach(n,std::vector<bool>(n));
            for(int r=0;r<n;++r) {
                std::vector<int> todo{r};reach[r][r]=true;
                for(std::size_t i=0;i<todo.size();++i)for(int w:graph[todo[i]])if(!reach[r][w]){
                    reach[r][w]=true;todo.push_back(w);
                }
            }
            std::set<int> all;
            for(int x=0;x<n;++x) {
                const int p=a.representative(x);
                assert(a.representative(p)==p);
                all.insert(p);
                int size=0;
                for(int y=0;y<n;++y) {
                    const bool together=reach[x][y]&&reach[y][x];
                    size+=together;
                    assert(a.same(x,y)==together);
                }
                assert(a.component_size(x)==size);
                auto group=a.members(x);
                assert(static_cast<int>(group.size())==size);
                for(int y:group)assert(reach[x][y]&&reach[y][x]);
            }
            const int count=all.size();
            assert(a.component_count()==count && merged==(count==old_count?0:old_count-count+1));
            old_count=count;
            std::set<E> expected;
            std::vector<int> rank(n,-1);
            const auto order=a.component_order();
            assert(order.size()==all.size());
            for(std::size_t j=0;j<order.size();++j)rank[order[j]]=j;
            for(int x=0;x<n;++x)for(int y:graph[x])if(!a.same(x,y)) {
                const E e{a.representative(x),a.representative(y)};
                expected.insert(e);assert(rank[e.first]>=0&&rank[e.first]<rank[e.second]);
            }
            const auto arcs=a.condensation_edges();
            assert(arcs.size()==expected.size() && std::set<E>(arcs.begin(),arcs.end())==expected);
        }
    }
    constexpr int n=160000;
    OnlineIncrementalSCC chain(n);
    for(int v=1;v<n;++v)if(v!=n/2)assert(chain.insert(v-1,v)==0);
    assert(chain.insert(n-1,0)==0);
    assert(chain.insert(n/2-1,n/2)==n);
    assert(chain.component_count()==1&&chain.component_size(0)==n&&chain.condensation_edges().empty());
}
