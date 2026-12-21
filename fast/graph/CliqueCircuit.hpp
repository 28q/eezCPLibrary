#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CliqueCircuit.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/CliqueCircuit.hpp.html
#include <algorithm>
#include <bit>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// A decomposable arithmetic circuit for all nonempty cliques.
// The graph is undirected; loops and repeated edges have no effect.
class CliqueCircuit {
public:
    using Count = unsigned __int128;
    template<class T>
    struct Profile { T total; std::vector<T> gradient; };

private:
    using Mask = std::uint64_t;
    enum Kind { input, sum, attach, join };
    struct Gate { int a,b; Kind kind; };
    static constexpr Count cap = Count(1)<<64;
    int n_, width_ = 0, root_ = -1;
    std::size_t limit_;
    std::vector<Gate> gates_;
    std::vector<Count> ways_;

    // sum = A+B, attach = A(1+B) with a singleton A,
    // join = A+B+AB on disjoint sets of input vertices.
    int make(int a,int b,Kind kind) {
        if (b < 0) return a;
        if (gates_.size() >= limit_) throw std::length_error("CliqueCircuit: node limit");
        Count x = ways_[a], y = ways_[b], z = cap;
        if (x < cap && y < cap) {
            if (kind == sum) z = x+y;
            else if (kind == attach) z = 1+y;
            else z = x+y+x*y;
        }
        ways_.push_back(std::min(z,cap));
        gates_.push_back({a,b,kind});
        return int(gates_.size())-1;
    }
    static Mask component(Mask u,const std::vector<Mask>& adj,bool complement) {
        Mask reached = u & -u, todo = reached;
        while (todo) {
            Mask v = adj[std::countr_zero(todo)];
            todo &= todo-1;
            Mask fresh = (complement ? ~v : v) & u & ~reached;
            todo |= fresh;
            reached |= fresh;
        }
        return reached;
    }
    // N(U) = circuit on the nonempty cliques in U. Cache within
    // each forward neighborhood; all children precede their parent.
    int sub(Mask u,const std::vector<int>& ids,const std::vector<Mask>& adj,
            std::map<Mask,int>& memo) {
        if (!u) return -1;
        if (!(u & (u-1))) return ids[std::countr_zero(u)];
        if (auto found = memo.find(u); found != memo.end()) return found->second;
        int answer;
        Mask part = component(u,adj,false);
        Kind kind = sum;
        if (part == u) {
            part = component(u,adj,true);
            kind = join;
        }
        if (part != u) {
            int a = sub(part,ids,adj,memo);
            int b = sub(u^part,ids,adj,memo);
            answer = make(a,b,kind);
        } else {
            int best = -1, v = -1;
            for (Mask m = u; m; m &= m-1) {
                int j = std::countr_zero(m);
                int score = std::popcount(u & ~adj[j]);
                if (score > best) best = score, v = j;
            }
            int a = sub(u^(Mask(1)<<v),ids,adj,memo);
            int b = sub(u&adj[v],ids,adj,memo);
            answer = make(a,make(ids[v],b,attach),sum);
        }
        memo.emplace(u,answer);
        return answer;
    }

public:
    CliqueCircuit(int n,const std::vector<std::pair<int,int>>& edges,
                  std::size_t limit = 2'000'000)
        : n_(n), limit_(std::min(limit,std::size_t(INT_MAX))) {
        if (n < 0) throw std::invalid_argument("CliqueCircuit: negative size");
        if (std::size_t(n) > limit_) throw std::length_error("CliqueCircuit: node limit");
        if (!n && edges.empty()) return;
        std::vector<std::vector<int>> g(n);
        for (auto [u,v] : edges) {
            if (u < 0 || u >= n || v < 0 || v >= n)
                throw std::out_of_range("CliqueCircuit: endpoint");
            if (u != v) g[u].push_back(v), g[v].push_back(u);
        }
        std::vector<int> deg(n), order;
        using Pair = std::pair<int,int>;
        std::priority_queue<Pair,std::vector<Pair>,std::greater<Pair>> heap;
        for (int u = 0; u < n; ++u) {
            auto& v = g[u];
            std::sort(v.begin(),v.end());
            v.erase(std::unique(v.begin(),v.end()),v.end());
            deg[u] = int(v.size());
            heap.emplace(deg[u],u);
        }
        while (!heap.empty()) {
            auto [d,u] = heap.top();
            heap.pop();
            if (d != deg[u]) continue;
            if (d > 64) throw std::length_error("CliqueCircuit: degeneracy");
            width_ = std::max(width_,d);
            deg[u] = -1;
            order.push_back(u);
            auto& v = g[u];
            std::erase_if(v,[&](int j) { return deg[j] < 0; });
            for (int j : v) heap.emplace(--deg[j],j);
        }

        gates_.resize(n,Gate{-1,-1,input});
        ways_.resize(n,1);
        std::vector<int> slot(n,-1);
        for (int& u : order) {
            const auto& ids = g[u];
            int d = int(ids.size());
            if (!d) continue;
            for (int i = 0; i < d; ++i) slot[ids[i]] = i;
            std::vector<Mask> adj(d);
            for (int i = 0; i < d; ++i) for (int v : g[ids[i]]) {
                int j = slot[v];
                if (j >= 0) {
                    adj[i] |= Mask(1)<<j;
                    adj[j] |= Mask(1)<<i;
                }
            }
            for (int i : ids) slot[i] = -1;
            std::map<Mask,int> memo;
            Mask all = d == 64 ? ~Mask(0) : (Mask(1)<<d)-1;
            u = make(u,sub(all,ids,adj,memo),attach);
        }
        while (order.size() > 1) {
            std::size_t k = 0;
            for (std::size_t i = 0; i < order.size(); i += 2)
                order[k++] = make(order[i],i+1 < order.size() ? order[i+1] : -1,sum);
            order.resize(k);
        }
        root_ = order.front();
    }

    int degeneracy() const { return width_; }
    std::size_t nodes() const { return gates_.size(); }
    Count count() const { return root_ < 0 ? 0 : ways_[root_]; }

    // Zero-based circuit order, not lexicographic. Returned IDs sorted.
    std::optional<std::vector<int>> kth(std::uint64_t k) const {
        if (k >= count()) return std::nullopt;
        std::vector<int> answer;
        auto visit = [&](auto&& self,int v,Count rank) -> void {
            if (v < n_) { answer.push_back(v); return; }
            auto [a,b,kind] = gates_[v];
            if (kind == attach) {
                answer.push_back(a);
                if (rank) self(self,b,rank-1);
            } else if (rank < ways_[a]) {
                self(self,a,rank);
            } else {
                rank -= ways_[a];
                if (rank < ways_[b]) self(self,b,rank);
                else {
                    rank -= ways_[b];
                    self(self,a,rank/ways_[b]);
                    self(self,b,rank%ways_[b]);
                }
            }
        };
        visit(visit,root_,k);
        std::sort(answer.begin(),answer.end());
        return answer;
    }

    // Any commutative semiring. Differentiate formally; neither
    // subtraction nor division by the weight is required.
    template<class T,class S>
    Profile<T> profile(const std::vector<T>& weights,const S& op) const {
        if (weights.size() != std::size_t(n_))
            throw std::invalid_argument("CliqueCircuit: weight count");
        if (root_ < 0) return {op.zero(),{}};
        std::vector<T> val = weights;
        val.reserve(nodes());
        for (int i = n_; i < int(nodes()); ++i) {
            auto [a,b,kind] = gates_[i];
            if (kind == sum) val.push_back(op.add(val[a],val[b]));
            else {
                T z = op.mul(val[a],op.add(op.one(),val[b]));
                val.push_back(kind == attach ? z : op.add(z,val[b]));
            }
        }
        std::vector<T> der(nodes(),op.zero());
        der[root_] = op.one();
        for (int i = int(nodes()); i-- > n_;) {
            auto [a,b,kind] = gates_[i];
            if (kind == sum) {
                der[a] = op.add(der[a],der[i]);
                der[b] = op.add(der[b],der[i]);
            } else {
                der[a] = op.add(der[a],op.mul(der[i],op.add(op.one(),val[b])));
                T f = kind == attach ? T(val[a]) : op.add(op.one(),val[a]);
                der[b] = op.add(der[b],op.mul(der[i],f));
            }
        }
        der.erase(der.begin()+n_,der.end());
        return {val[root_],std::move(der)};
    }
};
} // namespace eez::fast
