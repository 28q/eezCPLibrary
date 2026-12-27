#include "daily/algorithm/MandatoryTwoStopEndpointPairs.hpp"
#include "daily/algorithm/HeaviestRoadPathFrequencies.hpp"
#include "daily/algorithm/NonshorteningRoadAdditions.hpp"
#include "daily/algorithm/DisjointTwoRoadExcursions.hpp"
#include "daily/algorithm/IncreasingTimeAndFareItinerary.hpp"
#include "daily/algorithm/ConnectedStationBagLineColors.hpp"
#include "daily/algorithm/FlatFareLocalTaxiRelays.hpp"
#include "daily/algorithm/MostBalancedOneWayStations.hpp"
#include "daily/algorithm/MonotoneLabelAlternatingMarbles.hpp"
#include "daily/algorithm/SmallestJoinedRoadNumber.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
int I(){int x;cin>>x;return x;}
vector<pair<int,int>> edges(int m){vector<pair<int,int>> e;while(m--){int u=I()-1,v=I()-1;e.emplace_back(u,v);}return e;}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    string id=argv[1];
    if(id=="cf1276b"){int T=I();while(T--){int n=I(),m=I(),a=I()-1,b=I()-1;cout<<MandatoryTwoStopEndpointPairs::solve(n,edges(m),a,b).count()<<'\n';}}
    else if(id=="cf87d"){int n=I();vector<HeaviestRoadPathFrequencies::Road> e;for(int i=1;i<n;++i){int u=I()-1,v=I()-1,w=I();e.push_back({u,v,w});}
        auto a=HeaviestRoadPathFrequencies::solve(n,e);auto k=*max_element(a.begin(),a.end());cout<<k<<' '<<count(a.begin(),a.end(),k)<<'\n';
        for(int i=0;i<n-1;++i)if(a[i]==k)cout<<i+1<<' ';
    }else if(id=="cf954d"){int n=I(),m=I(),s=I()-1,t=I()-1;cout<<NonshorteningRoadAdditions::count(n,edges(m),s,t);}
    else if(id=="cf858f"){int n=I(),m=I();auto z=DisjointTwoRoadExcursions::solve(n,edges(m));cout<<z.size()<<'\n';for(auto t:z)cout<<t.start+1<<' '<<t.via+1<<' '<<t.end+1<<'\n';}
    else if(id=="cf960f"){int n=I(),m=I();vector<IncreasingTimeAndFareItinerary::Road> e;while(m--){int u=I()-1,v=I()-1,w=I();e.push_back({u,v,w});}
        cout<<IncreasingTimeAndFareItinerary::solve(n,e).size();
    }else if(id=="cf804c"){int n=I(),m=I();vector<vector<int>> bags(n),g(n);for(auto &r:bags){int k=I();while(k--)r.push_back(I()-1);}
        for(auto [u,v]:edges(n-1)){g[u].push_back(v);g[v].push_back(u);}vector<int> p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}
        auto c=ConnectedStationBagLineColors::solve(p,m,bags);cout<<c.colors<<'\n';for(int x:c.line)cout<<x+1<<' ';
    }else if(id=="cf95c"){int n=I(),m=I(),s=I()-1,t=I()-1;vector<FlatFareLocalTaxiRelays::Road> roads;while(m--){int u=I()-1,v=I()-1;unsigned w;cin>>w;roads.push_back({u,v,w});}
        vector<FlatFareLocalTaxiRelays::Taxi> cars(n);for(auto &c:cars)cin>>c.radius>>c.fare;
        auto z=FlatFareLocalTaxiRelays::solve(cars,roads,s,t);if(z)cout<<z->cost;else cout<<-1;
    }else if(id=="cf723e"){int T=I();while(T--){int n=I(),m=I();auto r=MostBalancedOneWayStations::solve(n,edges(m));cout<<r.count<<'\n';for(auto [u,v]:r.oriented)cout<<u+1<<' '<<v+1<<'\n';}}
    else if(id=="cf917b"){int n=I(),m=I();vector<MonotoneLabelAlternatingMarbles::Road> e;while(m--){int u=I()-1,v=I()-1;char c;cin>>c;e.push_back({u,v,c-'a'});}auto z=MonotoneLabelAlternatingMarbles::solve(n,e);
        for(auto &row:z){for(int x:row)cout<<(x>=0?'A':'B');cout<<'\n';}
    }else if(id=="cf1209f"){int n=I(),m=I();auto z=SmallestJoinedRoadNumber::solve(n,edges(m),0,1000000007);for(int i=1;i<n;++i)cout<<z[i].residue<<'\n';}
    else return 2;
}
