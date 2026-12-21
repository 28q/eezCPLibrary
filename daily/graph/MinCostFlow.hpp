#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinCostFlow.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class MinCostFlow {
    using Int = long long;
    using Id = std::size_t;
    static constexpr Int lo=std::numeric_limits<Int>::min(), hi=std::numeric_limits<Int>::max();
    struct Arc { int to; Int cap,cost; };
    std::vector<std::vector<Id>> adj_;
    std::vector<Arc> arc_;

    void check(int v) const {
        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range("min-cost flow vertex");
    }
    static Int add(Int a,Int b) {
        if ((b>0 && a>hi-b) || (b<0 && a<lo-b))
            throw std::overflow_error("min-cost flow addition overflow");
        return a+b;
    }
    static Int subtract(Int a,Int b) {
        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))
            throw std::overflow_error("min-cost flow difference overflow");
        return a-b;
    }
    // Evaluate a+b-c without rejecting cancellable intermediate overflow.
    static Int reweight(Int a,Int b,Int c) {
        if ((a<0)==(b<0) && (a<0)==(c<0))
            return add(subtract(a,c),b);
        return subtract(add(a,b),c);
    }
    static Int product(Int d,Int n) {
        if (d<lo/n || d>hi/n) throw std::overflow_error("min-cost flow product overflow");
        return d*n;
    }

public:
    struct Edge { int from,to; Int capacity,flow,cost; };
    struct Point { Int flow,cost; };

    explicit MinCostFlow(int n) {
        if (n<0) throw std::invalid_argument("negative graph size");
        adj_.resize(n);
    }

    Id add_edge(int u,int v,Int cap,Int cost) {
        check(u); check(v);
        if (cap<0 || cost==lo) throw std::invalid_argument("invalid capacity or cost");
        Id i=arc_.size();
        adj_[u].push_back(i); adj_[v].push_back(i+1);
        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});
        return i/2;
    }

    Id edge_count() const { return arc_.size()/2; }
    Edge edge(Id i) const {
        if (i>=edge_count()) throw std::out_of_range("min-cost flow edge");
        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];
        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};
    }

    // Additional flow/cost from the current residual graph. Consecutive
    // augmentations of equal marginal cost are coalesced into one segment.
    std::vector<Point> slope(int s,int t,Int limit) {
        check(s); check(t);
        if (s==t || limit<0) throw std::invalid_argument("invalid terminals or limit");
        std::vector<Point> curve{{0,0}};
        if (limit==0) return curve;
        const int n=int(adj_.size());
        std::vector<Int> h(n);
        if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0; })) {
            // Shortest distances from an implicit super-source to all vertices.
            for (int step=0;step<n;++step) {
                bool changed=false;
                for (Id i=0;i<arc_.size();++i) {
                    int u=arc_[i^1].to;
                    auto [v,c,w]=arc_[i];
                    if (c==0) continue;
                    Int candidate=add(h[u],w);
                    if (candidate<h[v]) {
                        if (step==n-1) throw std::invalid_argument("negative residual cycle");
                        h[v]=candidate; changed=true;
                    }
                }
                if (!changed) break;
            }
        }
        std::vector<std::optional<Int>> d(n);
        std::vector<Id> prev(n);
        std::optional<Int> last;
        Int f=0,cost=0;
        while (f<limit) {
            std::fill(d.begin(),d.end(),std::nullopt);
            using Node=std::pair<Int,int>;
            std::priority_queue<Node,std::vector<Node>,std::greater<Node>> q;
            d[s]=0; q.emplace(0,s);
            while (!q.empty()) {
                auto [du,u]=q.top(); q.pop();
                if (du!=*d[u]) continue;
                for (Id i:adj_[u]) {
                    auto [v,c,w]=arc_[i];
                    if (c==0) continue;
                    Int nd=add(du,reweight(w,h[u],h[v]));
                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v); }
                }
            }
            if (!d[t]) break;
            for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);
            Int send=limit-f;
            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);
            Int marginal=subtract(h[t],h[s]);
            cost=add(cost,product(marginal,send));
            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {
                arc_[prev[v]].cap-=send; arc_[prev[v]^1].cap+=send;
            }
            f+=send;
            if (last && *last==marginal) curve.pop_back();
            curve.push_back({f,cost});
            last=marginal;
        }
        return curve;
    }

    Point flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }
};

} // namespace eez::daily
