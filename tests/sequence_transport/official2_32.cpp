#include "daily/algorithm/ExpectedUnmarkedSeedHubs.hpp"
#include "daily/algorithm/ReachableContactCandidates.hpp"
#include "daily/algorithm/BipartiteSingleRoadAdditions.hpp"
#include "daily/algorithm/DagTotalBenefitPriceRoute.hpp"
#include "daily/algorithm/IntervalHubSpanningCost.hpp"
#include "daily/algorithm/SparseExitCircularJourneys.hpp"
#include "daily/algorithm/BottleneckFreightPairing.hpp"
#include "daily/algorithm/UniformTwoLevelDepotTree.hpp"
#include "daily/algorithm/EqualVertexPathPartition.hpp"
#include "daily/algorithm/StationClosuresForPrefixReach.hpp"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;int readi(){int x;cin>>x;return x;}
vector<E> edges(int m){vector<E>e(m);for(auto&[u,v]:e){u=readi()-1;v=readi()-1;}return e;}
vector<int> tree(int n){vector<vector<int>>g(n);for(auto[u,v]:edges(n-1)){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=readi();
    if(id=="abc149_f")cout<<ExpectedUnmarkedSeedHubs::expectation(tree(n));
    else if(id=="abc157_d"){int m=readi(),k=readi();auto e=edges(m),b=edges(k);for(int x:ReachableContactCandidates::counts(n,e,b))cout<<x<<' ';}
    else if(id=="abc282_d")cout<<BipartiteSingleRoadAdditions::count(n,edges(readi()));
    else if(id=="abc324_f"){vector<DagTotalBenefitPriceRoute::Edge>e(readi());for(auto&[u,v,b,c]:e){u=readi()-1;v=readi()-1;cin>>b>>c;}cout<<setprecision(18)<<DagTotalBenefitPriceRoute::maximum(n,e,0,n-1).value();}
    else if(id=="abc364_f"){vector<IntervalHubSpanningCost::Hub>h(readi());for(auto&[l,r,c]:h){l=readi()-1;r=readi()-1;cin>>c;}auto a=IntervalHubSpanningCost::minimum(n,h);if(a)cout<<*a;else cout<<-1;}
    else if(id=="abc372_f"){int m=readi(),k=readi();int64_t total=0;for(auto x:SparseExitCircularJourneys::counts(n,edges(m),0,k))total+=x;cout<<total%998244353;}
    else if(id=="abc383_e"){int m=readi(),k=readi();vector<BottleneckFreightPairing::Road>e(m);for(auto&[u,v,w]:e){u=readi()-1;v=readi()-1;cin>>w;}vector<int>a(k),b(k);for(auto&x:a)x=readi()-1;for(auto&x:b)x=readi()-1;cout<<BottleneckFreightPairing::minimum(n,e,a,b).value();}
    else if(id=="abc385_e")cout<<n-UniformTwoLevelDepotTree::maximum(tree(n)).value().size;
    else if(id=="abc397_e"){int k=readi();cout<<(EqualVertexPathPartition::partition(tree(n*k),k)?"Yes":"No");}
    else if(id=="abc401_e"){auto e=edges(readi());for(int x:StationClosuresForPrefixReach::minimum(n,e))cout<<x<<'\n';}
    else return 2;
}