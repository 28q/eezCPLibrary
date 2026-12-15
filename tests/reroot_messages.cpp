#include "../daily/tree/RerootMessages.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using eez::daily::reroot_messages;
using Edge = std::pair<int, int>;

struct Message {
    std::string text;
    explicit Message(std::string s) : text(std::move(s)) {}
};

static void check(int n, const std::vector<Edge>& edges) {
    const auto combine = [](const Message& a, const Message& b) { return Message(a.text + b.text); };
    const auto send = [](std::size_t i, int from, int to, const Message& m) {
        return Message("(" + std::to_string(from) + ">" + std::to_string(to) + "#" +
                       std::to_string(i) + ":" + m.text + ")");
    };
    const auto finish = [](int v, const Message& m) { return std::to_string(v) + ":" + m.text; };
    std::size_t sends = 0, finals = 0;
    const auto result = reroot_messages(n, edges, Message(""), combine,
        [&](std::size_t i, int from, int to, const Message& m) { ++sends; return send(i, from, to, m); },
        [&](int v, const Message& m) { ++finals; return finish(v, m); });
    assert(sends == 2 * edges.size() && finals == static_cast<std::size_t>(n));
    // Independent recursive specification: check the globally ordered edge list at every vertex.
    const auto naive = [&](const auto& self, int v, int blocked) -> Message {
        std::string text;
        for (std::size_t i = 0; i < edges.size(); ++i) {
            auto [a, b] = edges[i];
            if (b == v) std::swap(a, b);
            if (a == v && b != blocked) text += send(i, b, v, self(self, b, v)).text;
        }
        return Message(std::move(text));
    };
    for (int v = 0; v < n; ++v) assert(result.vertices[v] == finish(v, naive(naive, v, -1)));
    for (std::size_t i = 0; i < edges.size(); ++i) {
        const auto [a, b] = edges[i];
        assert(result.messages[i][0].text == send(i, a, b, naive(naive, a, b)).text);
        assert(result.messages[i][1].text == send(i, b, a, naive(naive, b, a)).text);
    }
}

int main() {
    check(0, {});
    check(1, {});
    check(5, {{2, 3}, {2, 0}, {1, 2}, {2, 4}}); // Parent occupies a middle ID at vertex 2.
    std::mt19937 rng(468731);
    for (int t = 0; t < 2200; ++t) {
        const int n = 1 + rng() % 18;
        std::vector<Edge> edges;
        for (int v = 1; v < n; ++v) if (rng() % 5 != 0) {
            const int p = rng() % v;
            if (rng() % 2) edges.emplace_back(v, p);
            else edges.emplace_back(p, v);
        }
        std::shuffle(edges.begin(), edges.end(), rng);
        check(n, edges);
    }

    const auto plus = std::plus<int>();
    const auto count = [](std::size_t, int, int, int x) { return x + 1; };
    const auto finish = [](int, int x) { return x + 1; };
    constexpr int n = 200000;
    std::vector<Edge> e;
    for (int v = 1; v < n; ++v) e.emplace_back(v - 1, v);
    {
        const auto x = reroot_messages(n, e, 0, plus, count, finish);
        assert(x.vertices.front() == n && x.vertices.back() == n);
        assert(x.messages[n / 2][0] == n / 2 + 1 && x.messages[n / 2][1] == n / 2 - 1);
    }
    for (auto& p : e) p.first = 0;
    {
        const auto x = reroot_messages(n, e, 0, plus, count, finish);
        assert(x.vertices.front() == n && x.vertices.back() == n);
        assert(x.messages.back()[0] == n - 1 && x.messages.front()[1] == 1);
    }
    struct ReadOnlyCombine {
        int operator()(const int& a, const int& b) const { return a + b; }
        int operator()(int&, int&) const { assert(false); return 0; }
    };
    struct ReadOnlySend {
        int operator()(std::size_t, int, int, const int& x) const { return x + 1; }
        int operator()(std::size_t, int, int, int&) const { assert(false); return 0; }
    };
    const auto readonly = reroot_messages(3, std::vector<Edge>{{0, 1}, {1, 2}}, 0,
                                           ReadOnlyCombine(), ReadOnlySend(), finish);
    assert(readonly.vertices == std::vector<int>(3, 3));
    const auto flags = reroot_messages(2, std::vector<Edge>{{1, 0}}, false, std::logical_or<>(),
        [](std::size_t, int v, int, bool x) { return v == 1 || x; }, [](int, bool x) { return x; });
    assert(flags.vertices[0] && !flags.vertices[1]);
    for (const auto& edges : {std::vector<Edge>{{0, 0}}, std::vector<Edge>{{1, 2}, {2, 1}},
                             std::vector<Edge>{{0, 1}, {1, 2}, {2, 0}}}) {
        bool bad = false;
        try { (void)reroot_messages(4, edges, 0, plus, count, finish); }
        catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
    }
    bool bad = false;
    try { (void)reroot_messages(4, std::vector<Edge>{{-1, 3}}, 0, plus, count, finish); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
}
