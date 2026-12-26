#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoNewBarnLinks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNewBarnLinks.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
inline std::uint64_t two_new_barn_links(int n,std::span<const std::pair<int,int>>roads,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);UnionFind uf(n);for(auto [u,v]:roads){check(u>=0&&u<n&&v>=0&&v<n);uf.merge(u,v);}
    std::vector<int> id(n);for(int i=0;i<n;++i)id[i]=uf.leader(i);
    auto costs=[&](int root){std::vector<U>result(n,std::numeric_limits<U>::max());int last=-1;
        for(int i=0;i<n;++i){if(id[i]==root)last=i;if(last>=0){U d=U(i-last);result[id[i]]=std::min(result[id[i]],d*d);}}
        last=-1;for(int i=n-1;i>=0;--i){if(id[i]==root)last=i;if(last>=0){U d=U(last-i);result[id[i]]=std::min(result[id[i]],d*d);}}
        return result;};
    auto a=costs(id[s]),b=costs(id[t]);U ans=std::numeric_limits<U>::max();for(int i=0;i<n;++i)if(id[i]==i)ans=std::min(ans,a[i]+b[i]);return ans;
}
} // namespace eez::daily
