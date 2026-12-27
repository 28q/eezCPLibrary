#include "daily/algorithm/ExactCountStationLampEdgeFlips.hpp"
#include "daily/algorithm/FairFrontRequeueSurvival.hpp"
#include "daily/algorithm/ProportionalTeamMergeWinCounts.hpp"
#include "daily/algorithm/NoncollinearThreeStopTreeTrips.hpp"
#include "daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp"
#include "daily/algorithm/ExactStepTreeStopWitness.hpp"
#include "daily/algorithm/OrderedTrainCouplingYard.hpp"
#include "daily/algorithm/MinimumFrustrationDeliveryOrder.hpp"
#include "daily/algorithm/LargestOtherTownTripExpense.hpp"
#include "daily/algorithm/NeighborBroadcastLabelHistory.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string key=argv[1];int n,m,k;
    auto edges=[&](int cnt){vector<P> e(cnt);for(auto&[a,b]:e){cin>>a>>b;--a;--b;}return e;};
    auto root=[&](const vector<P>& e){vector<V>g(n);for(auto[u,v]:e){g[u].push_back(v);g[v].push_back(u);}V p(n,-1),q{0};
        for(size_t i=0;i<q.size();++i){int v=q[i];for(int u:g[v])if(p[v]!=u){p[u]=v;q.push_back(u);}}return p;};
    if(key=="abc345_f"){cin>>n>>m>>k;auto z=exact_count_station_lamp_edge_flips(n,edges(m),k);if(!z)cout<<"No";else{cout<<"Yes\n"<<z->size()<<"\n";for(int i:*z)cout<<i+1<<" ";}}
    else if(key=="abc333_f"){cin>>n;for(auto p:fair_front_requeue_survival(n))cout<<p<<" ";}
    else if(key=="abc314_f"){cin>>n;for(auto a:proportional_team_merge_win_counts(n,edges(n-1)))cout<<a<<" ";}
    else if(key=="abc312_g"){cin>>n;cout<<noncollinear_three_stop_tree_trips(root(edges(n-1)));}
    else if(key=="abc309_d"){int left,right;cin>>left>>right>>m;cout<<longest_link_between_disjoint_networks(left+right,edges(m),0,left+right-1).length;}
    else if(key=="abc267_f"){cin>>n;auto p=root(edges(n-1));cin>>m;vector<pair<int,uint32_t>> q(m);for(auto&[u,d]:q){cin>>u>>d;--u;}for(int u:exact_step_tree_stop_witness(p,q))cout<<(u<0?-1:u+1)<<"\n";}
    else if(key=="abc225_d"){cin>>n>>m;OrderedTrainCouplingYard yard(n);while(m--){int op,x,y;cin>>op>>x;--x;if(op<3){cin>>y;--y;if(op==1)yard.couple(x,y);else yard.uncouple(x,y);}
            else{auto z=yard.train(x);cout<<z.size();for(int u:z)cout<<" "<<u+1;cout<<"\n";}}}
    else if(key=="abc256_e"){cin>>n;V want(n);vector<uint32_t>cost(n);for(int&v:want){cin>>v;--v;}for(auto&x:cost)cin>>x;cout<<minimum_frustration_delivery_order(want,cost).first;}
    else if(key=="abc222_f"){cin>>n;vector<P> e;vector<uint32_t> w0(n-1);for(int i=0;i<n-1;++i){int a,b;cin>>a>>b>>w0[i];e.emplace_back(a-1,b-1);}auto p=root(e);vector<uint32_t>w(n),f(n);
        for(int i=0;i<n-1;++i){auto[a,b]=e[i];w[p[a]==b?a:b]=w0[i];}for(auto&x:f)cin>>x;for(auto r:largest_other_town_trip_expense(p,w,f)){if(r)cout<<r->first;else cout<<-1;cout<<"\n";}}
    else if(key=="abc219_g"){cin>>n>>m>>k;auto e=edges(m);V seq(k);for(int& v:seq){cin>>v;--v;}vector<int64_t> initial(n);for(int v=0;v<n;++v)initial[v]=v+1;for(auto x:neighbor_broadcast_label_history(initial,e,seq).final)cout<<x<<" ";}
    else return 1;
}