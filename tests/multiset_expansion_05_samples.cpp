#include "daily/algorithm/OneDrinkFruitFeast.hpp"
#include "daily/algorithm/DisjointPreferencePairCount.hpp"
#include "daily/algorithm/IncreasingMultibagSelections.hpp"
#include "daily/algorithm/TopPairSumReceipts.hpp"
#include "daily/algorithm/TwoRuleCardDuel.hpp"
#include "daily/algorithm/MarketClearingPrice.hpp"
#include <iostream>
#include <string_view>
int main(int argc,char**argv){
    using namespace eez::daily;if(argc!=2)return 1;
    std::string_view id=argv[1];std::uint32_t n;std::cin>>n;
    if(id=="feast"){std::uint32_t a,b;std::cin>>a>>b;std::cout<<one_drink_feast(n,a,b);}
    else if(id=="cowpatibility"){std::vector<std::array<std::uint32_t,5>> a(n);for(auto& row:a)for(auto&x:row)std::cin>>x;std::cout<<disjoint_five_preference_pairs(a);}
    else if(id=="cardgame"){std::vector<std::int32_t> a(n),b;std::vector<bool> used(2*n+1);for(auto&x:a){std::cin>>x;used[x]=true;}
        for(std::uint32_t i=1;i<=2*n;++i)if(!used[i])b.push_back(i);
        auto s=std::span<const std::int32_t>(a);std::cout<<high_low_card_duels(s.first(n/2),s.subspan(n/2),b).wins;
    }else if(id=="arc084_a"){std::vector<std::vector<std::int32_t>> b(3,std::vector<std::int32_t>(n));for(auto& row:b)for(auto&x:row)std::cin>>x;std::cout<<increasing_multibag_count(b,UINT64_MAX);}
    else if(id=="abc149_e"){std::uint64_t k;std::cin>>k;std::vector<std::uint32_t>a(n);for(auto&x:a)std::cin>>x;std::cout<<top_pair_sum_total(a,a,k).value();}
    else if(id=="abc312_c"){std::size_t m;std::cin>>m;std::vector<std::uint32_t> a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<smallest_clearing_price(a,b);}
    else return 1;
    std::cout<<'\n';
}
