#include "daily/algorithm/PeriodicForcedFlightFares.hpp"
#include "daily/algorithm/DiscountStoreRoundTrip.hpp"
#include "daily/algorithm/ParallelWindowServicePlan.hpp"
#include "daily/algorithm/OneExpressTicketRoute.hpp"
#include "daily/algorithm/TotalRoadDistanceShortcut.hpp"
#include "daily/algorithm/TransitTransferStationMedian.hpp"
#include "daily/algorithm/WalkingSubwayTransfers.hpp"
#include "daily/algorithm/HotelOvernightDrivingPlan.hpp"
#include "daily/algorithm/UnrestrictedRoadWalkCounts.hpp"
#include "daily/algorithm/SharedIdentifierTreeWitness.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;using namespace eez::daily;
int I(){int x;cin>>x;return x;}
unsigned cents(){string s;cin>>s;auto at=s.find('.');if(at==string::npos)return stoul(s)*100;auto frac=s.substr(at+1);frac.resize(2,'0');return stoul(s.substr(0,at))*100+stoul(frac);}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n,m;
if(id=="uva590"){int tc=0;while(cin>>n>>m&&n){using A=PeriodicForcedFlightFares;vector<A::Arc>e;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(i!=j){vector<uint32_t>f(I());for(auto& x:f)cin>>x;e.push_back({i,j,f});}auto r=A::minimum(n,e,0,n-1,m);cout<<"Scenario #"<<++tc<<"\n";if(r)cout<<"The best flight costs "<<*r<<".\n";else cout<<"No flight possible.\n";}}
else if(id=="uva11284"){int tc=I();while(tc--){using A=DiscountStoreRoundTrip;n=I()+1;m=I();vector<A::Road>r(m);for(auto&[u,v,c]:r){u=I();v=I();c=cents();}vector<A::Deal>deals(I());for(auto&[v,a]:deals){v=I();a=cents();}auto z=A::maximum(n,r,0,deals);if(!z)cout<<"Don't leave the house\n";else cout<<"Daniel can save $"<<z/100<<'.'<<setw(2)<<setfill('0')<<z%100<<"\n";}}
else if(id=="uva11167"){int tc=0;while(cin>>n&&n){using A=ParallelWindowServicePlan;m=I();vector<A::Job> jobs(n);for(auto&[a,b,d]:jobs){d=I();a=I();b=I();}auto z=A::assign(jobs,m);cout<<"Case "<<++tc<<": "<<(z?"Yes":"No")<<"\n";if(z)for(auto&j:*z){cout<<j.size();for(auto[a,b]:j)cout<<" ("<<a<<','<<b<<')';cout<<'\n';}}}
else if(id=="uva11374"){while(cin>>n){using A=OneExpressTicketRoute;int s=I()-1,t=I()-1;auto edges=[](){vector<A::Edge>v(I());for(auto&[a,b,c]:v){a=I()-1;b=I()-1;cin>>c;}return v;};auto common=edges(),special=edges();auto r=A::shortest(n,common,special,s,t);if(!r)return 4;for(int v:r->stations)cout<<v+1<<' ';cout<<'\n';if(r->ticket<0)cout<<"Ticket Not Used\n";else cout<<r->board+1<<'\n';cout<<r->time<<'\n';}}
else if(id=="uva10724"){while(cin>>n>>m&&n){using A=TotalRoadDistanceShortcut;vector<A::Point>p(n);for(auto&[x,y]:p)cin>>x>>y;vector<pair<int,int>>e(m);for(auto&[u,v]:e){u=I()-1;v=I()-1;}auto r=A::choose(p,e);if(r)cout<<r->u+1<<' '<<r->v+1<<'\n';else cout<<"No road required\n";}}
else if(id=="uva11792"){int tc=I();while(tc--){n=I();m=I();vector<vector<int>>l(m);for(auto& a:l)for(int v;(v=I());)a.push_back(v-1);auto z=TransitTransferStationMedian::best(n,l);if(!z)return 4;cout<<"Krochanska is in: "<<z->station+1<<'\n';}}
else if(id=="uva10389"){int tc=I();string line;getline(cin,line);while(tc--){using A=WalkingSubwayTransfers;while(getline(cin,line)&&line.empty()){}istringstream h(line);A::Point s,t;h>>s.first>>s.second>>t.first>>t.second;vector<vector<A::Point>> l;while(getline(cin,line)&&!line.empty()){istringstream row(line);l.emplace_back();int x,y;while(row>>x>>y&&!(x==-1&&y==-1))l.back().emplace_back(x,y);}cout<<llround(A::time(s,t,l,10000.L/60,40000.L/60))<<'\n';}}
else if(id=="uva11635"){while(cin>>n&&n){using A=HotelOvernightDrivingPlan;vector<int>h(I());for(auto&v:h)v=I()-1;vector<A::Road>e(I());for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}auto r=A::stops(n,e,0,n-1,h,600);cout<<(r?int(r->size()):-1)<<'\n';}}
else if(id=="uva125"){int tc=0;while(cin>>m){vector<pair<int,int>>e(m);n=0;for(auto&[u,v]:e){u=I();v=I();n=max({n,u+1,v+1});}cout<<"matrix for city "<<tc++<<'\n';for(auto& row:UnrestrictedRoadWalkCounts::table(n,e,UINT32_MAX)){for(auto c:row)cout<<(c.infinite?-1:int64_t(c.count))<<' ';cout<<'\n';}}}
else if(id=="firetrucksarered"){n=I();vector<vector<int64_t>>ls(n);for(auto&l:ls){l.resize(I());for(auto&x:l)cin>>x;}auto tree=SharedIdentifierTreeWitness::build(ls);if(!tree)cout<<"impossible\n";else for(auto[u,v,l]:*tree)cout<<u+1<<' '<<v+1<<' '<<l<<'\n';}
else return 3;
}
