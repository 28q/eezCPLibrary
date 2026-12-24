// Local input/output driver for https://atcoder.jp/contests/abc332/tasks/abc332_d
#include "../daily/algorithm/RowColumnSwapDistance.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    int h,w;
    if (!(std::cin>>h>>w) || h<2 || h>5 || w<2 || w>5) return 1;
    std::vector<std::vector<int>> p(h,std::vector<int>(w)), q=p;
    for(auto g:{&p,&q}) for(auto& row:*g) for(auto& x:row) if(!(std::cin>>x)) return 1;
    using D=eez::daily::RowColumnSwapDistance;
    const auto r=D::solve(p,q);
    if(r.state==D::State::unknown) return 2; // impossible at the official dimensions
    if(r.state==D::State::optimal) std::cout<<r.best->count<<'\n';
    else std::cout<<-1<<'\n';
}
