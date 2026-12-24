#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRadiusCollectionWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRadiusCollectionWalk.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
// Start anywhere, collect marked vertices within radius of ANY visited vertex, and return.
inline std::vector<int> tree_radius_collection_walk(std::span<const int> parent,
        std::span<const int> marked,int radius) {
    using namespace transport_detail;Tree t(parent);
    check(marked.size()==parent.size() && radius>=0);bits(marked);
    if(std::find(marked.begin(),marked.end(),1)==marked.end()) return {t.root};
    std::vector<std::vector<int>> adj=t.child;
    std::vector<int> degree(t.n);std::vector<char> live(t.n,1);
    std::queue<int> q;
    for(int v=0;v<t.n;++v){if(v!=t.root)adj[v].push_back(parent[v]);
        degree[v]=static_cast<int>(adj[v].size()); if(degree[v]<=1 && !marked[v])q.push(v);}
    while(!q.empty()){
        int v=q.front();q.pop();live[v]=0;
        for(int u:adj[v])if(live[u] && --degree[u]==1 && !marked[u])q.push(u);
    }
    for(int v=0;v<t.n;++v)if(live[v] && degree[v]<=1)q.push(v);
    int here=q.front();
    while(radius-->0 && !q.empty()){
        for(auto k=q.size();k--;) {
            int v=q.front();q.pop();here=v;live[v]=0;
            for(int u:adj[v])if(live[u] && --degree[u]==1)q.push(u);
        }
    }
    auto it=std::find(live.begin(),live.end(),1);
    if(it==live.end())return {here};
    const int root=static_cast<int>(it-live.begin());
    struct Frame {int v,p;std::size_t i;};std::vector<Frame> st{{root,-1,0}};
    std::vector<int> walk{root};
    while(!st.empty()){
        auto& f=st.back(); if(f.i==adj[f.v].size()){
            st.pop_back();if(!st.empty())walk.push_back(st.back().v);continue;
        }
        int u=adj[f.v][f.i++];if(live[u] && u!=f.p){walk.push_back(u);st.push_back({u,f.v,0});}
    }
    return walk;
}
}
