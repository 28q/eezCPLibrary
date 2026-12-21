#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicWeightedTreeDiameter.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicWeightedTreeDiameter.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DynamicDiameterEdge { int u,v; long long weight; };
struct DynamicDiameterResult { long long length; int u,v; };

class DynamicWeightedTreeDiameter {
    using I = long long;
    using Id = std::size_t;
    static constexpr I limit = std::numeric_limits<I>::max()/4;
    struct Peak { I value; int endpoint; };
    struct Node {
        Peak high{}, left{}, right{};
        I low = 0, lazy = 0;
        DynamicDiameterResult path{};
    };
    struct Euler { int v; I depth; };
    std::vector<Node> data;
    std::vector<std::pair<Id,Id>> interval;
    std::vector<I> weights;
    Id length = 0;
    I total = 0;

    static Peak choose(Peak a,Peak b) { return a.value >= b.value ? a : b; }
    static DynamicDiameterResult choose(DynamicDiameterResult a,DynamicDiameterResult b) {
        return a.length >= b.length ? a : b;
    }
    static Node merge(const Node& a,const Node& b) {
        Node out;
        out.high = choose(a.high,b.high);
        out.low = std::max(a.low,b.low);
        out.left = choose(choose(a.left,b.left),{a.high.value+b.low,a.high.endpoint});
        out.right = choose(choose(a.right,b.right),{a.low+b.high.value,b.high.endpoint});
        out.path = choose(choose(a.path,b.path),
                          {a.left.value+b.high.value,a.left.endpoint,b.high.endpoint});
        out.path = choose(out.path,{a.high.value+b.right.value,a.high.endpoint,b.right.endpoint});
        return out;
    }
    void build(Id p,Id l,Id r,const std::vector<Euler>& tour) {
        if (r-l == 1) {
            const auto [v,d] = tour[l];
            data[p] = Node{{d,v},{-d,v},{-d,v},-2*d,0,{0,v,v}};
            return;
        }
        const Id mid = l+(r-l)/2;
        const Id right = p+2*(mid-l);
        build(p+1,l,mid,tour); build(right,mid,r,tour);
        data[p] = merge(data[p+1],data[right]);
    }
    void apply(Id p,I delta) {
        auto& x = data[p];
        x.high.value += delta;
        x.low -= 2*delta;
        x.left.value -= delta;
        x.right.value -= delta;
        x.lazy += delta;
    }
    void add(Id p,Id l,Id r,Id a,Id b,I delta) {
        if (a <= l && r <= b) { apply(p,delta); return; }
        const Id mid = l+(r-l)/2, right = p+2*(mid-l);
        if (data[p].lazy) {
            apply(p+1,data[p].lazy); apply(right,data[p].lazy);
            data[p].lazy = 0;
        }
        if (a < mid) add(p+1,l,mid,a,b,delta);
        if (b > mid) add(right,mid,r,a,b,delta);
        data[p] = merge(data[p+1],data[right]);
    }

public:
    DynamicWeightedTreeDiameter(int n,std::span<const DynamicDiameterEdge> edges,int root = 0) {
        if (n < 0 || root < 0 || (n ? root >= n : root != 0) ||
            edges.size() != static_cast<Id>(n ? n-1 : 0))
            throw std::invalid_argument("invalid dynamic diameter tree size or root");
        if (!n) return;
        std::vector<std::vector<std::pair<int,Id>>> graph(n);
        interval.resize(edges.size());
        weights.reserve(edges.size());
        for (Id i = 0; i < edges.size(); ++i) {
            const auto [u,v,w] = edges[i];
            if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("dynamic diameter endpoint");
            if (w < 0) throw std::invalid_argument("negative dynamic diameter weight");
            if (w > limit-total) throw std::overflow_error("sum of dynamic diameter weights");
            total += w;
            graph[u].emplace_back(v,i); graph[v].emplace_back(u,i);
            weights.push_back(w);
        }
        struct Frame { int v; Id parent_edge,next; I depth; };
        std::vector<Frame> stack{ {root,edges.size(),0,0} };
        std::vector<bool> seen(n);
        seen[root] = true;
        const auto vn = static_cast<Id>(n);
        if (vn > data.max_size()/4) throw std::length_error("dynamic diameter table too large");
        std::vector<Euler> tour{ {root,0} };
        tour.reserve(2*vn-1);
        while (!stack.empty()) {
            auto& f = stack.back();
            if (f.next < graph[f.v].size()) {
                const auto [v,e] = graph[f.v][f.next++];
                if (e == f.parent_edge) continue;
                if (seen[v]) throw std::invalid_argument("dynamic diameter tree has a cycle");
                seen[v] = true;
                const I d = f.depth+weights[e];
                interval[e].first = tour.size();
                tour.push_back({v,d});
                stack.push_back({v,e,0,d});
            } else {
                const Id e = f.parent_edge;
                stack.pop_back();
                if (!stack.empty()) {
                    interval[e].second = tour.size();
                    tour.push_back({stack.back().v,stack.back().depth});
                }
            }
        }
        if (tour.size() != 2*vn-1) throw std::invalid_argument("dynamic diameter tree disconnected");
        length = tour.size();
        data.resize(2*length);
        build(1,0,length,tour);
    }
    std::optional<DynamicDiameterResult> diameter() const {
        if (!length) return std::nullopt;
        return data[1].path;
    }
    void set_edge(Id id,I weight) {
        if (id >= weights.size()) throw std::out_of_range("dynamic diameter edge");
        if (weight < 0) throw std::invalid_argument("negative dynamic diameter weight");
        const I rest = total-weights[id];
        if (weight > limit-rest) throw std::overflow_error("sum of dynamic diameter weights");
        const I delta = weight-weights[id];
        total = rest+weight;
        weights[id] = weight;
        const auto [l,r] = interval[id];
        if (delta) add(1,0,length,l,r,delta);
    }
};

} // namespace eez::daily
