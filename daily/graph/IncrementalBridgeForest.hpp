#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalBridgeForest.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBridgeForest.hpp.html

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Bridges under edge insertions in an undirected multigraph.
class IncrementalBridgeForest {
    // Separate DSUs: ordinary connectivity never depends on forest orientation.
    std::vector<int> cc,ecc,anchor,parent,parent_edge,retired,path_a,path_b;
    std::vector<std::uint64_t> seen;
    std::vector<bool> bridge;
    std::uint64_t epoch=0;
    int active=0;

    static std::size_t checked_size(int n) {
        if(n<0) throw std::invalid_argument("negative bridge forest size");
        return std::size_t(n);
    }
    void check(int u) const {
        if(u<0 || u>=int(cc.size())) throw std::out_of_range("invalid vertex");
    }
    static int find(std::vector<int>& rep,int u) {
        int root=u;
        while(rep[root]>=0) root=rep[root];
        while(u!=root) {
            int p=rep[u];
            rep[u]=root;
            u=p;
        }
        return root;
    }
    static int unite(std::vector<int>& rep,int a,int b) {
        if(a==b) return a;
        if(rep[a]>rep[b]) std::swap(a,b);
        rep[a]+=rep[b];
        rep[b]=a;
        return a;
    }
    int block(int v) {
        return v==-1 ? -1 : anchor[find(ecc,v)];
    }
    // Reverse both vertex and edge links on the path up the smaller forest.
    void reroot(int v) {
        int child=-1,child_edge=-1;
        while(v!=-1) {
            const int above=block(parent[v]),edge=parent_edge[v];
            parent[v]=child;
            parent_edge[v]=child_edge;
            child=v;
            child_edge=edge;
            v=above;
        }
    }
    void contract(int a,int b) {
        ++epoch; // at most INT_MAX successful edge insertions
        path_a.clear(); path_b.clear();
        int lca=-1;
        auto step=[&](int& v,std::vector<int>& path) {
            if(v==-1) return false;
            v=block(v);
            path.push_back(v);
            if(seen[v]==epoch) {lca=v;return true;}
            seen[v]=epoch;
            v=parent[v];
            return false;
        };
        while(!step(a,path_a) && !step(b,path_b)) {}
        int root=find(ecc,lca);
        auto erase_path=[&](const std::vector<int>& path) {
            for(int v:path) {
                if(v==lca) break;
                int id=parent_edge[v];
                assert(id>=0 && bridge[id]);
                bridge[id]=false;
                --active;
                retired.push_back(id);
                root=unite(ecc,root,find(ecc,v));
            }
        };
        erase_path(path_a);
        erase_path(path_b);
        // The DSU root is chosen by size; the physical forest node stays LCA.
        anchor[root]=lca;
    }

public:
    explicit IncrementalBridgeForest(int n)
        : cc(checked_size(n),-1),ecc(cc.size(),-1),anchor(cc.size()),
          parent(cc.size(),-1),parent_edge(cc.size(),-1),seen(cc.size()) {
        std::iota(anchor.begin(),anchor.end(),0);
    }
    int connected_component(int v) { check(v); return find(cc,v); }
    int two_edge_component(int v) { check(v); return block(v); }
    bool connected(int u,int v) { return connected_component(u)==connected_component(v); }
    bool two_edge_connected(int u,int v) { return two_edge_component(u)==two_edge_component(v); }
    int bridge_count() const { return active; }
    bool is_bridge(int id) const { return bridge.at(id); }

    // Retired IDs from the latest successful add_edge, in unspecified order.
    std::span<const int> last_retired() const { return retired; }

    int add_edge(int u,int v) {
        check(u); check(v);
        if(bridge.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many bridge forest edges");
        const int id=int(bridge.size());
        bridge.push_back(false);
        retired.clear();
        int a=block(u),b=block(v);
        if(a==b) return id;
        int ca=find(cc,a),cb=find(cc,b);
        if(ca==cb) contract(a,b);
        else {
            if(cc[ca]<cc[cb]) { std::swap(a,b); std::swap(ca,cb); }
            reroot(a);
            parent[a]=b;
            parent_edge[a]=id;
            unite(cc,ca,cb);
            bridge[id]=true;
            ++active;
        }
        return id;
    }
};

} // namespace eez::daily
