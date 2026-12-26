#include "daily/algorithm/DailyRelayRadius.hpp"
#include "daily/algorithm/BoosterCheckpointTour.hpp"
#include "daily/algorithm/SignedTreeItinerary.hpp"
#include <iostream>
#include <iomanip>
#include <string>
int main(int argc,char**argv){if(argc!=2)return 1;
    using namespace eez::daily;std::string mode=argv[1];int n,m;std::cin>>n>>m;
    if(mode=="abc307_f"){
        std::vector<DailyRelayRoad> e(m);for(auto& [a,b,w]:e){std::cin>>a>>b>>w;--a;--b;}
        int k;std::cin>>k;std::vector<int>s(k);for(int& v:s){std::cin>>v;--v;}
        int d;std::cin>>d;std::vector<std::uint32_t> budgets(d);for(auto& x:budgets)std::cin>>x;
        for(int a:daily_relay_radius(n,e,s,budgets))std::cout<<a<<'\n';
    }else if(mode=="abc274_e"){
        std::vector<std::pair<int,int>> a(n),b(m);
        for(auto* ar:{&a,&b})for(auto& [x,y]:*ar)std::cin>>x>>y;
        std::cout<<std::setprecision(16)<<booster_checkpoint_tour(a,b)<<'\n';
    }else if(mode=="abc222_e"){
        int k;std::cin>>k;std::vector<int> route(m);for(int& x:route){std::cin>>x;--x;}
        std::vector<std::pair<int,int>> edges(n-1);for(auto& [u,v]:edges){std::cin>>u>>v;--u;--v;}
        HeavyLightDecomposition h(n,edges);std::cout<<signed_tree_itinerary(h,route,k,998244353,100000)<<'\n';
    }else return 1;
}
