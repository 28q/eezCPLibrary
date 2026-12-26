#include "daily/algorithm/GuaranteedTopElection.hpp"
#include "daily/algorithm/LabelSelfFrequency.hpp"
#include "daily/algorithm/ManhattanCakeSelection.hpp"
#include "daily/algorithm/TradeForPrefixVolumes.hpp"
#include <iostream>
#include <string_view>
int main(int argc,char**argv){
    using namespace eez::daily;
    if(argc!=2)return 1;
    std::string_view task(argv[1]);std::size_t n;std::cin>>n;
    if(task=="abc100_d"){std::size_t k;std::cin>>k;std::vector<std::array<std::int64_t,3>> a(n);
        for(auto& v:a)std::cin>>v[0]>>v[1]>>v[2];
        std::cout<<maximum_three_attribute_norm(a,k).value()<<'\n';
    }else if(task=="abc373_e"){std::size_t seats;std::uint64_t votes;std::cin>>seats>>votes;std::vector<std::uint64_t> a(n);
        for(auto& x:a){std::cin>>x;votes-=x;}
        for(auto x:guaranteed_election_votes(a,seats,votes)){if(x)std::cout<<*x;else std::cout<<-1;std::cout<<' ';}
        std::cout<<'\n';
    }else if(task=="arc087_a" || task=="abc271_c"){std::vector<std::uint32_t> a(n);for(auto& x:a)std::cin>>x;
        if(task=="arc087_a")std::cout<<minimum_self_frequency_deletions(a)<<'\n';
        else std::cout<<longest_tradable_book_prefix(a)<<'\n';
    }else return 1;
}
