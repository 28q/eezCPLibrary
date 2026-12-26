#include "daily/algorithm/BudgetedSkillPartitions.hpp"
#include "daily/algorithm/TolerantApartmentMatches.hpp"
#include "daily/algorithm/CardDuelOutcomeTable.hpp"
#include "daily/algorithm/UniformDiceSumDistribution.hpp"
#include "daily/algorithm/RepeatedPrizeMaximum.hpp"
#include "daily/algorithm/ExplicitSubsetGcdHistogram.hpp"
#include "daily/algorithm/HappyParticipationSizes.hpp"
#include "daily/algorithm/ReusableRecipeUnlocks.hpp"
#include "daily/algorithm/RankedShareGroups.hpp"
#include "daily/algorithm/TwoDimensionalCoinRadius.hpp"
#include "daily/algorithm/TriggeredRebateShopping.hpp"
#include "daily/algorithm/BalancedTwoSlotChambers.hpp"
#include <iomanip>
#include <iostream>
#include <string_view>
using I=std::int32_t;using W=std::int64_t;using U=std::uint32_t;using L=std::uint64_t;
int main(int argc,char**argv){if(argc!=2)return 1;using namespace eez::daily;std::string_view id=argv[1];U n;std::cin>>n;
    auto decimal=[](W micro){std::cout<<micro/1000000<<'.'<<std::setw(6)<<std::setfill('0')<<micro%1000000;};
    if(id=="cses1665"){U b;std::cin>>b;std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<budgeted_skill_partitions(a,b);}
    else if(id=="cses1084"){U m;L d;std::cin>>m>>d;std::vector<W>a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<tolerant_apartment_matches(a,b,d).size();}
    else if(id=="cses3400"){std::vector<std::array<U,3>> games(n);U m=0;for(auto&v:games){std::cin>>v[0]>>v[1]>>v[2];m=std::max(m,v[0]);}CardDuelOutcomeTable t(m);for(auto v:games)std::cout<<t.count(v[0],v[1],v[2])<<'\n';}
    else if(id=="cses1725"){U a,b;std::cin>>a>>b;decimal(exact_dice_interval_millionths(std::vector<U>(n,6),a,b));}
    else if(id=="cses1727"){U k;std::cin>>k;std::vector<std::pair<I,U>>p;for(U i=1;i<=k;++i)p.emplace_back(I(i),1);decimal(exact_best_prize_millionths(p,n).value());}
    else if(id=="cses3161"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;auto counts=explicit_subset_gcd_histogram(a);counts.resize(n+1);for(U i=1;i<=n;++i)std::cout<<counts[i]<<' ';}
    else if(id=="lc2860"){std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<happy_participation_sizes(a).size();}
    else if(id=="lc2115"){U m,k;std::cin>>m>>k;std::vector<ReusableRecipe>rec(m);for(auto&r:rec){U len;std::cin>>r.output>>len;r.inputs.resize(len);for(auto&v:r.inputs)std::cin>>v;}std::vector<std::size_t>s(k);for(auto&v:s)std::cin>>v;for(auto v:reusable_recipe_unlocks(n,rec,s).produced)std::cout<<v<<' ';}
    else if(id=="lc1561"){std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<ranked_share_groups(a,3,2).score;}
    else if(id=="uva10306"){while(n--){U m,r;std::cin>>m>>r;std::vector<std::pair<U,U>> coins(m);for(auto&[x,y]:coins)std::cin>>x>>y;auto z=two_dimensional_coin_radius(coins,r);if(z)std::cout<<z->size();else std::cout<<"not possible";std::cout<<'\n';}}
    else if(id=="uva10819"){U m;do{std::cin>>m;std::vector<std::pair<U,U>> goods(m);for(auto&[p,v]:goods)std::cin>>p>>v;std::cout<<triggered_rebate_shopping(goods,n,2000,200).value<<'\n';}while(std::cin>>n);}
    else if(id=="uva410"){U s;std::cin>>s;std::vector<U> mass(s);for(auto&x:mass)std::cin>>x;auto v=balanced_two_slot_chambers(mass,n);std::cout<<std::fixed<<std::setprecision(5)<<static_cast<long double>(v.numerator)/n;}
    else return 1;
    std::cout<<'\n';
}
