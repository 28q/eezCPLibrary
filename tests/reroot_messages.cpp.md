---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/RerootMessages.hpp
    title: "\u9806\u5E8F\u3092\u4FDD\u3064\u68EE\u306E\u5168\u65B9\u4F4D\u6728 DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/RerootMessages.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class M, class R>\nstruct RerootMessageResult\
    \ {\n    std::vector<R> vertices;\n    std::vector<std::array<M, 2>> messages;\n\
    };\n\ntemplate<class M, class Combine, class Send, class Finish>\nauto reroot_messages(int\
    \ n, std::span<const std::pair<int, int>> edges,\n                     const M&\
    \ identity, Combine combine, Send send, Finish finish) {\n    using Size = std::size_t;\n\
    \    using R = std::decay_t<std::invoke_result_t<Finish&, int, const M&>>;\n \
    \   constexpr Size none = std::numeric_limits<Size>::max();\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative rerooting forest size\");\n    if (edges.size()\
    \ > (n ? static_cast<Size>(n - 1) : 0))\n        throw std::invalid_argument(\"\
    rerooting requires a forest\");\n    std::vector<std::vector<Size>> adj(n);\n\
    \    for (Size i = 0; i < edges.size(); ++i) {\n        const auto [u, v] = edges[i];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    rerooting endpoint outside forest\");\n        adj[u].push_back(2 * i);\n    \
    \    adj[v].push_back(2 * i + 1);\n    }\n    const auto to = [&](Size arc) {\n\
    \        const auto [u, v] = edges[arc / 2];\n        return arc % 2 ? u : v;\n\
    \    };\n    std::vector<Size> parent(n, none);\n    std::vector<bool> seen(n);\n\
    \    std::vector<int> order;\n    order.reserve(n);\n    for (int root = 0; root\
    \ < n; ++root) {\n        if (seen[root]) continue;\n        Size start = order.size();\n\
    \        order.push_back(root);\n        seen[root] = true;\n        for (; start\
    \ < order.size(); ++start) {\n            const int v = order[start];\n      \
    \      for (Size a : adj[v]) {\n                if (a == parent[v]) continue;\n\
    \                const int w = to(a);\n                if (seen[w]) throw std::invalid_argument(\"\
    rerooting requires a forest\");\n                seen[w] = true;\n           \
    \     parent[w] = a ^ 1;\n                order.push_back(w);\n            }\n\
    \        }\n    }\n\n    const auto join = [&](const M& a, const M& b) -> M {\
    \ return combine(a, b); };\n    RerootMessageResult<M, R> result;\n    result.messages.assign(edges.size(),\
    \ std::array<M, 2>{identity, identity});\n    const auto value = [&](Size arc)\
    \ -> M& { return result.messages[arc / 2][arc % 2]; };\n    for (auto i = order.rbegin();\
    \ i != order.rend(); ++i) {\n        const int v = *i;\n        const Size p =\
    \ parent[v];\n        if (p == none) continue;\n        M acc = identity;\n  \
    \      for (Size a : adj[v]) if (a != p) acc = join(acc, value(a ^ 1));\n    \
    \    value(p) = send(p / 2, v, to(p), std::as_const(acc));\n    }\n\n    std::vector<M>\
    \ all(n, identity), prefix;\n    for (int v : order) {\n        const auto& outgoing\
    \ = adj[v];\n        const Size k = outgoing.size();\n        prefix.resize(k\
    \ + 1, identity);\n        prefix[0] = identity;\n        for (Size j = 0; j <\
    \ k; ++j) prefix[j + 1] = join(prefix[j], value(outgoing[j] ^ 1));\n        all[v]\
    \ = prefix[k];\n        M suffix = identity;\n        for (Size j = k; j-- > 0;)\
    \ {\n            const Size a = outgoing[j];\n            if (a != parent[v])\
    \ {\n                const M without = join(prefix[j], suffix);\n            \
    \    value(a) = send(a / 2, v, to(a), without);\n            }\n            suffix\
    \ = join(value(a ^ 1), suffix);\n        }\n    }\n    result.vertices.reserve(n);\n\
    \    for (int v = 0; v < n; ++v) {\n        const M& acc = std::as_const(all)[v];\n\
    \        result.vertices.push_back(finish(v, acc));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/reroot_messages.cpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#line 5 \"tests/reroot_messages.cpp\"\n#include\
    \ <cstdint>\n#include <functional>\n#include <random>\n#line 9 \"tests/reroot_messages.cpp\"\
    \n#include <string>\n#line 12 \"tests/reroot_messages.cpp\"\n\nusing eez::daily::reroot_messages;\n\
    using Edge = std::pair<int, int>;\n\nstruct Message {\n    std::string text;\n\
    \    explicit Message(std::string s) : text(std::move(s)) {}\n};\n\nstatic void\
    \ check(int n, const std::vector<Edge>& edges) {\n    const auto combine = [](const\
    \ Message& a, const Message& b) { return Message(a.text + b.text); };\n    const\
    \ auto send = [](std::size_t i, int from, int to, const Message& m) {\n      \
    \  return Message(\"(\" + std::to_string(from) + \">\" + std::to_string(to) +\
    \ \"#\" +\n                       std::to_string(i) + \":\" + m.text + \")\");\n\
    \    };\n    const auto finish = [](int v, const Message& m) { return std::to_string(v)\
    \ + \":\" + m.text; };\n    std::size_t sends = 0, finals = 0;\n    const auto\
    \ result = reroot_messages(n, edges, Message(\"\"), combine,\n        [&](std::size_t\
    \ i, int from, int to, const Message& m) { ++sends; return send(i, from, to, m);\
    \ },\n        [&](int v, const Message& m) { ++finals; return finish(v, m); });\n\
    \    assert(sends == 2 * edges.size() && finals == static_cast<std::size_t>(n));\n\
    \    // Independent recursive specification: check the globally ordered edge list\
    \ at every vertex.\n    const auto naive = [&](const auto& self, int v, int blocked)\
    \ -> Message {\n        std::string text;\n        for (std::size_t i = 0; i <\
    \ edges.size(); ++i) {\n            auto [a, b] = edges[i];\n            if (b\
    \ == v) std::swap(a, b);\n            if (a == v && b != blocked) text += send(i,\
    \ b, v, self(self, b, v)).text;\n        }\n        return Message(std::move(text));\n\
    \    };\n    for (int v = 0; v < n; ++v) assert(result.vertices[v] == finish(v,\
    \ naive(naive, v, -1)));\n    for (std::size_t i = 0; i < edges.size(); ++i) {\n\
    \        const auto [a, b] = edges[i];\n        assert(result.messages[i][0].text\
    \ == send(i, a, b, naive(naive, a, b)).text);\n        assert(result.messages[i][1].text\
    \ == send(i, b, a, naive(naive, b, a)).text);\n    }\n}\n\nint main() {\n    check(0,\
    \ {});\n    check(1, {});\n    check(5, {{2, 3}, {2, 0}, {1, 2}, {2, 4}}); //\
    \ Parent occupies a middle ID at vertex 2.\n    std::mt19937 rng(468731);\n  \
    \  for (int t = 0; t < 2200; ++t) {\n        const int n = 1 + rng() % 18;\n \
    \       std::vector<Edge> edges;\n        for (int v = 1; v < n; ++v) if (rng()\
    \ % 5 != 0) {\n            const int p = rng() % v;\n            if (rng() % 2)\
    \ edges.emplace_back(v, p);\n            else edges.emplace_back(p, v);\n    \
    \    }\n        std::shuffle(edges.begin(), edges.end(), rng);\n        check(n,\
    \ edges);\n    }\n\n    const auto plus = std::plus<int>();\n    const auto count\
    \ = [](std::size_t, int, int, int x) { return x + 1; };\n    const auto finish\
    \ = [](int, int x) { return x + 1; };\n    constexpr int n = 200000;\n    std::vector<Edge>\
    \ e;\n    for (int v = 1; v < n; ++v) e.emplace_back(v - 1, v);\n    {\n     \
    \   const auto x = reroot_messages(n, e, 0, plus, count, finish);\n        assert(x.vertices.front()\
    \ == n && x.vertices.back() == n);\n        assert(x.messages[n / 2][0] == n /\
    \ 2 + 1 && x.messages[n / 2][1] == n / 2 - 1);\n    }\n    for (auto& p : e) p.first\
    \ = 0;\n    {\n        const auto x = reroot_messages(n, e, 0, plus, count, finish);\n\
    \        assert(x.vertices.front() == n && x.vertices.back() == n);\n        assert(x.messages.back()[0]\
    \ == n - 1 && x.messages.front()[1] == 1);\n    }\n    struct ReadOnlyCombine\
    \ {\n        int operator()(const int& a, const int& b) const { return a + b;\
    \ }\n        int operator()(int&, int&) const { assert(false); return 0; }\n \
    \   };\n    struct ReadOnlySend {\n        int operator()(std::size_t, int, int,\
    \ const int& x) const { return x + 1; }\n        int operator()(std::size_t, int,\
    \ int, int&) const { assert(false); return 0; }\n    };\n    const auto readonly\
    \ = reroot_messages(3, std::vector<Edge>{{0, 1}, {1, 2}}, 0,\n               \
    \                            ReadOnlyCombine(), ReadOnlySend(), finish);\n   \
    \ assert(readonly.vertices == std::vector<int>(3, 3));\n    const auto flags =\
    \ reroot_messages(2, std::vector<Edge>{{1, 0}}, false, std::logical_or<>(),\n\
    \        [](std::size_t, int v, int, bool x) { return v == 1 || x; }, [](int,\
    \ bool x) { return x; });\n    assert(flags.vertices[0] && !flags.vertices[1]);\n\
    \    for (const auto& edges : {std::vector<Edge>{{0, 0}}, std::vector<Edge>{{1,\
    \ 2}, {2, 1}},\n                             std::vector<Edge>{{0, 1}, {1, 2},\
    \ {2, 0}}}) {\n        bool bad = false;\n        try { (void)reroot_messages(4,\
    \ edges, 0, plus, count, finish); }\n        catch (const std::invalid_argument&)\
    \ { bad = true; }\n        assert(bad);\n    }\n    bool bad = false;\n    try\
    \ { (void)reroot_messages(4, std::vector<Edge>{{-1, 3}}, 0, plus, count, finish);\
    \ }\n    catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\
    }\n"
  code: "#include \"../daily/tree/RerootMessages.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n#include\
    \ <random>\n#include <stdexcept>\n#include <string>\n#include <utility>\n#include\
    \ <vector>\n\nusing eez::daily::reroot_messages;\nusing Edge = std::pair<int,\
    \ int>;\n\nstruct Message {\n    std::string text;\n    explicit Message(std::string\
    \ s) : text(std::move(s)) {}\n};\n\nstatic void check(int n, const std::vector<Edge>&\
    \ edges) {\n    const auto combine = [](const Message& a, const Message& b) {\
    \ return Message(a.text + b.text); };\n    const auto send = [](std::size_t i,\
    \ int from, int to, const Message& m) {\n        return Message(\"(\" + std::to_string(from)\
    \ + \">\" + std::to_string(to) + \"#\" +\n                       std::to_string(i)\
    \ + \":\" + m.text + \")\");\n    };\n    const auto finish = [](int v, const\
    \ Message& m) { return std::to_string(v) + \":\" + m.text; };\n    std::size_t\
    \ sends = 0, finals = 0;\n    const auto result = reroot_messages(n, edges, Message(\"\
    \"), combine,\n        [&](std::size_t i, int from, int to, const Message& m)\
    \ { ++sends; return send(i, from, to, m); },\n        [&](int v, const Message&\
    \ m) { ++finals; return finish(v, m); });\n    assert(sends == 2 * edges.size()\
    \ && finals == static_cast<std::size_t>(n));\n    // Independent recursive specification:\
    \ check the globally ordered edge list at every vertex.\n    const auto naive\
    \ = [&](const auto& self, int v, int blocked) -> Message {\n        std::string\
    \ text;\n        for (std::size_t i = 0; i < edges.size(); ++i) {\n          \
    \  auto [a, b] = edges[i];\n            if (b == v) std::swap(a, b);\n       \
    \     if (a == v && b != blocked) text += send(i, b, v, self(self, b, v)).text;\n\
    \        }\n        return Message(std::move(text));\n    };\n    for (int v =\
    \ 0; v < n; ++v) assert(result.vertices[v] == finish(v, naive(naive, v, -1)));\n\
    \    for (std::size_t i = 0; i < edges.size(); ++i) {\n        const auto [a,\
    \ b] = edges[i];\n        assert(result.messages[i][0].text == send(i, a, b, naive(naive,\
    \ a, b)).text);\n        assert(result.messages[i][1].text == send(i, b, a, naive(naive,\
    \ b, a)).text);\n    }\n}\n\nint main() {\n    check(0, {});\n    check(1, {});\n\
    \    check(5, {{2, 3}, {2, 0}, {1, 2}, {2, 4}}); // Parent occupies a middle ID\
    \ at vertex 2.\n    std::mt19937 rng(468731);\n    for (int t = 0; t < 2200; ++t)\
    \ {\n        const int n = 1 + rng() % 18;\n        std::vector<Edge> edges;\n\
    \        for (int v = 1; v < n; ++v) if (rng() % 5 != 0) {\n            const\
    \ int p = rng() % v;\n            if (rng() % 2) edges.emplace_back(v, p);\n \
    \           else edges.emplace_back(p, v);\n        }\n        std::shuffle(edges.begin(),\
    \ edges.end(), rng);\n        check(n, edges);\n    }\n\n    const auto plus =\
    \ std::plus<int>();\n    const auto count = [](std::size_t, int, int, int x) {\
    \ return x + 1; };\n    const auto finish = [](int, int x) { return x + 1; };\n\
    \    constexpr int n = 200000;\n    std::vector<Edge> e;\n    for (int v = 1;\
    \ v < n; ++v) e.emplace_back(v - 1, v);\n    {\n        const auto x = reroot_messages(n,\
    \ e, 0, plus, count, finish);\n        assert(x.vertices.front() == n && x.vertices.back()\
    \ == n);\n        assert(x.messages[n / 2][0] == n / 2 + 1 && x.messages[n / 2][1]\
    \ == n / 2 - 1);\n    }\n    for (auto& p : e) p.first = 0;\n    {\n        const\
    \ auto x = reroot_messages(n, e, 0, plus, count, finish);\n        assert(x.vertices.front()\
    \ == n && x.vertices.back() == n);\n        assert(x.messages.back()[0] == n -\
    \ 1 && x.messages.front()[1] == 1);\n    }\n    struct ReadOnlyCombine {\n   \
    \     int operator()(const int& a, const int& b) const { return a + b; }\n   \
    \     int operator()(int&, int&) const { assert(false); return 0; }\n    };\n\
    \    struct ReadOnlySend {\n        int operator()(std::size_t, int, int, const\
    \ int& x) const { return x + 1; }\n        int operator()(std::size_t, int, int,\
    \ int&) const { assert(false); return 0; }\n    };\n    const auto readonly =\
    \ reroot_messages(3, std::vector<Edge>{{0, 1}, {1, 2}}, 0,\n                 \
    \                          ReadOnlyCombine(), ReadOnlySend(), finish);\n    assert(readonly.vertices\
    \ == std::vector<int>(3, 3));\n    const auto flags = reroot_messages(2, std::vector<Edge>{{1,\
    \ 0}}, false, std::logical_or<>(),\n        [](std::size_t, int v, int, bool x)\
    \ { return v == 1 || x; }, [](int, bool x) { return x; });\n    assert(flags.vertices[0]\
    \ && !flags.vertices[1]);\n    for (const auto& edges : {std::vector<Edge>{{0,\
    \ 0}}, std::vector<Edge>{{1, 2}, {2, 1}},\n                             std::vector<Edge>{{0,\
    \ 1}, {1, 2}, {2, 0}}}) {\n        bool bad = false;\n        try { (void)reroot_messages(4,\
    \ edges, 0, plus, count, finish); }\n        catch (const std::invalid_argument&)\
    \ { bad = true; }\n        assert(bad);\n    }\n    bool bad = false;\n    try\
    \ { (void)reroot_messages(4, std::vector<Edge>{{-1, 3}}, 0, plus, count, finish);\
    \ }\n    catch (const std::out_of_range&) { bad = true; }\n    assert(bad);\n\
    }\n"
  dependsOn:
  - daily/tree/RerootMessages.hpp
  isVerificationFile: false
  path: tests/reroot_messages.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/reroot_messages.cpp
layout: document
redirect_from:
- /library/tests/reroot_messages.cpp
- /library/tests/reroot_messages.cpp.html
title: tests/reroot_messages.cpp
---
