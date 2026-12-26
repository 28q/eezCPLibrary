#include "daily/algorithm/BoundedDiameterRoadCutCount.hpp"
#include "daily/algorithm/RootConnectedUnitClearing.hpp"
#include "daily/algorithm/AlternatingDepthSubtreeFlips.hpp"
#include "daily/algorithm/RootResetHeightBudget.hpp"
#include "daily/algorithm/LargestSmallestCutRegion.hpp"
#include "daily/algorithm/MaximumLeafRemovalMileage.hpp"
#include "daily/algorithm/OneHubMonochromeBranches.hpp"
#include "daily/algorithm/AlternatingTreeTagSurvival.hpp"
#include "daily/algorithm/SingleRewireCentroidCandidates.hpp"
#include "daily/algorithm/CyclicTimetableTaskSpan.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){
    if(argc!=2)return 1;
    string key=argv[1];int n,k,m,test=1;
    if(key=="cf1739d" || key=="cf1946c" || key=="cf1863e")cin>>test;
    auto root=[&](int N){vector<V>g(N);for(int j=1;j<N;++j){int x,y;cin>>x>>y;--x;--y;g[x].push_back(y);g[y].push_back(x);}
        V q{0},p(N,-1);for(size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(u!=p[q[i]]){p[u]=q[i];q.push_back(u);}
        return p;};
    for(int z=0;z<test;++z){
        if(key=="cf1499f"){cin>>n>>k;auto p=root(n);cout<<bounded_diameter_road_cut_count(p,k,998244353);}
        else if(key=="cf274b"){cin>>n;auto p=root(n);vector<int32_t>w(n);for(auto&v:w)cin>>v;cout<<root_connected_unit_clearing(p,w).moves();}
        else if(key=="cf429a"){cin>>n;auto p=root(n);V a(n),b(n);for(auto&v:a)cin>>v;for(auto&v:b)cin>>v;auto ops=alternating_depth_subtree_flips(p,a,b);
            for(int r:ops){for(int v=0;v<n;++v){int u=v,d=0;while(u>=0 && u!=r){u=p[u];++d;}if(u==r && d%2==0)a[v]^=1;}}assert(a==b);cout<<ops.size();}
        else if(key=="cf1739d"){cin>>n>>k;V p(n,-1);for(int j=1;j<n;++j){cin>>p[j];--p[j];}auto ans=root_reset_height_budget(p,k);assert(int(ans.reset.size())<=k);
            for(int v:ans.reset)p[v]=0;
            V d(n);for(int v=1;v<n;++v)d[v]=d[p[v]]+1;
            assert(*max_element(d.begin(),d.end())==ans.height);cout<<ans.height;}
        else if(key=="cf1946c"){cin>>n>>k;auto p=root(n);auto ans=largest_smallest_cut_region(p,k);assert(int(ans.cut_child.size())==k);V cut(n),sz(n);
            for(int v:ans.cut_child){assert(!cut[v]);cut[v]=1;}
            for(int v=0;v<n;++v){int u=v;while(p[u]>=0&&!cut[u])u=p[u];++sz[u];}for(int x:sz)assert(!x || x>=ans.minimum_size);cout<<ans.minimum_size;}
        else if(key=="cf911f"){cin>>n;auto p=root(n);auto ans=maximum_leaf_removal_mileage(p);V deg(n),gone(n);uint64_t gain=0;
            for(int j=1;j<n;++j){++deg[j];++deg[p[j]];}assert(int(ans.moves.size())==n-1);
            for(auto[u,v]:ans.moves){assert(!gone[u]&&!gone[v]&&deg[u]==1&&deg[v]==1&&u!=v);V dist(n,-1);int x=0;
                for(int j=u;j!=-1;j=p[j])dist[j]=x++;
                int j=v,y=0;while(dist[j]<0){j=p[j];++y;}gain+=dist[j]+y;
                gone[u]=1;if(p[u]>=0&&!gone[p[u]])--deg[p[u]];for(int z2=0;z2<n;++z2)if(!gone[z2]&&p[z2]==u)--deg[z2];}
            assert(gain==ans.mileage);cout<<gain;}
        else if(key=="cf763a"){cin>>n;auto p=root(n);V c(n);for(int&v:c)cin>>v;auto ans=one_hub_monochrome_branches(p,c);
            if(ans.empty())cout<<"NO";else{for(int v=1;v<n;++v)if(c[v]!=c[p[v]])for(int r:ans)assert(r==v||r==p[v]);cout<<"YES";}}
        else if(key=="abc148_f"){int a,b;cin>>n>>a>>b;auto p=root(n);cout<<alternating_tree_tag_survival(p,a-1,b-1);}
        else if(key=="cf708c"){cin>>n;auto p=root(n);for(int v:single_rewire_centroid_candidates(p))cout<<v<<" ";}
        else if(key=="cf1863e"){uint32_t cycle;cin>>n>>m>>cycle;vector<uint32_t>h(n);for(auto&v:h)cin>>v;vector<P>e(m);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}
            auto ans=cyclic_timetable_task_span(cycle,h,e);for(int i=0;i<n;++i)assert(ans.time[i]%cycle==h[i]);for(auto[a,b]:e)assert(ans.time[a]<=ans.time[b]);
            auto [it,jt]=minmax_element(ans.time.begin(),ans.time.end());assert(*jt-*it==ans.span);cout<<ans.span;}
        else return 1;
        cout<<"\n";
    }
}
