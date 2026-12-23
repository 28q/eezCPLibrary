#include "../daily/algorithm/LeftNeighborCopyPlan.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    using Clock=std::chrono::steady_clock;
    std::cout<<"n count_ms plan_ms writes sweeps\n";
    for (std::size_t n:{10000,50000,200000,1000000}) {
        std::vector<int> p(n),q(n);
        std::iota(p.begin(),p.end(),0);
        for(std::size_t i=n/2;i<n;++i)q[i]=int(i-n/2+1);
        std::array<double,7> dc{},dp{};
        std::uint64_t writes=0;std::size_t sweeps=0;
        for(std::size_t j=0;j<dc.size();++j){
            auto t=Clock::now();
            const auto c=eez::daily::left_neighbor_copy_count(p,q);
            auto u=Clock::now();
            const auto w=eez::daily::left_neighbor_copy_plan(p,q);
            auto v=Clock::now();
            if(!c || !w || *c!=w->count || *c!=std::uint64_t(n/2)*(n/2)-1)return 1;
            dc[j]=std::chrono::duration<double,std::milli>(u-t).count();
            dp[j]=std::chrono::duration<double,std::milli>(v-u).count();
            writes=*c;sweeps=w->sweeps.size();
        }
        std::sort(dc.begin(),dc.end());std::sort(dp.begin(),dp.end());
        std::cout<<n<<" "<<dc[3]<<" "<<dp[3]<<" "<<writes<<" "<<sweeps<<"\n";
    }
}
