#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestCommutePassengerCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestCommutePassengerCoverage.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>
#include <bit>

namespace eez::daily {
struct ShortestCommutePassengerCoverage {
    static int solve(int n,std::span<const std::pair<int,int>> edges,int s,std::span<const int> drivers,std::span<const int> riders){
        using namespace transport_detail;check(0<=s&&s<n&&riders.size()<=10);std::vector<std::vector<int>> g(n);
        for(auto [u,v]:edges){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}
        std::vector<int> q{s},d(n,-1),tag(n);d[s]=0;
        for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}
        check(size(q.size())==n);int k=0;for(int u:riders){check(0<=u&&u<n);if(u!=s)tag[u]|=1<<k++;}
        int lim=1<<k;std::vector<std::vector<char>> path(n,std::vector<char>(lim));path[s][0]=1;
        for(int u:q)for(int v:g[u])if(d[v]==d[u]+1)for(int mask=0;mask<lim;++mask)if(path[u][mask])path[v][mask|tag[v]]=1;
        std::vector<char> cover(lim);cover[0]=1;
        for(int u:drivers){check(0<=u&&u<n);auto next=cover;for(int a=0;a<lim;++a)if(cover[a])
                for(int b=0;b<lim;++b)if(path[u][b])next[a|b]=1;
            cover.swap(next);}
        int best=k;for(int a=0;a<lim;++a)if(cover[a])best=std::min(best,k-std::popcount(unsigned(a)));return best;
    }
};
} // namespace eez::daily
