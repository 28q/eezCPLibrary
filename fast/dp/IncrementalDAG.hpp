#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/IncrementalDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/IncrementalDAG.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace eez::fast {

// Editable forward DAG, one edge per ordered pair. Pull a prefix only
// when queried; propagate further only after an actual state change.
template<class Policy>
class IncrementalDAG {
    template<class P> static auto summary(int) -> typename P::aggregate_type;
    template<class P> static auto summary(...) -> std::monostate;
    static constexpr bool folded = requires { typename Policy::aggregate_type; };
public:
    using Seed = typename Policy::seed_type;
    using Weight = typename Policy::weight_type;
    using Value = typename Policy::value_type;
    using Aggregate = decltype(summary<Policy>(0));

private:
    struct Vertex {
        Seed seed;
        Value state;
        int root = -1, head = -1;
        bool pending = false;
    };
    // An edge simultaneously belongs to a target's AVL and a source's
    // doubly linked list. Tree rotations never change the stable slot.
    struct Edge {
        int u, v;
        Weight weight;
        [[no_unique_address]] Aggregate total;
        int child[2] = {-1,-1}, height = 1;
        int prev = -1, next = -1;
    };
    Policy op_;
    std::vector<Vertex> graph_;
    std::vector<Edge> edges_;
    int free_ = -1, count_ = 0;
    std::priority_queue<int,std::vector<int>,std::greater<int>> dirty_;

    void check(int v) const {
        if (v < 0 || v >= int(graph_.size())) throw std::out_of_range("vertex");
    }
    void forward(int u,int v) const {
        check(u);
        check(v);
        if (u >= v) throw std::invalid_argument("not forward");
    }
    void mark(int v) {
        if (!graph_[v].pending) {
            dirty_.push(v);
            graph_[v].pending = true;
        }
    }

    template<class F>
    void walk(int x,F& visit) const {
        if (x < 0) return;
        const Edge& e = edges_[x];
        walk(e.child[0],visit);
        visit(e.u,e.weight,graph_[e.u].state);
        walk(e.child[1],visit);
    }
    Aggregate unit() const {
        if constexpr (folded) return op_.identity();
        else return {};
    }
    Value evaluate(int v,const Seed& seed,int root) const {
        if constexpr (folded) {
            if (root < 0) return op_.finish(v,seed,unit());
            return op_.finish(v,seed,edges_[root].total);
        } else {
            return op_.finish_each(v,seed,[&](auto&& f) { walk(root,f); });
        }
    }
    int height(int x) const { return x < 0 ? 0 : edges_[x].height; }
    void pull(int x) {
        Edge& e = edges_[x];
        const int a = e.child[0], b = e.child[1];
        e.height = 1+std::max(height(a),height(b));
        if constexpr (folded) {
            const Policy& op = op_;
            auto z = op.lift(e.u,e.v,e.weight,graph_[e.u].state);
            if (a >= 0) z = op.combine(edges_[a].total,z);
            if (b >= 0) z = op.combine(z,edges_[b].total);
            e.total = std::move(z);
        }
    }
    int rotate(int x,int side) {
        int y = edges_[x].child[side];
        edges_[x].child[side] = edges_[y].child[1-side];
        edges_[y].child[1-side] = x;
        pull(x);
        pull(y);
        return y;
    }
    int balance(int x) {
        pull(x);
        int* c = edges_[x].child;
        for (int d = 0; d < 2; ++d) {
            if (height(c[d]) <= height(c[1-d])+1) continue;
            const int* z = edges_[c[d]].child;
            if (height(z[d]) < height(z[1-d])) c[d] = rotate(c[d],1-d);
            return rotate(x,d);
        }
        return x;
    }
    int find(int x,int u) const {
        while (x >= 0 && edges_[x].u != u) x = edges_[x].child[u > edges_[x].u];
        return x;
    }
    int put(int x,int id) {
        if (x < 0) {
            pull(id);
            return id;
        }
        int& c = edges_[x].child[edges_[id].u > edges_[x].u];
        c = put(c,id);
        return balance(x);
    }
    int extract(int x,int& id) {
        int& left = edges_[x].child[0];
        if (left < 0) {
            id = x;
            return edges_[x].child[1];
        }
        left = extract(left,id);
        return balance(x);
    }
    int remove(int x,int u) {
        auto& e = edges_[x];
        if (e.u != u) {
            int& c = e.child[u > e.u];
            c = remove(c,u);
            return balance(x);
        }
        if (e.child[1] < 0) return e.child[0];
        int y = -1;
        int rest = extract(e.child[1],y);
        edges_[y].child[0] = e.child[0];
        edges_[y].child[1] = rest;
        return balance(y);
    }
    void release(int x) {
        auto& e = edges_[x];
        if (e.prev < 0) graph_[e.u].head = e.next;
        else edges_[e.prev].next = e.next;
        if (e.next >= 0) edges_[e.next].prev = e.prev;
        e.next = free_;
        free_ = x;
        --count_;
    }
    void drop(int x) {
        if (x < 0) return;
        drop(edges_[x].child[0]);
        drop(edges_[x].child[1]);
        release(x);
    }

    void refresh(int x,int u) {
        if (edges_[x].u != u) refresh(edges_[x].child[u > edges_[x].u],u);
        pull(x);
    }
    void settle(int r) {
        while (!dirty_.empty() && dirty_.top() <= r) {
            const int u = dirty_.top();
            dirty_.pop();
            auto& a = graph_[u];
            a.pending = false;
            auto z = evaluate(u,a.seed,a.root);
            if (z == a.state) continue;
            a.state = std::move(z);
            for (int x = a.head; x >= 0; x = edges_[x].next) {
                int v = edges_[x].v;
                if constexpr (folded) refresh(graph_[v].root,u);
                mark(v);
            }
        }
    }

public:
    explicit IncrementalDAG(std::vector<Seed> seeds,Policy op): op_(std::move(op)) {
        if (seeds.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many vertices");
        graph_.reserve(seeds.size());
        for (int v = 0; v < int(seeds.size()); ++v) {
            Seed s = std::move(seeds[v]);
            auto state = evaluate(v,s,-1);
            graph_.push_back({std::move(s),std::move(state)});
        }
    }
    int edge_count() const { return count_; }
    void set_seed(int v,Seed seed) {
        check(v);
        graph_[v].seed = std::move(seed);
        mark(v);
    }
    void set_edge(int u,int v,Weight weight) {
        forward(u,v);
        int& root = graph_[v].root;
        int x = find(root,u);
        if (x < 0) {
            Edge fresh{u,v,std::move(weight),unit()};
            if (free_ < 0) {
                if (count_ == std::numeric_limits<int>::max())
                    throw std::length_error("too many edges");
                x = count_;
                edges_.push_back(std::move(fresh));
            } else {
                x = free_;
                free_ = edges_[x].next;
                edges_[x] = std::move(fresh);
            }
            ++count_;
            int& h = graph_[u].head;
            edges_[x].next = h;
            if (h >= 0) edges_[h].prev = x;
            h = x;
            root = put(root,x);
        } else {
            edges_[x].weight = std::move(weight);
            if constexpr (folded) refresh(root,u);
        }
        mark(v);
    }
    bool erase_edge(int u,int v) {
        forward(u,v);
        int& root = graph_[v].root;
        int x = find(root,u);
        if (x < 0) return false;
        root = remove(root,u);
        release(x);
        mark(v);
        return true;
    }
    void clear_in(int v) {
        check(v);
        if (graph_[v].root < 0) return;
        drop(graph_[v].root);
        graph_[v].root = -1;
        mark(v);
    }
    void clear_out(int u) {
        check(u);
        while (graph_[u].head >= 0) erase_edge(u,edges_[graph_[u].head].v);
    }
    void clear_incident(int v) {
        clear_in(v);
        clear_out(v);
    }

    Value dp(int v) {
        check(v);
        settle(v);
        return graph_[v].state;
    }
    Aggregate input(int v) requires folded {
        check(v);
        settle(v-1);
        int x = graph_[v].root;
        if (x < 0) return unit();
        return edges_[x].total;
    }
    template<class F>
    void for_each_input(int v,F&& visit) {
        check(v);
        settle(v-1);
        walk(graph_[v].root,visit);
    }
};
} // namespace eez::fast
