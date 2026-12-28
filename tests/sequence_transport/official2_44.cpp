#include "daily/algorithm/AlternatingJumpTollProfile.hpp"
#include "daily/algorithm/PrescribedHeightDiameterTree.hpp"
#include "daily/algorithm/EqualThirdsTreeCuts.hpp"
#include "daily/algorithm/RootPathOneOmissionGcd.hpp"
#include "daily/algorithm/MeetingHubFlightWindow.hpp"
#include "daily/algorithm/TotalTreePathLabelRange.hpp"
#include "daily/algorithm/EvenDegreeTreeErasure.hpp"
#include "daily/algorithm/UniqueMstUnitFareRaises.hpp"
#include "daily/algorithm/SubtreeMostFrequentLabelSums.hpp"
#include "daily/algorithm/ProperIntervalCrossingTree.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;
vector<int> root(int n){vector<vector<int>> g(n);for(int i=1,u,v;i<n;++i){cin>>u>>v;--u;--v;g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-2),q{0};p[0]=-1;for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(p[v]==-2){p[v]=q[i];q.push_back(v);}return p;}
template<class T>vector<T> readv(int n){vector<T>a(n);for(auto&x:a)cin>>x;return a;}
int main(int argc,char**argv){if(argc!=2)return 1;string id=argv[1];int n;cin>>n;
if(id=="cf283b"){for(auto x:AlternatingJumpTollProfile::totals(readv<uint32_t>(n-1)))if(x)cout<<*x<<'\n';else cout<<-1<<'\n';}
else if(id=="cf639b"){int d,h;cin>>d>>h;auto q=PrescribedHeightDiameterTree::build(n,d,h);if(!q)cout<<-1;else for(int i=1;i<n;++i)cout<<(*q)[i]+1<<' '<<i+1<<'\n';}
else if(id=="cf767c"){vector<int>p(n);vector<int32_t>a(n);for(int i=0;i<n;++i){cin>>p[i]>>a[i];--p[i];}auto x=EqualThirdsTreeCuts::choose(p,a);if(x)cout<<x->first+1<<' '<<x->second+1;else cout<<-1;}
else if(id=="cf842c"){auto a=readv<uint32_t>(n);for(auto v:RootPathOneOmissionGcd::maximum(root(n),a))cout<<v<<' ';}
else if(id=="cf853b"){int m,k;cin>>m>>k;vector<MeetingHubFlightWindow::Flight>f;while(m--){int day,u,v;uint32_t w;cin>>day>>u>>v>>w;f.push_back({day,max(u,v)-1,v==0,w});}auto z=MeetingHubFlightWindow::minimum(n,k,f);if(z)cout<<*z;else cout<<-1;}
else if(id=="cf915f"){auto a=readv<int32_t>(n);cout<<TotalTreePathLabelRange::sum(root(n),a);}
else if(id=="cf963b"){auto p=readv<int>(n);for(int&v:p)--v;auto z=EvenDegreeTreeErasure::order(p);if(!z)cout<<"NO";else{cout<<"YES\n";for(int v:*z)cout<<v+1<<'\n';}}
else if(id=="cf1108f"){int m;cin>>m;vector<UniqueMstUnitFareRaises::Edge>e(m);for(auto&[u,v,w]:e){cin>>u>>v>>w;--u;--v;}cout<<UniqueMstUnitFareRaises::plan(n,e).raise.size();}
else if(id=="cf600e"){auto a=readv<int32_t>(n);for(auto x:SubtreeMostFrequentLabelSums::sums(root(n),a))cout<<x<<' ';}
else if(id=="cf1278d"){vector<ProperIntervalCrossingTree::Interval>a(n);for(auto&[u,v]:a)cin>>u>>v;cout<<(ProperIntervalCrossingTree::is_tree(a)?"YES":"NO");}
else return 2;
}
