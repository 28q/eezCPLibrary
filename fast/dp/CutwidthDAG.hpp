#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/CutwidthDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/CutwidthDAG.hpp.html
#include <algorithm>
#include <cstddef>
#include <climits>
#include <map>
#include <set>
#include <type_traits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Dynamic forward arcs, fixed vertex order. The cut after i counts every
// active u->v with u <= i < v, including parallel and zero-weight arcs.
// S::mul is ordered; S::add is commutative. Use exact, nonthrowing policies.
template<class S>
class CutwidthDAG {
public:
    using value_type = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;
    using T = value_type;
    struct Edge { int id, u, v; T value; };
private:
    using List = std::vector<int>;
    using Values = std::vector<T>;
    struct Load { int net = 0, peak = 0; };
    static Load append(Load a, Load b) {
        return {a.net + b.net, std::max(a.peak, a.net + b.peak)};
    }
    struct Block {
        // Rows: unit at first vertex, actual seeds, then incoming arc IDs.
        // Columns: final vertex, then outgoing arc IDs (weight included).
        List in, out;
        Values mat;
        Load load;
        int cols() const { return int(out.size())+1; }
        int rows() const { return int(in.size())+2; }
        void reset(const T& zero) { mat.assign(std::size_t(rows())*cols(), zero); }
        T at(int i, int j) const { return mat[i*cols()+j]; }
    };

    int n_, limit_;
    S op_;
    std::vector<Block> tree_;
    List leaf_;
    Values vertex_, seed_;
    std::vector<Values> weight_;
    std::map<int,std::pair<int,int>> ends_;

    void check(int x) const {
        if (x < 0 || x >= n_) throw std::out_of_range("CutwidthDAG: vertex");
    }
    void validate(const Edge& e) const {
        check(e.u);
        check(e.v);
        if (e.u >= e.v || ends_.count(e.id))
            throw std::invalid_argument("CutwidthDAG: nonforward or duplicate ID");
    }
    static int find(const List& a, int id) {
        return int(std::find(a.begin(),a.end(),id) - a.begin());
    }
    void attach(const Edge& e) {
        ends_.emplace(e.id,std::pair{e.u,e.v});
        tree_[leaf_[e.u]].out.push_back(e.id);
        weight_[e.u].push_back(e.value);
        tree_[leaf_[e.v]].in.push_back(e.id);
    }
    void single(Block& a, int x) {
        int d = int(a.out.size()) - int(a.in.size());
        a.load = {d,std::max(0,d)};
        a.reset(op_.zero());
        for (int i = 0; i < a.rows(); ++i) {
            T w = i == 1 ? op_.mul(seed_[x],vertex_[x]) : T(vertex_[x]);
            int base = i*a.cols();
            a.mat[base] = w;
            for (int j = 0; j < int(a.out.size()); ++j)
                a.mat[base+1+j] = op_.mul(w,weight_[x][j]);
        }
    }

    // Arcs skipping the entire block are deliberately absent. Only an arc
    // with an endpoint here can affect the block, even after insertion.
    void merge(Block& z, const Block& a, const Block& b) const {
        z.load = append(a.load,b.load);
        z.in = a.in;
        z.out = b.out;
        for (int id : b.in)
            if (find(a.out,id) == int(a.out.size())) z.in.push_back(id);
        for (int id : a.out)
            if (find(b.in,id) == int(b.in.size())) z.out.push_back(id);

        z.reset(op_.zero());
        // Contributions that start on the right (including the seed row).
        for (int i = 1; i < b.rows(); ++i) {
            int k = i == 1 ? 1 : 2 + find(z.in,b.in[i-2]);
            if (k == z.rows()) continue;
            for (int j = 0; j < b.cols(); ++j) z.mat[k*z.cols()+j] = b.at(i,j);
        }
        // Each left-to-right path uses exactly one connecting arc.
        for (int p = 1; p < a.cols(); ++p) {
            int q = find(b.in,a.out[p-1]) + 2;
            if (q == b.rows()) {
                int col = find(z.out,a.out[p-1]) + 1;
                for (int i = 0; i < a.rows(); ++i) z.mat[i*z.cols()+col] = a.at(i,p);
                continue;
            }
            for (int i = 0; i < a.rows(); ++i) {
                T w = a.at(i,p);
                for (int j = 0; j < b.cols(); ++j) {
                    int idx = i*z.cols()+j;
                    z.mat[idx] = op_.add(z.mat[idx],op_.mul(w,b.at(q,j)));
                }
            }
        }
    }
    void rebuild(int x, int l, int r, int u, int v) {
        if (u >= 0 && (u < l || u >= r) && (v < l || v >= r)) return;
        if (r-l == 1) {
            leaf_[l] = x;
            single(tree_[x],l);
            return;
        }
        int m = (l+r)/2, y = x+2*(m-l);
        rebuild(x+1,l,m,u,v);
        rebuild(y,m,r,u,v);
        merge(tree_[x],tree_[x+1],tree_[y]);
    }
    void refresh(int u, int v = -1) { rebuild(0,0,n_,u,v); }
    Load traffic(int x, int l, int r, int a, int b) const {
        if (r <= a || b <= l) return {};
        if (a <= l && r <= b) return tree_[x].load;
        int m = (l+r)/2;
        return append(traffic(x+1,l,m,a,b), traffic(x+2*(m-l),m,r,a,b));
    }

    int peak(int u, int v) const {
        return traffic(0,0,n_,0,u+1).net + traffic(0,0,n_,u+1,v).peak;
    }
    void refresh_many(int x, int l, int r, const List& points, int& next) {
        if (next == int(points.size()) || points[next] >= r) return;
        if (r-l == 1) {
            single(tree_[x],l);
            ++next;
            return;
        }
        int m = (l+r)/2, y = x+2*(m-l);
        refresh_many(x+1,l,m,points,next);
        refresh_many(y,m,r,points,next);
        merge(tree_[x],tree_[x+1],tree_[y]);
    }

    T evaluate(int s, int t, bool seeds) const {
        if (s > t) return op_.zero();
        std::vector<std::pair<int,T>> carry;
        Values row;
        auto walk = [&](auto&& self, int x, int l, int r) -> void {
            if (r <= s || l > t) return;
            if (l < s || r > t+1) {
                int m = (l+r)/2;
                self(self,x+1,l,m);
                self(self,x+2*(m-l),m,r);
                return;
            }
            const Block& a = tree_[x];
            row.assign(a.cols(),op_.zero());
            if (seeds || l == s)
                for (int j = 0; j < a.cols(); ++j) row[j] = a.at(seeds ? 1 : 0,j);
            // Keep arcs that bypass this block without examining their span.
            for (int i = 0; i < int(carry.size());) {
                int k = find(a.in,carry[i].first)+2;
                if (k == a.rows()) { ++i; continue; }
                for (int j = 0; j < a.cols(); ++j)
                    row[j] = op_.add(row[j],op_.mul(carry[i].second,a.at(k,j)));
                if (i+1 != int(carry.size())) carry[i] = carry.back();
                carry.pop_back();
            }
            for (int j = 1; j < a.cols(); ++j)
                carry.emplace_back(a.out[j-1],row[j]);
        };
        walk(walk,0,0,n_);
        return row[0];
    }

public:
    CutwidthDAG(int n, int k, const std::vector<Edge>& edges = {}, S op = {})
        : n_(n), limit_(k), op_(std::move(op)) {
        if (n < 0 || k < 0) throw std::invalid_argument("CutwidthDAG: negative size");
        if (k > 4096 || n > (1<<26)) throw std::length_error("CutwidthDAG: size");
        leaf_.resize(n);
        vertex_.assign(n,op_.one());
        seed_.assign(n,op_.zero());
        weight_.resize(n);
        if (n) {
            tree_.resize(2*n-1);
            refresh(-1);
        }
        // Validate coverage before allocating any nontrivial matrix.
        List diff(n);
        for (const auto& e : edges) {
            validate(e);
            if (tree_[leaf_[e.u]].out.size() >= std::size_t(k) ||
                tree_[leaf_[e.v]].in.size() >= std::size_t(k))
                throw std::length_error("CutwidthDAG: width");
            attach(e);
            ++diff[e.u];
            --diff[e.v];
        }
        int load = 0;
        for (int d : diff) if ((load += d) > k) throw std::length_error("CutwidthDAG: width");
        if (!edges.empty()) refresh(-1);
    }

    int width() const { return n_ ? tree_[0].load.peak : 0; }
    void insert(const Edge& e) {
        validate(e);
        // Load at u, plus the largest prefix increase strictly before v.
        if (peak(e.u,e.v) >= limit_) throw std::length_error("CutwidthDAG: width");
        attach(e);
        refresh(e.u,e.v);
    }
    // Check the entire explicit batch before installing any of its IDs.
    // Allocation failures and exceptions from user operations are not covered.
    void insert_many(const std::vector<Edge>& edges) {
        if (edges.empty()) return;
        if (edges.size() > INT_MAX) throw std::length_error("CutwidthDAG: batch size");
        std::set<int> ids;
        std::map<int,int> delta;
        for (const Edge& e : edges) {
            validate(e);
            if (!ids.insert(e.id).second) throw std::invalid_argument("CutwidthDAG: duplicate ID");
            ++delta[e.u];
            --delta[e.v];
        }
        List points;
        int prev = 0, added = 0;
        for (auto [x,d] : delta) {
            if (added && added > limit_-peak(prev,x))
                throw std::length_error("CutwidthDAG: width");
            points.push_back(x);
            added += d;
            prev = x;
        }
        for (const Edge& e : edges) attach(e);
        int next = 0;
        refresh_many(0,0,n_,points,next);
    }
    bool erase(int id) {
        auto pos = ends_.find(id);
        if (pos == ends_.end()) return false;
        auto [u,v] = pos->second;
        List& a = tree_[leaf_[u]].out;
        List& b = tree_[leaf_[v]].in;
        int j = find(a,id);
        a.erase(a.begin()+j);
        weight_[u].erase(weight_[u].begin()+j);
        b.erase(b.begin()+find(b,id));
        ends_.erase(pos);
        refresh(u,v);
        return true;
    }
    void set_edge(int id, T value) {
        auto pos = ends_.find(id);
        if (pos == ends_.end()) throw std::out_of_range("CutwidthDAG: edge");
        int u = pos->second.first;
        weight_[u][find(tree_[leaf_[u]].out,id)] = std::move(value);
        refresh(u);
    }
    void set_seed(int v, T value) {
        check(v);
        seed_[v] = std::move(value);
        refresh(v);
    }
    void set_vertex(int v, T value) {
        check(v);
        vertex_[v] = std::move(value);
        refresh(v);
    }
    int clear_in(int v) {
        check(v);
        const List& ids = tree_[leaf_[v]].in;
        int count = int(ids.size());
        while (!ids.empty()) erase(ids.back());
        return count;
    }
    int clear_incident(int v) {
        int count = clear_in(v);
        return count + clear_out(v);
    }
    int clear_out(int v) {
        check(v);
        const List& ids = tree_[leaf_[v]].out;
        int count = int(ids.size());
        while (!ids.empty()) erase(ids.back());
        return count;
    }
    // Endpoints included. The trivial path at v contributes vertex[v].
    T paths(int s, int t) const { check(s); check(t); return evaluate(s,t,false); }
    T dp(int t) const { check(t); return evaluate(0,t,true); }
};
} // namespace eez::fast
