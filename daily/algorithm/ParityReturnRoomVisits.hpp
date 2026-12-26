#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityReturnRoomVisits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityReturnRoomVisits.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<std::uint32_t> parity_room_first_days(std::span<const int>next,std::uint32_t mod){
    using namespace transport_detail;int n=size(next.size());check(mod>0);std::vector<std::uint32_t>d(n);
    for(int i=0;i<n;++i){check(next[i]>=0&&next[i]<=i);if(i+1<n)d[i+1]=(2*U(d[i])+2+mod-d[next[i]])%mod;}return d;
}
} // namespace eez::daily
