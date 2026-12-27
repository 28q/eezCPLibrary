#include "daily/algorithm/FibonacciTerritoryCuts.hpp"
#include "daily/algorithm/SimultaneousDirectedTripDemands.hpp"
#include "daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp"
#include "daily/algorithm/MaximumDistanceTerminalPairing.hpp"
#include "daily/algorithm/RootReturnBudgetFullTreeTour.hpp"
#include "daily/algorithm/RoadClosuresAndPrizeCollection.hpp"
#include "daily/algorithm/TreePathStationMexProfile.hpp"
#include "daily/algorithm/UniformChargeRoadRepairOrder.hpp"
#include "daily/algorithm/ShortestCommutePassengerCoverage.hpp"
#include "daily/algorithm/FirstRoadPrefixForStationBand.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;
int I(){int x;cin>>x;return x;}
vector<E> edges(int m,int offset=1){vector<E> e;while(m--){int a=I()-offset,b=I()-offset;e.emplace_back(a,b);}return e;}
vector<int> root(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    string id=argv[1];
    if(id=="cf1491e"){int n=I();auto p=root(n,edges(n-1));cout<<(FibonacciTerritoryCuts::solve(p)?"YES":"NO");}
    else if(id=="cf555e"){int n=I(),m=I(),k=I();auto e=edges(m),q=edges(k);cout<<(SimultaneousDirectedTripDemands::solve(n,e,q)?"Yes":"No");}
    else if(id=="cf723f"){int n=I(),m=I();auto e=edges(m);int s=I()-1,t=I()-1,a=I(),b=I();auto z=TwoHubDegreeBudgetRoadTree::solve(n,e,s,t,a,b);
        if(!z)cout<<"No";else{cout<<"Yes\n";for(int i:*z)cout<<e[i].first+1<<' '<<e[i].second+1<<'\n';}}
    else if(id=="cf700b"){int n=I(),k=I();vector<int> a(2*k);for(auto &x:a)x=I()-1;auto p=root(n,edges(n-1));
        cout<<MaximumDistanceTerminalPairing::solve(p,a,vector<uint32_t>(n,1)).total;}
    else if(id=="cf1918f"){int n=I(),k=I();vector<int>p(n,-1);for(int i=1;i<n;++i)p[i]=I()-1;cout<<RootReturnBudgetFullTreeTour(p).steps(k);}
    else if(id=="cf1416d"){using R=RoadClosuresAndPrizeCollection;int n=I(),m=I(),k=I();vector<uint32_t> a(n);for(auto&x:a)cin>>x;auto e=edges(m);
        vector<R::Event>q;while(k--){int op=I(),v=I()-1;q.push_back({op==1?R::Kind::collect:R::Kind::close,v});}for(auto x:R::solve(a,e,q))cout<<(x?x->value:0)<<'\n';}
    else if(id=="cf1527d"){int tc=I();while(tc--){int n=I();for(auto v:TreePathStationMexProfile::solve(n,edges(n-1,0)))cout<<v<<' ';cout<<'\n';}}
    else if(id=="cf1515f"){int n=I(),m=I();unsigned cost;cin>>cost;vector<uint32_t> a(n);for(auto&x:a)cin>>x;auto e=edges(m);auto r=UniformChargeRoadRepairOrder::solve(a,e,cost);
        if(!r)cout<<"NO";else{cout<<"YES\n";for(int x:*r)cout<<x+1<<'\n';}}
    else if(id=="cf1741g"){int tc=I();while(tc--){int n=I(),m=I();auto e=edges(m);int f=I();vector<int>h(f),r,d;vector<char>pass(f);for(auto &x:h)x=I()-1;
        int k=I();while(k--)pass[I()-1]=1;for(int j=0;j<f;++j)(pass[j]?r:d).push_back(h[j]);cout<<ShortestCommutePassengerCoverage::solve(n,e,0,d,r)<<'\n';}}
    else if(id=="cf1706e"){int tc=I();while(tc--){int n=I(),m=I(),q=I();FirstRoadPrefixForStationBand f(n,edges(m));while(q--){int l=I()-1,r=I()-1;cout<<*f.first(l,r)<<' ';}cout<<'\n';}}
    else return 2;
}
