#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BracketPathAttendancePurchases.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BracketPathAttendancePurchases.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>

namespace eez::daily {
struct BracketPathAttendancePurchases {
    using U=std::uint64_t;
    static U minimum(std::span<const int> miss,std::span<const std::uint32_t> price){
        using namespace transport_detail;(void)size(miss.size());std::size_t n=miss.size();check(n>0&&std::has_single_bit(n)&&price.size()==n-1);
        int h=static_cast<int>(std::bit_width(n)-1);for(int m:miss)check(m>=0);constexpr U inf=std::numeric_limits<U>::max();
        std::vector<std::vector<U>> dp(n*2,std::vector<U>(h+2,inf));
        for(std::size_t i=0;i<n;++i)for(int j=0;j<=std::min(miss[i],h);++j)dp[n+i][j]=0;
        for(std::size_t i=n;i-->1;){for(int j=0;j<=h;++j){auto both=[&](int k,U cost){U a=dp[2*i][k],b=dp[2*i+1][k];return a==inf||b==inf?inf:a+b+cost;};
                dp[i][j]=std::min(both(j,price[i-1]),both(j+1,0));}}
        return dp[1][0];
    }
};
} // namespace eez::daily
