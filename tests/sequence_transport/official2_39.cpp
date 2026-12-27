#include "daily/algorithm/SeparateRoadSystemMeetingStations.hpp"
#include "daily/algorithm/StrictlyPositiveEnergyItinerary.hpp"
#include "daily/algorithm/RoadCostsPlusLargestStationFee.hpp"
#include "daily/algorithm/HighestSingleTollWithinTripBudget.hpp"
#include "daily/algorithm/InterchangeElevatorTravelTime.hpp"
#include "daily/algorithm/BestAdditionalServiceDepot.hpp"
#include "daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp"
#include "daily/algorithm/DifferentInitialWordTransferRoute.hpp"
#include "daily/algorithm/RouteExcludingEveryShortestRoad.hpp"
#include "daily/algorithm/OvernightOnlyScheduledTransfers.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <map>
using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}string S(){string x;cin>>x;return x;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n;
if(id=="uva10171"){while(cin>>n&&n){vector<SeparateRoadSystemMeetingStations::Arc>a,b;while(n--){char c,f,u,v;int w;cin>>c>>f>>u>>v>>w;auto& e=c=='Y'?a:b;e.push_back({u-'A',v-'A',unsigned(w)});if(f=='B')e.push_back({v-'A',u-'A',unsigned(w)});}char u,v;cin>>u>>v;auto r=SeparateRoadSystemMeetingStations::best(26,a,b,u-'A',v-'A');if(!r)cout<<"You will never meet.\n";else{cout<<r->cost;for(int j:r->stations)cout<<' '<<char('A'+j);cout<<'\n';}}}
else if(id=="uva10557"){while(cin>>n&&n!=-1){vector<int32_t>v(n);vector<pair<int,int>>e;for(int i=0;i<n;++i){int k;cin>>v[i]>>k;while(k--)e.emplace_back(i,I()-1);}cout<<(StrictlyPositiveEnergyItinerary::can(v,e,0,n-1,100)?"winnable":"hopeless")<<'\n';}}
else if(id=="uva10246"){int m,q,tc=0;while(cin>>n>>m>>q&&n){vector<uint32_t>w(n);for(auto&x:w)cin>>x;vector<RoadCostsPlusLargestStationFee::Road>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}auto z=RoadCostsPlusLargestStationFee::costs(w,e);cout<<"Case #"<<++tc<<'\n';while(q--){int a=I()-1,b=I()-1;cout<<z[a][b]<<'\n';}}}
else if(id=="uva12047"){int tc=I();while(tc--){int v=I(),m=I(),s=I()-1,t=I()-1,lim=I();vector<HighestSingleTollWithinTripBudget::Arc>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}auto z=HighestSingleTollWithinTripBudget::best(v,e,s,t,unsigned(lim));cout<<(z?int64_t(z->cost):-1)<<'\n';}}
else if(id=="uva10801"){int k;while(cin>>n>>k){vector<InterchangeElevatorTravelTime::Lift>l(n);for(auto& x:l)cin>>x.seconds_per_floor;string row;getline(cin,row);for(auto&x:l){getline(cin,row);istringstream in(row);uint16_t f;while(in>>f)x.stops.push_back(f);}auto z=InterchangeElevatorTravelTime::minimum(l,0,static_cast<uint16_t>(k));if(z)cout<<*z<<'\n';else cout<<"IMPOSSIBLE\n";}}
else if(id=="uva10278"){int tc=I();string line;getline(cin,line);while(tc--){while(getline(cin,line)&&line.empty()){}istringstream h(line);int f,v;h>>f>>v;vector<int>already;while(f--){getline(cin,line);already.push_back(stoi(line)-1);}vector<BestAdditionalServiceDepot::Road>e;while(getline(cin,line)&&!line.empty()){istringstream read(line);int a,b;uint32_t w;read>>a>>b>>w;e.push_back({a-1,b-1,w});}auto z=BestAdditionalServiceDepot::choose(v,e,already);if(!z)return 1;cout<<z->station+1<<'\n';}}
else if(id=="uva10269"){int tc=I();while(tc--){int villages=I(),castles=I(),m=I(),l=I(),k=I();vector<int>through(villages+castles);for(int i=0;i<villages;++i)through[i]=1;vector<BoundedFreeRidesThroughAllowedStops::Road>e(m);for(auto&[a,b,d]:e){a=I()-1;b=I()-1;cin>>d;}auto z=BoundedFreeRidesThroughAllowedStops::minimum(through,e,villages+castles-1,0,l,k);if(!z)return 1;cout<<*z<<'\n';}}
else if(id=="uva11492"){while(cin>>n&&n){map<string,int> ids;auto put=[&](const string& name){return ids.emplace(name,int(ids.size())).first->second;};int s=put(S()),t=put(S());vector<DifferentInitialWordTransferRoute::Word>e;while(n--){int u=put(S()),v=put(S());e.push_back({u,v,S()});}auto z=DifferentInitialWordTransferRoute::minimum(int(ids.size()),e,s,t);if(z)cout<<*z<<'\n';else cout<<"impossivel\n";}}
else if(id=="uva12144"){int m;while(cin>>n>>m&&n){int s=I(),t=I();vector<RouteExcludingEveryShortestRoad::Arc>e(m);for(auto&[a,b,w]:e){a=I();b=I();cin>>w;}cout<<RouteExcludingEveryShortestRoad::solve(n,e,s,t).distance.value_or(-1)<<'\n';}}
else if(id=="uva10187"){int tc=I();for(int j=1;j<=tc;++j){int m=I();map<string,int>ids;auto put=[&](const string& name){return ids.emplace(name,int(ids.size())).first->second;};vector<OvernightOnlyScheduledTransfers::Trip>e;while(m--){int a=put(S()),b=put(S()),h=I(),d=I();e.push_back({a,b,h,d});}int s=put(S()),t=put(S());auto z=OvernightOnlyScheduledTransfers::minimum(int(ids.size()),e,s,t);cout<<"Test Case "<<j<<".\n";if(!z)cout<<"There is no route Vladimir can take.\n";else cout<<"Vladimir needs "<<*z<<" litre(s) of blood.\n";}}
else return 3;
}
