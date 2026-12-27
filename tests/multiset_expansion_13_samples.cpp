#include "daily/algorithm/FirstGenreShoppingReward.hpp"
#include "daily/algorithm/PublicLowerCardExchange.hpp"
#include "daily/algorithm/TwoMachineStageQuota.hpp"
#include "daily/algorithm/PairFloorQuotientSum.hpp"
#include "daily/algorithm/OptimalDivisionServices.hpp"
#include "daily/algorithm/DestructiveColorBoxUnions.hpp"
#include "daily/algorithm/DieProductHitChance.hpp"
#include "daily/algorithm/FiniteRerollStoppingValue.hpp"
#include "daily/algorithm/CampaignSpeakerSwings.hpp"
#include "daily/algorithm/NoOtherListedDivisors.hpp"
#include "daily/algorithm/SwissGestureTournament.hpp"
#include "daily/algorithm/CapacityBoxJewelPacking.hpp"
#include <iostream>
#include <iomanip>
using namespace std;using namespace eez::daily;
int main(int argc,char** argv){
 if(argc!=2)return 1;
 string id=argv[1];cout<<setprecision(18);
 if(id=="abc383_f"){unsigned n,b,k;cin>>n>>b>>k;vector<GenrePurchase>a(n);for(auto& x:a)cin>>x.price>>x.value>>x.genre;cout<<first_genre_shopping_reward(a,b,k);}
 else if(id=="abc380_f"){int n,m,l;cin>>n>>m>>l;vector<int>x(n),y(m),z(l);for(auto p:{&x,&y,&z})for(auto& a:*p)cin>>a;cout<<(public_lower_card_exchange(x,y,z)?"Takahashi":"Aoki");}
 else if(id=="abc374_e"){unsigned n,b;cin>>n>>b;vector<MachineStage>a(n);for(auto&x:a)cin>>x.units_a>>x.price_a>>x.units_b>>x.price_b;cout<<two_machine_stage_quota(a,b);}
 else if(id=="abc356_e"||id=="abc170_d"){int n;cin>>n;vector<uint32_t>a(n);for(auto&x:a)cin>>x;if(id=="abc356_e")cout<<pair_floor_quotient_sum(a);else cout<<no_other_listed_divisors(a).size();}
 else if(id=="abc350_e"){uint64_t n;unsigned a,x,y;cin>>n>>a>>x>>y;cout<<optimal_division_service(n,a,x,y);}
 else if(id=="abc329_f"){int n,q;cin>>n>>q;vector<int64_t>a(n);for(auto&x:a)cin>>x;DestructiveColorBoxes b(a);while(q--){int x,y;cin>>x>>y;cout<<b.move_all(x-1,y-1)<<'\n';}}
 else if(id=="abc300_e"){uint64_t n;cin>>n;cout<<die_product_hit_chance(n);}
 else if(id=="abc266_e"){unsigned n;cin>>n;cout<<finite_reroll_values({1,2,3,4,5,6},n).back();}
 else if(id=="abc187_d"){unsigned n;cin>>n;vector<pair<uint32_t,uint32_t>> a(n);for(auto&[x,y]:a)cin>>x>>y;cout<<campaign_speaker_swings(a)->size();}
 else if(id=="abc222_c"){int n,m;cin>>n>>m;vector<string>a(2*n);for(auto&x:a)cin>>x;for(auto [i,w]:swiss_gesture_tournament(a))cout<<i+1<<'\n';}
 else if(id=="abc195_d"){int n,m,q;cin>>n>>m>>q;vector<pair<uint32_t,uint32_t>> a(n);for(auto&[x,y]:a)cin>>x>>y;vector<uint32_t>b(m);for(auto&x:b)cin>>x;
    while(q--){int l,r;cin>>l>>r;auto c=b;c.erase(c.begin()+l-1,c.begin()+r);cout<<capacity_box_jewel_packing(a,c).value<<'\n';}}
 else return 1;
}
