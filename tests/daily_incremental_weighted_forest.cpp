#include "../daily/tree/IncrementalWeightedForest.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    std::mt19937 rng(624889);
    for(int trial=0;trial<3700;++trial) {
        const int n=1+rng()%45;
        IncrementalWeightedForest f(n);
        std::vector<std::vector<std::pair<int,int>>> g(n);
        auto bfs=[&](int u) {
            std::vector<int> dist(n,-1),parent(n,-1),queue{u};
            dist[u]=0;parent[u]=u;
            for(std::size_t i=0;i<queue.size();++i)for(auto [v,w]:g[queue[i]])if(dist[v]<0) {
                dist[v]=dist[queue[i]]+w;parent[v]=queue[i];queue.push_back(v);
            }
            return std::pair{dist,parent};
        };
        for(int q=0;q<55;++q) {
            int u=rng()%n,v=rng()%n,w=rng()%20;
            bool can=bfs(u).first[v]<0;
            assert(f.link(u,v,w)==can);
            if(can){g[u].emplace_back(v,w);g[v].emplace_back(u,w);}
            const int s=rng()%n,t=rng()%n;
            auto [d,p]=bfs(s);
            assert(f.connected(s,t)==(d[t]>=0) && f.distance(s,t).value_or(-1)==d[t]);
            if(d[t]>=0) {
                std::vector<int> path{t};
                while(path.back()!=s)path.push_back(p[path.back()]);
                std::reverse(path.begin(),path.end());
                int k=rng()%path.size();
                assert(f.kth_on_path(s,t,k)==path[k] && !f.kth_on_path(s,t,path.size()));
            }else assert(!f.kth_on_path(s,t,0));
            const auto far=f.farthest(s);
            assert(d[far.vertex]==far.distance && far.distance==*std::max_element(d.begin(),d.end()));
            const auto dia=f.diameter(s);
            assert(d[dia.u]>=0 && bfs(dia.u).first[dia.v]==dia.distance);
            int best=0,c=0;
            for(int x=0;x<n;++x)if(d[x]>=0){
                ++c; const auto row=bfs(x).first;
                best=std::max(best,*std::max_element(row.begin(),row.end()));
            }
            assert(best==dia.distance && f.component_size(s)==c);
        }
    }
    constexpr int n=131072;
    IncrementalWeightedForest balanced(n);
    for(int len=1;len<n;len*=2)for(int l=0;l<n;l+=2*len)
        assert(balanced.link(l+len-1,l+len));
    assert(balanced.distance(0,n-1)==n-1 && balanced.diameter(0).distance==n-1);
    assert(balanced.kth_on_path(n-1,0,n/2)==n/2-1);
    const auto max=std::numeric_limits<std::int64_t>::max();
    IncrementalWeightedForest extreme(3);
    assert(extreme.link(0,1,max));
    try{(void)extreme.link(1,2,1);assert(false);}catch(const std::overflow_error&){}
    assert(!extreme.connected(0,2));
    assert(extreme.link(1,2,0) && extreme.diameter(2).distance==max);
}
