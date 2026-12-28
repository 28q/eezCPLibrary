#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformSubtreeClearanceRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformSubtreeClearanceRounds.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct UniformSubtreeClearanceRounds {
    static long double expected(const std::vector<int>& p){transport_detail::Tree t(p);long double a=0,c=0;
        for(int d:t.depth){long double y=1/(1.L+d)-c,z=a+y;c=(z-a)-y;a=z;}return a;}
};
} // namespace eez::daily
