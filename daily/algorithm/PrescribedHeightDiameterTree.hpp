#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedHeightDiameterTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedHeightDiameterTree.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct PrescribedHeightDiameterTree {
    static std::optional<std::vector<int>> build(int n,int d,int h) {
        transport_detail::check(n>0&&h>=0&&d>=0);
        if(n==1){if(d==0&&h==0)return std::vector<int>{-1};return std::nullopt;}
        if(!h||h>d||d>=n||d-h>h||(d==1&&n>2))return std::nullopt;
        std::vector<int> p(n,d>h?0:1);p[0]=-1;
        for(int i=1;i<=h;++i)p[i]=i-1;
        for(int i=h+1;i<=d;++i)p[i]=(i==h+1?0:i-1);
        return p;
    }
};
} // namespace eez::daily
