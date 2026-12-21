#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalTopologicalOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalTopologicalOrder.hpp.html
#include "TopologicalSort.hpp"
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TopologicalInsertion {
    bool accepted;
    std::vector<int> cycle; // On rejection: u, v, ..., u for the proposed u -> v.
};

class IncrementalTopologicalOrder {
    std::vector<std::vector<int>> out,in;
    std::vector<int> permutation,position_,pred;
    std::vector<bool> forward_mark,backward_mark;
    std::vector<int> forward,backward,slots;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative topological order size");
        return n;
    }
    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= out.size())
            throw std::out_of_range("incremental topological vertex");
    }
    void add(int u,int v) { out[u].push_back(v); in[v].push_back(u); }

public:
    IncrementalTopologicalOrder(int n,std::span<const std::pair<int,int>> initial = {})
        : out(checked(n)),in(n),position_(n),pred(n),forward_mark(n),backward_mark(n) {
        for (auto [u,v] : initial) { check(u); check(v); add(u,v); }
        auto init = topological_sort(out);
        if (!init.acyclic()) throw std::invalid_argument("initial topological graph is cyclic");
        permutation = std::move(init.order);
        for (int i = 0; i < n; ++i) position_[permutation[i]] = i;
    }
    std::span<const int> order() const { return permutation; }
    int rank(int v) const { check(v); return position_[v]; }

    TopologicalInsertion insert(int u,int v) {
        check(u); check(v);
        if (u == v) return {false,{u,u}};
        const int hi = position_[u],lo = position_[v];
        if (hi < lo) { add(u,v); return {true,{}}; }

        forward.assign(1,v); forward_mark[v] = true; pred[v] = -1;
        for (std::size_t i = 0; i < forward.size() && !forward_mark[u]; ++i) {
            const int x = forward[i];
            for (int y : out[x]) if (position_[y] <= hi && !forward_mark[y]) {
                forward_mark[y] = true; pred[y] = x; forward.push_back(y);
            }
        }
        if (forward_mark[u]) {
            std::vector<int> cycle;
            for (int x = u; x != -1; x = pred[x]) cycle.push_back(x);
            cycle.push_back(u);
            std::reverse(cycle.begin(),cycle.end());
            for (int x : forward) forward_mark[x] = false;
            return {false,std::move(cycle)};
        }

        backward.assign(1,u); backward_mark[u] = true;
        for (std::size_t i = 0; i < backward.size(); ++i)
            for (int y : in[backward[i]]) if (position_[y] >= lo && !backward_mark[y]) {
                backward_mark[y] = true; backward.push_back(y);
            }

        auto by_position = [&](int a,int b) { return position_[a] < position_[b]; };
        std::sort(backward.begin(),backward.end(),by_position);
        std::sort(forward.begin(),forward.end(),by_position);
        slots.clear();
        std::size_t b = 0,f = 0;
        while (b < backward.size() || f < forward.size()) {
            if (f == forward.size() || (b < backward.size() && by_position(backward[b],forward[f])))
                slots.push_back(position_[backward[b++]]);
            else
                slots.push_back(position_[forward[f++]]);
        }
        // The two reached sets are disjoint: an intersection would give v -> u.
        // Move ancestors earlier, then descendants later, leaving other ranks alone.
        std::size_t i = 0;
        for (int x : backward) {
            backward_mark[x] = false;
            position_[x] = slots[i++]; permutation[position_[x]] = x;
        }
        for (int x : forward) {
            forward_mark[x] = false;
            position_[x] = slots[i++]; permutation[position_[x]] = x;
        }
        add(u,v);
        return {true,{}};
    }
};

} // namespace eez::daily
