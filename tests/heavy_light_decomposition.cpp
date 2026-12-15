#include "../daily/tree/HeavyLightDecomposition.hpp"

#include <algorithm>
#include <cassert>
#include <queue>
#include <random>

using H=eez::daily::HeavyLightDecomposition;
using E=std::vector<std::pair<int,int>>;
static std::vector<int> bfs(const std::vector<std::vector<int>>& g,int s) {
    std::vector<int> parent(g.size(),-2);
    std::queue<int> q;
    parent[s]=-1; q.push(s);
    while(!q.empty()) {
        int u=q.front();q.pop();
        for(int v:g[u]) if(parent[v]==-2) {parent[v]=u;q.push(v);}
    }
    return parent;
}
static bool desc(const std::vector<int>& parent,int v,int u) {
    for(;v>=0;v=parent[v]) if(v==u) return true;
    return false;
}
int main() {
    std::mt19937 rng(703031);
    for(int t=0;t<1150;++t) {
        int n=1+rng()%65,root=rng()%n;
        E edges;
        std::vector<std::vector<int>> g(n);
        for(int i=1;i<n;++i) {
            int u=rng()%i;
            edges.emplace_back(i,u);
            g[u].push_back(i);g[i].push_back(u);
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        H h(n,edges,root);
        auto canonical=bfs(g,root);
        for(int v=0;v<n;++v) {
            assert(h.vertex_at(h.position(v))==v && h.parent(v)==canonical[v]);
            auto [l,r]=h.subtree(v);
            for(int u=0;u<n;++u)
                assert((l<=h.position(u) && h.position(u)<r)==desc(canonical,u,v));
            int k=0;
            for(int u=v;u!=-1;u=canonical[u]) assert(h.ancestor(v,k++)==u);
            assert(h.depth(v)==k-1 && h.ancestor(v,k)==-1);
        }
        for(int q=0;q<75;++q) {
            int u=rng()%n,v=rng()%n;
            auto p=bfs(g,u);
            std::vector<int> path;
            for(int w=v;w!=-1;w=p[w]) path.push_back(w);
            std::reverse(path.begin(),path.end());
            int common=u;
            while(!desc(canonical,v,common)) common=canonical[common];
            assert(h.lca(u,v)==common);
            for(int k=0;k<int(path.size());++k) assert(h.kth_on_path(u,v,k)==path[k]);
            assert(h.kth_on_path(u,v,int(path.size()))==-1);
            for(bool edge:{false,true}) {
                std::vector<int> got,expect=path;
                if(edge)expect.erase(std::find(expect.begin(),expect.end(),common));
                h.for_each_path(u,v,[&](H::Segment s){
                    if(s.reversed) for(int i=s.r;i-- > s.l;) got.push_back(h.vertex_at(i));
                    else for(int i=s.l;i<s.r;++i) got.push_back(h.vertex_at(i));
                },edge);
                assert(got==expect);
            }
            auto reroot=bfs(g,v);
            std::vector<int> seen(n);
            int ranges=0;
            h.for_each_rerooted_subtree(u,v,[&](int l,int r){
                ++ranges;
                for(int i=l;i<r;++i) ++seen[h.vertex_at(i)];
            });
            assert(1<=ranges && ranges<=2);
            for(int i=0;i<n;++i) assert(seen[i]==desc(reroot,i,u));
        }
    }
    for(bool star:{false,true}) {
        const int n=200000;
        E edges;
        for(int i=1;i<n;++i) edges.emplace_back(i,star?0:i-1);
        H h(n,edges,n-1);
        assert(h.ancestor(0,h.depth(0))==n-1);
        assert(h.kth_on_path(n-1,0,star?1:n-1)==0);
        int count=0;
        h.for_each_path(n-1,0,[&](H::Segment s){count+=s.r-s.l;},true);
        assert(count==(star?1:n-1));
    }
    H empty(0,{});
    assert(empty.size()==0);
    {
        H one(1,{});
        bool invalid=false;
        try { one.ancestor(0,-1); } catch(const std::out_of_range&) {invalid=true;}
        assert(invalid);
        invalid=false;
        try { one.vertex_at(-1); } catch(const std::out_of_range&) {invalid=true;}
        assert(invalid);
        invalid=false;
        try { H bad(1,{},1); } catch(const std::invalid_argument&) {invalid=true;}
        assert(invalid);
    }
    for(const E& e:{E{{0,1},{0,1}},E{{0,1},{1,3}},E{{0,0},{1,2}}}) {
        bool invalid=false;
        try { H bad(3,e); } catch(const std::invalid_argument&) {invalid=true;}
        assert(invalid);
    }
}
