#include "../daily/tree/TreePathColorCounts.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    using V=std::vector<long long>;
    assert((tree_path_color_counts({}, {},2)==V{0,0}));
    std::mt19937 rng(369796);
    for (int trial=0;trial<6000;++trial) {
        const int n=rng()%39,k=1+rng()%17;
        std::vector<int> colors(n);
        std::vector<E> edges;
        std::vector<std::vector<int>> g(n);
        for (int p=0;p<n;++p) {
            colors[p]=rng()%k;
            if (p && rng()%4) {
                int v=rng()%p;
                edges.emplace_back(p,v); g[p].push_back(v); g[v].push_back(p);
            }
        }
        V expected(k);
        for (int s=0;s<n;++s) {
            std::vector<int> q{s}, mask(n,-1);
            mask[s]=1<<colors[s];
            for (std::size_t i=0;i<q.size();++i) for (int v:g[q[i]]) if (mask[v]<0) {
                mask[v]=mask[q[i]]|(1<<colors[v]); q.push_back(v);
            }
            for (int t=s+1;t<n;++t) if (mask[t]>=0)
                for (int c=0;c<k;++c) expected[c]+=mask[t]>>c&1;
        }
        assert(tree_path_color_counts(colors,edges,k,false)==expected);
        for (int c:colors) ++expected[c];
        assert(tree_path_color_counts(colors,edges,k,true)==expected);
    }
    assert((tree_path_color_counts(std::vector{0,1,0},std::vector<E>{ {0,1},{1,2} },3)==V{5,4,0}));
    assert((tree_path_color_counts(std::vector{0},{},1)==V{1}));
    assert((tree_path_color_counts(std::vector{0,1},std::vector<E>{ {0,1} },2)==V{2,2}));
    assert((tree_path_color_counts(std::vector{0,1,2,3,4},std::vector<E>{ {0,1},{1,2},{2,3},{2,4} },5)
           ==V{5,8,10,5,5}));
    assert((tree_path_color_counts(std::vector{1,6,1,4,3,0,6,4},
            std::vector<E>{ {2,0},{0,1},{1,6},{3,4},{4,5},{5,7},{6,7} },8)
           ==V{18,15,0,14,23,0,23,0}));
    constexpr int n=200000;
    std::vector<int> colors(n);
    std::vector<E> line;
    for (int v=0;v<n;++v) {
        colors[v]=v;
        if (v) line.emplace_back(v-1,v);
    }
    const auto a=tree_path_color_counts(colors,line,n);
    for(int v=0;v<n;++v) assert(a[v]==1LL*(v+1)*(n-v));
    std::fill(colors.begin(),colors.end(),0);
    assert(tree_path_color_counts(colors,line,1)[0]==1LL*n*(n+1)/2);
    try {
        (void)tree_path_color_counts(std::vector{0,1},std::vector<E>{ {0,1},{1,0} },2);
        assert(false);
    } catch (const std::invalid_argument&) {}
}
