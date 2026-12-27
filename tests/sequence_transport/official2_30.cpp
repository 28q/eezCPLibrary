#include "daily/algorithm/CircularOneTimePrizeWalk.hpp"
#include "daily/algorithm/LineShortcutDistanceHistogram.hpp"
#include "daily/algorithm/CyclicSuccessorWalkPrize.hpp"
#include "daily/algorithm/ForbiddenRoadJourneyCounts.hpp"
#include "daily/algorithm/LeafJoinedStarDepots.hpp"
#include "daily/algorithm/UniqueFarthestRoadNetworks.hpp"
#include "daily/algorithm/MonochromeLeafTreeRegions.hpp"
#include "daily/algorithm/InheritedSwingReach.hpp"
#include "daily/algorithm/TwoDepotTimetableStocks.hpp"
#include "daily/algorithm/LastCircularStationVisitors.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
int readi(){int x;cin>>x;return x;} vector<int> parentTree(int n){vector<vector<int>>g(n);for(int i=1;i<n;++i){int u=readi()-1,v=readi()-1;g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t j=0;j<q.size();++j)for(int v:g[q[j]])if(v!=p[q[j]]){p[v]=q[j];q.push_back(v);}return p;}
unsigned minute(){string s;cin>>s;return unsigned(60*stoi(s.substr(0,2))+stoi(s.substr(3)));}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=readi();
    if(id=="abc095_d"){int64_t c;cin>>c;vector<CircularOneTimePrizeWalk::Stop>a(n);for(auto&[x,v]:a)cin>>x>>v;cout<<CircularOneTimePrizeWalk::solve(c,a);}
    else if(id=="abc160_d"){int x=readi()-1,y=readi()-1;auto a=LineShortcutDistanceHistogram::solve(n,x,y);for(int i=1;i<n;++i)cout<<a[i]<<'\n';}
    else if(id=="abc175_d"){uint32_t k;cin>>k;vector<int>p(n);vector<int32_t>s(n);for(int&x:p)x=readi()-1;for(auto&x:s)cin>>x;cout<<CyclicSuccessorWalkPrize::solve(p,s,k);}
    else if(id=="abc212_e"){int m=readi(),k=readi();vector<ForbiddenRoadJourneyCounts::Edge>e(m);for(auto&[a,b]:e){a=readi()-1;b=readi()-1;}cout<<ForbiddenRoadJourneyCounts::solve(n,e,0,k)[0];}
    else if(id=="abc303_e"){auto p=parentTree(n);auto t=LeafJoinedStarDepots::solve(p).value();vector<int>levels(n,-1);for(int c:t.owner)++levels[c];sort(levels.begin(),levels.end());for(int d:levels)if(d>=2)cout<<d<<' ';}
    else if(id=="abc281_g")cout<<UniqueFarthestRoadNetworks::count(n,readi());
    else if(id=="abc340_g"){vector<int>c(n);for(int&i:c)i=readi();auto p=parentTree(n);cout<<MonochromeLeafTreeRegions::count(p,c);}
    else if(id=="vine"||id=="train"||id=="last"){for(int t=1;t<=n;++t){cout<<"Case #"<<t<<": ";
        if(id=="vine"){int l=readi();vector<InheritedSwingReach::Support>a(l);for(auto&[x,h]:a)cin>>x>>h;uint64_t goal;cin>>goal;cout<<(InheritedSwingReach::reaches(a,goal)?"YES":"NO");}
        else if(id=="train"){auto turn=unsigned(readi());int l=readi(),r=readi();vector<TwoDepotTimetableStocks::Trip>a;for(int s=0;s<2;++s)for(int j=0;j<(s?r:l);++j){auto d=minute(),v=minute();a.push_back({s,d,v});}auto m=TwoDepotTimetableStocks::minimum(a,turn);cout<<m[0]<<' '<<m[1];}
        else{int l=readi(),g=readi();uint64_t steps;cin>>steps;vector<LastCircularStationVisitors::Guest>a;while(g--){int x=readi()-1;char ch;cin>>ch;a.push_back({x,ch=='C'});}for(int v:LastCircularStationVisitors::count(l,a,steps))cout<<v<<' ';}
        cout<<'\n';}}else return 2;
}