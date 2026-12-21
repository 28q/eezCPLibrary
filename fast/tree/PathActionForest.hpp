#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/PathActionForest.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/PathActionForest.hpp.html
#include <algorithm>
#include <climits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Link-cut forest. Both endpoints are included. A tag's position 0 is always
// the first vertex u of the exposed u -> v path, even after arbitrary reroots.
template<class Ops>
class PathActionForest {
public:
    using T = typename Ops::value_type;
    using Tag = typename Ops::tag_type;

private:
    struct Node {
        int parent = -1, child[2] = {-1,-1}, count = 1;
        int first,last;
        bool flip = false;
        T value,forward,backward;
        std::optional<Tag> lazy;
        Node(int id, const T& x) : first(id), last(id), value(x), forward(x), backward(x) {}
    };
    std::vector<Node> t_;
    std::vector<int> stack_;
    Ops op_;

    void check(int x) const {
        if (x < 0 || x >= size()) throw std::out_of_range("PathActionForest vertex");
    }
    int count(int x) const { return x < 0 ? 0 : t_[x].count; }
    bool root(int x) const {
        int p = t_[x].parent;
        return p < 0 || (t_[p].child[0] != x && t_[p].child[1] != x);
    }
    void pull(int x) {
        Node& v = t_[x];
        int l = v.child[0], r = v.child[1];
        v.count = 1+count(l)+count(r);
        v.first = l < 0 ? x : t_[l].first;
        v.last = r < 0 ? x : t_[r].last;
        v.forward = v.backward = v.value;
        if (l >= 0) {
            v.forward = op_.combine(t_[l].forward,v.forward);
            v.backward = op_.combine(v.backward,t_[l].backward);
        }
        if (r >= 0) {
            v.forward = op_.combine(v.forward,t_[r].forward);
            v.backward = op_.combine(t_[r].backward,v.backward);
        }
    }
    void reverse(int x) {
        Node& v = t_[x];
        if (v.count == 1) return;
        std::swap(v.child[0],v.child[1]);
        std::swap(v.first,v.last);
        std::swap(v.forward,v.backward);
        if (v.lazy) v.lazy = op_.reversed(*v.lazy,v.count);
        v.flip = !v.flip;
    }
    void stamp(int x, const Tag& tag) {
        Node& v = t_[x];
        if (v.count == 1) {
            v.value = v.forward = v.backward = op_.apply(tag,v.value,1);
            return;
        }
        v.forward = op_.apply(tag,v.forward,v.count);
        v.backward = op_.apply(op_.reversed(tag,v.count),v.backward,v.count);
        v.value = op_.apply(op_.shifted(tag,count(v.child[0])),v.value,1);
        if (v.lazy) v.lazy = op_.compose(tag,*v.lazy);
        else v.lazy = tag;
    }
    void push(int x) {
        Node& v = t_[x];
        int l = v.child[0], r = v.child[1];
        if (v.flip) {
            if (l >= 0) reverse(l);
            if (r >= 0) reverse(r);
            v.flip = false;
        }
        if (v.lazy) {
            if (l >= 0) stamp(l,*v.lazy);
            if (r >= 0) stamp(r,op_.shifted(*v.lazy,count(l)+1));
            v.lazy.reset();
        }
    }
    void rotate(int x) {
        int y = t_[x].parent, z = t_[y].parent, d = t_[y].child[1] == x;
        if (!root(y)) t_[z].child[t_[z].child[1] == y] = x;
        t_[x].parent = z;
        int b = t_[x].child[1-d];
        t_[y].child[d] = b;
        if (b >= 0) t_[b].parent = y;
        t_[x].child[1-d] = y;
        t_[y].parent = x;
        pull(y);
        pull(x);
    }
    void splay(int x) {
        stack_.clear();
        for (int p=x;; p=t_[p].parent) {
            stack_.push_back(p);
            if (root(p)) break;
        }
        while (!stack_.empty()) {
            push(stack_.back());
            stack_.pop_back();
        }
        while (!root(x)) {
            int y = t_[x].parent;
            if (!root(y)) {
                int z = t_[y].parent;
                rotate((t_[z].child[1]==y) == (t_[y].child[1]==x) ? y : x);
            }
            rotate(x);
        }
    }
    void access(int x) {
        int last = -1;
        for (int y=x; y>=0; y=t_[y].parent) {
            splay(y);
            // The detached suffix keeps y as its path parent.
            t_[y].child[1] = last;
            pull(y);
            last = y;
        }
        splay(x);
    }
    bool expose(int u, int v) {
        check(u);
        check(v);
        access(u);
        reverse(u);
        access(v);
        return t_[v].first == u;
    }
    void path(int u, int v) {
        if (!expose(u,v)) throw std::invalid_argument("PathActionForest disconnected");
    }

public:
    PathActionForest(std::vector<T> values, Ops op) : op_(std::move(op)) {
        if (values.size() > INT_MAX) throw std::length_error("PathActionForest size");
        t_.reserve(values.size());
        stack_.reserve(values.size());
        for (int i=0; i<int(values.size()); ++i) t_.emplace_back(i,values[i]);
    }
    int size() const { return int(t_.size()); }
    bool connected(int u, int v) { return expose(u,v); }
    bool link(int u, int v) {
        if (expose(u,v)) return false;
        t_[u].parent = v;
        return true;
    }
    bool cut(int u, int v) {
        if (!expose(u,v) || t_[v].count != 2) return false;
        t_[v].child[0] = -1;
        t_[u].parent = -1;
        pull(v);
        return true;
    }
    void set(int v, const T& value) {
        check(v);
        access(v);
        t_[v].value = value;
        pull(v);
    }
    T get(int v) {
        check(v);
        access(v);
        return t_[v].value;
    }
    int length(int u, int v) { path(u,v); return t_[v].count; }
    T fold(int u, int v) { path(u,v); return t_[v].forward; }
    void apply(int u, int v, const Tag& tag) { path(u,v); stamp(v,tag); }
    int kth(int u, int v, int k) {
        path(u,v);
        if (k < 0 || k >= t_[v].count) throw std::out_of_range("PathActionForest rank");
        for (int x=v;;) {
            push(x);
            int m = count(t_[x].child[0]);
            if (k == m) {
                splay(x);
                return x;
            }
            x = t_[x].child[k>m];
            if (k > m) k -= m+1;
        }
    }
    // pred(identity()) must hold and true prefixes must form an initial interval.
    template<class Predicate>
    int first_failure(int u, int v, Predicate pred) {
        path(u,v);
        T prefix = op_.identity();
        if (!pred(prefix)) throw std::invalid_argument("PathActionForest predicate");
        if (pred(t_[v].forward)) return -1;
        for (int x=v;;) {
            push(x);
            int l = t_[x].child[0];
            if (l >= 0) {
                auto y = op_.combine(prefix,t_[l].forward);
                if (!pred(y)) {
                    x = l;
                    continue;
                }
                prefix = std::move(y);
            }
            prefix = op_.combine(prefix,t_[x].value);
            if (!pred(prefix)) {
                splay(x);
                return x;
            }
            x = t_[x].child[1];
            if (x < 0) throw std::invalid_argument("PathActionForest predicate");
        }
    }
};

} // namespace eez::fast
