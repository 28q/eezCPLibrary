#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/EulerTourForest.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/EulerTourForest.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Vertex-valued undirected forest; topology changes are independent of all query roots.
template<class T>
class EulerTourForest {
public:
    struct Summary { int size; T sum; };
private:
    struct Node {
        T value{},sum{},lazy{};
        std::uint64_t priority = 0;
        int left = 0,right = 0,parent = 0,tokens = 0,vertices = 0;
        bool vertex = false,pending = false;
    };
    std::vector<Node> node{Node{}};
    std::vector<int> free_markers;
    std::map<std::pair<int,int>,std::pair<int,int>> edge;
    int vertices;
    std::uint64_t state;

    static int checked(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max())/3)
            throw std::length_error("Euler tour forest too large");
        return static_cast<int>(n);
    }
    int id(int v) const {
        if (v < 0 || v >= vertices) throw std::out_of_range("Euler tour forest vertex");
        return v+1;
    }
    std::uint64_t random() {
        auto z = (state += UINT64_C(0x9e3779b97f4a7c15));
        z = (z^(z>>30))*UINT64_C(0xbf58476d1ce4e5b9);
        z = (z^(z>>27))*UINT64_C(0x94d049bb133111eb);
        return z^(z>>31);
    }
    int new_node(bool v,const T& x) {
        int i;
        if (!v && !free_markers.empty()) {
            i = free_markers.back(); free_markers.pop_back();
        } else {
            i = static_cast<int>(node.size());
            node.emplace_back();
        }
        node[i] = Node{x,x,T{},random(),0,0,0,1,static_cast<int>(v),v,false};
        return i;
    }
    void apply(int u,const T& delta) {
        if (!node[u].vertices) return;
        auto& x = node[u];
        if (x.vertex) x.value = x.value+delta;
        x.sum = x.sum+delta*x.vertices;
        x.lazy = x.lazy+delta;
        x.pending = true;
    }
    void push(int u) {
        auto& x = node[u];
        if (!x.pending) return;
        apply(x.left,x.lazy); apply(x.right,x.lazy);
        x.lazy = T{}; x.pending = false;
    }
    void pull(int u) {
        auto& x = node[u];
        const auto& l = node[x.left];
        const auto& r = node[x.right];
        if (x.left) node[x.left].parent = u;
        if (x.right) node[x.right].parent = u;
        x.tokens = 1+l.tokens+r.tokens;
        x.vertices = static_cast<int>(x.vertex)+l.vertices+r.vertices;
        x.sum = l.sum+x.value+r.sum;
    }
    int root(int u) const {
        while (node[u].parent) u = node[u].parent;
        return u;
    }
    int position(int u) const {
        int p = node[node[u].left].tokens;
        while (node[u].parent) {
            const int v = node[u].parent;
            if (node[v].right == u) p += node[node[v].left].tokens+1;
            u = v;
        }
        return p;
    }
    int merge(int a,int b) {
        if (!a || !b) {
            const int x = a ? a : b;
            if (x) node[x].parent = 0;
            return x;
        }
        if (node[a].priority < node[b].priority) {
            push(a);
            node[a].right = merge(node[a].right,b);
            pull(a); node[a].parent = 0;
            return a;
        }
        push(b);
        node[b].left = merge(a,node[b].left);
        pull(b); node[b].parent = 0;
        return b;
    }
    std::pair<int,int> split(int u,int k) {
        if (!u) return {0,0};
        push(u);
        const int l = node[node[u].left].tokens;
        if (k <= l) {
            auto [a,b] = split(node[u].left,k);
            node[u].left = b;
            pull(u); node[u].parent = 0;
            return {a,u};
        }
        auto [a,b] = split(node[u].right,k-l-1);
        node[u].right = a;
        pull(u); node[u].parent = 0;
        return {u,b};
    }
    int rotate(int u) {
        const auto [a,b] = split(root(u),position(u));
        return merge(b,a);
    }
    static std::pair<int,int> key(int u,int v) {
        return u < v ? std::pair{u,v} : std::pair{v,u};
    }
    std::pair<int,int> markers(int u,int v) const {
        const auto it = edge.find(key(u,v));
        if (it == edge.end()) return {0,0};
        const auto [a,b] = it->second;
        return u < v ? std::pair{a,b} : std::pair{b,a};
    }
    template<class Action>
    void section(int first,int last,Action action) {
        const int tour = rotate(first),end = position(last);
        const auto [a,rest] = split(tour,1);
        const auto [mid,b] = split(rest,end-1);
        action(mid);
        merge(merge(a,mid),b);
    }
    Summary stats(int i) const { return {node[i].vertices,node[i].sum}; }

public:
    explicit EulerTourForest(std::span<const T> values,std::uint64_t seed = std::random_device{}())
        : vertices(checked(values.size())),state(seed) {
        node.reserve(3*values.size()+1);
        for (const auto& x : values) new_node(true,x);
    }
    int size() const { return vertices; }
    bool connected(int u,int v) const { return root(id(u)) == root(id(v)); }
    bool link(int u,int v) {
        const int x = id(u),y = id(v);
        if (root(x) == root(y)) return false;
        const int a = new_node(false,T{}),b = new_node(false,T{});
        edge.emplace(key(x,y),x < y ? std::pair{a,b} : std::pair{b,a});
        const int ux = rotate(x),vy = rotate(y);
        merge(merge(merge(ux,a),vy),b);
        return true;
    }
    bool cut(int u,int v) {
        const int x = id(u),y = id(v);
        const auto [a,b] = markers(x,y);
        if (!a) return false;
        const int tour = rotate(a),p = position(b);
        const auto rest = split(tour,1).second;
        const auto after = split(rest,p-1).second;
        split(after,1);
        free_markers.push_back(a); free_markers.push_back(b);
        edge.erase(key(x,y));
        return true;
    }
    Summary component(int v) const { return stats(root(id(v))); }
    void add_component(int v,const T& delta) { apply(root(id(v)),delta); }
    std::optional<Summary> subtree(int v,int parent) {
        const auto [a,b] = markers(id(parent),id(v));
        if (!a) return std::nullopt;
        std::optional<Summary> answer;
        section(a,b,[&](int mid) { answer = stats(mid); });
        return answer;
    }
    bool add_subtree(int v,int parent,const T& delta) {
        const auto [a,b] = markers(id(parent),id(v));
        if (!a) return false;
        section(a,b,[&](int mid) { apply(mid,delta); });
        return true;
    }
    void set(int v,const T& value) {
        const int u = id(v),p = position(u);
        const auto [a,r] = split(root(u),p);
        const auto [mid,b] = split(r,1);
        node[mid].value = value;
        pull(mid);
        merge(merge(a,mid),b);
    }
};

} // namespace eez::daily
