#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ShortCycles.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/ShortCycles.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
// Vertex-simple undirected cycles; different parallel input edges are
// different choices. F is a commutative semiring with F(0), + and *.
template<class F>
class ShortCycles {
public:
    struct Profile {
        F total;
        // Partial derivatives, not contributions multiplied by own weight.
        std::vector<F> vertex, edge;
    };
private:
    struct Arc { int to, id; };
    int n_, unique_ = 0;
    std::vector<int> group_, rank_;
    std::vector<std::vector<Arc>> adj_;

    template<bool four>
    Profile evaluate(const std::vector<F>& x, const std::vector<F>& w) const {
        if (x.size() != adj_.size() || w.size() != group_.size())
            throw std::invalid_argument("cycle weight count");
        std::vector<F> y(unique_,F(0)), g(unique_,F(0)), h(n_,F(0));
        for (std::size_t i = 0; i < group_.size(); ++i) {
            int j = group_[i];
            if (j >= 0) y[j] = y[j] + w[i];
        }
        std::vector<int> mark(n_,INT_MIN);
        std::vector<int> direct(four ? 0 : n_);
        std::vector<F> sums(four ? n_ : 0,F(0));
        F total(0);
        for (int a = 0; a < n_; ++a) {
            // a is the unique maximum in degree order.
            int lower = 0;
            for (auto [b,i] : adj_[a]) {
                if (rank_[b] >= rank_[a]) break;
                ++lower;
                if constexpr (!four) { mark[b] = a; direct[b] = i; }
            }
            if (lower < 2) continue;
            for (int pass = 0; pass < (four ? 2 : 1); ++pass) {
                int stamp = pass ? -a-1 : a;
                for (int t = 0; t < lower; ++t) {
                    auto [b,i] = adj_[a][pass ? lower-1-t : t];
                    F via = x[b]*y[i];
                    F leave(0);
                    for (auto [c,j] : adj_[b]) {
                        if (rank_[c] >= (four ? rank_[a] : rank_[b])) break;
                        if constexpr (four) {
                            // Sums of earlier a-d-c wedges excluding both
                            // endpoints. Reverse order supplies the other side.
                            F path = via*y[j];
                            if (mark[c] != stamp) {
                                mark[c] = stamp;
                                sums[c] = path;
                                continue;
                            }
                            F rest = x[a]*x[c]*sums[c];
                            leave = leave + rest*y[j];
                            g[j] = g[j] + rest*via;
                            if (!pass) {
                                F both = path*sums[c];
                                h[a] = h[a] + x[c]*both;
                                h[c] = h[c] + x[a]*both;
                            }
                            sums[c] = sums[c] + path;
                        } else {
                            if (mark[c] != a) continue;
                            int k = direct[c];
                            F ends = x[a]*x[c];
                            F rest = ends*y[k];
                            F path = via*y[j];
                            F both = path*y[k];
                            h[a] = h[a] + x[c]*both;
                            h[c] = h[c] + x[a]*both;
                            leave = leave + rest*y[j];
                            g[j] = g[j] + rest*via;
                            g[k] = g[k] + ends*path;
                        }
                    }
                    if (!pass) total = total + via*leave;
                    h[b] = h[b] + y[i]*leave;
                    g[i] = g[i] + x[b]*leave;
                }
            }
        }
        std::vector<F> answer;
        answer.reserve(group_.size());
        for (int j : group_) answer.push_back(j < 0 ? F(0) : g[j]);
        return {std::move(total),std::move(h),std::move(answer)};
    }
public:
    ShortCycles(int n, const std::vector<std::pair<int,int>>& edges) : n_(n) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        if (edges.size() > INT_MAX) throw std::length_error("edge count");
        adj_.resize(n);
        group_.assign(edges.size(),-1);
        struct Edge { int u,v,id; };
        std::vector<Edge> sorted;
        sorted.reserve(edges.size());
        for (int i = 0; i < int(edges.size()); ++i) {
            auto [u,v] = edges[i];
            if (u < 0 || u >= n || v < 0 || v >= n)
                throw std::out_of_range("cycle endpoint");
            if (u > v) std::swap(u,v);
            if (u != v) sorted.push_back({u,v,i});
        }
        std::sort(sorted.begin(),sorted.end(),[](const Edge& a, const Edge& b) {
            return a.u != b.u ? a.u < b.u : a.v < b.v;
        });
        int prev = -1, end = -1;
        for (auto [u,v,i] : sorted) {
            if (u != prev || v != end) {
                adj_[u].push_back({v,unique_});
                adj_[v].push_back({u,unique_});
                prev = u; end = v; ++unique_;
            }
            group_[i] = unique_-1;
        }
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int u, int v) {
            auto a = adj_[u].size(), b = adj_[v].size();
            return a != b ? a < b : u < v;
        });
        rank_.resize(n);
        for (int i = 0; i < n; ++i) rank_[order[i]] = i;
        for (auto& row : adj_) std::sort(row.begin(),row.end(),[&](Arc a, Arc b) {
            return rank_[a.to] < rank_[b.to];
        });
    }
    Profile triangles(const std::vector<F>& vertex, const std::vector<F>& edge) const {
        return evaluate<false>(vertex,edge);
    }
    Profile quadrangles(const std::vector<F>& vertex, const std::vector<F>& edge) const {
        return evaluate<true>(vertex,edge);
    }
};
} // namespace eez::fast
