#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/FactorForest.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/FactorForest.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
// Dynamic sum-product on an undirected forest. A directed view of each
// edge stores W[state_here][state_neighbor], not necessarily symmetric.
template<int D,class Semiring>
class FactorForest {
    static_assert(D > 0);
public:
    using T = typename Semiring::value_type;
    using Row = std::array<T,D>;
    using Matrix = std::array<Row,D>;

private:
    struct Node {
        int up = -1, child[2] = {-1,-1}, first = -1, last = -1, incident = -1;
        bool flip = false;
        Row unary;
        Matrix joint;
    };
    // Per-vertex AVL of directed incidences. Nonvirtual entries contribute
    // a vector of ones. No inverse is ever needed on removal.
    struct Edge {
        int key, child[2], height;
        Matrix weight;
        Row message, product;
    };
    Semiring op_;
    T zero_;
    Row ones_;
    std::vector<Node> tree_;
    std::vector<Edge> edges_;
    std::vector<int> spine_;
    int free_ = -1;

    void check(int v) const {
        if (v < 0 || std::size_t(v) >= tree_.size()) throw std::out_of_range("vertex index");
    }
    static Matrix transpose(Matrix w) {
        for (int i = 0; i < D; ++i)
            for (int j = 0; j < i; ++j) std::swap(w[i][j],w[j][i]);
        return w;
    }
    Matrix mult(const Matrix& a,const Matrix& b) const {
        Matrix c;
        for (int i = 0; i < D; ++i) for (int j = 0; j < D; ++j) {
            T z = zero_;
            for (int k = 0; k < D; ++k) z = op_.add(z,op_.mul(a[i][k],b[k][j]));
            c[i][j] = z;
        }
        return c;
    }
    const Row& product(int p) const { return p < 0 ? ones_ : edges_[p].product; }
    int height(int p) const { return p < 0 ? 0 : edges_[p].height; }
    void renew(int p) {
        auto& e = edges_[p];
        int l = e.child[0], r = e.child[1];
        e.height = 1+std::max(height(l),height(r));
        for (int j = 0; j < D; ++j)
            e.product[j] = op_.mul(e.message[j],op_.mul(product(l)[j],product(r)[j]));
    }
    int tilt(int p,int d) {
        int t = edges_[p].child[d];
        edges_[p].child[d] = edges_[t].child[d^1];
        edges_[t].child[d^1] = p;
        renew(p);
        renew(t);
        return t;
    }
    int balance(int p) {
        for (int d : {0,1}) {
            int& c = edges_[p].child[d];
            if (height(c) <= 1+height(edges_[p].child[d^1])) continue;
            if (height(edges_[c].child[d]) < height(edges_[c].child[d^1]))
                c = tilt(c,d^1);
            return tilt(p,d);
        }
        renew(p);
        return p;
    }
    int insert(int p,int v,const Matrix& w) {
        if (p < 0) {
            int t = free_;
            free_ = edges_[t].child[0];
            edges_[t] = Edge{v,{-1,-1},1,w,ones_,ones_};
            return t;
        }
        int& c = edges_[p].child[v > edges_[p].key];
        c = insert(c,v,w);
        return balance(p);
    }
    int erase(int p,int v) {
        auto& e = edges_[p];
        if (e.key == v) {
            if (e.child[0] < 0 || e.child[1] < 0) {
                int live = std::max(e.child[0],e.child[1]);
                e.child[0] = free_;
                free_ = p;
                return live;
            }
            int t = e.child[1];
            while (edges_[t].child[0] >= 0) t = edges_[t].child[0];
            e.key = edges_[t].key;
            e.weight = edges_[t].weight;
            e.message = edges_[t].message;
            e.child[1] = erase(e.child[1],e.key);
        } else {
            int& c = e.child[v > e.key];
            c = erase(c,v);
        }
        return balance(p);
    }
    int edge(int u,int v) const {
        int p = tree_[u].incident;
        while (p >= 0 && edges_[p].key != v) p = edges_[p].child[v > edges_[p].key];
        return p;
    }
    void message(int p,int v,const Row& values) {
        auto& e = edges_[p];
        if (v == e.key) e.message = values;
        else message(e.child[v > e.key],v,values);
        renew(p);
    }

    // Preferred-path summary, including all virtual branches. Each endpoint
    // is an exposed axis; a singleton has only diagonal entries.
    void pull(int x) {
        auto& t = tree_[x];
        int l = t.child[0], r = t.child[1];
        t.first = l < 0 ? x : tree_[l].first;
        t.last = r < 0 ? x : tree_[r].last;
        const Row& side = product(t.incident);
        if (l < 0) {
            for (int i = 0; i < D; ++i) {
                t.joint[i].fill(zero_);
                t.joint[i][i] = op_.mul(t.unary[i],side[i]);
            }
        } else {
            t.joint = mult(tree_[l].joint,edges_[edge(tree_[l].last,x)].weight);
            for (int i = 0; i < D; ++i) {
                T w = op_.mul(t.unary[i],side[i]);
                for (int j = 0; j < D; ++j) t.joint[j][i] = op_.mul(t.joint[j][i],w);
            }
        }
        if (r >= 0)
            t.joint = mult(mult(t.joint,edges_[edge(x,tree_[r].first)].weight),tree_[r].joint);
    }
    void reverse(int x) {
        if (x < 0) return;
        auto& t = tree_[x];
        std::swap(t.first,t.last);
        std::swap(t.child[0],t.child[1]);
        t.joint = transpose(t.joint);
        t.flip = !t.flip;
    }
    void push(int x) {
        auto& t = tree_[x];
        if (t.flip) {
            reverse(t.child[0]);
            reverse(t.child[1]);
            t.flip = false;
        }
    }
    bool root(int x) const {
        int p = tree_[x].up;
        return p < 0 || (tree_[p].child[0] != x && tree_[p].child[1] != x);
    }
    int side(int x) const { return tree_[tree_[x].up].child[1] == x; }
    void rotate(int x) {
        int p = tree_[x].up, g = tree_[p].up, d = side(x);
        int b = tree_[x].child[d^1];
        if (!root(p)) tree_[g].child[side(p)] = x;
        tree_[x].up = g;
        tree_[p].up = x;
        tree_[x].child[d^1] = p;
        tree_[p].child[d] = b;
        if (b >= 0) tree_[b].up = p;
        pull(p);
        pull(x);
    }
    void splay(int x) {
        spine_.clear();
        for (int p = x;;p = tree_[p].up) {
            spine_.push_back(p);
            if (root(p)) break;
        }
        for (auto it = spine_.rbegin(); it != spine_.rend(); ++it) push(*it);
        while (!root(x)) {
            int p = tree_[x].up;
            if (!root(p)) rotate(side(x) == side(p) ? p : x);
            rotate(x);
        }
    }
    // Key by the adjacent endpoint (first of a preferred suffix), not its
    // auxiliary root, which changes on rotations.
    void make_virtual(int x,int suffix) {
        const auto& s = tree_[suffix];
        const auto& w = edges_[edge(x,s.first)].weight;
        Row sum, contribution;
        for (int i = 0; i < D; ++i) {
            sum[i] = zero_;
            for (const auto& y : s.joint[i]) sum[i] = op_.add(sum[i],y);
        }
        for (int i = 0; i < D; ++i) {
            contribution[i] = zero_;
            for (int j = 0; j < D; ++j)
                contribution[i] = op_.add(contribution[i],op_.mul(w[i][j],sum[j]));
        }
        message(tree_[x].incident,s.first,contribution);
    }
    void access(int u) {
        int last = -1;
        for (int x = u; x >= 0; x = tree_[x].up) {
            splay(x);
            int& r = tree_[x].child[1];
            if (r >= 0) make_virtual(x,r); // r keeps its path-parent pointer
            if (last >= 0) message(tree_[x].incident,tree_[last].first,ones_);
            r = last;
            pull(x);
            last = x;
        }
        splay(u);
    }
    bool expose(int u,int v) {
        check(u);
        check(v);
        access(u);
        reverse(u);
        access(v);
        return tree_[v].first == u;
    }

public:
    FactorForest(const std::vector<Row>& unary,Semiring ops)
        : op_(std::move(ops)), zero_(op_.zero()) {
        if (unary.size() > std::size_t(std::numeric_limits<int>::max()/2))
            throw std::length_error("too many vertices");
        ones_.fill(op_.one());
        tree_.resize(unary.size());
        spine_.reserve(unary.size());
        edges_.resize(2*unary.size());
        for (int i = 0; i < int(edges_.size()); ++i) {
            edges_[i].child[0] = free_;
            free_ = i;
        }
        for (int i = 0; i < int(tree_.size()); ++i) {
            tree_[i].unary = unary[i];
            pull(i);
        }
    }

    bool link(int u,int v,const Matrix& w) {
        if (expose(u,v)) return false;
        auto& a = tree_[u];
        auto& b = tree_[v];
        a.incident = insert(a.incident,v,w);
        b.incident = insert(b.incident,u,transpose(w));
        a.up = v;
        make_virtual(v,u);
        pull(v);
        return true;
    }

    bool cut(int u,int v) {
        check(u);
        check(v);
        if (edge(u,v) < 0) return false;
        expose(u,v);
        auto& a = tree_[u];
        auto& b = tree_[v];
        b.child[0] = a.up = -1;
        a.incident = erase(a.incident,v);
        b.incident = erase(b.incident,u);
        pull(u);
        pull(v);
        return true;
    }

    bool set_edge(int u,int v,const Matrix& w) {
        check(u);
        check(v);
        if (edge(u,v) < 0) return false;
        expose(u,v);
        edges_[edge(u,v)].weight = w;
        edges_[edge(v,u)].weight = transpose(w);
        pull(v);
        return true;
    }

    void set_vertex(int v,const Row& unary) {
        check(v);
        access(v);
        tree_[v].unary = unary;
        pull(v);
    }

    bool connected(int u,int v) { return expose(u,v); }

    std::optional<Matrix> joint(int u,int v) {
        if (!expose(u,v)) return std::nullopt;
        return tree_[v].joint;
    }

    Row marginal(int v) {
        check(v);
        access(v);
        Row answer;
        answer.fill(zero_);
        for (const auto& r : tree_[v].joint)
            for (int j = 0; j < D; ++j) answer[j] = op_.add(answer[j],r[j]);
        return answer;
    }

    T total(int v) {
        T answer = zero_;
        for (const auto& x : marginal(v)) answer = op_.add(answer,x);
        return answer;
    }
};
} // namespace eez::fast
