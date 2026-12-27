#include "daily/algorithm/CommonForestRoadAugmentations.hpp"
#include "daily/algorithm/JumpAndSlideDepthItinerary.hpp"
#include "daily/algorithm/DailyLeafDistanceReattachments.hpp"
#include "daily/algorithm/TwoPassTreePaintingTour.hpp"
#include "daily/algorithm/ThreeEdgeJourneyStationScore.hpp"
#include "daily/algorithm/TreePathsWithOneInspectionStop.hpp"
#include "daily/algorithm/NearestCompatibleUpstreamStations.hpp"
#include "daily/algorithm/MaximumRouteLabelMultiplicity.hpp"
#include "daily/algorithm/OneWayTravelClassObservations.hpp"
#include "daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp"
#include <iostream>
#include <numeric>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int v;cin>>v;return v;}
vector<E> roads(int m,int base){vector<E>e(m);for(auto&[a,b]:e){a=I()-base;b=I()-base;}return e;}
vector<int> tree(int n,int base){vector<vector<int>>g(n);for(auto [u,v]:roads(n-1,base)){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
int main(int argc,char** argv){if(argc!=2)return 2;string id=argv[1];int n=I();
if(id=="cf1559d2"){int m1=I(),m2=I();auto a=roads(m1,1),b=roads(m2,1);auto e=CommonForestRoadAugmentations::maximum(n,a,b);cout<<e.size()<<'\n';for(auto [u,v]:e)cout<<u+1<<' '<<v+1<<'\n';}
else if(id=="cf1602d"){vector<int>a(n+1),b(n+1);for(int i=1;i<=n;++i)a[i]=I();for(int i=1;i<=n;++i)b[i]=I();auto z=JumpAndSlideDepthItinerary::shortest(a,b);if(!z)cout<<-1;else {cout<<z->size()<<'\n';for(int x:*z)cout<<x<<' ';}}
else if(id=="cf1899f"){while(n--){int v=I(),q=I();vector<int>d(q);for(int& x:d)x=I();auto z=DailyLeafDistanceReattachments::build(v,d);for(auto [a,b]:z.edges)cout<<a+1<<' '<<b+1<<'\n';for(auto [u,a,b]:z.days)if(u<0)cout<<"-1 -1 -1\n";else cout<<u+1<<' '<<a+1<<' '<<b+1<<'\n';}}
else if(id=="cf1975d"){while(n--){int v=I(),a=I()-1,b=I()-1;auto p=tree(v,1);cout<<TwoPassTreePaintingTour::minimum(p,a,b)<<'\n';}}
else if(id=="cf400d"){int m=I(),k=I();vector<int>z;for(int i=0;i<k;++i){int c=I();while(c--)z.push_back(i);}vector<ZeroFareInterchangeZoneMatrix::Road>e(m);for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}auto r=ZeroFareInterchangeZoneMatrix::build(z,k,e);if(!r)cout<<"No";else{cout<<"Yes\n";for(auto&row:*r){for(auto w:row)cout<<w<<' ';cout<<'\n';}}}
else if(id=="lc2242"){int m=I();vector<int32_t>w(n);for(auto&x:w)x=I();auto e=roads(m,0);auto z=ThreeEdgeJourneyStationScore::best(w,e);cout<<(z?z->score:-1);}
else if(id=="lc2867"){vector<int>prime(n+1,1);prime[0]=prime[1]=0;for(int i=2;i<=n/i;++i)if(prime[i])for(int j=i*i;j<=n;j+=i)prime[j]=0;prime.erase(prime.begin());auto p=tree(n,1);cout<<TreePathsWithOneInspectionStop::count(p,prime);}
else if(id=="lc1766"){vector<int>type(n);for(int&x:type)x=I();vector<vector<int>>ok(51,vector<int>(51));for(int a=1;a<=50;++a)for(int b=1;b<=50;++b)ok[a][b]=gcd(a,b)==1;auto p=tree(n,0);for(int v:NearestCompatibleUpstreamStations::find(p,type,ok))cout<<v<<' ';}
else if(id=="cf919d"){int m=I();string s;cin>>s;vector<int>label(s.begin(),s.end());auto e=roads(m,1);cout<<MaximumRouteLabelMultiplicity::value(label,e).value_or(-1);}
else if(id=="cf1388c"){while(n--){int v=I();I();vector<uint32_t>home(v);vector<int64_t>h(v);for(auto&x:home)cin>>x;for(auto&x:h)cin>>x;auto p=tree(v,1);cout<<(OneWayTravelClassObservations::reconcile(p,home,h)?"YES":"NO")<<'\n';}}
else return 3;
}
