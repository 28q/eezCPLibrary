#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedChargerOperatingTime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerOperatingTime.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <optional>
#include <utility>

namespace eez::daily {
struct SharedChargerOperatingTime {
    using U=std::uint64_t;struct Device{std::uint32_t usage,reserve;};
    static std::optional<std::pair<U,U>> limit(std::span<const Device> devices,std::uint32_t power){
        using namespace transport_detail;(void)size(devices.size());std::vector<Device>a(devices.begin(),devices.end());U demand=0;
        for(auto [u,b]:a){check(u>0&&b>0);demand+=u;}if(demand<=power)return {};
        std::sort(a.begin(),a.end(),[](auto x,auto y){return U(x.reserve)*y.usage<U(y.reserve)*x.usage;});
        auto le=[](U x,U y,U z,U w){bool reverse=false;while(true){U a=x/y,b=z/w;if(a!=b)return reverse?a>b:a<b;
                U r=x%y,s=z%w;if(r==0||s==0)return r==s||(reverse?s==0:r==0);
                x=y;y=r;z=w;w=s;reverse=!reverse;}};
        U use=0,stock=0;for(auto[u,b]:a){if(use>power&&le(stock,use-power,b,u))break;use+=u;stock+=b;}
        U den=use-power,g=std::gcd(stock,den);return std::pair<U,U>{stock/g,den/g};
    }
};
} // namespace eez::daily
