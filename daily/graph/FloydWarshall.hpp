#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FloydWarshall.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class FloydWarshall {
public:
    struct Edge { int from, to; long long cost; };
    enum class State { unreachable, finite, negative_infinity };

private:
    std::vector<std::vector<std::optional<long long>>> dist_;
    std::vector<std::vector<int>> next_;
    void check(int u, int v) const {
        if (u < 0 || v < 0 || u >= size() || v >= size())
            throw std::out_of_range("Floyd-Warshall vertex");
    }
    static long long add(long long x,long long y) {
        if ((y > 0 && x > std::numeric_limits<long long>::max()-y) ||
            (y < 0 && x < std::numeric_limits<long long>::min()-y))
            throw std::overflow_error("Floyd-Warshall distance overflow");
        return x+y;
    }

public:
    FloydWarshall(int n, std::span<const Edge> edges) {
        if (n < 0) throw std::invalid_argument("negative graph size");
        dist_.assign(n, std::vector<std::optional<long long>>(n));
        next_.assign(n, std::vector<int>(n,-1));
        for (int i=0;i<n;++i) { dist_[i][i]=0; next_[i][i]=i; }
        for (auto [u,v,w]:edges) {
            check(u,v);
            if (!dist_[u][v] || w < *dist_[u][v]) {
                dist_[u][v]=w; next_[u][v]=v;
            }
        }
        std::vector<std::vector<int>> adj(n), rev(n);
        for (int u=0;u<n;++u) for (int v=0;v<n;++v) if (u!=v && dist_[u][v]) {
            adj[u].push_back(v); rev[v].push_back(u);
        }
        std::vector<int> bad;
        for (int k=0;k<n;++k) {
            // Do not use a negative closed walk as an intermediate pivot:
            // repeatedly reusing it would amplify distances spuriously.
            if (*dist_[k][k]<0) { bad.push_back(k); continue; }
            for (int u=0;u<n;++u) if (dist_[u][k]) {
                const auto a=*dist_[u][k];
                for (int v=0;v<n;++v) if (dist_[k][v]) {
                    auto d=add(a,*dist_[k][v]);
                    if (!dist_[u][v] || d < *dist_[u][v]) {
                        dist_[u][v]=d; next_[u][v]=next_[u][k];
                    }
                }
            }
        }
        const auto reachable=[&](int s,const auto& g) {
            std::vector<bool> seen(n);
            std::vector<int> queue{s};
            seen[s]=true;
            for (std::size_t i=0;i<queue.size();++i)
                for (int v:g[queue[i]]) if (!seen[v]) {
                    seen[v]=true; queue.push_back(v);
                }
            return seen;
        };
        for (int k:bad) {
            auto from=reachable(k,adj), to=reachable(k,rev);
            for (int u=0;u<n;++u) if (to[u])
                for (int v=0;v<n;++v) if (from[v]) next_[u][v]=-2;
        }
    }

    int size() const { return int(dist_.size()); }

    State state(int u,int v) const {
        check(u,v);
        return next_[u][v]==-2 ? State::negative_infinity :
               next_[u][v]==-1 ? State::unreachable : State::finite;
    }

    std::optional<long long> distance(int u,int v) const {
        return state(u,v)==State::finite ? dist_[u][v] : std::nullopt;
    }

    std::vector<int> path(int u,int v) const {
        if (state(u,v)!=State::finite) return {};
        std::vector<int> p{u};
        while (u!=v) { u=next_[u][v]; p.push_back(u); }
        return p;
    }
};

} // namespace eez::daily
