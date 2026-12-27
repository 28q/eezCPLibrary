#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InheritedSwingReach.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InheritedSwingReach.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <utility>

namespace eez::daily {
struct InheritedSwingReach {
    using U=std::uint64_t;using Support=std::pair<U,U>;
    static bool reaches(std::span<const Support> a,U goal){
        using transport_detail::check;check(!a.empty()&&a[0].second>=a[0].first);
        U prev=0;for(auto[x,l]:a){check(x>prev&&l>0&&x<goal);prev=x;}
        std::deque<Support> q;for(std::size_t i=0;i<a.size();++i){auto[x,l]=a[i];U reach=x;
            if(i){while(!q.empty()&&x-q.front().first>q.front().second)q.pop_front();if(q.empty())return false;
                reach=std::min(l,x-q.front().first);}
            if(goal-x<=reach)return true;
            q.emplace_back(x,reach);
        }
        return false;
    }
};
} // namespace eez::daily
