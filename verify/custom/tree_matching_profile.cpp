#include <algorithm>
#include <iostream>
#include <string>
#include "../../daily/tree/TreeMatchingProfile.hpp"
std::string decimal(__int128_t x){
    bool negative=x<0;
    if(negative)x=-x;
    std::string out;
    do{out+=char('0'+x%10);x/=10;}while(x);
    if(negative)out+='-';
    std::reverse(out.begin(),out.end());
    return out;
}
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,m,min;
    while(std::cin>>n>>m>>min){
        if(m<0)return 1;
        using namespace eez::daily;
        std::vector<TreeMatchingEdge> edges(m);
        for(auto& e:edges)if(!(std::cin>>e.u>>e.v>>e.weight))return 1;
        auto out=tree_matching_profile(n,edges,min?TreeMatchingObjective::minimum:TreeMatchingObjective::maximum);
        for(std::size_t i=0;i<out.size();++i)std::cout<<decimal(out[i])<<(i+1==out.size()?'\n':' ');
    }
}
