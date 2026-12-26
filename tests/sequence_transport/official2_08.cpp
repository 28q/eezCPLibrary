#include "daily/algorithm/FirstCircularRelayTimes.hpp"
#include "daily/algorithm/FreeEndpointRequiredCityTour.hpp"
#include "daily/algorithm/TwoNewBarnLinks.hpp"
#include "daily/algorithm/ContestedPasturePlacement.hpp"
#include "daily/algorithm/WeightedBarnExitMeetings.hpp"
#include "daily/algorithm/BreedCompatibleLineRelay.hpp"
#include "daily/algorithm/DirectoryBaseTypingCost.hpp"
#include "daily/algorithm/OppositeParityJumpDistance.hpp"
#include "daily/algorithm/MinimumTraversalPotionRoute.hpp"
#include "daily/algorithm/ArrowLinePopulation.hpp"
#include <iostream>
#include <string>
using namespace std;using namespace eez::daily;using V=vector<int>;using P=pair<int,int>;
int main(int argc,char**argv){if(argc!=2)return 1;string s=argv[1];int n,m,k;
    if(s=="abc136_d"){string a;cin>>a;for(auto v:arrow_line_population(a,vector<uint64_t>(a.size(),1),a.size()*2+2).at)cout<<v<<" ";}
    else if(s=="abc214_c"){cin>>n;vector<uint64_t>f(n),d(n);for(auto&v:f)cin>>v;for(auto&v:d)cin>>v;for(auto x:first_circular_relay_times(d,f))cout<<x<<" ";}
    else if(s=="abc190_e"){cin>>n>>m;vector<P>e(m);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cin>>k;V r(k);for(int&v:r){cin>>v;--v;}auto a=required_city_tour(n,e,r);cout<<(a?a->first+1:-1);}
    else if(s=="usaco_twobarns"){cin>>k;while(k--){cin>>n>>m;vector<P>e(m);for(auto&[u,v]:e){cin>>u>>v;--u;--v;}cout<<two_new_barn_links(n,e,0,n-1)<<" ";}}
    else if(s=="usaco_closest"){cin>>n>>m>>k;vector<pair<int32_t,uint32_t>>a(n);for(auto&[x,w]:a)cin>>x>>w;vector<int32_t>r(m);for(auto&x:r)cin>>x;cout<<contested_pasture_placement(a,r,k);}
    else if(s=="usaco_meetings"){cin>>n>>m;vector<BarnWalker>a(n);for(auto&[x,w,d]:a)cin>>w>>x>>d;cout<<weighted_barn_exit_meetings(m,a).meetings;}
    else if(s=="usaco_telephone"){cin>>n>>k;V b(n);for(auto&v:b){cin>>v;--v;}vector<V>a(k,V(k));for(auto&r:a){string t;cin>>t;for(int i=0;i<k;++i)r[i]=t[i]-'0';}
        auto ans=breed_compatible_line_relay(b,a);if(ans)cout<<*ans;else cout<<-1;}
    else if(s=="usaco_dir"){cin>>n;V p(n,-1);vector<uint32_t>l(n);for(int i=0;i<n;++i){string name;cin>>name>>k;l[i]=static_cast<uint32_t>(name.size());while(k--){int v;cin>>v;p[v-1]=i;}}cout<<directory_base_typing_cost(p,l).cost;}
    else if(s=="cf1272e"){cin>>n;vector<uint32_t>a(n);for(auto&v:a)cin>>v;for(int x:opposite_parity_jump_distance(a))cout<<x<<" ";}
    else if(s=="usaco_potions"){cin>>n;V a(n),p(n,-1);for(int&v:a){cin>>v;--v;}vector<V>g(n);for(int i=1;i<n;++i){int u,v;cin>>u>>v;g[u-1].push_back(v-1);g[v-1].push_back(u-1);}
        V todo{0};for(size_t i=0;i<todo.size();++i)for(int v:g[todo[i]])if(v!=p[todo[i]]){p[v]=todo[i];todo.push_back(v);}
        cout<<minimum_traversal_potion_route(p,a).collected;}
    else return 1;
}
