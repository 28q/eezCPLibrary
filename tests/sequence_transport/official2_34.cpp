#include "daily/algorithm/OneWayRingOrientationCost.hpp"
#include "daily/algorithm/StationRetirementDistanceTotals.hpp"
#include "daily/algorithm/MutuallyReachableDepotInstallations.hpp"
#include "daily/algorithm/SingleCompanyConnectivityCounts.hpp"
#include "daily/algorithm/SubtreeDepthStationPalindrome.hpp"
#include "daily/algorithm/AllRootedDepotSubtreeCentroids.hpp"
#include "daily/algorithm/SingleRootSuccessorRepairs.hpp"
#include "daily/algorithm/DisjointWholeDepotSubtrees.hpp"
#include "daily/algorithm/TwoHopRootShortcutCoverage.hpp"
#include "daily/algorithm/SharedRouteMaskShortestCycle.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;int I(){int x;cin>>x;return x;}
vector<E> edges(int m){vector<E>e(m);for(auto&[u,v]:e){u=I()-1;v=I()-1;}return e;}
vector<int> tree(int n){vector<vector<int>>g(n);for(auto[u,v]:edges(n-1)){g[u].push_back(v);g[v].push_back(u);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
vector<int> parents(int n){vector<int>p(n,-1);for(int i=1;i<n;++i)p[i]=I()-1;return p;}
int main(int argc,char** argv){if(argc!=2)return 2;string id=argv[1];int n=I();
    if(id=="cf24a"){vector<OneWayRingOrientationCost::Road>e(n);for(auto&[u,v,w]:e){u=I()-1;v=I()-1;cin>>w;}cout<<OneWayRingOrientationCost::minimum(n,e).cost;}
    else if(id=="cf295b"){vector<vector<uint32_t>>w(n,vector<uint32_t>(n));for(auto&r:w)for(auto&x:r)cin>>x;vector<int>p(n);for(int&x:p)x=I()-1;for(auto v:StationRetirementDistanceTotals::totals(w,p))cout<<v<<' ';}
    else if(id=="cf427c"){vector<uint32_t>w(n);for(auto&x:w)cin>>x;auto e=edges(I());auto a=MutuallyReachableDepotInstallations::minimum(w,e);cout<<a.total<<' '<<a.ways;}
    else if(id=="cf506d"){int m=I();vector<SingleCompanyConnectivityCounts::Road>e(m);for(auto&[a,b,c]:e){a=I()-1;b=I()-1;c=I();}auto q=edges(I());for(int v:SingleCompanyConnectivityCounts::count(n,e,q))cout<<v<<'\n';}
    else if(id=="cf570d"){int q=I();auto p=parents(n);string s;cin>>s;vector<int>v;for(char c:s)v.push_back(c-'a');SubtreeDepthStationPalindrome a(p,v);while(q--){int u=I()-1,d=I()-1;cout<<(a.can(u,d)?"Yes":"No")<<'\n';}}
    else if(id=="cf685b"){int q=I();auto a=AllRootedDepotSubtreeCentroids::centroids(parents(n));while(q--)cout<<a[I()-1]+1<<'\n';}
    else if(id=="cf698b"){vector<int>p(n);for(int&x:p)x=I()-1;auto a=SingleRootSuccessorRepairs::repair(p);cout<<a.changed.size()<<'\n';for(int x:a.next)cout<<x+1<<' ';}
    else if(id=="cf743d"){vector<int32_t>w(n);for(auto&x:w)cin>>x;auto p=tree(n);auto a=DisjointWholeDepotSubtrees::maximum(p,w);if(a)cout<<a->sum;else cout<<"Impossible";}
    else if(id=="cf1029e")cout<<TwoHopRootShortcutCoverage::endpoints(tree(n)).size();
    else if(id=="cf1205b"){vector<uint64_t>w(n);for(auto&x:w)cin>>x;cout<<SharedRouteMaskShortestCycle::length(w).value_or(-1);}
    else return 2;
}