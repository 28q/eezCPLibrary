#include "daily/algorithm/RootShortcutEccentricityProfile.hpp"
#include "daily/algorithm/TwiceTraversableTreeRewards.hpp"
#include "daily/algorithm/LongCycleOrIndependentStations.hpp"
#include "daily/algorithm/CyclicTwoHopTreeTour.hpp"
#include "daily/algorithm/FixedAncestorPileGameAllRoots.hpp"
#include "daily/algorithm/CommonDivisorTreeTrip.hpp"
#include "daily/algorithm/NoncrossingCircularTreePlacements.hpp"
#include "daily/algorithm/UniformSubtreeClearanceRounds.hpp"
#include "daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp"
#include "daily/algorithm/GrowingTreeSubtreeCredits.hpp"
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;using namespace eez::daily;using Edge=pair<int,int>;
int I(){int x;cin>>x;return x;}
vector<Edge> edges(int m){vector<Edge>e(m);for(auto&[a,b]:e){a=I()-1;b=I()-1;}return e;}
vector<int> parents(int n,const vector<Edge>&e){vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();i++)for(int x:g[q[i]])if(x!=p[q[i]]){p[x]=q[i];q.push_back(x);}return p;}
int main(int argc,char**argv){if(argc!=2)return 2;string id=argv[1];int n=I();
if(id=="cf1632e1"){while(n--){int k=I();for(int x:RootShortcutEccentricityProfile::profile(parents(k,edges(k-1))))cout<<x<<' ';cout<<'\n';}}
else if(id=="cf1000g"){int q=I();vector<uint32_t>a(n),w(n),c(n-1);for(auto&x:a)cin>>x;vector<Edge>e(n-1);for(int j=0;j<n-1;++j){e[j].first=I()-1;e[j].second=I()-1;cin>>c[j];}auto p=parents(n,e);for(int j=0;j<n-1;++j){auto[u,v]=e[j];w[p[u]==v?u:v]=c[j];}TwiceTraversableTreeRewards f(p,w,a);while(q--){int u=I()-1,v=I()-1;cout<<f.profit(u,v)<<'\n';}}
else if(id=="cf1325f"){auto a=LongCycleOrIndependentStations::find(n,edges(I()));cout<<(a.cycle?2:1)<<'\n';if(a.cycle)cout<<a.vertices.size()<<'\n';for(int v:a.vertices)cout<<v+1<<' ';}
else if(id=="cf1819c"){auto a=CyclicTwoHopTreeTour::tour(parents(n,edges(n-1)));if(!a)cout<<"No";else{cout<<"Yes\n";for(int v:*a)cout<<v+1<<' ';}}
else if(id=="cf1498f"){int k=I();auto p=parents(n,edges(n-1));vector<uint64_t>a(n);for(auto&x:a)cin>>x;for(bool y:FixedAncestorPileGameAllRoots::first_wins(p,a,k))cout<<y<<' ';}
else if(id=="cf1101d"){vector<uint32_t>a(n);for(auto&x:a)cin>>x;cout<<CommonDivisorTreeTrip::longest(parents(n,edges(n-1)),a);}
else if(id=="cf1172b")cout<<NoncrossingCircularTreePlacements::count(parents(n,edges(n-1)),998244353);
else if(id=="cf280c")cout<<setprecision(20)<<UniformSubtreeClearanceRounds::expected(parents(n,edges(n-1)));
else if(id=="cf1827d"){while(n--){int k=I();vector<int>p(k,-1);for(int j=1;j<k;++j)p[j]=I()-1;auto a=GrowingTreeDoubleCentroidDeficit::extra(p);for(int j=1;j<k;++j)cout<<a[j]<<' ';cout<<'\n';}}
else if(id=="cf1891f"){using G=GrowingTreeSubtreeCredits;while(n--){int k=I();vector<G::Event>e;while(k--){int what=I(),v=I()-1;if(what==1)e.push_back(G::Event::leaf(v));else e.push_back(G::Event::add(v,I()));}for(auto x:G::balances(e))cout<<x<<' ';cout<<'\n';}}
else return 3;
}
