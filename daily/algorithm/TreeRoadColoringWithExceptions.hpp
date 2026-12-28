#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeRoadColoringWithExceptions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeRoadColoringWithExceptions.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct TreeRoadColoringWithExceptions {
    struct Plan{int palette;std::vector<int> color;};
    static Plan minimum(const std::vector<int>& p,int k) {
        using namespace transport_detail;Tree t(p);check(k>=0&&k<=t.n);std::vector<int>degree(t.n),freq(t.n),color(t.n,-1);
        if(t.n==1)return {0,std::move(color)};
        for(int v=0;v<t.n;++v){degree[v]=size(t.child[v].size())+(p[v]>=0);++freq[degree[v]];}
        int above=t.n-freq[0],c=1;for(;c<t.n;++c){above-=freq[c];if(above<=k)break;}
        for(int v:t.order){int j=0;for(int u:t.child[v]){if(degree[v]<=c&&j==color[v])j=(j+1)%c;color[u]=j;j=(j+1)%c;}}
        return {c,std::move(color)};
    }
};
} // namespace eez::daily
