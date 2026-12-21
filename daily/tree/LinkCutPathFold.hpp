#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/LinkCutPathFold.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// The represented graph is an undirected forest. Op combines the left word
// with the right word and is associative with the supplied identity.
template<class T,class Op>
class LinkCutPathFold {
    struct Node {
        T value,forward,backward;
        int child[2]{},parent = 0,size = 1;
        bool reversed = false;
    };
    Op op;
    std::vector<Node> node;
    std::vector<int> stack;

    int id(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= node.size()-1)
            throw std::out_of_range("link-cut vertex");
        return v+1;
    }
    bool aux_root(int x) const {
        const int p = node[x].parent;
        return !p || (node[p].child[0] != x && node[p].child[1] != x);
    }
    void pull(int x) {
        auto& v = node[x];
        const auto& l = node[v.child[0]];
        const auto& r = node[v.child[1]];
        v.size = 1+l.size+r.size;
        v.forward = op(op(l.forward,v.value),r.forward);
        v.backward = op(op(r.backward,v.value),l.backward);
    }
    void flip(int x) {
        if (!x) return;
        auto& v = node[x];
        std::swap(v.child[0],v.child[1]);
        std::swap(v.forward,v.backward);
        v.reversed = !v.reversed;
    }
    void push(int x) {
        auto& v = node[x];
        if (v.reversed) {
            flip(v.child[0]); flip(v.child[1]);
            v.reversed = false;
        }
    }
    void rotate(int x) {
        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1] == x;
        const int b = node[x].child[1-d];
        if (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;
        node[x].parent = g;
        node[x].child[1-d] = p; node[p].parent = x;
        node[p].child[d] = b;
        if (b) node[b].parent = p;
        pull(p); pull(x);
    }
    void splay(int x) {
        stack.clear(); stack.push_back(x);
        for (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }
        for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);
        while (!aux_root(x)) {
            const int p = node[x].parent,g = node[p].parent;
            if (!aux_root(p)) {
                const bool zigzig = (node[p].child[1] == x) == (node[g].child[1] == p);
                rotate(zigzig ? p : x);
            }
            rotate(x);
        }
    }
    void access(int x) {
        int last = 0;
        for (int y = x; y; y = node[y].parent) {
            splay(y);
            node[y].child[1] = last;
            if (last) node[last].parent = y;
            pull(y); last = y;
        }
        splay(x);
    }
    void make_root(int x) { access(x); flip(x); }
    int find_root(int x) {
        access(x);
        while (node[x].child[0]) {
            push(x);
            x = node[x].child[0];
        }
        splay(x);
        return x;
    }
    bool expose(int x,int y) {
        make_root(x);
        if (find_root(y) != x) return false;
        access(y);
        return true;
    }
    int select(int x,int k) {
        for (;;) {
            push(x);
            const int l = node[x].child[0],m = node[l].size;
            if (k < m) x = l;
            else if (k > m) { k -= m+1; x = node[x].child[1]; }
            else { splay(x); return x; }
        }
    }

public:
    LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine)) {
        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("link-cut forest size");
        node.reserve(values.size()+1);
        node.push_back({identity,identity,identity,{},0,0,false});
        for (const auto& x : values) node.push_back({x,x,x});
    }
    int size() const { return static_cast<int>(node.size()-1); }
    bool connected(int u,int v) {
        const int x = id(u),y = id(v);
        return x == y || find_root(x) == find_root(y);
    }
    bool link(int u,int v) {
        const int x = id(u),y = id(v);
        if (x == y) return false;
        make_root(x);
        if (find_root(y) == x) return false;
        node[x].parent = y;
        return true;
    }
    bool cut(int u,int v) {
        const int x = id(u),y = id(v);
        if (x == y) return false;
        make_root(x); access(y);
        if (node[y].child[0] != x || node[x].child[1]) return false;
        node[y].child[0] = 0; node[x].parent = 0;
        pull(y);
        return true;
    }
    void set(int v,T x) {
        const int u = id(v);
        access(u);
        node[u].value = std::move(x);
        pull(u);
    }
    std::optional<T> fold(int u,int v) {
        const int x = id(u),y = id(v);
        if (!expose(x,y)) return std::nullopt;
        return node[y].forward;
    }
    std::optional<int> path_size(int u,int v) {
        const int x = id(u),y = id(v);
        if (!expose(x,y)) return std::nullopt;
        return node[y].size;
    }
    std::optional<int> kth_on_path(int u,int v,int k) {
        const int x = id(u),y = id(v);
        if (k < 0 || !expose(x,y) || k >= node[y].size) return std::nullopt;
        return select(y,k)-1;
    }
};

} // namespace eez::daily
