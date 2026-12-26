#include "daily/algorithm/StableGapBridges.hpp"
#include "daily/algorithm/RankedQuartersPursuit.hpp"
#include "daily/algorithm/RisingDailyStorePrices.hpp"
#include "daily/algorithm/ExtremeOneOrTwoDisposals.hpp"
#include "daily/algorithm/PriorityQuantumCompletions.hpp"
#include "daily/algorithm/ExactTwoComponentPurchase.hpp"
#include "daily/algorithm/CompleteSeriesBonuses.hpp"
#include "daily/algorithm/StickTriangleProfiles.hpp"
#include "daily/algorithm/ChangingOutputLeaders.hpp"
#include "daily/algorithm/TwoChoicePrioritySuffix.hpp"
#include "daily/algorithm/WeightedCompletionDishes.hpp"
#include "daily/algorithm/RoundWeightedPairScores.hpp"
#include <iostream>
#include <string_view>
using U=std::uint32_t;using L=std::uint64_t;using I=std::int32_t;using W=std::int64_t;
int main(int argc,char**argv){using namespace eez::daily;if(argc!=2)return 1;std::string_view id=argv[1];U n;std::cin>>n;
    if(id=="cf1539c"){L k,x;std::cin>>k>>x;std::vector<W>a(n);for(auto&v:a)std::cin>>v;std::cout<<stable_gap_bridges(a,x,k).groups;}
    else if(id=="cf1530c"||id=="cf1671c"||id=="cf1832b"||id=="cf1849b"){while(n--){U size;std::cin>>size;
        if(id=="cf1530c"){std::vector<U>a(size),b(size);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<ranked_quarters_pursuit(a,b);}
        else if(id=="cf1671c"){U k;std::cin>>k;std::vector<U>a(size);for(auto&v:a)std::cin>>v;std::cout<<rising_daily_purchase_count(a,k);}
        else if(id=="cf1832b"){U k;std::cin>>k;std::vector<I>a(size);for(auto&v:a)std::cin>>v;std::cout<<extreme_one_two_disposals(a,k).value().retained;}
        else{L k;std::cin>>k;std::vector<L>a(size);for(auto&v:a)std::cin>>v;for(auto i:priority_quantum_completions(a,k))std::cout<<i+1<<' ';}
        std::cout<<'\n';}}
    else if(id=="abc054_d"){std::uint16_t x,y;std::cin>>x>>y;std::vector<TwoComponentPack>p(n);for(auto&v:p)std::cin>>v.a>>v.b>>v.cost;auto c=exact_two_component_purchase(p,x,y);if(c)std::cout<<*c;else std::cout<<-1;}
    else if(id=="abc104_c"){L g;std::cin>>g;std::vector<BonusSeries>a(n);for(U i=0;i<n;++i){auto&v=a[i];std::cin>>v.count>>v.bonus;v.points=(i+1)*100;}std::cout<<complete_series_bonuses(a,g).value().problems;}
    else if(id=="abc143_d"){std::vector<U>a(n);for(auto&v:a)std::cin>>v;auto r=stick_triangle_profiles(a);std::cout<<r.acute+r.right+r.obtuse;}
    else if(id=="usaco_cereal"){U m;std::cin>>m;std::vector<std::pair<std::size_t,std::size_t>>p(n);for(auto&[x,y]:p){std::cin>>x>>y;--x;--y;}for(auto c:two_choice_priority_suffix(m,p))std::cout<<c<<'\n';}
    else if(id=="usaco_measurement"){W g;std::cin>>g;std::map<U,std::size_t> names;std::vector<std::tuple<U,U,I>> logs(n);for(auto&[day,cow,delta]:logs){std::cin>>day>>cow>>delta;names.try_emplace(cow,names.size());}std::sort(logs.begin(),logs.end());ChangingOutputLeaders board(names.size(),g,true);U changed=0;for(auto [d,c,v]:logs){(void)d;changed+=board.change(names.at(c),v);}std::cout<<changed;}
    else if(id=="lc1402"){std::vector<I>a(n);for(auto&x:a)std::cin>>x;std::cout<<weighted_completion_dishes(a).score;}
    else if(id=="lc1799"){std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<round_weighted_pair_scores(a).score;}
    else return 1;
    std::cout<<'\n';
}
