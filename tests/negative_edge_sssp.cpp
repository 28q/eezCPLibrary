#include "../fast/graph/NegativeEdgeSSSP.hpp"
#include <bit>
#include <cassert>
#include <random>

using namespace eez::fast::negative_sssp;

int brute_cover(int n,const std::vector<Edge>& edges) {
    int best = n;
    for (unsigned tails = 0; tails < (1u << n); ++tails) {
        unsigned heads = 0;
        for (auto [u,v,w] : edges) if (w < 0 && !(tails & (1u << u))) heads |= 1u << v;
        best = std::min(best,std::popcount(tails)+std::popcount(heads));
    }
    return best;
}

void check(int n,const std::vector<Edge>& edges,int start) {
    constexpr Weight inf = Weight(1)<<110;
    std::vector<std::vector<Weight>> d(n,std::vector<Weight>(n,inf));
    for (int i=0;i<n;++i) d[i][i]=0;
    for (auto [u,v,w] : edges) d[u][v]=std::min(d[u][v],Weight(w));
    for (int k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j)
        if (d[i][k]!=inf && d[k][j]!=inf)
            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);

    const int k=brute_cover(n,edges);
    const auto got=solve(n,edges,start,k);
    assert(got.cover_size==k && got.source==start);
    for (int v=0;v<n;++v) {
        bool bad=false;
        for (int j=0;j<n;++j) if (d[start][j]!=inf && d[j][j]<0 && d[j][v]!=inf) bad=true;
        if (bad) {
            assert(got.state[v]==State::minus_infinity && !got.path(v));
        } else if(d[start][v]==inf) {
            assert(got.state[v]==State::unreachable && !got.path(v));
        } else {
            assert(got.state[v]==State::finite && got.distance[v]==d[start][v]);
            const auto witness=got.path(v);
            assert(witness && witness->size() < std::size_t(n));
            std::vector<bool> visited(n);
            int u=start;
            visited[u]=true;
            Weight sum=0;
            for(int id:*witness) {
                assert(0<=id && id < static_cast<int>(edges.size()) && edges[id].from==u);
                u=edges[id].to;
                assert(!visited[u]);
                visited[u]=true;
                sum+=edges[id].weight;
            }
            assert(sum==d[start][v] && u==v);
            if(v==start) assert(witness->empty());
        }
    }
    if(k) {
        try { solve(n,edges,start,k-1); assert(false); }
        catch (const std::length_error&) {}
    }
}

int main() {
    constexpr long long mx=std::numeric_limits<long long>::max();
    constexpr long long mn=std::numeric_limits<long long>::min();
    check(1,{},0);
    check(1,{{0,0,-1}},0);
    check(2,{{0,1,-4},{1,0,4}},0);
    check(2,{{0,1,-4},{1,0,5},{1,1,0}},0);
    check(4,{{0,1,mx},{1,2,mx},{2,3,mn}},0);
    check(6,{{0,1,7},{0,1,2},{1,2,0},{2,1,0},{2,3,-9},{4,4,-1},{4,5,0}},0);
    check(6,{{0,1,0},{1,2,0},{2,1,-1},{2,3,mx},{0,4,8},{4,4,0},{3,5,-2}},0);
    check(4,{{0,2,-3},{1,2,-1},{1,3,-2},{0,3,1}},0);

    std::mt19937 rng(70619);
    for(int i=0;i<2200;++i){
        const int n=1+rng()%8;
        std::vector<Edge> e;
        for(int j=rng()%(n*n+4);j>0;--j) {
            long long w=int(rng()%23)-11;
            if(i%13==0)w=rng()%2?mn:mx;
            if(i%5==0)w=std::max(0LL,w);
            e.push_back({int(rng()%n),int(rng()%n),w});
        }
        check(n,e,rng()%n);
    }

    // Reverse insertion order allows each preliminary BF scan to traverse
    // only one edge. The finite and no-negative-edge versions both fall back.
    constexpr int n=12000;
    std::vector<Edge> chain;
    for(int i=n-1;i>0;--i)chain.push_back({i-1,i,1});
    auto d=solve(n,chain,0,0);
    assert(d.cover_size==0 && d.distance.back()==n-1 && d.path(n-1)->size()==n-1);
    chain[123].weight=mn;
    d=solve(n,chain,0,1);
    assert(d.cover_size==1 && d.state.back()==State::finite);
    assert(d.distance.back()==Weight(mn)+n-2 && d.path(n-1)->size()==n-1);

    // A negative cycle reached only after many ordered scans, followed by a
    // nonnegative propagation tail. A disconnected negative cycle stays absent.
    constexpr int m=130;
    std::vector<Edge> cycle{{60,59,-2},{129,129,-1}};
    for(int i=m-2;i>0;--i)cycle.push_back({i-1,i,1});
    const auto bad=solve(m,cycle,0,2);
    for(int i=0;i<59;++i) assert(bad.state[i]==State::finite && bad.distance[i]==i);
    for(int i=59;i<=128;++i) assert(bad.state[i]==State::minus_infinity && !bad.path(i));
    assert(bad.state[129]==State::unreachable && !bad.path(129));

    try { solve(-1,{},0); assert(false); } catch(const std::invalid_argument&) {}
    try { solve(1,{},0,-1); assert(false); } catch(const std::invalid_argument&) {}
    try { solve(0,{},0); assert(false); } catch(const std::out_of_range&) {}
    try { solve(2,{{0,2,4}},0); assert(false); } catch(const std::out_of_range&) {}
    try { d.path(n); assert(false); } catch(const std::out_of_range&) {}
}
