#include "daily/algorithm/ExactLengthRoadOpeningThresholds.hpp"
#include "daily/algorithm/PoweredCitiesAfterLineRetirements.hpp"
#include "daily/algorithm/SimpleTripViaOneRequiredStation.hpp"
#include "daily/algorithm/WeightedNetworkRelabelingEdits.hpp"
#include "daily/algorithm/OrientedSegmentPlotterTour.hpp"
#include "daily/algorithm/IncrementalClosestCityGroupMerges.hpp"
#include "daily/algorithm/RepeatedExactTreeJumpDistances.hpp"
#include "daily/algorithm/IncrementalAirportTripDistanceSum.hpp"
#include "daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp"
#include "daily/algorithm/FastestSlalomEquipment.hpp"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;using namespace eez::daily;int I(){int x;cin>>x;return x;}
vector<pair<int,int>> edges(int m){vector<pair<int,int>>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}return e;}
vector<int> parents(int n){auto e=edges(n-1);vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();i++)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();
if(id=="abc236g"){int m=I();uint64_t k;cin>>k;for(int x:ExactLengthRoadOpeningThresholds::first(n,edges(m),0,k))cout<<x<<' ';}
else if(id=="abc264e"){int plants=I(),m=I();auto e=edges(m);vector<int>q(I());for(int&v:q)v=I()-1;for(int x:PoweredCitiesAfterLineRetirements::counts(n,plants,e,q))cout<<x<<'\n';}
else if(id=="abc318g"){int m=I(),a=I()-1,b=I()-1,c=I()-1;cout<<(SimpleTripViaOneRequiredStation::exists(n,edges(m),a,b,c)?"Yes":"No");}
else if(id=="abc371c"){auto graph=[&](){vector<vector<int>>g(n,vector<int>(n));for(auto[a,b]:edges(I()))g[a][b]=g[b][a]=1;return g;};auto g=graph(),h=graph();vector<vector<uint32_t>>c(n,vector<uint32_t>(n));for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)c[i][j]=c[j][i]=I();cout<<WeightedNetworkRelabelingEdits::solve(g,h,c).cost;}
else if(id=="abc374d"){using A=OrientedSegmentPlotterTour;int s=I(),t=I();vector<A::Segment>e(n);for(auto&[a,b]:e)cin>>a.first>>a.second>>b.first>>b.second;cout<<setprecision(18)<<A::minimum({0,0},e,s,t);}
else if(id=="abc409f"){int q=I();IncrementalClosestCityGroupMerges a(n+q);auto add=[&](){int x=I(),y=I();a.add(x,y);};while(n--)add();while(q--){int type=I();if(type==1)add();else if(type==2)cout<<a.join_nearest().value_or(-1)<<'\n';else{int u=I()-1,v=I()-1;cout<<(a.same(u,v)?"Yes":"No")<<'\n';}}}
else if(id=="abc414f"){while(n--){int v=I(),k=I();auto a=RepeatedExactTreeJumpDistances::minimum(parents(v),0,k);for(int i=1;i<v;i++)cout<<a[i]<<' ';cout<<'\n';}}
else if(id=="abc416e"){using A=IncrementalAirportTripDistanceSum;int m=I();vector<A::Road>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;cin>>c;}int k=I(),t=I();vector<int>h(k);for(int&v:h)v=I()-1;A z(n,e,h,t);int q=I();while(q--){int x=I();if(x==1){int a=I()-1,b=I()-1,w=I();z.road(a,b,w);}else if(x==2)z.airport(I()-1);else cout<<z.sum()<<'\n';}}
else if(id=="abc240e"){for(auto[a,b]:MinimumWidthLeafSubtreeIntervals::assign(parents(n)))cout<<a<<' '<<b<<'\n';}
else if(id=="slalom2"){int h=I(),k=I();vector<FastestSlalomEquipment::Gate>g(k);for(auto&v:g)cin>>v.left>>v.height;vector<int>a(I());for(int&v:a)cin>>v;auto z=FastestSlalomEquipment::choose(g,n,h,a);if(z)cout<<*z;else cout<<"IMPOSSIBLE";}
else return 3;
}
