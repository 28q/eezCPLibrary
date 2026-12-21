#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/HubDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/HubDAG.hpp.html
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {
// Path sums in a fixed forward DAG with updates touching a designated set of hubs.
// Products are ordered along the path. No commutativity of mul or division.
template<class Ring>
class HubDAG {
public:
    using T = typename Ring::value_type;
    struct Edge { int from, to; T weight; };

private:
    static_assert(!std::is_same_v<T, bool>, "use an integer or wrapper for GF(2)");
    using V = std::vector<T>;
    using M = std::vector<V>;
    Ring op;
    T zero, one;
    int n, f, k;
    std::vector<int> hub, fixed;
    M p, pt, in, out, enter, leave, direct, transfer;

    void check(int v) const {
        if (v < 0 || v >= n) throw std::out_of_range("HubDAG: vertex");
    }
    int center(int v) const {
        check(v);
        if (hub[v] < 0) throw std::invalid_argument("HubDAG: not a hub");
        return hub[v];
    }
    void accum(T& z, const T& a, const T& b) const {
        z = op.add(z, op.mul(a, b));
    }

public:
    // Only edges between non-hubs are passed in the constructor.
    // Repeated edges add their weights. Other edges are initially absent.
    HubDAG(int vertices, std::vector<int> hubs, const std::vector<Edge>& backbone, Ring policy)
        : op(std::move(policy)), zero(op.zero()), one(op.one()), n(vertices), f(0), k(0) {
        if (n < 0 || hubs.size() > std::size_t(n)) throw std::invalid_argument("HubDAG: dimensions");
        hub.assign(n,-1);
        fixed.assign(n,-1);
        std::sort(hubs.begin(), hubs.end());
        for (int v : hubs) {
            check(v);
            if (hub[v] >= 0) throw std::invalid_argument("HubDAG: duplicate hub");
            hub[v] = k++;
        }
        for (int i = 0; i < n; ++i) if (hub[i] < 0) fixed[i] = f++;
        std::vector<std::vector<std::pair<int,T>>> next(f);
        for (const auto& e : backbone) {
            check(e.from);
            check(e.to);
            if (e.from >= e.to || hub[e.from] >= 0 || hub[e.to] >= 0)
                throw std::invalid_argument("HubDAG: invalid fixed edge");
            next[fixed[e.from]].emplace_back(fixed[e.to], e.weight);
        }
        // P: path sums without any hub. Store both triangular orientations
        // to stream a whole row or column during a single edge assignment.
        p.resize(f);
        pt.resize(f);
        for (int a = f; a-- > 0;) {
            p[a].assign(f - a, zero);
            p[a][0] = one;
            for (const auto& [b,w] : next[a])
                for (int t = b; t < f; ++t) accum(p[a][t-a], w, p[b][t-b]);
            pt[a].assign(a+1, zero);
            for (int b = a; b < f; ++b) pt[b][a] = p[a][b-a];
        }
        if (k) {
            in = out = enter = leave = M(k,V(f,zero));
            direct = transfer = M(k,V(k,zero));
        }
    }

    // For fixed->hub edges V and hub->fixed edges U, maintain
    // enter=P*V, leave=U*P and transfer=direct+U*P*V.
    void set_edge(int u, int v, T weight) {
        check(u);
        check(v);
        const int a = hub[u], b = hub[v];
        if (u >= v || (a < 0 && b < 0)) throw std::invalid_argument("HubDAG: immutable or backward edge");
        if (a < 0) {
            const int i = fixed[u];
            const T delta = op.sub(weight, in[b][i]);
            in[b][i] = std::move(weight);
            for (int t = 0; t <= i; ++t) accum(enter[b][t], pt[i][t], delta);
            for (int h = 0; h < b; ++h) accum(transfer[h][b], leave[h][i], delta);
        } else if (b < 0) {
            const int i = fixed[v];
            const T delta = op.sub(weight, out[a][i]);
            out[a][i] = std::move(weight);
            for (int t = i; t < f; ++t) accum(leave[a][t], delta, p[i][t-i]);
            for (int h = a+1; h < k; ++h) accum(transfer[a][h], delta, enter[h][i]);
        } else {
            transfer[a][b] = op.add(transfer[a][b], op.sub(weight, direct[a][b]));
            direct[a][b] = std::move(weight);
        }
    }
    void erase_edge(int u, int v) { set_edge(u,v,zero); }
    void clear_in(int v) {
        const int i = center(v);
        std::fill(in[i].begin(),in[i].end(),zero);
        std::fill(enter[i].begin(),enter[i].end(),zero);
        for (int a=0; a<i; ++a) direct[a][i] = transfer[a][i] = zero;
    }
    void clear_out(int v) {
        const int i = center(v);
        std::fill(out[i].begin(),out[i].end(),zero);
        std::fill(leave[i].begin(),leave[i].end(),zero);
        std::fill(direct[i].begin(),direct[i].end(),zero);
        std::fill(transfer[i].begin(),transfer[i].end(),zero);
    }
    void clear_incident(int v) { clear_in(v); clear_out(v); }

    T path(int u, int v) const {
        check(u);
        check(v);
        if (u >= v) return u == v ? one : zero;
        const int a = hub[u], b = hub[v], i = fixed[u], j = fixed[v];
        T ans = a < 0 && b < 0 ? p[i][j-i] : zero;
        V dp(k,zero);
        if (a >= 0) dp[a] = one;
        else for (int h=0; h<k; ++h) dp[h] = enter[h][i];
        for (int h=0; h<k; ++h) {
            if (h == b) return dp[h];
            if (b < 0) accum(ans,dp[h],leave[h][j]);
            for (int t=h+1; t<k; ++t) accum(dp[t],dp[h],transfer[h][t]);
        }
        return ans;
    }
};
} // namespace eez::fast
