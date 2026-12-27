#include "daily/algorithm/NonmultipleScoreSelection.hpp"
#include "daily/algorithm/WeeklyOverlapShopProfits.hpp"
#include "daily/algorithm/ThreeCustomRodOrders.hpp"
#include "daily/algorithm/DoublingTicketChance.hpp"
#include "daily/algorithm/NonorthogonalBagSelections.hpp"
#include "daily/algorithm/CappedUpgradeStaffing.hpp"
#include "daily/algorithm/GreedyCashMachine.hpp"
#include "daily/algorithm/ChangingTwoListPairSums.hpp"
#include "daily/algorithm/NearestEligibleRoomId.hpp"
#include "daily/algorithm/ForbiddenGapSubsetCounts.hpp"
#include "daily/algorithm/MinimumForbiddenPairSum.hpp"
#include "daily/algorithm/RunningRewardThresholds.hpp"
#include <cassert>
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
int main(int argc,char**argv){if(argc!=2)return 1;string id=argv[1];cout<<setprecision(18);
 if(id=="arc075_a"){int n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;auto z=nonmultiple_score_selection(a,10);cout<<(z?z->sum:0);}
 else if(id=="abc080_c"){int n;cin>>n;vector<OverlapProfitShop>a(n);for(auto& z:a)for(unsigned j=0;j<10;++j){unsigned x;cin>>x;z.mask|=x<<j;}for(auto&z:a){z.profit.resize(11);for(auto& x:z.profit)cin>>x;}cout<<weekly_overlap_shop_profits(10,a).profit;}
 else if(id=="abc119_c"){int n;array<uint32_t,3> t;cin>>n>>t[0]>>t[1]>>t[2];vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<three_custom_rod_orders(a,t)->cost;}
 else if(id=="abc126_c"){uint64_t n,k;cin>>n>>k;cout<<doubling_ticket_chance(n,k).probability;}
 else if(id=="abc168_e"){int n;cin>>n;vector<pair<int64_t,int64_t>>a(n);for(auto&[x,y]:a)cin>>x>>y;cout<<nonorthogonal_bag_selections(a);}
 else if(id=="abc322_e"||id=="abc219_d"){unsigned n,d=2,p=0,x,y;vector<unsigned>t;cin>>n;if(id=="abc322_e"){cin>>d>>p;t.assign(d,p);}else{cin>>x>>y;t={x,y};}vector<UpgradePlan>a(n);
   for(auto&z:a){if(id=="abc322_e")cin>>z.cost;else z.cost=1;z.gain.resize(d);for(auto& k:z.gain)cin>>k;}auto r=capped_upgrade_staffing(t,a);if(r)cout<<*r;else cout<<-1;}
 else if(id=="lc2241"){unsigned q;cin>>q;GreedyCashMachine a({20,50,100,200,500});while(q--){char op;cin>>op;if(op=='D'){array<uint64_t,5>v;for(auto&x:v)cin>>x;a.deposit(v);}else{uint64_t x;cin>>x;auto v=a.withdraw(x);if(!v)cout<<-1;else for(auto f:*v)cout<<f<<' ';cout<<'\n';}}}
 else if(id=="lc1865"){unsigned n,m,q;cin>>n>>m;vector<int32_t>a(n),b(m);for(auto p:{&a,&b})for(auto&x:*p)cin>>x;ChangingTwoListPairSums z(a,b);cin>>q;while(q--){char op;cin>>op;if(op=='C'){int64_t t;cin>>t;cout<<z.count(t)<<'\n';}else{unsigned i;int32_t d;cin>>i>>d;z.add(i,d);}}}
 else if(id=="lc1847"){unsigned n,q;cin>>n>>q;vector<pair<int32_t,uint32_t>>a(n),b(q);for(auto p:{&a,&b})for(auto&[x,y]:*p)cin>>x>>y;for(auto z:nearest_eligible_room_ids(a,b))cout<<z.value_or(-1)<<' ';}
 else if(id=="lc2597"){unsigned n,k;cin>>n>>k;vector<int32_t>a(n);for(auto&x:a)cin>>x;cout<<forbidden_gap_subset_count(a,k);}
 else if(id=="lc2834"){uint32_t n,t;cin>>n>>t;cout<<minimum_forbidden_pair_sum(n,t).sum%1000000007;}
 else if(id=="lc3181"){unsigned n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<running_reward_thresholds(a);}
 else return 1;
}
