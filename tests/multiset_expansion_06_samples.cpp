#include "daily/algorithm/ScoreFrequencyClasses.hpp"
#include "daily/algorithm/UniformGrowthHarvest.hpp"
#include "daily/algorithm/OptimalAgreeingDice.hpp"
#include "daily/algorithm/ExchangeableNestLabels.hpp"
#include "daily/algorithm/IntegralAverageSubsetCount.hpp"
#include "daily/algorithm/JointStockTwoRecipes.hpp"
#include "daily/algorithm/SingleOrJointOrders.hpp"
#include <iomanip>
#include <iostream>
#include <string_view>
int main(int argc,char** argv){
    using namespace eez::daily;
    if(argc!=2)return 1;
    std::string_view id=argv[1];std::uint32_t n;std::cin>>n;
    if(id=="abc343_d"){std::size_t q;std::cin>>q;ScoreFrequencyClasses s(n);while(q--){std::size_t i;std::int64_t b;std::cin>>i>>b;std::cout<<s.change(i-1,b)<<'\n';}}
    else if(id=="abc379_d"){UniformGrowthHarvest g;while(n--){unsigned t;std::cin>>t;if(t==1)g.plant();else{std::uint64_t x;std::cin>>x;if(t==2)g.grow(x);else std::cout<<g.harvest(x)<<'\n';}}}
    else if(id=="abc392_d"){std::vector<std::vector<std::int32_t>> dice(n);for(auto& row:dice){unsigned k;std::cin>>k;row.resize(k);for(auto& x:row)std::cin>>x;}
        auto d=best_agreeing_dice(dice).value();std::cout<<std::setprecision(17)<<static_cast<long double>(d.numerator)/d.denominator<<'\n';}
    else if(id=="abc395_d"){std::size_t q;std::cin>>q;ExchangeableNests e(n);while(q--){unsigned t;std::size_t a,b;std::cin>>t>>a;if(t==3)std::cout<<e.nest_of(a-1)+1<<'\n';else{std::cin>>b;if(t==1)e.move(a-1,b-1);else e.swap_contents(a-1,b-1);}}}
    else if(id=="abc262_d"){std::vector<std::int64_t> a(n);for(auto&x:a)std::cin>>x;std::cout<<integer_average_subset_count(a,998244353)<<'\n';}
    else if(id=="abc338_c"){std::vector<std::uint32_t> v(n),a(n),b(n);for(auto* r:{&v,&a,&b})for(auto&x:*r)std::cin>>x;auto p=two_recipe_stock(v,a,b).value();std::cout<<std::uint64_t(p.first)+p.second<<'\n';}
    else if(id=="arc096_a"){std::uint32_t pb,pc,x,y;std::cin>>pb>>pc>>x>>y;std::cout<<single_or_joint_orders(x,y,n,pb,2*pc).cost<<'\n';}
    else return 1;
}
