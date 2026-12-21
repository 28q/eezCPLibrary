#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGGrundyGame.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DAGGrundyGame.hpp.html
#include "TopologicalSort.hpp"
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct GrundyTransition { int to; std::size_t edge; };
struct GrundyWinningMove { std::size_t token; int from,to; std::size_t edge; };

class DAGGrundyGame {
    using Id=std::size_t;
    std::vector<unsigned> value_;
    std::vector<std::vector<GrundyTransition>> lower_;

    void check(int v) const {
        if(v<0 || static_cast<Id>(v)>=value_.size()) throw std::out_of_range("Grundy position");
    }

public:
    DAGGrundyGame(int n,std::span<const std::pair<int,int>> edges) {
        if(n<0) throw std::invalid_argument("negative Grundy graph size");
        value_.resize(n);lower_.resize(n);
        std::vector<std::vector<int>> g(n);
        std::vector<std::vector<Id>> outgoing(n);
        for(Id i=0;i<edges.size();++i) {
            auto [u,v]=edges[i];check(u);check(v);
            g[u].push_back(v);outgoing[u].push_back(i);
        }
        const auto topo=topological_sort(g);
        if(!topo.acyclic()) throw std::invalid_argument("Grundy game requires a DAG");
        std::vector<int> stamp(n,-1);
        std::vector<GrundyTransition> witness(n);
        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it) {
            const int u=*it;
            for(Id e:outgoing[u]) {
                const int v=edges[e].second;
                const unsigned d=value_[v];
                if(stamp[d]!=u) {stamp[d]=u;witness[d]={v,e};}
            }
            unsigned d=0;
            while(stamp[d]==u) {lower_[u].push_back(witness[d]);++d;}
            value_[u]=d;
        }
    }

    unsigned grundy(int v) const {check(v);return value_[v];}
    const std::vector<unsigned>& values() const {return value_;}

    // Every strictly lower nimber is reachable in one move by the mex property.
    std::optional<GrundyTransition> reducing_move(int v,unsigned target) const {
        if(target>=grundy(v)) return std::nullopt;
        return lower_[v][target];
    }

    unsigned nim_sum(std::span<const int> tokens) const {
        unsigned result=0;
        for(int v:tokens) result^=grundy(v);
        return result;
    }

    std::optional<GrundyWinningMove> winning_move(std::span<const int> tokens) const {
        const unsigned sum=nim_sum(tokens);
        if(!sum) return std::nullopt;
        for(Id i=0;i<tokens.size();++i) {
            const int u=tokens[i];
            const unsigned target=value_[u]^sum;
            if(target<value_[u]) {
                const auto [v,e]=lower_[u][target];
                return GrundyWinningMove{i,u,v,e};
            }
        }
        throw std::logic_error("nonzero nim sum has no reduction");
    }
};
}  // namespace eez::daily
