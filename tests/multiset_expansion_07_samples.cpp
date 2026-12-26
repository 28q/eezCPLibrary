#include "daily/algorithm/StrictWinningAssignments.hpp"
#include "daily/algorithm/HighRewardRestDays.hpp"
#include "daily/algorithm/FirstRepeatFlowerValue.hpp"
#include "daily/algorithm/SquareRectangleStickStock.hpp"
#include "daily/algorithm/DisplayGiftOrCash.hpp"
#include "daily/algorithm/DecimalGrowthPopulation.hpp"
#include "daily/algorithm/MajorityDominantRunner.hpp"
#include "daily/algorithm/AdversarialCountdownRemovals.hpp"
#include "daily/algorithm/LimitedGrowthMultipliers.hpp"
#include "daily/algorithm/RewardQuestCooldown.hpp"
#include "daily/algorithm/FirstSpecialPricePurchases.hpp"
#include "daily/algorithm/ExactFixedSizeMixture.hpp"
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
using U=std::uint32_t;using L=std::uint64_t;
int main(int argc,char**argv){
    using namespace eez::daily;if(argc!=2)return 1;std::string_view id=argv[1];U t=1;
    if(id=="abc034_d"){U n,k;std::cin>>n>>k;std::vector<std::pair<U,U>> a(n);for(auto&[w,p]:a)std::cin>>w>>p;auto v=best_fixed_size_mixture(a,k);std::cout<<std::setprecision(17)<<static_cast<long double>(v.numerator)/v.denominator<<'\n';return 0;}
    if(id=="cf1394a"){U n,rest,cut;std::cin>>n>>rest>>cut;std::vector<U>a(n);for(auto&v:a)std::cin>>v;std::cout<<max_rest_day_rewards(a,n,cut,rest)<<'\n';return 0;}
    if(id=="cf1393b"){ShapeStickStock s;U n,q;std::cin>>n;while(n--){U x;std::cin>>x;s.add(x);}std::cin>>q;while(q--){char op;U x;std::cin>>op>>x;if(op=='+')s.add(x);else if(!s.remove(x))return 2;std::cout<<(s.can_make(1,1)?"YES":"NO")<<'\n';}return 0;}
    std::cin>>t;DecimalGrowthPopulation growth(id=="cf1513c"?200000:0);
    while(t--){
        if(id=="cf1828c"){U n;std::cin>>n;std::vector<std::int32_t> a(n),b(n);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<strict_winning_assignments(a,b);}
        else if(id=="cf1379c"){U k,m;std::cin>>k>>m;std::vector<std::pair<U,U>> f(m);for(auto&[a,b]:f)std::cin>>a>>b;std::cout<<best_flower_multibuy(f,k).value().value;}
        else if(id=="cf1470a"){U n,m;std::cin>>n>>m;std::vector<std::size_t> r(n);std::vector<U> p(m);for(auto& j:r){std::cin>>j;--j;}for(auto&x:p)std::cin>>x;std::cout<<gift_or_cash(p,r).cost;}
        else if(id=="cf1513c"){std::string number;U steps;std::cin>>number>>steps;std::vector<std::uint8_t> a;for(auto c:number)a.push_back(c-'0');std::cout<<growth.total(a,steps);}
        else if(id=="cf1552b"){U n;std::cin>>n;std::vector<std::vector<std::int32_t>> a(n,std::vector<std::int32_t>(5));for(auto&row:a)for(auto&x:row)std::cin>>x;auto w=majority_dominant_runner(a);if(w)std::cout<<*w+1;else std::cout<<-1;}
        else if(id=="cf1749c"){U n;std::cin>>n;std::vector<U> a(n);for(auto&v:a)std::cin>>v;std::cout<<max_guaranteed_countdown(a);}
        else if(id=="cf1759e"){U n,h;std::cin>>n>>h;std::vector<U>a(n);for(auto&v:a)std::cin>>v;std::cout<<max_three_boost_absorptions(h,a);}
        else if(id=="cf1760f"){U n,d;L c;std::cin>>n>>c>>d;std::vector<U>a(n);for(auto&v:a)std::cin>>v;auto z=longest_reward_cooldown(a,d,c);if(z.kind==QuestCooldown::Kind::impossible)std::cout<<"Impossible";else if(z.kind==QuestCooldown::Kind::unlimited)std::cout<<"Infinity";else std::cout<<z.days;}
        else if(id=="cf1791g2"){U n;L budget;std::cin>>n>>budget;std::vector<std::pair<U,U>> p(n);for(U i=0;i<n;++i){U v;std::cin>>v;p[i]={v+i+1,v+std::min(i+1,n-i)};}std::cout<<special_first_purchases(p,budget).size();}
        else return 1;
        std::cout<<'\n';
    }
}
