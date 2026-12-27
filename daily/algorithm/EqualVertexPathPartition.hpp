#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualVertexPathPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualVertexPathPartition.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <array>

namespace eez::daily {
struct EqualVertexPathPartition {
    using Paths=std::vector<std::vector<int>>;
    static std::optional<Paths> partition(std::span<const int> p,int k){
        transport_detail::Tree t(p);transport_detail::check(k>0);if(t.n%k)return {};
        std::vector<int>s(t.n,1),degree(t.n);std::vector<std::array<int,2>> g(t.n);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int u=*it,v=p[u];if(v<0)continue;s[v]+=s[u];
            if(s[u]%k){if(degree[u]>=2||degree[v]>=2)return {};g[u][degree[u]++]=v;g[v][degree[v]++]=u;}}
        Paths ans;std::vector<bool> seen(t.n);for(int i=0;i<t.n;++i)if(!seen[i]&&degree[i]<2){std::vector<int> path;int last=-1,u=i;
            while(u>=0){seen[u]=true;path.push_back(u);int next=-1;for(int j=0;j<degree[u];++j)if(g[u][j]!=last)next=g[u][j];last=u;u=next;}
            if(int(path.size())!=k)return {};
            ans.push_back(std::move(path));}
        return ans;
    }
};
} // namespace eez::daily
