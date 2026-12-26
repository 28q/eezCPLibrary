#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MixedSlowdownCheckpoints.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MixedSlowdownCheckpoints.hpp.html
#include "detail/TransportTree.hpp"
#include "../math/Rational64.hpp"

namespace eez::daily {
template<class Scalar=Rational64>
inline Scalar mixed_slowdown_time(std::uint32_t finish,std::span<const std::uint32_t>ts,std::span<const std::uint32_t>ds){
    using namespace transport_detail;size(ts.size());size(ds.size());std::vector<std::uint32_t>a(ts.begin(),ts.end()),b(ds.begin(),ds.end());
    std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::size_t i=0,j=0;U pace=1;Scalar time(0),pos(0);
    for(;;){std::uint32_t target=j<b.size()?std::min(finish,b[j]):finish;Scalar land=time+(Scalar(target)-pos)*Scalar(pace);
        if(i<a.size()&&Scalar(a[i])<land){Scalar next(a[i]);pos=pos+(next-time)/Scalar(pace);time=next;}
        else{time=land;pos=Scalar(target);if(target==finish)return time;}
        while(i<a.size()&&Scalar(a[i])==time){++i;++pace;}while(j<b.size()&&Scalar(b[j])==pos){++j;++pace;}
    }
}
} // namespace eez::daily
