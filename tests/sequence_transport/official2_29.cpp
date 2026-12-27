#include "daily/algorithm/PrescribedTwoHopPairNetwork.hpp"
#include "daily/algorithm/HypotheticalSingleLineFarePaths.hpp"
#include "daily/algorithm/IntervalInducedForestComponentTotal.hpp"
#include "daily/algorithm/RandomRoadEndpointLoadAveraging.hpp"
#include "daily/algorithm/TreeServiceNeighborhoodDistribution.hpp"
#include "daily/algorithm/ImplicitBinaryStationNavigation.hpp"
#include "daily/algorithm/SameLineTerminalDistanceTotals.hpp"
#include "daily/algorithm/RandomTerminalPairingComponentMean.hpp"
#include "daily/algorithm/MonotoneSuccessorStationLabelings.hpp"
#include "daily/algorithm/LimitedVertexDisjointPrizePaths.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;
int I(){int x;cin>>x;return x;}
vector<E> edges(int m){vector<E>e;while(m--){int a=I()-1,b=I()-1;e.emplace_back(a,b);}return e;}
vector<int> root(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;
    string id=argv[1];int n=I();
    if(id=="abc131_e"){int k=I();auto ans=PrescribedTwoHopPairNetwork::solve(n,k);if(!ans)cout<<-1;else{cout<<ans->size()<<'\n';for(auto[a,b]:*ans)cout<<a+1<<' '<<b+1<<'\n';}}
    else if(id=="abc133_f"){using P=HypotheticalSingleLineFarePaths;int q=I();vector<E>e;vector<int>type(n-1),c(n);vector<uint32_t>w(n-1),length(n);
        for(int i=0;i<n-1;++i){int a=I()-1,b=I()-1;e.emplace_back(a,b);cin>>type[i]>>w[i];}auto p=root(n,e);
        for(int i=0;i<n-1;++i){auto[a,b]=e[i];int x=p[a]==b?a:b;c[x]=type[i];length[x]=w[i];}
        vector<P::Query> ask;while(q--){int co=I();uint32_t val;cin>>val;int a=I()-1,b=I()-1;ask.push_back({a,b,co,val});}
        for(auto x:P::solve(p,c,length,ask))cout<<x<<'\n';}
    else if(id=="abc173_f")cout<<IntervalInducedForestComponentTotal::solve(n,edges(n-1)).total;
    else if(id=="abc199_f"){int m=I(),k=I();vector<int64_t>a(n);for(auto&x:a)cin>>x;for(auto x:RandomRoadEndpointLoadAveraging::solve(a,edges(m),k))cout<<x<<'\n';}
    else if(id=="abc207_f"){for(auto x:TreeServiceNeighborhoodDistribution::solve(root(n,edges(n-1))))cout<<x<<'\n';}
    else if(id=="abc243_d"){uint64_t x;string s;cin>>x>>s;cout<<ImplicitBinaryStationNavigation::finish(x,s);}
    else if(id=="abc359_g"){auto p=root(n,edges(n-1));vector<int>c(n);for(auto&x:c)cin>>x;uint64_t sum=0;
        for(auto[_,v]:SameLineTerminalDistanceTotals::solve(p,c,vector<uint32_t>(n,1))){(void)_;sum+=v;}cout<<sum;}
    else if(id=="abc321_g"){int m=I();vector<int>r(m),b(m);for(auto&x:r)x=I()-1;for(auto&x:b)x=I()-1;cout<<RandomTerminalPairingComponentMean::solve(n,r,b);}
    else if(id=="abc387_f"){int m=I();vector<int>a(n);for(auto&x:a)x=I()-1;cout<<MonotoneSuccessorStationLabelings::count(a,m);}
    else if(id=="abc416_f"){int k=I();vector<int32_t>a(n);for(auto&x:a)cin>>x;cout<<LimitedVertexDisjointPrizePaths::solve(root(n,edges(n-1)),a,k);}
    else return 2;
}
