#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/cut_forest_fold.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/cut_forest_fold.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Nonempty undirected tree. Fold order is DFS preorder from root, visiting
// adjacency in input edge order. op must be associative with identity e.
template<class T, class Op>
class CutForestFold {
    int n_, root_;
    T e_;
    Op op_;
    std::vector<int> tin_, tout_, child_;
    std::vector<T> seg_;

    T fold(int first, int last) const {
        auto l = std::size_t(n_) + first, r = std::size_t(n_) + last;
        T left = e_, right = e_;
        for (; l < r; l /= 2, r /= 2) {
            if (l & 1) left = op_(left, seg_[l++]);
            if (r & 1) right = op_(seg_[--r], right);
        }
        return op_(left, right);
    }

public:
    CutForestFold(const std::vector<std::pair<int, int>>& edges,
                  const std::vector<T>& values, T e, Op op, int root = 0)
        : root_(root), e_(std::move(e)), op_(std::move(op)) {
        if (values.empty() || values.size() > std::size_t(std::numeric_limits<int>::max()) ||
            edges.size() != values.size() - 1)
            throw std::invalid_argument("expected nonempty tree with n-1 edges");
        n_ = static_cast<int>(values.size());
        if (root < 0 || root >= n_) throw std::out_of_range("root vertex");
        std::vector<std::vector<std::pair<int, int>>> adj(n_);
        for (int id = 0; id < n_ - 1; ++id) {
            auto [u, v] = edges[id];
            if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range("edge endpoint");
            adj[u].emplace_back(v, id);
            adj[v].emplace_back(u, id);
        }
        tin_.assign(n_, -1);
        tout_.resize(n_);
        child_.resize(n_ - 1);
        seg_.assign(std::size_t(n_) * 2, e_);
        struct Frame { int v, edge; std::size_t next; };
        std::vector<Frame> dfs{{root, -1, 0}};
        int clock = 1;
        tin_[root] = 0;
        seg_[n_] = values[root];
        while (!dfs.empty()) {
            auto& f = dfs.back();
            if (f.next == adj[f.v].size()) {
                tout_[f.v] = clock;
                dfs.pop_back();
                continue;
            }
            const auto [v, id] = adj[f.v][f.next++];
            if (id == f.edge) continue;
            if (tin_[v] >= 0) throw std::invalid_argument("cycle in tree");
            child_[id] = v;
            tin_[v] = clock++;
            seg_[std::size_t(n_) + tin_[v]] = values[v];
            dfs.push_back({v, id, 0});
        }
        if (clock != n_) throw std::invalid_argument("disconnected tree");
        for (int i = n_; --i > 0;)
            seg_[i] = op_(seg_[std::size_t(i) * 2], seg_[std::size_t(i) * 2 + 1]);
    }

    void set(int v, T value) {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex index");
        auto i = std::size_t(n_) + tin_[v];
        seg_[i] = std::move(value);
        while ((i /= 2) != 0) seg_[i] = op_(seg_[2*i], seg_[2*i+1]);
    }

    // Return (rootmost vertex, preorder fold) for each component, in preorder
    // of those vertices. Cut IDs refer to the original input order.
    std::vector<std::pair<int, T>> fold_components(const std::vector<int>& cut_edges) const {
        std::vector<int> cuts;
        cuts.reserve(cut_edges.size());
        for (int id : cut_edges) {
            if (id < 0 || id >= n_ - 1) throw std::out_of_range("cut edge index");
            cuts.push_back(child_[id]);
        }
        std::sort(cuts.begin(), cuts.end(), [&](int x, int y) { return tin_[x] < tin_[y]; });
        cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());

        std::vector<std::pair<int, T>> answer;
        answer.reserve(cuts.size() + 1);
        struct Frame { std::size_t component; int next; };
        std::vector<Frame> stack;
        auto push = [&](int v) {
            stack.push_back({answer.size(), tin_[v]});
            answer.emplace_back(v, e_);
        };
        auto append_gap = [&](const Frame& f, int last) {
            auto& value = answer[f.component].second;
            if (f.next < last) value = op_(value, fold(f.next, last));
        };
        auto finish = [&] {
            const auto& f = stack.back();
            append_gap(f, tout_[answer[f.component].first]);
            stack.pop_back();
        };

        push(root_);
        for (int v : cuts) {
            while (tout_[answer[stack.back().component].first] <= tin_[v]) finish();
            auto& parent = stack.back();
            append_gap(parent, tin_[v]);
            parent.next = tout_[v];
            push(v);
        }
        while (!stack.empty()) finish();
        return answer;
    }
};
} // namespace eez::daily
