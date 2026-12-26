#include "daily/algorithm/ForbiddenMenuPairs.hpp"
#include <iostream>
#include <string_view>
int main(int argc,char**argv){
    using namespace eez::daily;
    if(argc!=2 || std::string_view(argv[1])!="abc331_e")return 1;
    std::size_t n,m,b;std::cin>>n>>m>>b;std::vector<std::uint32_t> left(n),right(m);
    for(auto& x:left)std::cin>>x;
    for(auto& x:right)std::cin>>x;
    std::vector<std::pair<std::size_t,std::size_t>> blocked(b);
    for(auto& [i,j]:blocked){std::cin>>i>>j;--i;--j;}
    std::cout<<best_allowed_menu_pair(left,right,blocked).value().total<<'\n';
}
