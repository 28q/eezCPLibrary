#include "daily/algorithm/LastDepartureTransitBlackout.hpp"
#include "daily/algorithm/TerminatingItineraryOffsetEdits.hpp"
#include "daily/algorithm/FarNeighborConnectivityProfile.hpp"
#include "daily/algorithm/UniformLayerBranchingDepotCenter.hpp"
#include "daily/algorithm/TreeRoadColoringWithExceptions.hpp"
#include "daily/algorithm/RootRouteCreditPrefixFares.hpp"
#include "daily/algorithm/PartitionRoadsIntoTwoHopTrips.hpp"
#include "daily/algorithm/BudgetedDagShowplaceItinerary.hpp"
#include "daily/algorithm/AcyclicCompletionOfRoadDirections.hpp"
#include "daily/algorithm/MinimumDiameterRingRoadRetirement.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int x;cin>>x;return x;}
vector<E> edges(int m){vector<E>e(m);for(auto&[u,v]:e){u=I()-1;v=I()-1;}return e;}
vector<int> parents(int n,const vector<E>& e){vector<vector<int>>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}vector<int>q{0},p(n,-1);for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}return p;}
int main(int argc,char** argv){if(argc!=2)return 2;string id=argv[1];int n=I();
if(id=="cf2000g"){while(n--){int v=I(),m=I(),t=I(),a=I(),b=I();vector<LastDepartureTransitBlackout::Road>r(m);for(auto&[u,w,x,y]:r){u=I()-1;w=I()-1;cin>>x>>y;}cout<<LastDepartureTransitBlackout::times(v,r,v-1,t,a,b)[0]<<'\n';}}
else if(id=="cf1787d"){while(n--){int k=I();vector<int32_t>v(k);for(auto&x:v)cin>>x;cout<<TerminatingItineraryOffsetEdits::count(v)<<'\n';}}
else if(id=="cf1805d"){auto p=parents(n,edges(n-1));for(int x:FarNeighborConnectivityProfile::counts(p))cout<<x<<' ';}
else if(id=="cf1067b"){int k=I();auto p=parents(n,edges(n-1));cout<<(UniformLayerBranchingDepotCenter::find(p,k)?"Yes":"No");}
else if(id=="cf1141g"){int k=I();auto e=edges(n-1);auto p=parents(n,e);auto z=TreeRoadColoringWithExceptions::minimum(p,k);cout<<z.palette<<'\n';for(auto[u,v]:e)cout<<1+z.color[p[u]==v?u:v]<<' ';}
else if(id=="cf1714g"){while(n--){int k=I();vector<int>p(k,-1);vector<uint32_t>a(k),b(k);for(int i=1;i<k;++i){p[i]=I()-1;cin>>a[i]>>b[i];}auto z=RootRouteCreditPrefixFares::counts(p,a,b);for(int i=1;i<k;++i)cout<<z[i]<<' ';cout<<'\n';}}
else if(id=="cf405e"){auto e=edges(I());auto z=PartitionRoadsIntoTwoHopTrips::split(n,e);if(!z)cout<<"No solution";else for(auto [a,b,c,l,r]:*z){(void)l;(void)r;cout<<a+1<<' '<<b+1<<' '<<c+1<<'\n';}}
else if(id=="cf721c"){int m=I(),limit=I();vector<BudgetedDagShowplaceItinerary::Arc>e(m);for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}auto z=BudgetedDagShowplaceItinerary::best(n,e,0,n-1,limit);if(!z)return 1;cout<<z->stations.size()<<'\n';for(int v:z->stations)cout<<v+1<<' ';}
else if(id=="cf1385e"){while(n--){int v=I(),m=I();vector<AcyclicCompletionOfRoadDirections::Road>r(m);for(auto&[a,b,f]:r){f=I()!=0;a=I()-1;b=I()-1;}auto z=AcyclicCompletionOfRoadDirections::orient(v,r);if(!z)cout<<"NO\n";else{cout<<"YES\n";for(auto[a,b]:*z)cout<<a+1<<' '<<b+1<<'\n';}}}
else if(id=="cf835f"){vector<MinimumDiameterRingRoadRetirement::Road>r(n);for(auto&[u,v,w]:r){u=I()-1;v=I()-1;cin>>w;}cout<<MinimumDiameterRingRoadRetirement::best(n,r).diameter;}
else return 3;
}
