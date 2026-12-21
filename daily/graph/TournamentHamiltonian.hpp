#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TournamentHamiltonian.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html
#include <array>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// beats(a,b) represents one orientation for each distinct unordered pair.
template<class Beats>
std::vector<int> tournament_hamiltonian_path(int n,Beats beats) {
    if (n<0) throw std::invalid_argument("negative tournament size");
    std::vector<int> path;
    path.reserve(n);
    for (int v=0;v<n;++v) {
        std::size_t lo=0,hi=path.size();
        while (lo<hi) {
            const auto mid=lo+(hi-lo)/2;
            if (beats(path[mid],v)) lo=mid+1; else hi=mid;
        }
        path.insert(path.begin()+lo,v);
    }
    return path;
}

template<class Beats>
std::optional<std::vector<int>> tournament_hamiltonian_cycle(int n,Beats beats) {
    const auto path=tournament_hamiltonian_path(n,[&](int a,int b){return beats(a,b);});
    if (n<3) return std::nullopt;
    int end=n-1;
    while (end>=2 && !beats(path[end],path.front())) --end;
    if (end<2) return std::nullopt;
    std::vector<int> cycle(path.begin(),path.begin()+end+1),incoming(n);
    std::vector<bool> inside(n);
    for (int v:cycle) inside[v]=true;
    for (int v=0;v<n;++v) if (!inside[v])
        for (int u:cycle) incoming[v]+=int(beats(u,v));
    auto enter=[&](int u) {
        inside[u]=true;
        for (int v=0;v<n;++v) if (!inside[v]) incoming[v]+=int(beats(u,v));
    };
    while (cycle.size()<path.size()) {
        const auto len=cycle.size();
        int mixed=-1;
        std::vector<int> above,below;
        for (int v=0;v<n;++v) if (!inside[v]) {
            if (!incoming[v]) above.push_back(v);
            else if (static_cast<std::size_t>(incoming[v])==len) below.push_back(v);
            else { mixed=v; break; }
        }
        if (mixed!=-1) {
            for (std::size_t i=0;i<len;++i) if (beats(cycle[i],mixed) && beats(mixed,cycle[(i+1)%len])) {
                cycle.insert(cycle.begin()+i+1,mixed); enter(mixed); break;
            }
            continue;
        }
        int a=-1,b=-1;
        for (int x:below) {
            for (int y:above) if (beats(x,y)) { a=x;b=y; break; }
            if (a!=-1) break;
        }
        if (a==-1) return std::nullopt;
        const std::array pair{a,b};
        cycle.insert(cycle.begin()+1,pair.begin(),pair.end());
        enter(a); enter(b);
    }
    return cycle;
}
}  // namespace eez::daily
