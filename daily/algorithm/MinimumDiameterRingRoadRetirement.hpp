#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumDiameterRingRoadRetirement.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"

namespace eez::daily {
struct MinimumDiameterRingRoadRetirement {
    struct Road{int u,v;std::uint32_t length;};struct Plan{int road;std::uint64_t diameter;};
    static Plan best(int n,const std::vector<Road>& e) {
        using namespace transport_detail;check(n>=1&&size(e.size())==n);UnionFind f(n);std::vector<std::vector<int>>adj(n);
        for(int i=0;i<n;++i){auto [u,v,w]=e[i];(void)w;check(u>=0&&u<n&&v>=0&&v<n);f.merge(u,v);adj[u].push_back(i);adj[v].push_back(i);}check(f.component_count()==1);
        auto other=[&](int i,int v){return e[i].u==v?e[i].v:e[i].u;};std::vector<std::size_t>deg(n);std::vector<int>q;
        for(int i=0;i<n;++i){deg[i]=adj[i].size();if(deg[i]==1)q.push_back(i);}
        std::vector<bool>gone(n);std::vector<U>h(n);U internal=0;
        for(std::size_t i=0;i<q.size();++i){int v=q[i];for(int id:adj[v])if(!gone[id]){
            gone[id]=true;int u=other(id,v);U x=h[v]+e[id].length;internal=std::max(internal,x+h[u]);h[u]=std::max(h[u],x);--deg[v];if(--deg[u]==1)q.push_back(u);}}
        int start=0;while(!deg[start])++start;int v=start,last=-1;std::vector<int>ring,edge;
        do {ring.push_back(v);int next=-1;for(int id:adj[v])if(!gone[id]&&id!=last){next=id;break;}check(next>=0);
            edge.push_back(next);last=next;v=other(next,v);}while(v!=start);
        struct S{U len,left,right,wide;};auto join=[](S a,U w,S b){return S{a.len+w+b.len,std::max(a.left,a.len+w+b.left),std::max(b.right,b.len+w+a.right),std::max({a.wide,b.wide,a.right+w+b.left})};};
        int k=size(ring.size());std::vector<S>pre(k),suf(k);for(int i=0;i<k;++i)pre[i]=suf[i]=S{0,h[ring[i]],h[ring[i]],0};
        for(int i=1;i<k;++i)pre[i]=join(pre[i-1],e[edge[i-1]].length,pre[i]);
        for(int i=k-1;i>0;--i)suf[i-1]=join(suf[i-1],e[edge[i-1]].length,suf[i]);
        Plan best{edge.back(),std::max(internal,pre.back().wide)};
        for(int i=0;i+1<k;++i){U diameter=std::max(internal,join(suf[i+1],e[edge.back()].length,pre[i]).wide);
            if(diameter<best.diameter)best={edge[i],diameter};}
        return best;
    }
};
} // namespace eez::daily
