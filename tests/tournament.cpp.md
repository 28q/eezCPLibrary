---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/Tournament.hpp
    title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u8FBA\u64CD\u4F5C\u30FB\u5F37\
      \u9023\u7D50\u6210\u5206\u30FB\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/graph/TournamentHamiltonian.hpp
    title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u30CF\u30DF\u30EB\u30C8\u30F3\
      \u8DEF\u30FB\u9589\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/Tournament.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Tournament.hpp.html\n\
    #line 2 \"daily/graph/TournamentHamiltonian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// beats(a,b) represents one orientation\
    \ for each distinct unordered pair.\ntemplate<class Beats>\nstd::vector<int> tournament_hamiltonian_path(int\
    \ n,Beats beats) {\n    if (n<0) throw std::invalid_argument(\"negative tournament\
    \ size\");\n    std::vector<int> path;\n    path.reserve(n);\n    for (int v=0;v<n;++v)\
    \ {\n        std::size_t lo=0,hi=path.size();\n        while (lo<hi) {\n     \
    \       const auto mid=lo+(hi-lo)/2;\n            if (beats(path[mid],v)) lo=mid+1;\
    \ else hi=mid;\n        }\n        path.insert(path.begin()+lo,v);\n    }\n  \
    \  return path;\n}\n\ntemplate<class Beats>\nstd::optional<std::vector<int>> tournament_hamiltonian_cycle(int\
    \ n,Beats beats) {\n    const auto path=tournament_hamiltonian_path(n,[&](int\
    \ a,int b){return beats(a,b);});\n    if (n<3) return std::nullopt;\n    int end=n-1;\n\
    \    while (end>=2 && !beats(path[end],path.front())) --end;\n    if (end<2) return\
    \ std::nullopt;\n    std::vector<int> cycle(path.begin(),path.begin()+end+1),incoming(n);\n\
    \    std::vector<bool> inside(n);\n    for (int v:cycle) inside[v]=true;\n   \
    \ for (int v=0;v<n;++v) if (!inside[v])\n        for (int u:cycle) incoming[v]+=int(beats(u,v));\n\
    \    auto enter=[&](int u) {\n        inside[u]=true;\n        for (int v=0;v<n;++v)\
    \ if (!inside[v]) incoming[v]+=int(beats(u,v));\n    };\n    while (cycle.size()<path.size())\
    \ {\n        const auto len=cycle.size();\n        int mixed=-1;\n        std::vector<int>\
    \ above,below;\n        for (int v=0;v<n;++v) if (!inside[v]) {\n            if\
    \ (!incoming[v]) above.push_back(v);\n            else if (static_cast<std::size_t>(incoming[v])==len)\
    \ below.push_back(v);\n            else { mixed=v; break; }\n        }\n     \
    \   if (mixed!=-1) {\n            for (std::size_t i=0;i<len;++i) if (beats(cycle[i],mixed)\
    \ && beats(mixed,cycle[(i+1)%len])) {\n                cycle.insert(cycle.begin()+i+1,mixed);\
    \ enter(mixed); break;\n            }\n            continue;\n        }\n    \
    \    int a=-1,b=-1;\n        for (int x:below) {\n            for (int y:above)\
    \ if (beats(x,y)) { a=x;b=y; break; }\n            if (a!=-1) break;\n       \
    \ }\n        if (a==-1) return std::nullopt;\n        const std::array pair{a,b};\n\
    \        cycle.insert(cycle.begin()+1,pair.begin(),pair.end());\n        enter(a);\
    \ enter(b);\n    }\n    return cycle;\n}\n}  // namespace eez::daily\n#line 4\
    \ \"daily/graph/Tournament.hpp\"\n#include <algorithm>\n#line 6 \"daily/graph/Tournament.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <numeric>\n#line 11 \"daily/graph/Tournament.hpp\"\
    \n#include <string>\n#include <utility>\n#line 14 \"daily/graph/Tournament.hpp\"\
    \n\nnamespace eez::daily {\n\n// A complete orientation, with vertices 0..size()-1\
    \ and no self-loops.\nclass Tournament {\npublic:\n    struct Decomposition {\n\
    \        std::vector<int> id;\n        // Every vertex in groups[i] beats every\
    \ vertex in groups[j] for i < j.\n        std::vector<std::vector<int>> groups;\n\
    \    };\n\nprivate:\n    std::vector<std::vector<bool>> adj_;\n    std::vector<int>\
    \ out_;\n    mutable bool ready_ = false;\n    mutable Decomposition components_;\n\
    \n    static int checked_size(std::size_t n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"Tournament size\");\n        return static_cast<int>(n);\n\
    \    }\n    void check(int v) const {\n        if (v < 0 || v >= size()) throw\
    \ std::out_of_range(\"Tournament vertex\");\n    }\n    std::optional<std::array<int,\
    \ 3>> triangle_in(const std::vector<int>& vertices) const {\n        const int\
    \ n = static_cast<int>(vertices.size());\n        const auto order = tournament_hamiltonian_path(n,\
    \ [&](int u, int v) {\n            return adj_[vertices[u]][vertices[v]];\n  \
    \      });\n        // A backward edge of minimum span closes a triangle with\
    \ its predecessor.\n        for (int span = 2; span < n; ++span) for (int i =\
    \ 0; i < n - span; ++i) {\n            const int a = vertices[order[i]], b = vertices[order[i\
    \ + span - 1]];\n            const int c = vertices[order[i + span]];\n      \
    \      if (adj_[c][a]) return std::array<int, 3>{a, b, c};\n        }\n      \
    \  return std::nullopt;\n    }\n    void build_scc() const {\n        if (ready_)\
    \ return;\n        const int n = size();\n        std::vector<int> order(n);\n\
    \        std::iota(order.begin(), order.end(), 0);\n        std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) {\n            return out_[a] != out_[b] ? out_[a]\
    \ > out_[b] : a < b;\n        });\n        Decomposition result;\n        result.id.resize(n);\n\
    \        std::int64_t sum = 0;\n        int first = 0;\n        for (int i = 0;\
    \ i < n; ++i) {\n            sum += out_[order[i]];\n            const std::int64_t\
    \ k = static_cast<std::int64_t>(i) + 1;\n            // Equality holds exactly\
    \ when this prefix has no incoming arc.\n            if (sum != k * (k - 1) /\
    \ 2 + k * (n - k)) continue;\n            const int id = static_cast<int>(result.groups.size());\n\
    \            result.groups.emplace_back(order.begin() + first, order.begin() +\
    \ i + 1);\n            for (int j = first; j <= i; ++j) result.id[order[j]] =\
    \ id;\n            first = i + 1;\n        }\n        components_ = std::move(result);\n\
    \        ready_ = true;\n    }\n\npublic:\n    // Initially u -> v exactly when\
    \ u < v. There are no missing edges.\n    explicit Tournament(int n = 0) {\n \
    \       if (n < 0) throw std::invalid_argument(\"negative Tournament size\");\n\
    \        adj_.assign(n, std::vector<bool>(n));\n        out_.resize(n);\n    \
    \    for (int u = 0; u < n; ++u) {\n            out_[u] = n - 1 - u;\n       \
    \     for (int v = u + 1; v < n; ++v) adj_[u][v] = true;\n        }\n    }\n \
    \   // Both directions are queried and checked, but beats(v,v) is never called.\n\
    \    template<class Beats>\n    Tournament(int n, Beats beats) : Tournament(n)\
    \ {\n        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v) {\n \
    \           const bool uv = static_cast<bool>(beats(u, v));\n            const\
    \ bool vu = static_cast<bool>(beats(v, u));\n            if (uv == vu) throw std::invalid_argument(\"\
    not a Tournament\");\n            if (!uv) flip_edge(u, v);\n        }\n    }\n\
    \    // Square '0'/'1' matrix, zero diagonal, exactly one 1 per unordered pair.\n\
    \    explicit Tournament(const std::vector<std::string>& matrix)\n        : Tournament(checked_size(matrix.size()))\
    \ {\n        const int n = size();\n        for (int u = 0; u < n; ++u) {\n  \
    \          if (matrix[u].size() != matrix.size())\n                throw std::invalid_argument(\"\
    Tournament matrix shape\");\n            for (char c : matrix[u]) if (c != '0'\
    \ && c != '1')\n                throw std::invalid_argument(\"Tournament matrix\
    \ entry\");\n            if (matrix[u][u] != '0') throw std::invalid_argument(\"\
    Tournament self-loop\");\n        }\n        for (int u = 0; u < n; ++u) for (int\
    \ v = u + 1; v < n; ++v) {\n            if (matrix[u][v] == matrix[v][u])\n  \
    \              throw std::invalid_argument(\"not a Tournament\");\n          \
    \  if (matrix[u][v] == '0') flip_edge(u, v);\n        }\n    }\n\n    int size()\
    \ const { return static_cast<int>(adj_.size()); }\n    bool beats(int u, int v)\
    \ const { check(u); check(v); return adj_[u][v]; }\n    int out_degree(int v)\
    \ const { check(v); return out_[v]; }\n    int in_degree(int v) const { check(v);\
    \ return size() - 1 - out_[v]; }\n    const std::vector<int>& out_degrees() const\
    \ { return out_; }\n    std::vector<int> in_degrees() const {\n        auto result\
    \ = out_;\n        for (int& d : result) d = size() - 1 - d;\n        return result;\n\
    \    }\n    std::vector<int> out_neighbors(int v) const {\n        check(v);\n\
    \        std::vector<int> result;\n        result.reserve(out_[v]);\n        for\
    \ (int u = 0; u < size(); ++u) if (adj_[v][u]) result.push_back(u);\n        return\
    \ result;\n    }\n    std::vector<int> in_neighbors(int v) const {\n        check(v);\n\
    \        std::vector<int> result;\n        result.reserve(size() - 1 - out_[v]);\n\
    \        for (int u = 0; u < size(); ++u) if (adj_[u][v]) result.push_back(u);\n\
    \        return result;\n    }\n    std::optional<int> source() const {\n    \
    \    for (int v = 0; v < size(); ++v) if (out_[v] == size() - 1) return v;\n \
    \       return std::nullopt;\n    }\n    std::optional<int> sink() const {\n \
    \       for (int v = 0; v < size(); ++v) if (out_[v] == 0) return v;\n       \
    \ return std::nullopt;\n    }\n    void flip_edge(int u, int v) {\n        check(u);\
    \ check(v);\n        if (u == v) throw std::invalid_argument(\"Tournament self-loop\"\
    );\n        const bool uv = adj_[u][v];\n        adj_[u][v] = !uv; adj_[v][u]\
    \ = uv;\n        out_[u] += uv ? -1 : 1;\n        out_[v] += uv ? 1 : -1;\n  \
    \      ready_ = false;\n    }\n    // Copies of this value are independent snapshots;\
    \ references are not.\n    const Decomposition& scc() const { build_scc(); return\
    \ components_; }\n    bool reachable(int u, int v) const {\n        check(u);\
    \ check(v);\n        const auto& ids = scc().id;\n        return ids[u] <= ids[v];\
    \  // Includes the length-zero path u == v.\n    }\n    bool is_strongly_connected()\
    \ const {\n        return size() != 0 && scc().groups.size() == 1;\n    }\n  \
    \  bool is_transitive() const {\n        return scc().groups.size() == adj_.size();\n\
    \    }\n    std::optional<std::vector<int>> topological_order() const {\n    \
    \    if (!is_transitive()) return std::nullopt;\n        std::vector<int> result;\n\
    \        result.reserve(size());\n        for (const auto& group : scc().groups)\
    \ result.push_back(group.front());\n        return result;\n    }\n    std::vector<int>\
    \ hamiltonian_path() const {\n        return tournament_hamiltonian_path(size(),\
    \ [&](int u, int v) { return adj_[u][v]; });\n    }\n    // A simple directed\
    \ path containing exactly vertex_count vertices.\n    // The empty path exists;\
    \ an oversized request has no solution.\n    std::optional<std::vector<int>> path(int\
    \ vertex_count) const {\n        if (vertex_count < 0) throw std::invalid_argument(\"\
    negative Tournament path size\");\n        if (vertex_count > size()) return std::nullopt;\n\
    \        return tournament_hamiltonian_path(vertex_count, [&](int u, int v) {\
    \ return adj_[u][v]; });\n    }\n    // Length counts edges, so this path has\
    \ edge_count + 1 vertices.\n    std::optional<std::vector<int>> path_of_length(int\
    \ edge_count) const {\n        if (edge_count < 0) throw std::invalid_argument(\"\
    negative Tournament path length\");\n        if (edge_count >= size()) return\
    \ std::nullopt;\n        return path(edge_count + 1);\n    }\n    std::optional<std::vector<int>>\
    \ shortest_path(int source, int target) const {\n        check(source); check(target);\n\
    \        std::vector<int> parent(size(), -1), queue{source};\n        parent[source]\
    \ = source;\n        for (std::size_t i = 0; i < queue.size() && parent[target]\
    \ == -1; ++i) {\n            const int v = queue[i];\n            for (int u =\
    \ 0; u < size(); ++u) if (adj_[v][u] && parent[u] == -1) {\n                parent[u]\
    \ = v; queue.push_back(u);\n                if (u == target) break;\n        \
    \    }\n        }\n        if (parent[target] == -1) return std::nullopt;\n  \
    \      std::vector<int> result;\n        for (int v = target;; v = parent[v])\
    \ {\n            result.push_back(v);\n            if (v == source) break;\n \
    \       }\n        std::reverse(result.begin(), result.end());\n        return\
    \ result;\n    }\n    std::optional<std::array<int, 3>> directed_triangle() const\
    \ {\n        std::vector<int> vertices(size());\n        std::iota(vertices.begin(),\
    \ vertices.end(), 0);\n        return triangle_in(vertices);\n    }\n    // Exactly\
    \ vertex_count distinct vertices (and equally many edges).\n    // Cycles have\
    \ at least three vertices and do not repeat the first at the end.\n    std::optional<std::vector<int>>\
    \ cycle(int vertex_count) const {\n        if (vertex_count < 0) throw std::invalid_argument(\"\
    negative Tournament cycle size\");\n        if (vertex_count < 3 || vertex_count\
    \ > size()) return std::nullopt;\n        const auto& groups = scc().groups;\n\
    \        const auto found = std::find_if(groups.begin(), groups.end(), [&](const\
    \ auto& group) {\n            return group.size() >= static_cast<std::size_t>(vertex_count);\n\
    \        });\n        if (found == groups.end()) return std::nullopt;\n      \
    \  const auto& vertices = *found;\n        const auto triangle = triangle_in(vertices);\n\
    \        std::vector<int> result(triangle->begin(), triangle->end());\n      \
    \  result.reserve(vertex_count);\n        std::vector<bool> inside(size());\n\
    \        for (int v : result) inside[v] = true;\n        while (result.size()\
    \ < static_cast<std::size_t>(vertex_count)) {\n            const int length =\
    \ static_cast<int>(result.size());\n            std::vector<int> above, below;\n\
    \            bool inserted = false;\n            for (int v : vertices) if (!inside[v])\
    \ {\n                for (int i = 0; i < length; ++i)\n                    if\
    \ (adj_[result[i]][v] && adj_[v][result[(i + 1) % length]]) {\n              \
    \          result.insert(result.begin() + i + 1, v);\n                       \
    \ inside[v] = true; inserted = true; break;\n                    }\n         \
    \       if (inserted) break;\n                // No insertion position means that\
    \ all incident cycle edges agree.\n                (adj_[v][result.front()] ?\
    \ above : below).push_back(v);\n            }\n            if (inserted) continue;\n\
    \            int a = -1, b = -1;\n            for (int u : below) {\n        \
    \        for (int v : above) if (adj_[u][v]) { a = u; b = v; break; }\n      \
    \          if (a != -1) break;\n            }\n            // Strong connectivity\
    \ guarantees a below -> above edge.\n            // Replace one cycle vertex by\
    \ the two outside vertices, growing by one.\n            inside[result[1]] = false;\n\
    \            result[1] = a;\n            result.insert(result.begin() + 2, b);\n\
    \            inside[a] = inside[b] = true;\n        }\n        return result;\n\
    \    }\n    std::optional<std::vector<int>> hamiltonian_cycle() const {\n    \
    \    if (size() < 3 || !is_strongly_connected()) return std::nullopt;\n      \
    \  return tournament_hamiltonian_cycle(size(), [&](int u, int v) { return adj_[u][v];\
    \ });\n    }\n    // New vertex i is the old vertex vertices[i]; duplicate IDs\
    \ are rejected.\n    Tournament induced(const std::vector<int>& vertices) const\
    \ {\n        const int n = checked_size(vertices.size());\n        std::vector<bool>\
    \ seen(size());\n        for (int v : vertices) {\n            check(v);\n   \
    \         if (seen[v]) throw std::invalid_argument(\"duplicate Tournament vertex\"\
    );\n            seen[v] = true;\n        }\n        return Tournament(n, [&](int\
    \ u, int v) { return adj_[vertices[u]][vertices[v]]; });\n    }\n    Tournament\
    \ reversed() const {\n        return Tournament(size(), [&](int u, int v) { return\
    \ adj_[v][u]; });\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/tournament.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    \nusing eez::daily::Tournament;\nusing Matrix = std::vector<std::string>;\n\n\
    template<class Error, class F> void rejects(F f) {\n    bool caught = false;\n\
    \    try { f(); } catch (const Error&) { caught = true; }\n    assert(caught);\n\
    }\nMatrix empty_matrix(int n) { return Matrix(n, std::string(n, '0')); }\nstd::vector<std::vector<bool>>\
    \ closure(const Matrix& a) {\n    const int n = static_cast<int>(a.size());\n\
    \    std::vector<std::vector<bool>> r(n, std::vector<bool>(n));\n    for (int\
    \ u = 0; u < n; ++u) for (int v = 0; v < n; ++v)\n        r[u][v] = u == v ||\
    \ a[u][v] == '1';\n    for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)\n\
    \        for (int v = 0; v < n; ++v) r[u][v] = r[u][v] || (r[u][k] && r[k][v]);\n\
    \    return r;\n}\nvoid verify_path(const Matrix& a, const std::vector<int>& path,\
    \ bool cycle, int vertices = -1) {\n    const int n = static_cast<int>(a.size());\n\
    \    if (vertices < 0) vertices = n;\n    assert(path.size() == static_cast<std::size_t>(vertices));\n\
    \    std::vector<bool> seen(n);\n    for (int i = 0; i < vertices; ++i) {\n  \
    \      const int v = path[i];\n        assert(v >= 0 && v < n && !seen[v]);\n\
    \        seen[v] = true;\n        if (i) assert(a[path[i - 1]][v] == '1');\n \
    \   }\n    if (cycle) assert(vertices >= 3 && a[path.back()][path.front()] ==\
    \ '1');\n}\nvoid verify(const Tournament& g, const Matrix& a) {\n    const int\
    \ n = static_cast<int>(a.size());\n    assert(g.size() == n);\n    const auto\
    \ reach = closure(a);\n    const auto& s = g.scc();\n    assert(s.id.size() ==\
    \ a.size());\n    const auto ins = g.in_degrees();\n    std::vector<bool> seen(n);\n\
    \    for (int id = 0; id < static_cast<int>(s.groups.size()); ++id) {\n      \
    \  assert(!s.groups[id].empty());\n        for (int v : s.groups[id]) {\n    \
    \        assert(v >= 0 && v < n && !seen[v]);\n            seen[v] = true;\n \
    \           assert(s.id[v] == id);\n        }\n    }\n    bool strong = n > 0,\
    \ transitive = true;\n    for (int u = 0; u < n; ++u) {\n        assert(seen[u]);\n\
    \        int degree = 0;\n        for (int v = 0; v < n; ++v) {\n            assert(g.beats(u,\
    \ v) == (a[u][v] == '1'));\n            degree += a[u][v] == '1';\n          \
    \  assert(g.reachable(u, v) == reach[u][v]);\n            assert((s.id[u] == s.id[v])\
    \ == (reach[u][v] && reach[v][u]));\n            if (s.id[u] < s.id[v]) assert(a[u][v]\
    \ == '1');\n            strong = strong && reach[u][v];\n            if (u !=\
    \ v && reach[u][v] && reach[v][u]) transitive = false;\n        }\n        assert(g.out_degree(u)\
    \ == degree && g.out_degrees()[u] == degree);\n        assert(g.in_degree(u) ==\
    \ n - 1 - degree && ins[u] == n - 1 - degree);\n    }\n    assert(g.is_strongly_connected()\
    \ == strong);\n    assert(g.is_transitive() == transitive);\n    verify_path(a,\
    \ g.hamiltonian_path(), false);\n    const auto cycle = g.hamiltonian_cycle();\n\
    \    assert(bool(cycle) == (strong && n >= 3));\n    if (cycle) verify_path(a,\
    \ *cycle, true);\n    const auto order = g.topological_order();\n    assert(bool(order)\
    \ == transitive);\n    if (order) {\n        verify_path(a, *order, false);\n\
    \        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j)\n       \
    \     assert(a[(*order)[i]][(*order)[j]] == '1');\n    }\n}\nvoid flip(Matrix&\
    \ a, int u, int v) { std::swap(a[u][v], a[v][u]); }\n\n// Independent subset DP:\
    \ fix the smallest vertex of a cycle as its start.\nstd::vector<bool> brute_cycle_sizes(const\
    \ Matrix& a) {\n    const int n = static_cast<int>(a.size());\n    std::vector<bool>\
    \ possible(n + 1);\n    std::vector<unsigned> endpoints(1u << n);\n    for (int\
    \ v = 0; v < n; ++v) endpoints[1u << v] = 1u << v;\n    for (unsigned mask = 1;\
    \ mask < endpoints.size(); ++mask) {\n        const int start = std::countr_zero(mask),\
    \ count = std::popcount(mask);\n        for (unsigned ends = endpoints[mask];\
    \ ends; ends &= ends - 1) {\n            const int end = std::countr_zero(ends);\n\
    \            if (count >= 3 && a[end][start] == '1') possible[count] = true;\n\
    \            for (int v = start + 1; v < n; ++v)\n                if (!(mask >>\
    \ v & 1u) && a[end][v] == '1')\n                    endpoints[mask | (1u << v)]\
    \ |= 1u << v;\n        }\n    }\n    return possible;\n}\n\nvoid verify_convenience(const\
    \ Tournament& g, const Matrix& a) {\n    const int n = g.size();\n    for (int\
    \ k = 0; k <= n + 1; ++k) {\n        const auto p = g.path(k);\n        assert(bool(p)\
    \ == (k <= n));\n        if (p) verify_path(a, *p, false, k);\n        const auto\
    \ by_edges = g.path_of_length(k);\n        assert(bool(by_edges) == (k < n));\n\
    \        if (by_edges) verify_path(a, *by_edges, false, k + 1);\n    }\n    std::optional<int>\
    \ source, sink;\n    const auto reverse = g.reversed();\n    const auto twice\
    \ = reverse.reversed();\n    for (int v = 0; v < n; ++v) {\n        std::vector<int>\
    \ out, in;\n        for (int u = 0; u < n; ++u) {\n            if (a[v][u] ==\
    \ '1') out.push_back(u);\n            if (a[u][v] == '1') in.push_back(u);\n \
    \           assert(reverse.beats(v, u) == (a[u][v] == '1'));\n            assert(twice.beats(v,\
    \ u) == (a[v][u] == '1'));\n        }\n        assert(g.out_neighbors(v) == out\
    \ && g.in_neighbors(v) == in);\n        assert(reverse.out_degree(v) == static_cast<int>(in.size()));\n\
    \        if (in.empty()) source = v;\n        if (out.empty()) sink = v;\n   \
    \ }\n    assert(g.source() == source && g.sink() == sink);\n    assert(reverse.source()\
    \ == sink && reverse.sink() == source);\n    const int infinity = n + 1;\n   \
    \ std::vector<std::vector<int>> distance(n, std::vector<int>(n, infinity));\n\
    \    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)\n        if (u ==\
    \ v) distance[u][v] = 0;\n        else if (a[u][v] == '1') distance[u][v] = 1;\n\
    \    for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)\n        for (int\
    \ v = 0; v < n; ++v)\n            distance[u][v] = std::min(distance[u][v], distance[u][k]\
    \ + distance[k][v]);\n    std::vector<bool> cycle_sizes;\n    if (n <= 6) cycle_sizes\
    \ = brute_cycle_sizes(a);\n    else {\n        int largest_scc = 0;\n        for\
    \ (int u = 0; u < n; ++u) {\n            int count = 0;\n            for (int\
    \ v = 0; v < n; ++v)\n                count += distance[u][v] < infinity && distance[v][u]\
    \ < infinity;\n            largest_scc = std::max(largest_scc, count);\n     \
    \   }\n        cycle_sizes.resize(n + 1);\n        for (int k = 3; k <= largest_scc;\
    \ ++k) cycle_sizes[k] = true;\n    }\n    for (int k = 0; k <= n + 1; ++k) {\n\
    \        const auto c = g.cycle(k);\n        assert(bool(c) == (k <= n && cycle_sizes[k]));\n\
    \        if (c) verify_path(a, *c, true, k);\n    }\n    for (int u = 0; u < n;\
    \ ++u) for (int v = 0; v < n; ++v) {\n        if (n > 6 && v != u && v != (u +\
    \ 7) % n) continue;\n        const auto p = g.shortest_path(u, v);\n        assert(bool(p)\
    \ == (distance[u][v] < infinity));\n        if (p) {\n            assert(p->front()\
    \ == u && p->back() == v);\n            verify_path(a, *p, false, distance[u][v]\
    \ + 1);\n        }\n    }\n    bool has_triangle = false;\n    for (int u = 0;\
    \ u < n; ++u) for (int v = u + 1; v < n; ++v)\n        for (int w = v + 1; w <\
    \ n; ++w)\n            if (a[u][v] == a[v][w] && a[v][w] == a[w][u]) has_triangle\
    \ = true;\n    const auto triangle = g.directed_triangle();\n    assert(bool(triangle)\
    \ == has_triangle);\n    if (triangle) verify_path(a, std::vector<int>(triangle->begin(),\
    \ triangle->end()), true, 3);\n}\n\nint main() {\n    std::size_t exhaustive =\
    \ 0;\n    // All labelled tournaments, including every orientation on six vertices.\n\
    \    for (int n = 0; n <= 6; ++n) {\n        const int edges = n * (n - 1) / 2;\n\
    \        for (unsigned mask = 0; mask < (1u << edges); ++mask) {\n           \
    \ auto a = empty_matrix(n);\n            int bit = 0;\n            for (int u\
    \ = 0; u < n; ++u) for (int v = u + 1; v < n; ++v, ++bit) {\n                const\
    \ bool uv = (mask >> bit) & 1u;\n                a[u][v] = uv ? '1' : '0'; a[v][u]\
    \ = uv ? '0' : '1';\n            }\n            Tournament g(a);\n           \
    \ verify(g, a);\n            verify_convenience(g, a);\n            if (n >= 2)\
    \ {\n                const auto before = g.scc();\n                g.flip_edge(0,\
    \ n - 1); flip(a, 0, n - 1);\n                verify(g, a);  // Rebuild after\
    \ a cached decomposition.\n                verify_convenience(g, a);\n       \
    \         g.flip_edge(n - 1, 0); flip(a, 0, n - 1);\n                assert(g.scc().id\
    \ == before.id && g.scc().groups == before.groups);\n            }\n         \
    \   ++exhaustive;\n        }\n    }\n    std::mt19937 rng(492314);\n    for (int\
    \ tc = 0; tc < 120; ++tc) {\n        const int n = 2 + static_cast<int>(rng()\
    \ % 45);\n        auto a = empty_matrix(n);\n        for (int u = 0; u < n; ++u)\
    \ for (int v = u + 1; v < n; ++v) {\n            a[u][v] = (rng() & 1u) ? '1'\
    \ : '0';\n            a[v][u] = a[u][v] == '1' ? '0' : '1';\n        }\n     \
    \   int calls = 0;\n        Tournament g(n, [&](int u, int v) {\n            assert(u\
    \ != v); ++calls; return a[u][v] == '1';\n        });\n        assert(calls ==\
    \ n * (n - 1));\n        for (int j = 0; j < 8; ++j) {\n            verify(g,\
    \ a);\n            const int u = static_cast<int>(rng() % n);\n            int\
    \ v = static_cast<int>(rng() % (n - 1));\n            if (v >= u) ++v;\n     \
    \       g.flip_edge(u, v); flip(a, u, v);\n        }\n        verify(g, a);\n\
    \        verify_convenience(g, a);\n        std::vector<int> vertices(n);\n  \
    \      std::iota(vertices.begin(), vertices.end(), 0);\n        std::shuffle(vertices.begin(),\
    \ vertices.end(), rng);\n        vertices.resize(n / 2);\n        auto sub = empty_matrix(static_cast<int>(vertices.size()));\n\
    \        for (std::size_t u = 0; u < vertices.size(); ++u)\n            for (std::size_t\
    \ v = 0; v < vertices.size(); ++v) sub[u][v] = a[vertices[u]][vertices[v]];\n\
    \        verify(g.induced(vertices), sub);\n        verify(g.induced({}), {});\n\
    \        auto copy = g;\n        copy.flip_edge(0, 1);\n        auto changed =\
    \ a; flip(changed, 0, 1);\n        verify(copy, changed); verify(g, a);\n    }\n\
    \    {\n        // Large source-to-sink chain of nontrivial SCCs; all degrees\
    \ tie in each SCC.\n        const int n = 3000;\n        Tournament g(n, [](int\
    \ u, int v) {\n            return u / 3 != v / 3 ? u / 3 < v / 3 : (u + 1) % 3\
    \ == v % 3;\n        });\n        const auto& s = g.scc();\n        assert(s.groups.size()\
    \ == static_cast<std::size_t>(n / 3));\n        for (int v = 0; v < n; ++v) assert(s.id[v]\
    \ == v / 3);\n        assert(g.reachable(0, n - 1) && !g.reachable(n - 1, 0));\n\
    \        assert(!g.is_transitive() && !g.hamiltonian_cycle());\n        const\
    \ auto triangle = g.cycle(3);\n        assert(triangle && triangle->size() ==\
    \ 3 && !g.cycle(4));\n        Tournament ordered(n);\n        assert(ordered.is_transitive());\n\
    \        auto path = ordered.hamiltonian_path();\n        for (int v = 0; v <\
    \ n; ++v) assert(path[v] == v);\n    }\n    int empty_calls = 0;\n    Tournament\
    \ empty(0, [&](int, int) { ++empty_calls; return false; });\n    Tournament singleton(1,\
    \ [&](int, int) { ++empty_calls; return false; });\n    assert(empty_calls ==\
    \ 0 && singleton.is_strongly_connected());\n    rejects<std::invalid_argument>([]\
    \ { Tournament g(-1); });\n    rejects<std::invalid_argument>([] { Tournament\
    \ g(2, [](int, int) { return false; }); });\n    rejects<std::invalid_argument>([]\
    \ { Tournament g(2, [](int, int) { return true; }); });\n    for (const Matrix&\
    \ a : std::vector<Matrix>{{\"\"}, {\"1\"}, {\"00\", \"0\"}, {\"00\", \"00\"},\
    \ {\"01\", \"10\"}, {\"0x\", \"00\"}})\n        rejects<std::invalid_argument>([&]\
    \ { Tournament g(a); });\n    Tournament g(3);\n    rejects<std::out_of_range>([&]\
    \ { (void)g.beats(-1, 0); });\n    rejects<std::out_of_range>([&] { (void)g.beats(0,\
    \ 3); });\n    rejects<std::out_of_range>([&] { (void)g.out_degree(3); });\n \
    \   rejects<std::out_of_range>([&] { (void)g.in_degree(-1); });\n    rejects<std::out_of_range>([&]\
    \ { (void)g.out_neighbors(3); });\n    rejects<std::out_of_range>([&] { (void)g.in_neighbors(-1);\
    \ });\n    rejects<std::out_of_range>([&] { (void)g.reachable(3, 0); });\n   \
    \ rejects<std::out_of_range>([&] { (void)g.reachable(0, -1); });\n    rejects<std::out_of_range>([&]\
    \ { g.flip_edge(0, 3); });\n    rejects<std::invalid_argument>([&] { g.flip_edge(1,\
    \ 1); });\n    rejects<std::out_of_range>([&] { (void)g.induced({0, 3}); });\n\
    \    rejects<std::invalid_argument>([&] { (void)g.induced({1, 1}); });\n    rejects<std::invalid_argument>([&]\
    \ { (void)g.path(-1); });\n    rejects<std::invalid_argument>([&] { (void)g.path_of_length(-1);\
    \ });\n    rejects<std::invalid_argument>([&] { (void)g.cycle(-1); });\n    assert(!g.path(std::numeric_limits<int>::max()));\n\
    \    assert(!g.path_of_length(std::numeric_limits<int>::max()));\n    assert(!g.cycle(std::numeric_limits<int>::max()));\n\
    \    rejects<std::out_of_range>([&] { (void)g.shortest_path(-1, 0); });\n    rejects<std::out_of_range>([&]\
    \ { (void)g.shortest_path(0, 3); });\n    std::cout << \"OK: \" << exhaustive\
    \ << \" exhaustive tournaments, all cycle lengths vs subset DP, exact-size paths,\
    \ shortest paths, triangles, random updates, induced subgraphs, large SCCs, invalid\
    \ inputs\\n\";\n}\n"
  code: "#include \"../daily/graph/Tournament.hpp\"\n#include <bit>\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n\nusing eez::daily::Tournament;\nusing\
    \ Matrix = std::vector<std::string>;\n\ntemplate<class Error, class F> void rejects(F\
    \ f) {\n    bool caught = false;\n    try { f(); } catch (const Error&) { caught\
    \ = true; }\n    assert(caught);\n}\nMatrix empty_matrix(int n) { return Matrix(n,\
    \ std::string(n, '0')); }\nstd::vector<std::vector<bool>> closure(const Matrix&\
    \ a) {\n    const int n = static_cast<int>(a.size());\n    std::vector<std::vector<bool>>\
    \ r(n, std::vector<bool>(n));\n    for (int u = 0; u < n; ++u) for (int v = 0;\
    \ v < n; ++v)\n        r[u][v] = u == v || a[u][v] == '1';\n    for (int k = 0;\
    \ k < n; ++k) for (int u = 0; u < n; ++u)\n        for (int v = 0; v < n; ++v)\
    \ r[u][v] = r[u][v] || (r[u][k] && r[k][v]);\n    return r;\n}\nvoid verify_path(const\
    \ Matrix& a, const std::vector<int>& path, bool cycle, int vertices = -1) {\n\
    \    const int n = static_cast<int>(a.size());\n    if (vertices < 0) vertices\
    \ = n;\n    assert(path.size() == static_cast<std::size_t>(vertices));\n    std::vector<bool>\
    \ seen(n);\n    for (int i = 0; i < vertices; ++i) {\n        const int v = path[i];\n\
    \        assert(v >= 0 && v < n && !seen[v]);\n        seen[v] = true;\n     \
    \   if (i) assert(a[path[i - 1]][v] == '1');\n    }\n    if (cycle) assert(vertices\
    \ >= 3 && a[path.back()][path.front()] == '1');\n}\nvoid verify(const Tournament&\
    \ g, const Matrix& a) {\n    const int n = static_cast<int>(a.size());\n    assert(g.size()\
    \ == n);\n    const auto reach = closure(a);\n    const auto& s = g.scc();\n \
    \   assert(s.id.size() == a.size());\n    const auto ins = g.in_degrees();\n \
    \   std::vector<bool> seen(n);\n    for (int id = 0; id < static_cast<int>(s.groups.size());\
    \ ++id) {\n        assert(!s.groups[id].empty());\n        for (int v : s.groups[id])\
    \ {\n            assert(v >= 0 && v < n && !seen[v]);\n            seen[v] = true;\n\
    \            assert(s.id[v] == id);\n        }\n    }\n    bool strong = n > 0,\
    \ transitive = true;\n    for (int u = 0; u < n; ++u) {\n        assert(seen[u]);\n\
    \        int degree = 0;\n        for (int v = 0; v < n; ++v) {\n            assert(g.beats(u,\
    \ v) == (a[u][v] == '1'));\n            degree += a[u][v] == '1';\n          \
    \  assert(g.reachable(u, v) == reach[u][v]);\n            assert((s.id[u] == s.id[v])\
    \ == (reach[u][v] && reach[v][u]));\n            if (s.id[u] < s.id[v]) assert(a[u][v]\
    \ == '1');\n            strong = strong && reach[u][v];\n            if (u !=\
    \ v && reach[u][v] && reach[v][u]) transitive = false;\n        }\n        assert(g.out_degree(u)\
    \ == degree && g.out_degrees()[u] == degree);\n        assert(g.in_degree(u) ==\
    \ n - 1 - degree && ins[u] == n - 1 - degree);\n    }\n    assert(g.is_strongly_connected()\
    \ == strong);\n    assert(g.is_transitive() == transitive);\n    verify_path(a,\
    \ g.hamiltonian_path(), false);\n    const auto cycle = g.hamiltonian_cycle();\n\
    \    assert(bool(cycle) == (strong && n >= 3));\n    if (cycle) verify_path(a,\
    \ *cycle, true);\n    const auto order = g.topological_order();\n    assert(bool(order)\
    \ == transitive);\n    if (order) {\n        verify_path(a, *order, false);\n\
    \        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j)\n       \
    \     assert(a[(*order)[i]][(*order)[j]] == '1');\n    }\n}\nvoid flip(Matrix&\
    \ a, int u, int v) { std::swap(a[u][v], a[v][u]); }\n\n// Independent subset DP:\
    \ fix the smallest vertex of a cycle as its start.\nstd::vector<bool> brute_cycle_sizes(const\
    \ Matrix& a) {\n    const int n = static_cast<int>(a.size());\n    std::vector<bool>\
    \ possible(n + 1);\n    std::vector<unsigned> endpoints(1u << n);\n    for (int\
    \ v = 0; v < n; ++v) endpoints[1u << v] = 1u << v;\n    for (unsigned mask = 1;\
    \ mask < endpoints.size(); ++mask) {\n        const int start = std::countr_zero(mask),\
    \ count = std::popcount(mask);\n        for (unsigned ends = endpoints[mask];\
    \ ends; ends &= ends - 1) {\n            const int end = std::countr_zero(ends);\n\
    \            if (count >= 3 && a[end][start] == '1') possible[count] = true;\n\
    \            for (int v = start + 1; v < n; ++v)\n                if (!(mask >>\
    \ v & 1u) && a[end][v] == '1')\n                    endpoints[mask | (1u << v)]\
    \ |= 1u << v;\n        }\n    }\n    return possible;\n}\n\nvoid verify_convenience(const\
    \ Tournament& g, const Matrix& a) {\n    const int n = g.size();\n    for (int\
    \ k = 0; k <= n + 1; ++k) {\n        const auto p = g.path(k);\n        assert(bool(p)\
    \ == (k <= n));\n        if (p) verify_path(a, *p, false, k);\n        const auto\
    \ by_edges = g.path_of_length(k);\n        assert(bool(by_edges) == (k < n));\n\
    \        if (by_edges) verify_path(a, *by_edges, false, k + 1);\n    }\n    std::optional<int>\
    \ source, sink;\n    const auto reverse = g.reversed();\n    const auto twice\
    \ = reverse.reversed();\n    for (int v = 0; v < n; ++v) {\n        std::vector<int>\
    \ out, in;\n        for (int u = 0; u < n; ++u) {\n            if (a[v][u] ==\
    \ '1') out.push_back(u);\n            if (a[u][v] == '1') in.push_back(u);\n \
    \           assert(reverse.beats(v, u) == (a[u][v] == '1'));\n            assert(twice.beats(v,\
    \ u) == (a[v][u] == '1'));\n        }\n        assert(g.out_neighbors(v) == out\
    \ && g.in_neighbors(v) == in);\n        assert(reverse.out_degree(v) == static_cast<int>(in.size()));\n\
    \        if (in.empty()) source = v;\n        if (out.empty()) sink = v;\n   \
    \ }\n    assert(g.source() == source && g.sink() == sink);\n    assert(reverse.source()\
    \ == sink && reverse.sink() == source);\n    const int infinity = n + 1;\n   \
    \ std::vector<std::vector<int>> distance(n, std::vector<int>(n, infinity));\n\
    \    for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v)\n        if (u ==\
    \ v) distance[u][v] = 0;\n        else if (a[u][v] == '1') distance[u][v] = 1;\n\
    \    for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)\n        for (int\
    \ v = 0; v < n; ++v)\n            distance[u][v] = std::min(distance[u][v], distance[u][k]\
    \ + distance[k][v]);\n    std::vector<bool> cycle_sizes;\n    if (n <= 6) cycle_sizes\
    \ = brute_cycle_sizes(a);\n    else {\n        int largest_scc = 0;\n        for\
    \ (int u = 0; u < n; ++u) {\n            int count = 0;\n            for (int\
    \ v = 0; v < n; ++v)\n                count += distance[u][v] < infinity && distance[v][u]\
    \ < infinity;\n            largest_scc = std::max(largest_scc, count);\n     \
    \   }\n        cycle_sizes.resize(n + 1);\n        for (int k = 3; k <= largest_scc;\
    \ ++k) cycle_sizes[k] = true;\n    }\n    for (int k = 0; k <= n + 1; ++k) {\n\
    \        const auto c = g.cycle(k);\n        assert(bool(c) == (k <= n && cycle_sizes[k]));\n\
    \        if (c) verify_path(a, *c, true, k);\n    }\n    for (int u = 0; u < n;\
    \ ++u) for (int v = 0; v < n; ++v) {\n        if (n > 6 && v != u && v != (u +\
    \ 7) % n) continue;\n        const auto p = g.shortest_path(u, v);\n        assert(bool(p)\
    \ == (distance[u][v] < infinity));\n        if (p) {\n            assert(p->front()\
    \ == u && p->back() == v);\n            verify_path(a, *p, false, distance[u][v]\
    \ + 1);\n        }\n    }\n    bool has_triangle = false;\n    for (int u = 0;\
    \ u < n; ++u) for (int v = u + 1; v < n; ++v)\n        for (int w = v + 1; w <\
    \ n; ++w)\n            if (a[u][v] == a[v][w] && a[v][w] == a[w][u]) has_triangle\
    \ = true;\n    const auto triangle = g.directed_triangle();\n    assert(bool(triangle)\
    \ == has_triangle);\n    if (triangle) verify_path(a, std::vector<int>(triangle->begin(),\
    \ triangle->end()), true, 3);\n}\n\nint main() {\n    std::size_t exhaustive =\
    \ 0;\n    // All labelled tournaments, including every orientation on six vertices.\n\
    \    for (int n = 0; n <= 6; ++n) {\n        const int edges = n * (n - 1) / 2;\n\
    \        for (unsigned mask = 0; mask < (1u << edges); ++mask) {\n           \
    \ auto a = empty_matrix(n);\n            int bit = 0;\n            for (int u\
    \ = 0; u < n; ++u) for (int v = u + 1; v < n; ++v, ++bit) {\n                const\
    \ bool uv = (mask >> bit) & 1u;\n                a[u][v] = uv ? '1' : '0'; a[v][u]\
    \ = uv ? '0' : '1';\n            }\n            Tournament g(a);\n           \
    \ verify(g, a);\n            verify_convenience(g, a);\n            if (n >= 2)\
    \ {\n                const auto before = g.scc();\n                g.flip_edge(0,\
    \ n - 1); flip(a, 0, n - 1);\n                verify(g, a);  // Rebuild after\
    \ a cached decomposition.\n                verify_convenience(g, a);\n       \
    \         g.flip_edge(n - 1, 0); flip(a, 0, n - 1);\n                assert(g.scc().id\
    \ == before.id && g.scc().groups == before.groups);\n            }\n         \
    \   ++exhaustive;\n        }\n    }\n    std::mt19937 rng(492314);\n    for (int\
    \ tc = 0; tc < 120; ++tc) {\n        const int n = 2 + static_cast<int>(rng()\
    \ % 45);\n        auto a = empty_matrix(n);\n        for (int u = 0; u < n; ++u)\
    \ for (int v = u + 1; v < n; ++v) {\n            a[u][v] = (rng() & 1u) ? '1'\
    \ : '0';\n            a[v][u] = a[u][v] == '1' ? '0' : '1';\n        }\n     \
    \   int calls = 0;\n        Tournament g(n, [&](int u, int v) {\n            assert(u\
    \ != v); ++calls; return a[u][v] == '1';\n        });\n        assert(calls ==\
    \ n * (n - 1));\n        for (int j = 0; j < 8; ++j) {\n            verify(g,\
    \ a);\n            const int u = static_cast<int>(rng() % n);\n            int\
    \ v = static_cast<int>(rng() % (n - 1));\n            if (v >= u) ++v;\n     \
    \       g.flip_edge(u, v); flip(a, u, v);\n        }\n        verify(g, a);\n\
    \        verify_convenience(g, a);\n        std::vector<int> vertices(n);\n  \
    \      std::iota(vertices.begin(), vertices.end(), 0);\n        std::shuffle(vertices.begin(),\
    \ vertices.end(), rng);\n        vertices.resize(n / 2);\n        auto sub = empty_matrix(static_cast<int>(vertices.size()));\n\
    \        for (std::size_t u = 0; u < vertices.size(); ++u)\n            for (std::size_t\
    \ v = 0; v < vertices.size(); ++v) sub[u][v] = a[vertices[u]][vertices[v]];\n\
    \        verify(g.induced(vertices), sub);\n        verify(g.induced({}), {});\n\
    \        auto copy = g;\n        copy.flip_edge(0, 1);\n        auto changed =\
    \ a; flip(changed, 0, 1);\n        verify(copy, changed); verify(g, a);\n    }\n\
    \    {\n        // Large source-to-sink chain of nontrivial SCCs; all degrees\
    \ tie in each SCC.\n        const int n = 3000;\n        Tournament g(n, [](int\
    \ u, int v) {\n            return u / 3 != v / 3 ? u / 3 < v / 3 : (u + 1) % 3\
    \ == v % 3;\n        });\n        const auto& s = g.scc();\n        assert(s.groups.size()\
    \ == static_cast<std::size_t>(n / 3));\n        for (int v = 0; v < n; ++v) assert(s.id[v]\
    \ == v / 3);\n        assert(g.reachable(0, n - 1) && !g.reachable(n - 1, 0));\n\
    \        assert(!g.is_transitive() && !g.hamiltonian_cycle());\n        const\
    \ auto triangle = g.cycle(3);\n        assert(triangle && triangle->size() ==\
    \ 3 && !g.cycle(4));\n        Tournament ordered(n);\n        assert(ordered.is_transitive());\n\
    \        auto path = ordered.hamiltonian_path();\n        for (int v = 0; v <\
    \ n; ++v) assert(path[v] == v);\n    }\n    int empty_calls = 0;\n    Tournament\
    \ empty(0, [&](int, int) { ++empty_calls; return false; });\n    Tournament singleton(1,\
    \ [&](int, int) { ++empty_calls; return false; });\n    assert(empty_calls ==\
    \ 0 && singleton.is_strongly_connected());\n    rejects<std::invalid_argument>([]\
    \ { Tournament g(-1); });\n    rejects<std::invalid_argument>([] { Tournament\
    \ g(2, [](int, int) { return false; }); });\n    rejects<std::invalid_argument>([]\
    \ { Tournament g(2, [](int, int) { return true; }); });\n    for (const Matrix&\
    \ a : std::vector<Matrix>{{\"\"}, {\"1\"}, {\"00\", \"0\"}, {\"00\", \"00\"},\
    \ {\"01\", \"10\"}, {\"0x\", \"00\"}})\n        rejects<std::invalid_argument>([&]\
    \ { Tournament g(a); });\n    Tournament g(3);\n    rejects<std::out_of_range>([&]\
    \ { (void)g.beats(-1, 0); });\n    rejects<std::out_of_range>([&] { (void)g.beats(0,\
    \ 3); });\n    rejects<std::out_of_range>([&] { (void)g.out_degree(3); });\n \
    \   rejects<std::out_of_range>([&] { (void)g.in_degree(-1); });\n    rejects<std::out_of_range>([&]\
    \ { (void)g.out_neighbors(3); });\n    rejects<std::out_of_range>([&] { (void)g.in_neighbors(-1);\
    \ });\n    rejects<std::out_of_range>([&] { (void)g.reachable(3, 0); });\n   \
    \ rejects<std::out_of_range>([&] { (void)g.reachable(0, -1); });\n    rejects<std::out_of_range>([&]\
    \ { g.flip_edge(0, 3); });\n    rejects<std::invalid_argument>([&] { g.flip_edge(1,\
    \ 1); });\n    rejects<std::out_of_range>([&] { (void)g.induced({0, 3}); });\n\
    \    rejects<std::invalid_argument>([&] { (void)g.induced({1, 1}); });\n    rejects<std::invalid_argument>([&]\
    \ { (void)g.path(-1); });\n    rejects<std::invalid_argument>([&] { (void)g.path_of_length(-1);\
    \ });\n    rejects<std::invalid_argument>([&] { (void)g.cycle(-1); });\n    assert(!g.path(std::numeric_limits<int>::max()));\n\
    \    assert(!g.path_of_length(std::numeric_limits<int>::max()));\n    assert(!g.cycle(std::numeric_limits<int>::max()));\n\
    \    rejects<std::out_of_range>([&] { (void)g.shortest_path(-1, 0); });\n    rejects<std::out_of_range>([&]\
    \ { (void)g.shortest_path(0, 3); });\n    std::cout << \"OK: \" << exhaustive\
    \ << \" exhaustive tournaments, all cycle lengths vs subset DP, exact-size paths,\
    \ shortest paths, triangles, random updates, induced subgraphs, large SCCs, invalid\
    \ inputs\\n\";\n}\n"
  dependsOn:
  - daily/graph/Tournament.hpp
  - daily/graph/TournamentHamiltonian.hpp
  isVerificationFile: false
  path: tests/tournament.cpp
  requiredBy: []
  timestamp: '2026-12-27 19:15:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/tournament.cpp
layout: document
redirect_from:
- /library/tests/tournament.cpp
- /library/tests/tournament.cpp.html
title: tests/tournament.cpp
---
