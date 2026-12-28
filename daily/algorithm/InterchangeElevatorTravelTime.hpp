#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InterchangeElevatorTravelTime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/InterchangeElevatorTravelTime.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <map>
#include <optional>

namespace eez::daily {
struct InterchangeElevatorTravelTime {
    struct Lift{std::uint16_t seconds_per_floor;std::vector<std::uint16_t> stops;};
    static std::optional<std::int64_t> minimum(std::vector<Lift> lifts,std::uint16_t from,std::uint16_t to,std::uint32_t transfer=60) {
        if(from==to)return 0;
        using namespace transport_detail;WeightedDigraph g;std::map<std::uint16_t,int> hub;std::vector<int>sources;
        auto node=[&](){if(g.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("elevator states");int i=size(g.size());g.emplace_back();return i;};
        for(auto& [sec,stops]:lifts){std::sort(stops.begin(),stops.end());stops.erase(std::unique(stops.begin(),stops.end()),stops.end());
            int previous=-1;std::uint16_t last=0;for(auto level:stops){auto h=hub.find(level);if(h==hub.end())h=hub.emplace(level,node()).first;
                int v=node();g[v].push_back({h->second,0});g[h->second].push_back({v,transfer});if(level==from)sources.push_back(v);
                if(previous>=0){std::int64_t time=std::int64_t(level-last)*sec;g[previous].push_back({v,time});g[v].push_back({previous,time});}last=level;previous=v;}}
        auto it=hub.find(to);if(it==hub.end())return std::nullopt;
        return dijkstra(g,sources).dist[it->second];
    }
};
} // namespace eez::daily
