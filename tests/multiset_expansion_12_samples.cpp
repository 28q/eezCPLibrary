#include "daily/algorithm/CappedCheckoutLanes.hpp"
#include "daily/algorithm/ExercisePlateStackMoves.hpp"
#include "daily/algorithm/FreshBatchServiceOrders.hpp"
#include "daily/algorithm/TeachOneSharedLanguage.hpp"
#include "daily/algorithm/BaseDoubleToppingCost.hpp"
#include "daily/algorithm/ShoppingOfferBaskets.hpp"
#include "daily/algorithm/PositionalBallotRankings.hpp"
#include "daily/algorithm/WeightQuotaTalentRatio.hpp"
#include "daily/algorithm/RankedTeamBuildingCount.hpp"
#include "daily/algorithm/NearestSpareIntegerSeats.hpp"
#include "daily/algorithm/NthPeriodicServiceStart.hpp"
#include "daily/algorithm/CompleteTwoDistanceMarks.hpp"
#include <iostream>
#include <string>
#include <string_view>
using namespace eez::daily;using U=std::uint32_t;using L=std::uint64_t;using W=std::int64_t;using I=std::int32_t;
int main(int argc,char**argv){if(argc!=2)return 1;std::string_view id=argv[1];U n;std::cin>>n;
    if(id=="bit_party"||id=="weightlifting"||id=="fresh_chocolate"||id=="final_exam"||id=="haircut"){
        for(U tc=1;tc<=n;++tc){std::cout<<"Case #"<<tc<<": ";if(id=="bit_party"){U r,b,c;std::cin>>r>>b>>c;std::vector<CheckoutLane>a(c);for(auto&v:a)std::cin>>v.capacity>>v.per_item>>v.setup;std::cout<<earliest_capped_checkout(a,r,b).value();}
            else if(id=="weightlifting"){U n,w;std::cin>>n>>w;std::vector<std::vector<U>>v(n,std::vector<U>(w));for(auto&row:v)for(auto&x:row)std::cin>>x;std::cout<<exercise_plate_stack_moves(v);}
            else if(id=="fresh_chocolate"){U n,p;std::cin>>n>>p;std::vector<U>a(n);for(auto&x:a)std::cin>>x;std::cout<<fresh_batch_service_orders(a,p).happy;}
            else if(id=="final_exam"){U n,m;std::cin>>n>>m;std::vector<std::pair<W,W>> z(n);for(auto&[a,b]:z)std::cin>>a>>b;NearestSpareIntegerSeats seats(z);for(U i=0;i<m;++i){W x;std::cin>>x;std::cout<<seats.take(x).value()<<' ';}}
            else{U b;L n;std::cin>>b>>n;std::vector<L>p(b);for(auto&x:p)std::cin>>x;std::cout<<nth_periodic_service_start(p,n).value().server+1;}std::cout<<'\n';}return 0;}
    if(id=="cf479d"){U l,x,y;std::cin>>l>>x>>y;std::vector<U> marks(n);for(auto&v:marks)std::cin>>v;auto add=complete_two_distance_marks(marks,l,x,y);std::set<U> all(marks.begin(),marks.end());for(auto v:add)if(v>l||!all.insert(v).second)return 2;for(auto d:{x,y}){bool ok=false;for(auto p:all)if(p>=d&&all.contains(p-d))ok=true;if(!ok)return 2;}std::cout<<add.size();}
    else if(id=="usaco_talent"){U quota;std::cin>>quota;std::vector<std::pair<U,U>> a(n);for(auto&[w,v]:a)std::cin>>w>>v;std::cout<<weight_quota_talent_ratio(a,quota).value();}
    else if(id=="usaco_team"){U m,k;std::cin>>m>>k;std::vector<I>a(n),b(m);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;std::cout<<ranked_team_building_count(a,b,k);}
    else if(id=="lc1733"){U people,f;std::cin>>people>>f;std::vector<std::vector<std::size_t>> known(people);std::vector<std::pair<std::size_t,std::size_t>> pair(f);for(auto&row:known){U len;std::cin>>len;row.resize(len);for(auto&v:row){std::cin>>v;--v;}}for(auto&[i,j]:pair){std::cin>>i>>j;--i;--j;}std::cout<<teach_one_shared_language(n,known,pair).value().teach.size();}
    else if(id=="lc1774"){U m,target;std::cin>>m>>target;std::vector<U>a(n),b(m);for(auto&v:a)std::cin>>v;for(auto&v:b)std::cin>>v;std::cout<<base_double_topping_cost(a,b,target).value().cost;}
    else if(id=="lc638"){U f;std::cin>>f;std::vector<U>unit(n),need(n);for(auto&x:unit)std::cin>>x;for(auto&x:need)std::cin>>x;std::vector<BasketOffer>offers(f);for(auto&o:offers){o.quantities.resize(n);for(auto&v:o.quantities)std::cin>>v;std::cin>>o.price;}std::cout<<shopping_offer_baskets(unit,need,offers);}
    else if(id=="lc1366"){std::vector<std::string> votes(n);for(auto&s:votes)std::cin>>s;auto names=votes.at(0);std::sort(names.begin(),names.end());std::vector<std::vector<std::size_t>> ranked(n);for(U i=0;i<n;++i)for(char c:votes[i])ranked[i].push_back(names.find(c));for(auto i:positional_ballot_rankings(names.size(),ranked).order)std::cout<<names[i];}
    else return 1;
    std::cout<<'\n';
}
