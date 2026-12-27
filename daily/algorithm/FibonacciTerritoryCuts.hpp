#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciTerritoryCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciTerritoryCuts.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <array>
#include <utility>

namespace eez::daily {
struct FibonacciTerritoryCuts {
    static std::optional<std::vector<int>> solve(std::span<const int> p){
        using namespace transport_detail;Tree t(p);std::vector<long long> fib{1,2};
        while(fib.back()<t.n)fib.push_back(fib.back()+fib[fib.size()-2]);
        auto it=std::find(fib.begin(),fib.end(),t.n);if(it==fib.end())return {};
        std::vector<std::vector<std::pair<int,int>>> g(t.n);
        for(int u=0;u<t.n;++u)if(p[u]>=0){g[u].emplace_back(p[u],u);g[p[u]].emplace_back(u,u);}
        std::vector<char> cut(t.n);std::vector<int> par(t.n),incoming(t.n),sub(t.n),ans;
        std::vector<std::pair<int,int>> work{{0,static_cast<int>(it-fib.begin())}};
        while(!work.empty()){auto [s,k]=work.back();work.pop_back();if(k==0)continue;
            std::vector<int> q{s};par[s]=-1;for(std::size_t i=0;i<q.size();++i){int u=q[i];sub[u]=1;
                for(auto [v,id]:g[u])if(v!=par[u]&&!cut[id]){par[v]=u;incoming[v]=id;q.push_back(v);}
            }
            int x=-1;long long a=fib[k-1],b=fib[k]-a;
            for(auto j=q.rbegin();j!=q.rend();++j){int u=*j;if(par[u]>=0){sub[par[u]]+=sub[u];if(sub[u]==a||sub[u]==b)x=u;}}
            if(x<0)return {};
            int id=incoming[x];cut[id]=1;ans.push_back(id);
            int l=k-1,r=std::max(0,k-2);if(sub[x]!=a)std::swap(l,r);
            work.emplace_back(x,l);work.emplace_back(par[x],r);
        }
        return ans;
    }
};
} // namespace eez::daily
