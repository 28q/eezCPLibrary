#include "daily/algorithm/BestBinomialCardPair.hpp"
#include "daily/algorithm/FadingHappinessSelections.hpp"
#include "daily/algorithm/RepeatedMinimumMultipliers.hpp"
#include "daily/algorithm/ParallelUnitTakeaway.hpp"
#include "daily/algorithm/FourDayPailExchanges.hpp"
#include "daily/algorithm/PatienceLineMinimum.hpp"
#include "daily/algorithm/IndependentDrawInversions.hpp"
#include "daily/algorithm/YumChaTableOrder.hpp"
#include "daily/algorithm/OvertimeRoutePairs.hpp"
#include "daily/algorithm/AnnualStrongestRetirement.hpp"
#include "daily/algorithm/MaximumIncrementProduct.hpp"
#include "daily/algorithm/RisingEmptyBottleCost.hpp"
#include <cassert>
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
int main(int argc,char** argv){if(argc!=2)return 1;string id=argv[1];
 if(id=="arc095_b"){unsigned n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;auto z=*best_binomial_card_pair(a);cout<<a[z.first]<<' '<<a[z.second];}
 else if(id=="lc3075"||id=="lc2233"){unsigned n,k;cin>>n>>k;vector<uint32_t>a(n);for(auto&x:a)cin>>x;if(id=="lc3075")cout<<fading_happiness_selections(a,k).total;else cout<<maximum_increment_product(a,k).product;}
 else if(id=="lc3266"){unsigned n,m;uint64_t k;cin>>n>>k>>m;vector<uint32_t>a(n);for(auto&x:a)cin>>x;for(auto x:repeated_minimum_multipliers(a,k,m))cout<<x<<' ';}
 else if(id=="cses2208"){unsigned t;cin>>t;while(t--){unsigned n;cin>>n;vector<uint64_t>a(n);for(auto&x:a)cin>>x;cout<<(parallel_unit_takeaway(a)?"first":"second")<<'\n';}}
 else if(id=="backforth"){vector<uint32_t>a(10),b(10);for(auto p:{&a,&b})for(auto&x:*p)cin>>x;cout<<four_day_pail_exchanges(a,b).size();}
 else if(id=="lemonade"){unsigned n;cin>>n;vector<uint64_t>a(n);for(auto&x:a)cin>>x;cout<<patience_line_minimum(a).joined;}
 else if(id=="cses1728"){unsigned n;cin>>n;vector<unsigned>a(n);for(auto&x:a)cin>>x;auto z=independent_draw_inversion_millionths(a);cout<<z/1000000<<'.'<<setw(6)<<setfill('0')<<z%1000000;}
 else if(id=="uva11566"){unsigned n,b,t,k;while(cin>>n>>b>>t>>k&&(n||b||t||k)){vector<pair<uint32_t,uint32_t>>a(k);for(auto&[x,v]:a){cin>>x;for(unsigned j=0;j<=n;++j){unsigned s;cin>>s;v+=s;}}
    auto z=yum_cha_table_order(n+1,b,t,a);cout<<fixed<<setprecision(2)<<static_cast<long double>(z.value_or(0))/(n+1)<<'\n';}}
 else if(id=="uva11389"){unsigned n,d,r;while(cin>>n>>d>>r&&(n||d||r)){vector<uint32_t>a(n),b(n);for(auto p:{&a,&b})for(auto&x:*p)cin>>x;cout<<overtime_route_pairs(a,b,d).excess*r<<'\n';}}
 else if(id=="knigs"){unsigned k,n;cin>>k>>n;vector<pair<int32_t,int32_t>>a(k+n-1);for(auto&[x,y]:a)cin>>x>>y;auto z=annual_strongest_retirement(a,2011,n);for(unsigned y=0;y<n;++y)if(z[y]==0){cout<<2011+y;return 0;}cout<<"unknown";}
 else if(id=="lc1518"||id=="lc3100"){unsigned n,k,s;cin>>n>>k>>s;cout<<rising_empty_bottle_cost(n,k,s)->drinks;}
 else return 1;
}
