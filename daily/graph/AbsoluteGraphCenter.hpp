#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/AbsoluteGraphCenter.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/AbsoluteGraphCenter.hpp.html

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Center of a weighted undirected graph, including points inside edges.
class AbsoluteGraphCenter {
public:
    using Weight=std::uint64_t;
    using Wide=__uint128_t;
    struct Edge { int u,v; Weight weight; };
    struct Center {
        Wide twice_radius;
        int vertex,edge; // edge == -1 at a vertex, vertex == -1 inside an edge
        Wide twice_offset; // measured from edges[edge].u
    };
    struct Tree { Center center; std::vector<int> edges; };

private:
    static constexpr Wide inf=~Wide(0);
    using Item=std::pair<Wide,int>;
    using Adj=std::vector<std::vector<std::pair<int,int>>>;
    std::vector<Edge> edges;
    Adj adj;
    struct Search { std::vector<Wide> dist; std::vector<int> parent; };

    Search dijkstra(std::span<const Item> seeds,int scale) const {
        Search a{std::vector<Wide>(adj.size(),inf),std::vector<int>(adj.size(),-1)};
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;
        for(auto [d,u]:seeds) if(d<a.dist[u]) {
            a.dist[u]=d;
            pending.emplace(d,u);
        }
        while(!pending.empty()) {
            auto [d,u]=pending.top(); pending.pop();
            if(d!=a.dist[u]) continue;
            for(auto [v,id]:adj[u]) {
                Wide next=d+Wide(edges[id].weight)*scale;
                if(next>=a.dist[v]) continue;
                a.dist[v]=next; a.parent[v]=id;
                pending.emplace(next,v);
            }
        }
        return a;
    }

public:
    AbsoluteGraphCenter(int n,std::vector<Edge> input) : edges(std::move(input)) {
        if(n<=0) throw std::invalid_argument("empty graph");
        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many graph edges");
        adj.resize(n);
        for(int id=0;id<int(edges.size());++id) {
            auto [u,v,w]=edges[id];
            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("edge endpoint");
            adj[u].emplace_back(v,id);
            adj[v].emplace_back(u,id);
        }
    }

    std::optional<Center> center(std::span<const int> terminals) const {
        if(terminals.empty()) throw std::invalid_argument("empty terminal set");
        const int n=int(adj.size());
        std::vector<int> labels(terminals.begin(),terminals.end());
        std::sort(labels.begin(),labels.end());
        labels.erase(std::unique(labels.begin(),labels.end()),labels.end());
        for(int v:labels) if(v<0 || v>=n) throw std::out_of_range("terminal vertex");
        const int k=int(labels.size());
        std::vector<std::vector<Wide>> dist;
        for(int v:labels) {
            const Item seed{0,v};
            auto d=dijkstra(std::span<const Item>(&seed,1),1).dist;
            if(d[labels.front()]==inf) return std::nullopt;
            dist.push_back(std::move(d));
        }
        Center best{inf,-1,-1,0};
        std::vector<std::vector<int>> order(n);
        for(int u=0;u<n;++u) if(dist[0][u]!=inf) {
            auto& row=order[u];
            row.resize(k);
            std::iota(row.begin(),row.end(),0);
            std::sort(row.begin(),row.end(),[&](int a,int b){return dist[a][u]>dist[b][u];});
            Wide radius=2*dist[row[0]][u];
            if(radius<best.twice_radius) best={radius,u,-1,0};
        }

        for(int id=0;id<int(edges.size());++id) {
            auto [u,v,weight]=edges[id];
            if(u==v || !weight || order[u].empty()) continue;
            const Wide w=weight, end=2*w;
            Wide prev_cut=0, prev_dv=0;
            bool switched=false;
            const auto& row=order[u];
            for(int i=0;i<k;) {
                Wide du=dist[row[i]][u],dv=0;
                do { dv=std::max(dv,dist[row[i++]][v]); }
                while(i<k && dist[row[i]][u]==du);
                if(switched && dv<=prev_dv) continue; // dominated terminal pair

                const Wide cut=dv+w-du;
                Wide x=prev_cut;
                Wide radius=2*du+x;
                if(switched) {
                    // Envelope on [prev_cut,cut] is max(flat_up+x,flat_down-x).
                    const Wide flat_up=2*du,flat_down=2*(w+prev_dv);
                    if(flat_down>flat_up) x=std::clamp((flat_down-flat_up)/2,prev_cut,cut);
                    radius=std::max(flat_up+x,flat_down-x);
                }
                if(x && x<end && radius<best.twice_radius)
                    best={radius,-1,id,x};
                switched=true;
                prev_cut=cut; prev_dv=dv;
            }
            // After the last switch all lines decrease, so the endpoint
            // already examined among the vertices is optimal on that tail.
        }
        return best;
    }

    std::optional<Tree> minimum_diameter_spanning_tree() const {
        std::vector<int> terminals(adj.size());
        std::iota(terminals.begin(),terminals.end(),0);
        auto c=center(terminals);
        if(!c) return std::nullopt;
        std::vector<Item> seeds;
        if(c->edge==-1) seeds.emplace_back(0,c->vertex);
        else {
            auto [u,v,w]=edges[c->edge];
            seeds.emplace_back(c->twice_offset,u);
            seeds.emplace_back(2*Wide(w)-c->twice_offset,v);
        }
        auto search=dijkstra(seeds,2);
        std::vector<int> result;
        int roots=0;
        for(int id:search.parent) {
            if(id==-1) ++roots;
            else result.push_back(id);
        }
        if(roots==2) result.push_back(c->edge);
        return Tree{*c,std::move(result)};
    }
};

} // namespace eez::daily
