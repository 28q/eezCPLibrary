#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/OnlineSubstrings.hpp
// https://28q.github.io/eezCPLibrary/fast/string/OnlineSubstrings.hpp.html
#include <climits>
#include <deque>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::fast {
// Append-only byte string. End-position counts live on the suffix-link tree;
// the auxiliary trees store root-to-state paths with no orientation changes.
class OnlineSubstrings {
    struct State {
        std::uint64_t mass = 0;
        int child[2]{}, parent = 0, span = 0, count = 0, pending = 0;
        int link = 0, length = 0, end = 0, head = -1;
    };
    struct Arc { int to, next; unsigned char ch; };
    std::deque<State> s = std::deque<State>(2); // 0 null, 1 empty string
    std::deque<Arc> arcs;
    std::vector<int> path;
    int last = 1;
    std::uint64_t kinds = 0;
    __uint128_t pairs = 0;

    int edge(int v, unsigned char c) const {
        for (int i = s[v].head; i >= 0; i = arcs[i].next)
            if (arcs[i].ch == c) return i;
        return -1;
    }
    void add_edge(int v, unsigned char c, int to) {
        arcs.push_back({to,s[v].head,c});
        s[v].head = int(arcs.size())-1;
    }
    bool root(int v) const {
        const auto& p = s[s[v].parent];
        return p.child[0] != v && p.child[1] != v;
    }
    void apply(int v, int delta) {
        if (!v) return;
        auto& x = s[v];
        x.count += delta;
        x.pending += delta;
        x.mass += std::uint64_t(x.span)*delta;
    }
    void push(int v) {
        auto& x = s[v];
        if (!x.pending) return;
        for (int w : x.child) apply(w,x.pending);
        x.pending = 0;
    }
    void pull(int v) {
        auto& x = s[v];
        int own = x.length-s[x.link].length;
        x.span = own;
        x.mass = std::uint64_t(own)*x.count;
        for (int w : x.child) {
            x.span += s[w].span;
            x.mass += s[w].mass;
        }
    }
    void rotate(int v) {
        int p = s[v].parent, g = s[p].parent;
        int d = s[p].child[1] == v;
        int mid = s[v].child[1-d];
        if (!root(p)) s[g].child[s[g].child[1] == p] = v;
        s[v].parent = g;
        s[v].child[1-d] = p;
        s[p].parent = v;
        s[p].child[d] = mid;
        if (mid) s[mid].parent = p;
        pull(p);
        pull(v);
    }
    void splay(int v) {
        path.clear();
        for (int x = v;; x = s[x].parent) {
            path.push_back(x);
            if (root(x)) break;
        }
        for (auto it = path.rbegin(); it != path.rend(); ++it) push(*it);
        while (!root(v)) {
            int p = s[v].parent, g = s[p].parent;
            if (!root(p)) {
                bool zig = (s[g].child[1] == p) == (s[p].child[1] == v);
                rotate(zig ? p : v);
            }
            rotate(v);
        }
    }
    void expose(int v) {
        int tail = 0;
        for (int x = v; x; x = s[x].parent) {
            splay(x);
            s[x].child[1] = tail;
            pull(x);
            tail = x;
        }
        splay(v);
    }
    int split(int q, int length) {
        expose(q);
        // All older end positions of q belong to the clone too. Detach
        // the ancestors before changing the span carried by q.
        int ancestors = s[q].child[0], p = s[q].link, v = int(s.size());
        s[ancestors].parent = 0;
        s[q].child[0] = 0;
        s.emplace_back();
        s[v].length = length;
        s[v].end = s[q].end;
        s[v].count = s[q].count;
        s[v].parent = s[v].link = p;
        s[q].parent = s[q].link = v;
        pull(q);
        pull(v);
        for (int e = s[q].head; e >= 0; e = arcs[e].next)
            add_edge(v,arcs[e].ch,arcs[e].to);
        return v;
    }
public:
    struct Match { int count, first; };
    struct Common { int text, other, length; };

    int size() const { return s[last].length; }
    std::uint64_t distinct() const { return kinds; }
    __uint128_t equal_pairs() const { return pairs; }

    void append(unsigned char ch) {
        if (size() >= INT_MAX/4) throw std::length_error("text length");
        int v = int(s.size()), p = last;
        s.emplace_back();
        s[v].end = s[v].length = size()+1;
        int e = -1;
        while (p && (e = edge(p,ch)) < 0) {
            add_edge(p,ch,v);
            p = s[p].link;
        }
        int parent = 1;
        if (p) {
            int q = arcs[e].to;
            parent = q;
            if (s[p].length+1 < s[q].length) {
                parent = split(q,s[p].length+1);
                while (p) {
                    int i = edge(p,ch);
                    if (i < 0 || arcs[i].to != q) break;
                    arcs[i].to = parent;
                    p = s[p].link;
                }
            }
        }
        s[v].parent = s[v].link = parent;
        pull(v);
        kinds += s[v].span;
        expose(v);
        // A new suffix with t previous occurrences creates exactly t pairs.
        pairs += s[v].mass;
        apply(v,1);
        last = v;
    }

    // The empty pattern occurs at every boundary, but does not contribute
    // to distinct() or equal_pairs().
    Match find(std::string_view pattern) {
        if (pattern.empty()) return {size()+1,0};
        if (pattern.size() > std::size_t(size())) return {0,-1};
        int v = 1;
        for (unsigned char c : pattern) {
            int e = edge(v,c);
            if (e < 0) return {0,-1};
            v = arcs[e].to;
        }
        expose(v);
        return {s[v].count,s[v].end-int(pattern.size())};
    }

    // Longest common substring. Break ties by other start, then text start.
    Common longest_common(std::string_view other) const {
        if (other.size() > INT_MAX) throw std::length_error("other text length");
        Common best{0,0,0};
        int v = 1, length = 0;
        for (int j = 0; j < int(other.size()); ++j) {
            unsigned char c = other[j];
            int e;
            while ((e = edge(v,c)) < 0 && v != 1) {
                v = s[v].link;
                length = s[v].length;
            }
            if (e < 0) continue;
            v = arcs[e].to;
            ++length;
            if (length > best.length)
                best = {s[v].end-length,j+1-length,length};
        }
        return best;
    }
};
} // namespace eez::fast
