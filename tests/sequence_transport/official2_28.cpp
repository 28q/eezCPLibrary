#include "daily/algorithm/SameGenerationAncestorCohorts.hpp"
#include "daily/algorithm/DownstreamFillUpstreamDrain.hpp"
#include "daily/algorithm/SingleRoadRemovalsForTwoZones.hpp"
#include "daily/algorithm/FarthestTourAfterStationExclusions.hpp"
#include "daily/algorithm/AcyclicFunctionalRoadReversals.hpp"
#include "daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp"
#include "daily/algorithm/HistoricalUpwardDocumentItineraries.hpp"
#include "daily/algorithm/EditableRandomThreeStopPerimeter.hpp"
#include "daily/algorithm/RewindClockStationCoverTour.hpp"
#include "daily/algorithm/AlternatingDepthSubtreeCredits.hpp"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;using namespace eez::daily;using E=pair<int,int>;
int I(){int x;cin>>x;return x;}
vector<E> edges(int m){vector<E> e;while(m--){int a=I()-1,b=I()-1;e.emplace_back(a,b);}return e;}
vector<int> root(int n,const vector<E>&e){vector<vector<int>>g(n);for(auto[a,b]:e){g[a].push_back(b);g[b].push_back(a);}vector<int>p(n,-1),q{0};for(size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(v!=p[q[i]]){p[v]=q[i];q.push_back(v);}return p;}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    string id=argv[1];
    if(id=="cf208e"){int n=I();vector<int> p(n);for(auto&v:p)v=I()-1;SameGenerationAncestorCohorts f(p);int q=I();while(q--){int v=I()-1,k=I();cout<<f.count(v,k)<<' ';}}
    else if(id=="cf343d"){int n=I();auto p=root(n,edges(n-1));DownstreamFillUpstreamDrain w(p);int k=I();while(k--){int op=I(),v=I()-1;if(op==1)w.fill(v);else if(op==2)w.drain(v);else cout<<w.full(v)<<'\n';}}
    else if(id=="cf19e"){int n=I(),m=I();auto a=SingleRoadRemovalsForTwoZones::solve(n,edges(m));cout<<a.size()<<'\n';for(int x:a)cout<<x+1<<' ';}
    else if(id=="cf1904e"){int n=I(),q=I();FarthestTourAfterStationExclusions t(root(n,edges(n-1)));while(q--){int v=I()-1,k=I();vector<int>a(k);for(auto&x:a)x=I()-1;cout<<t.query(v,a).distance<<'\n';}}
    else if(id=="cf711d"){int n=I();vector<int>a(n);for(auto&x:a)x=I()-1;cout<<AcyclicFunctionalRoadReversals::count(a,1000000007);}
    else if(id=="cf1363e"){int n=I();vector<uint32_t>w(n);vector<int>a(n),b(n);for(int j=0;j<n;++j)cin>>w[j]>>a[j]>>b[j];auto r=BinaryCargoSubtreeReshuffleCost::solve(root(n,edges(n-1)),w,a,b);if(r)cout<<*r;else cout<<-1;}
    else if(id=="cf466e"){using R=HistoricalUpwardDocumentItineraries;using T=R::Event;int n=I(),k=I();vector<T>a;while(k--){int op=I(),x=I()-1;if(op==1)a.push_back(T::link(x,I()-1));else if(op==2)a.push_back(T::dispatch(x));else a.push_back(T::ask(x,I()-1));}for(bool v:R::solve(n,a))cout<<(v?"YES\n":"NO\n");}
    else if(id=="cf500d"){int n=I();vector<E>e;vector<uint32_t>w(n-1),weight(n);for(int i=0;i<n-1;++i){int a=I()-1,b=I()-1;cin>>w[i];e.emplace_back(a,b);}
        auto p=root(n,e);vector<int>v(n-1);for(int i=0;i<n-1;++i){auto[a,b]=e[i];v[i]=p[a]==b?a:b;weight[v[i]]=w[i];}
        EditableRandomThreeStopPerimeter f(p,weight);int k=I();cout<<setprecision(15);while(k--){int j=I()-1;f.set(v[j],I());cout<<f.expectation()<<'\n';}}
    else if(id=="cf1340d"){int n=I();auto z=RewindClockStationCoverTour::solve(root(n,edges(n-1)));cout<<z.visits.size()<<'\n';for(auto[u,t]:z.visits)cout<<u+1<<' '<<t<<'\n';}
    else if(id=="cf383c"){int n=I(),q=I();vector<int32_t>a(n);for(auto&v:a)cin>>v;AlternatingDepthSubtreeCredits c(root(n,edges(n-1)),a);
        while(q--){int op=I(),v=I()-1;if(op==1)c.add(v,I());else cout<<c.get(v)<<'\n';}}
    else return 2;
}
