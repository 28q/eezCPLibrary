#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FundamentalCycles.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/FundamentalCycles.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class FundamentalCycles {
    using Id=std::size_t;
    std::vector<std::pair<int,int>> edges_;
    std::vector<int> parent_,depth_;
    std::vector<Id> incoming_,basis_;
    std::vector<bool> tree_;
    void check(int v) const {
        if (v<0 || Id(v)>=parent_.size()) throw std::out_of_range("cycle-space vertex");
    }

public:
    struct Cycle {
        // The closing vertex is not repeated.
        std::vector<int> vertices;
        std::vector<Id> edges;
    };

    FundamentalCycles(int n,std::span<const std::pair<int,int>> edges)
        :edges_(edges.begin(),edges.end()) {
        if (n<0) throw std::invalid_argument("negative graph size");
        parent_.assign(n,-2); depth_.resize(n); incoming_.resize(n);
        tree_.resize(edges.size());
        std::vector<std::vector<Id>> adjacency(n);
        for (Id i=0;i<edges.size();++i) {
            auto [u,v]=edges[i]; check(u); check(v);
            adjacency[u].push_back(i); adjacency[v].push_back(i);
        }
        std::vector<int> queue;
        for (int s=0;s<n;++s) if (parent_[s]==-2) {
            parent_[s]=-1; queue.clear(); queue.push_back(s);
            for (Id j=0;j<queue.size();++j) {
                int u=queue[j];
                for (Id i:adjacency[u]) {
                    auto [a,b]=edges[i];
                    int v=u==a ? b:a;
                    if (parent_[v]!=-2) continue;
                    parent_[v]=u; depth_[v]=depth_[u]+1; incoming_[v]=i;
                    tree_[i]=true; queue.push_back(v);
                }
            }
        }
        for (Id i=0;i<edges.size();++i) if (!tree_[i]) basis_.push_back(i);
    }

    const std::vector<Id>& basis_edges() const { return basis_; }
    bool is_tree_edge(Id e) const { return tree_.at(e); }

    std::optional<Cycle> cycle(Id e) const {
        if (is_tree_edge(e)) return std::nullopt;
        auto [a,b]=edges_[e];
        Cycle c{{a},{e}};
        if (a==b) return c;
        std::vector<int> right;
        std::vector<Id> edges_right;
        int u=b,v=a;
        while (u!=v) {
            if (depth_[u]>=depth_[v]) {
                c.vertices.push_back(u); c.edges.push_back(incoming_[u]);
                u=parent_[u];
            } else {
                right.push_back(v); edges_right.push_back(incoming_[v]);
                v=parent_[v];
            }
        }
        c.vertices.push_back(u);
        c.vertices.insert(c.vertices.end(),right.rbegin(),right.rend());
        c.vertices.pop_back(); // do not repeat a when the path closes
        c.edges.insert(c.edges.end(),edges_right.rbegin(),edges_right.rend());
        return c;
    }
};

} // namespace eez::daily
