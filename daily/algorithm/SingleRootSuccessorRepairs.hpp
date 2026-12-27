#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRootSuccessorRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRootSuccessorRepairs.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct SingleRootSuccessorRepairs {
    struct Plan{int root;std::vector<int> next,changed;};
    static Plan repair(std::span<const int> next){
        using namespace transport_detail;int n=size(next.size());check(n>0);Plan a{-1,{next.begin(),next.end()},{}};for(int v:next)check(0<=v&&v<n);
        std::vector<int> owner(n,-1),rep;for(int i=0;i<n;++i)if(owner[i]<0){int v=i;while(owner[v]<0){owner[v]=i;v=next[v];}
            if(owner[v]==i){rep.push_back(v);if(next[v]==v&&a.root<0)a.root=v;}}
        if(a.root<0)a.root=rep.front();
        for(int v:rep)if(a.next[v]!=a.root){a.next[v]=a.root;a.changed.push_back(v);}
        return a;
    }
};
} // namespace eez::daily
