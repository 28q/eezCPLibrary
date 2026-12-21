#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/RerootMessages.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html
#include <array>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<class M, class R>
struct RerootMessageResult {
    std::vector<R> vertices;
    std::vector<std::array<M, 2>> messages;
};

template<class M, class Combine, class Send, class Finish>
auto reroot_messages(int n, std::span<const std::pair<int, int>> edges,
                     const M& identity, Combine combine, Send send, Finish finish) {
    using Size = std::size_t;
    using R = std::decay_t<std::invoke_result_t<Finish&, int, const M&>>;
    constexpr Size none = std::numeric_limits<Size>::max();
    if (n < 0) throw std::invalid_argument("negative rerooting forest size");
    if (edges.size() > (n ? static_cast<Size>(n - 1) : 0))
        throw std::invalid_argument("rerooting requires a forest");
    std::vector<std::vector<Size>> adj(n);
    for (Size i = 0; i < edges.size(); ++i) {
        const auto [u, v] = edges[i];
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("rerooting endpoint outside forest");
        adj[u].push_back(2 * i);
        adj[v].push_back(2 * i + 1);
    }
    const auto to = [&](Size arc) {
        const auto [u, v] = edges[arc / 2];
        return arc % 2 ? u : v;
    };
    std::vector<Size> parent(n, none);
    std::vector<bool> seen(n);
    std::vector<int> order;
    order.reserve(n);
    for (int root = 0; root < n; ++root) {
        if (seen[root]) continue;
        Size start = order.size();
        order.push_back(root);
        seen[root] = true;
        for (; start < order.size(); ++start) {
            const int v = order[start];
            for (Size a : adj[v]) {
                if (a == parent[v]) continue;
                const int w = to(a);
                if (seen[w]) throw std::invalid_argument("rerooting requires a forest");
                seen[w] = true;
                parent[w] = a ^ 1;
                order.push_back(w);
            }
        }
    }

    const auto join = [&](const M& a, const M& b) -> M { return combine(a, b); };
    RerootMessageResult<M, R> result;
    result.messages.assign(edges.size(), std::array<M, 2>{identity, identity});
    const auto value = [&](Size arc) -> M& { return result.messages[arc / 2][arc % 2]; };
    for (auto i = order.rbegin(); i != order.rend(); ++i) {
        const int v = *i;
        const Size p = parent[v];
        if (p == none) continue;
        M acc = identity;
        for (Size a : adj[v]) if (a != p) acc = join(acc, value(a ^ 1));
        value(p) = send(p / 2, v, to(p), std::as_const(acc));
    }

    std::vector<M> all(n, identity), prefix;
    for (int v : order) {
        const auto& outgoing = adj[v];
        const Size k = outgoing.size();
        prefix.resize(k + 1, identity);
        prefix[0] = identity;
        for (Size j = 0; j < k; ++j) prefix[j + 1] = join(prefix[j], value(outgoing[j] ^ 1));
        all[v] = prefix[k];
        M suffix = identity;
        for (Size j = k; j-- > 0;) {
            const Size a = outgoing[j];
            if (a != parent[v]) {
                const M without = join(prefix[j], suffix);
                value(a) = send(a / 2, v, to(a), without);
            }
            suffix = join(value(a ^ 1), suffix);
        }
    }
    result.vertices.reserve(n);
    for (int v = 0; v < n; ++v) {
        const M& acc = std::as_const(all)[v];
        result.vertices.push_back(finish(v, acc));
    }
    return result;
}

} // namespace eez::daily
