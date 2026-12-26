#include "daily/algorithm/SignedProductSelection.hpp"
#include <iostream>
#include <string_view>
int main(int argc,char** argv){
    if(argc!=2 || std::string_view(argv[1])!="abc173_e")return 1;
    std::size_t n,k;std::cin>>n>>k;std::vector<std::int32_t> xs(n);for(auto& x:xs)std::cin>>x;
    constexpr std::int64_t mod=1000000007;std::int64_t p=1;
    for(auto j:eez::daily::max_product_indices(xs,k))p=(p*xs[j])%mod;
    std::cout<<(p+mod)%mod<<'\n';
}
