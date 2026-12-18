#include "../daily/graph/BridgeAugmentation.hpp"
#include "../daily/graph/NegativeCycle.hpp"
#include "../daily/graph/StrongOrientation.hpp"
#include "../daily/tree/BinaryTreeReconstruction.hpp"
#include "../daily/tree/OfflineLCA.hpp"
#include "../daily/tree/TreePathIntersection.hpp"

#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <numeric>
#include <random>

using P=std::pair<int,int>;
using namespace eez::daily;

static bool reachable_all(int n,const std::vector<P>& edges,int s,bool undirected,int omit=-1) {
    std::vector<int> q{s};
    std::vector<bool> done(n);
    done[s]=true;
    for (std::size_t i=0;i<q.size();++i)
        for (int j=0;j<int(edges.size());++j) if (j!=omit) {
            auto [a,b]=edges[j];
            if (undirected && b==q[i]) std::swap(a,b);
            if (a==q[i] && !done[b]) { done[b]=true; q.push_back(b); }
        }
    return int(q.size())==n;
}

static int brute_lca(const std::vector<int>& parent,int a,int b) {
    std::vector<bool> seen(parent.size());
    for (;a!=-1;a=parent[a]) seen[a]=true;
    for (;b!=-1;b=parent[b]) if (seen[b]) return b;
    return -1;
}

static std::vector<int> path(const std::vector<int>& parent,int a,int b) {
    const int r=brute_lca(parent,a,b);
    if (r==-1) return {};
    std::vector<int> out{r},x;
    for (;a!=r;a=parent[a]) x.push_back(a);
    out.insert(out.begin(),x.begin(),x.end());
    x.clear();
    for (;b!=r;b=parent[b]) x.push_back(b);
    out.insert(out.end(),x.rbegin(),x.rend());
    return out;
}

int main() {
    std::mt19937 rng(51093);
    auto r=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<2200;++rep) {
        const int n=1+r(10);
        std::vector<P> es;
        for (int m=r(26);m--; ) es.emplace_back(r(n),r(n));
        const bool connected=reachable_all(n,es,0,true);
        bool bridgefree=connected;
        std::vector<bool> bridge(es.size());
        if (connected) for (int i=0;i<int(es.size());++i)
            if (!reachable_all(n,es,0,true,i)) bridge[i]=true,bridgefree=false;
        auto ori=strong_orientation(n,es);
        assert(bool(ori)==bridgefree);
        if (ori) {
            assert(ori->size()==es.size());
            for (int i=0;i<int(es.size());++i) {
                const auto [a,b]=es[i];
                assert(((*ori)[i]==P{a,b} || (*ori)[i]==P{b,a}));
            }
            for (int i=0;i<n;++i) assert(reachable_all(n,*ori,i,false));
        }
        if (!connected) {
            try { (void)augment_bridges(n,es); assert(false); }
            catch (const std::invalid_argument&) {}
            continue;
        }
        auto add=augment_bridges(n,es);
        std::vector<int> comp(n,-1);
        int count=0;
        for (int v=0;v<n;++v) if (comp[v]==-1) {
            std::vector<int> q{v}; comp[v]=count;
            for (std::size_t i=0;i<q.size();++i)
                for (int j=0;j<int(es.size());++j) if (!bridge[j]) {
                    auto [a,b]=es[j]; if (b==q[i]) std::swap(a,b);
                    if (a==q[i] && comp[b]==-1) { comp[b]=count; q.push_back(b); }
                }
            ++count;
        }
        std::vector<int> degree(count);
        for (int i=0;i<int(es.size());++i) if (bridge[i]) {
            ++degree[comp[es[i].first]]; ++degree[comp[es[i].second]];
        }
        std::size_t leaves=std::count(degree.begin(),degree.end(),1);
        assert(add.size()==(leaves+1)/2);
        es.insert(es.end(),add.begin(),add.end());
        for (int i=0;i<int(es.size());++i) assert(reachable_all(n,es,0,true,i));
    }
    for (int rep=0;rep<2000;++rep) {
        const int n=1+r(8);
        std::vector<BellmanFordEdge> es;
        std::vector<std::vector<long long>> dist(n,std::vector<long long>(n,1LL<<40));
        for (int i=0;i<n;++i) dist[i][i]=0;
        for (int m=r(36);m--; ) {
            const int a=r(n),b=r(n),w=r(31)-15;
            es.push_back({a,b,w});
            dist[a][b]=std::min(dist[a][b],static_cast<long long>(w));
        }
        for (int k=0;k<n;++k)
            for (int a=0;a<n;++a)
                for (int b=0;b<n;++b) dist[a][b]=std::min(dist[a][b],dist[a][k]+dist[k][b]);
        bool negative=false;
        for (int i=0;i<n;++i) negative|=dist[i][i]<0;
        auto cycle=find_negative_cycle(n,es);
        assert(bool(cycle)==negative);
        if (cycle) {
            assert(!cycle->edges.empty() && cycle->vertices.size()==cycle->edges.size()+1);
            assert(cycle->vertices.front()==cycle->vertices.back());
            long long weight=0;
            std::vector<bool> seen(n);
            for (std::size_t i=0;i<cycle->edges.size();++i) {
                const auto [a,b,w]=es.at(cycle->edges[i]);
                assert(a==cycle->vertices[i] && b==cycle->vertices[i+1]);
                assert(!seen[a]); seen[a]=true; weight+=w;
            }
            assert(weight<0);
        }
    }
    for (int rep=0;rep<1900;++rep) {
        const int n=1+r(55);
        std::vector<int> parent(n,-1), perm(n);
        std::iota(perm.begin(),perm.end(),0);
        std::shuffle(perm.begin(),perm.end(),rng);
        std::vector<TreePathLift<int,std::plus<int>>::Edge> es;
        for (int i=1;i<n;++i) if (r(7)) {
            const int u=perm[i],v=perm[r(i)];
            parent[u]=v; es.push_back({v,u,0,0});
        }
        const TreePathLift<int,std::plus<int>> tree(n,es,0,{});
        std::vector<P> qs;
        for (int i=0;i<40;++i) qs.emplace_back(r(n),r(n));
        const auto ans=offline_lca(parent,qs);
        for (int i=0;i<int(qs.size());++i) {
            const auto [a,b]=qs[i];
            const int c=r(n),d=r(n);
            auto x=path(parent,a,b),y=path(parent,c,d);
            std::vector<int> common;
            for (int v:x) if (std::find(y.begin(),y.end(),v)!=y.end()) common.push_back(v);
            const auto got=tree_path_intersection(tree,a,b,c,d);
            assert(bool(got)==!common.empty());
            if (got) assert((*got==P{common.front(),common.back()}));
            assert(ans[i]==brute_lca(parent,a,b));
        }
    }
    for (int rep=0;rep<1500;++rep) {
        const int n=1+r(100);
        std::vector<int> left(n,-1),right(n,-1),order,pre,post;
        std::vector<P> slots{{0,0},{0,1}};
        for (int i=1;i<n;++i) {
            const int pos=r(int(slots.size()));
            const auto [p,side]=slots[pos];
            slots[pos]=slots.back(); slots.pop_back();
            (side ? right : left)[p]=i;
            slots.emplace_back(i,0); slots.emplace_back(i,1);
        }
        auto traverse=[&](auto&& self,int v)->void {
            if (v==-1) return;
            pre.push_back(v); self(self,left[v]); order.push_back(v);
            self(self,right[v]); post.push_back(v);
        };
        traverse(traverse,0);
        for (auto kind:{BinaryTreeOrder::preorder,BinaryTreeOrder::postorder}) {
            auto result=reconstruct_binary_tree<int>(order,kind==BinaryTreeOrder::preorder ? pre : post,kind);
            assert(result && order[result->root]==0);
            for (int i=0;i<n;++i) {
                const int v=order[i];
                assert(left[v]==(result->left[i]<0 ? -1 : order[result->left[i]]));
                assert(right[v]==(result->right[i]<0 ? -1 : order[result->right[i]]));
            }
        }
    }
    const std::vector<int> bad_parent{1,0};
    try { (void)offline_lca(bad_parent,{}); assert(false); }
    catch (const std::invalid_argument&) {}
    const std::vector<int> inorder{0,1,2},bad_pre{1,2,0},same{1,1,2};
    assert(!reconstruct_binary_tree<int>(inorder,bad_pre));
    assert(!reconstruct_binary_tree<int>(same,same));
    assert(strong_orientation(0,{})->empty() && augment_bridges(0,{}).empty());
    assert(!find_negative_cycle(0,{}));
    const std::vector<BellmanFordEdge> low{{0,0,std::numeric_limits<long long>::min()}};
    assert(find_negative_cycle(1,low)->edges.size()==1);
    const int big=200000;
    std::vector<int> parent(big); std::iota(parent.begin(),parent.end(),-1);
    const std::vector<P> qs{{big-1,big/2},{big-1,big-1}};
    assert((offline_lca(parent,qs)==std::vector<int>{big/2,big-1}));
    std::vector<int> vertices(big); std::iota(vertices.begin(),vertices.end(),0);
    assert(reconstruct_binary_tree<int>(vertices,vertices)->right[big-2]==big-1);
    std::vector<P> chain;
    for (int i=1;i<big;++i) chain.emplace_back(i-1,i);
    assert((augment_bridges(big,chain)==std::vector<P>{{0,big-1}}));
    chain.emplace_back(0,big-1);
    assert(strong_orientation(big,chain)->size()==chain.size());
}
