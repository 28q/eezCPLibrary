#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DynamicFunctionalGraph.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

struct DynamicFunctionalOrbit { int entry,tail_length,cycle_length; };

namespace detail {

struct EmptyFunctionalGraphFold {};

// A rooted forest with one omitted outgoing edge per functional cycle.
// Augmentation sees only the two auxiliary children, never virtual children.
template<class Augmentation>
class DynamicFunctionalGraphCore {
protected:
    [[no_unique_address]] Augmentation augmentation_;
    struct Node { int child[2]{},parent = 0,size = 1; };
    std::vector<Node> node;
    std::vector<int> extra, successor; // internal IDs start at 1; zero is absent.

    static std::size_t checked(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("functional graph too large");
        return n+1;
    }
    int index(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= successor.size())
            throw std::out_of_range("dynamic functional graph vertex");
        return v+1;
    }
    bool aux_root(int x) const {
        const int p = node[x].parent;
        return !p || (node[p].child[0] != x && node[p].child[1] != x);
    }
    void pull(int x) {
        node[x].size = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;
        if constexpr (!std::is_same_v<Augmentation,EmptyFunctionalGraphFold>)
            augmentation_.pull(x,node[x].child[0],node[x].child[1]);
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
        while (!aux_root(x)) {
            const int p = node[x].parent,g = node[p].parent;
            if (!aux_root(p)) {
                const bool zigzig = (node[p].child[1] == x) == (node[g].child[1] == p);
                rotate(zigzig ? p : x);
            }
            rotate(x);
        }
    }
    int access(int x) {
        int last = 0;
        for (int y = x; y; y = node[y].parent) {
            splay(y);
            node[y].child[1] = last;
            if (last) node[last].parent = y;
            pull(y); last = y;
        }
        splay(x);
        return last;
    }
    int select(int x,int k) {
        for (;;) {
            const int l = node[x].child[0], m = node[l].size;
            if (k < m) x = l;
            else if (k > m) { k -= m+1; x = node[x].child[1]; }
            else { splay(x); return x; }
        }
    }
    int root(int x) { access(x); return select(x,0); }
    int depth(int x) const { return node[node[x].child[0]].size; } // after access(x)
    void link_root(int x,int y) { access(x); node[x].parent = y; }
    void cut_parent(int x) {
        access(x);
        node[node[x].child[0]].parent = 0;
        node[x].child[0] = 0;
        pull(x);
    }
    void attach(int x,int y) {
        if (root(y) == x) extra[x] = y;
        else link_root(x,y);
    }

public:
    explicit DynamicFunctionalGraphCore(std::span<const int> next,Augmentation augmentation)
        : augmentation_(std::move(augmentation)),
          node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end()) {
        node[0].size = 0;
        for (int v : next) index(v);
        for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));
    }
    int size() const { return static_cast<int>(successor.size()); }
    int next(int u) const { return successor[index(u)-1]; }
    void set_next(int u,int v) {
        const int x = index(u), y = index(v);
        if (successor[u] == v) return;
        const int r = root(x), cycle_head = extra[r];
        if (x == r) {
            extra[r] = 0;
        } else {
            cut_parent(x);
            if (root(cycle_head) == x) {
                // The cut opened the old cycle. Its omitted edge is now a tree edge.
                extra[r] = 0;
                link_root(r,cycle_head);
            }
        }
        attach(x,y);
        successor[u] = v;
    }
    int jump(int v,std::uint64_t steps) {
        const int x = index(v);
        access(x);
        const int d = depth(x);
        if (steps <= static_cast<std::uint64_t>(d)) return select(x,d-static_cast<int>(steps))-1;
        const int r = select(x,0), h = extra[r];
        access(h);
        const int cycle = depth(h)+1;
        const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);
        return (step ? select(h,cycle-step) : r)-1;
    }
    DynamicFunctionalOrbit orbit(int v) {
        const int x = index(v), h = extra[root(x)];
        access(x);
        const int d = depth(x);
        const int entry = access(h);
        const int cycle = depth(h)+1;
        access(entry);
        return {entry-1,d-depth(entry),cycle};
    }
};

} // namespace detail

class DynamicFunctionalGraph : private detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold> {
    using Core=detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>;
public:
    explicit DynamicFunctionalGraph(std::span<const int> next) : Core(next,{}) {}

    int size() const { return Core::size(); }
    int next(int u) const { return Core::next(u); }
    void set_next(int u,int v) { Core::set_next(u,v); }
    int jump(int v,std::uint64_t steps) { return Core::jump(v,steps); }
    DynamicFunctionalOrbit orbit(int v) { return Core::orbit(v); }
};

} // namespace eez::daily
