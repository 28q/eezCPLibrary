#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TogglePortalLineCrossing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TogglePortalLineCrossing.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct LineTogglePortal{std::uint32_t at,back;bool active;};
inline std::uint32_t toggle_portal_line_crossing(const std::vector<LineTogglePortal>&portals,std::uint32_t mod=998244353){
    using namespace transport_detail;check(mod>0);std::vector<std::uint32_t>place;std::vector<U>pref{0};U active=0;
    for(auto p:portals){check(p.back<p.at&&(place.empty()||place.back()<p.at));
        auto idx=static_cast<std::size_t>(std::lower_bound(place.begin(),place.end(),p.back)-place.begin());
        U delta=(U(p.at)-p.back+pref.back()+mod-pref[idx])%mod;pref.push_back((pref.back()+delta)%mod);place.push_back(p.at);if(p.active)active=(active+delta)%mod;}
    return static_cast<std::uint32_t>(((place.empty()?0:U(place.back()))+1+active)%mod);
}
} // namespace eez::daily
