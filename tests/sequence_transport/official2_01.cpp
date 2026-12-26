#include "daily/algorithm/FirstDeparturePassenger.hpp"
#include "daily/algorithm/ReciprocalDelayRoute.hpp"
#include "daily/algorithm/ForwardStationClosures.hpp"
#include "daily/algorithm/MovableHubStops.hpp"
#include <iostream>
#include <string>
int main(int argc,char** argv) {
    if(argc!=2)return 1;
    using namespace eez::daily;
    std::string mode=argv[1];int n,m;std::cin>>n>>m;
    if(mode=="abc212_f"){
        int q;std::cin>>q;std::vector<PassengerTrip> a(m);
        for(auto& [u,v,s,e]:a){std::cin>>u>>v>>s>>e;--u;--v;}
        FirstDeparturePassenger path(n,a);
        while(q--){int x,y,z;std::cin>>x>>y>>z;auto pos=path.observe(y-1,x,z);
            if(pos.trip<0)std::cout<<pos.station+1<<'\n';
            else std::cout<<a[pos.trip].from+1<<' '<<a[pos.trip].to+1<<'\n';
        }
    }else if(mode=="abc204_e"){
        std::vector<ReciprocalDelayArc> a;
        while(m--){int u,v,c,d;std::cin>>u>>v>>c>>d;--u;--v;a.push_back({u,v,c,d});a.push_back({v,u,c,d});}
        std::cout<<reciprocal_delay_arrival(n,a,0).back()<<'\n';
    }else if(mode=="abc291_f"){
        std::vector<std::pair<int,int>> a;
        for(int i=0;i<n;++i){std::string row;std::cin>>row;for(int k=0;k<m;++k)if(row[k]=='1')a.emplace_back(i,i+k+1);}
        auto z=forward_station_closures(n,a);
        for(int k=1;k<n-1;++k)std::cout<<z[k]<<' ';
    }else if(mode=="abc257_f"){
        std::vector<std::pair<int,int>> a;std::vector<int> loose;
        while(m--){int u,v;std::cin>>u>>v;if(u==0)loose.push_back(v-1);else a.emplace_back(u-1,v-1);}
        for(int d:movable_hub_stops(n,a,loose,0,n-1))std::cout<<d<<' ';
    }else return 1;
}
