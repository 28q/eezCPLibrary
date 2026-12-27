#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ImplicitHeapTreeDistanceShell.hpp.html
#include "detail/TransportTree.hpp"
#include <algorithm>

namespace eez::daily {
inline std::uint64_t implicit_heap_tree_distance_shell(std::uint64_t n,std::uint64_t x,std::uint64_t k){
    using namespace transport_detail;check(x>0 && x<=n);U ans=0,child=0;
    auto desc=[&](U v,U d)->U{if(d>=64 || v>(n>>d))return 0;
        return std::min<U>(U{1}<<d,n-(v<<d)+1);
    };
    for(U up=0,v=x;v!=0 && up<=k;++up,child=v,v>>=1){U d=k-up;
        ans+=desc(v,d)-(child && d?desc(child,d-1):0);
    }return ans;
}
} // namespace eez::daily
