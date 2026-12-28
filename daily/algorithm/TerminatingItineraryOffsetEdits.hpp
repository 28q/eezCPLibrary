#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerminatingItineraryOffsetEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TerminatingItineraryOffsetEdits.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct TerminatingItineraryOffsetEdits {
    static std::uint64_t count(const std::vector<std::int32_t>& offset) {
        using namespace transport_detail;int n=size(offset.size());if(!n)return 0;std::vector<int>to(n,n);
        std::vector<std::vector<int>>rev(std::size_t(n)+1);
        for(int v=0;v<n;++v){auto u=std::int64_t(v)+offset[v];if(u>=0&&u<n)to[v]=static_cast<int>(u);rev[to[v]].push_back(v);}
        std::vector<int>q{n};std::vector<U>sub(std::size_t(n)+1);
        for(std::size_t k=0;k<q.size();++k)for(int v:rev[q[k]])q.push_back(v);
        for(std::size_t k=q.size();k-- >1;){int v=q[k];++sub[v];sub[to[v]]+=sub[v];}
        std::vector<char>visited(n);int v=0;U total=0,steps=0;
        while(v<n&&!visited[v]){visited[v]=1;++steps;total+=U(n)+1+sub[n]-sub[v];v=to[v];}
        if(v==n)total+=(U(n)-steps)*(2*U(n)+1);
        return total;
    }
};
} // namespace eez::daily
