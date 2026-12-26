#include "daily/algorithm/GuestHeightPairing.hpp"
#include "daily/algorithm/CededBerryBaskets.hpp"
#include "daily/algorithm/UniformPlateDepletion.hpp"
#include <iomanip>
#include <iostream>
#include <string_view>
int main(int argc,char**argv){
    using namespace eez::daily;if(argc!=2)return 1;
    std::string_view task=argv[1];std::size_t n;std::cin>>n;
    if(task=="abc181_e"){std::size_t m;std::cin>>m;std::vector<std::int32_t> x(n),g(m);
        for(auto& v:x)std::cin>>v;
        for(auto& v:g)std::cin>>v;
        std::cout<<best_guest_height_pair(x,g).value().first<<'\n';
    }else if(task=="berries"){std::uint32_t k;std::cin>>k;std::vector<std::uint32_t> t(n);for(auto& x:t)std::cin>>x;
        std::cout<<after_ceding_largest_baskets(t,k)<<'\n';
    }else if(task=="dp_j"){std::vector<std::uint8_t> plates;for(std::size_t i=0;i<n;++i){unsigned x;std::cin>>x;plates.push_back(x);}
        std::cout<<std::setprecision(17)<<expected_plate_draws(plates)<<'\n';
    }else return 1;
}
