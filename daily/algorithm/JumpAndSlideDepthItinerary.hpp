#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JumpAndSlideDepthItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/JumpAndSlideDepthItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <set>
#include <optional>

namespace eez::daily {
struct JumpAndSlideDepthItinerary {
    static std::optional<std::vector<int>> shortest(const std::vector<int>& up,const std::vector<int>& slip) {
        using namespace transport_detail;check(up.size()==slip.size()&&!up.empty());int n=size(up.size())-1;
        std::set<int> unseen;for(int i=0;i<=n;++i){check(0<=up[i]&&up[i]<=i&&0<=slip[i]&&slip[i]<=n-i);unseen.insert(i);}check(slip[0]==0);
        std::vector<int> from(n+1,-1),landing(n+1),q{n};from[n]=n;
        for(std::size_t i=0;i<q.size()&&from[0]<0;++i){int v=q[i];auto it=unseen.lower_bound(v-up[v]);
            while(it!=unseen.end()&&*it<=v){int j=*it;it=unseen.erase(it);int u=j+slip[j];if(from[u]<0){from[u]=v;landing[u]=j;q.push_back(u);}}}
        if(from[0]<0)return std::nullopt;
        std::vector<int> path;for(int v=0;v!=n;v=from[v])path.push_back(landing[v]);
        std::reverse(path.begin(),path.end());return path;
    }
};
} // namespace eez::daily
