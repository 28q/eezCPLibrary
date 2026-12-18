#include "../daily/tree/AdditiveTreeReconstruction.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

static std::vector<U> distances(const std::vector<std::vector<std::pair<int,U>>>& graph,int from) {
    std::vector<U> d(graph.size());
    std::vector<bool> seen(graph.size());
    std::vector<int> queue{from};seen[from]=true;
    for(std::size_t i=0;i<queue.size();++i) for(auto [v,w]:graph[queue[i]]) if(!seen[v]) {
        seen[v]=true;d[v]=d[queue[i]]+w;queue.push_back(v);
    }
    assert(queue.size()==graph.size());
    return d;
}
static void verify(const std::vector<std::vector<I>>& target,const AdditiveTree& tree) {
    const auto n=target.size();
    assert(tree.vertex_count>=static_cast<int>(n));
    assert(tree.edges.size()==static_cast<std::size_t>(tree.vertex_count?tree.vertex_count-1:0));
    std::vector<std::vector<std::pair<int,U>>> g(tree.vertex_count);
    for(auto [a,b,w]:tree.edges) {g.at(a).emplace_back(b,w);g.at(b).emplace_back(a,w);}
    for(std::size_t i=0;i<n;++i) {
        const auto d=distances(g,static_cast<int>(i));
        for(std::size_t j=0;j<n;++j) assert(d[j]==2*U(target[i][j]));
    }
}
std::vector<std::vector<I>> matrix(std::size_t n) { return std::vector<std::vector<I>>(n,std::vector<I>(n)); }

int main() {
    std::mt19937 rng(973158);
    auto r=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<4300;++it) {
        const int n=1+r(10);
        auto target=matrix(n);
        for(int i=0;i<n;++i) for(int j=0;j<i;++j) target[i][j]=target[j][i]=r(14);
        bool four=true;
        for(int a=0;a<n && four;++a) for(int b=0;b<n && four;++b)
            for(int c=0;c<n && four;++c) for(int d=0;d<n && four;++d) {
                std::array<I,3> x{target[a][b]+target[c][d],target[a][c]+target[b][d],target[a][d]+target[b][c]};
                std::sort(x.begin(),x.end());
                four=x[1]==x[2];
            }
        const auto got=reconstruct_additive_tree(target);
        assert(bool(got)==four);
        if(got) verify(target,*got);
    }
    for(int it=0;it<3600;++it) {
        const int n=1+r(23);
        std::vector<std::vector<std::pair<int,U>>> g(n);
        for(int v=1;v<n;++v) {
            const int p=r(v);const U w=r(15);
            g[p].emplace_back(v,w);g[v].emplace_back(p,w);
        }
        const auto zero=distances(g,0);
        std::vector<int> selected;
        for(int u=0;u<n;++u) if(!(zero[u]&1U) && r(4)) selected.push_back(u);
        std::shuffle(selected.begin(),selected.end(),rng);
        auto target=matrix(selected.size());
        for(std::size_t i=0;i<selected.size();++i) {
            const auto d=distances(g,selected[i]);
            for(std::size_t j=0;j<selected.size();++j) {
                assert(!(d[selected[j]]&1U));target[i][j]=static_cast<I>(d[selected[j]]/2);
            }
        }
        const auto got=reconstruct_additive_tree(target);
        assert(got);
        verify(target,*got);
    }
    const std::vector<std::vector<I>> unit{ {0,1,1}, {1,0,1}, {1,1,0} };
    const auto star=reconstruct_additive_tree(unit);
    assert(star && star->vertex_count==4);
    for(auto e:star->edges) assert(e.twice_length==1);
    constexpr I high=std::numeric_limits<I>::max();
    const std::vector<std::vector<I>> large{ {0,high,high}, {high,0,high}, {high,high,0} };
    const auto x=reconstruct_additive_tree(large);
    assert(x);verify(large,*x);
    const std::vector<std::vector<I>> bad{ {0,high,high,1}, {high,0,1,high}, {high,1,0,1}, {1,high,1,0} };
    assert(!reconstruct_additive_tree(bad));
    constexpr int n=1350;
    auto line=matrix(n);
    for(int i=0;i<n;++i) for(int j=0;j<i;++j) line[i][j]=line[j][i]=i-j;
    assert(reconstruct_additive_tree(line)->vertex_count==n);
}
