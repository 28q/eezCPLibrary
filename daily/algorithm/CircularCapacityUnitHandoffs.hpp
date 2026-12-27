#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularCapacityUnitHandoffs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCapacityUnitHandoffs.hpp.html
#include "detail/TransportTree.hpp"
#include <string_view>

namespace eez::daily {
struct CircularCapacityUnitHandoffs {
    using U=std::uint64_t;
    static U remaining(std::span<const std::uint32_t> cap,std::string_view dir,U minutes){
        using namespace transport_detail;int n=size(cap.size());check(dir.size()==cap.size());U total=0;std::size_t start=0;
        for(int i=0;i<n;++i){check(cap[i]>0&&(dir[i]=='L'||dir[i]=='R'));total+=cap[i];if(i&&dir[i]!=dir[i-1])start=std::size_t(i);}
        if(!start)return total;
        for(std::size_t t=0;t<cap.size();){std::size_t first=(start+t)%cap.size(),end=first;char d=dir[first];U sum=0;
            do{end=(start+t)%cap.size();sum+=cap[end];++t;}while(t<cap.size()&&dir[(start+t)%cap.size()]==d);
            U branch=sum-cap[d=='R'?end:first];total-=std::min(minutes,branch);}
        return total;
    }
};
} // namespace eez::daily
