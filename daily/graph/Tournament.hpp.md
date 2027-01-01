---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/TournamentHamiltonian.hpp
    title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u30CF\u30DF\u30EB\u30C8\u30F3\
      \u8DEF\u30FB\u9589\u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/tournament.cpp
    title: tests/tournament.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/Tournament.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Tournament.hpp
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
    \ adj_[v][u]; });\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Tournament.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/Tournament.hpp.html\n#include\
    \ \"TournamentHamiltonian.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// A complete orientation, with vertices 0..size()-1 and no\
    \ self-loops.\nclass Tournament {\npublic:\n    struct Decomposition {\n     \
    \   std::vector<int> id;\n        // Every vertex in groups[i] beats every vertex\
    \ in groups[j] for i < j.\n        std::vector<std::vector<int>> groups;\n   \
    \ };\n\nprivate:\n    std::vector<std::vector<bool>> adj_;\n    std::vector<int>\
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
    \ adj_[v][u]; });\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TournamentHamiltonian.hpp
  isVerificationFile: false
  path: daily/graph/Tournament.hpp
  requiredBy:
  - tests/tournament.cpp
  timestamp: '2026-12-27 19:15:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/Tournament.hpp
layout: document
title: "\u30C8\u30FC\u30CA\u30E1\u30F3\u30C8\u306E\u8FBA\u64CD\u4F5C\u30FB\u5F37\u9023\
  \u7D50\u6210\u5206\u30FB\u5230\u9054\u5224\u5B9A"
---

異なる各二頂点間にちょうど一方向の辺を持つ有向グラフを扱う。頂点は `0..N-1`。辺の向きを保持し、次数、強連結成分、到達可能性、推移性、ハミルトン路・閉路を求める。

## 構築と辺操作

- `eez::daily::Tournament(n = 0)`: `u < v` のとき `u -> v` である推移的トーナメントを作る。辺が未設定の状態はない。
- `Tournament(n, beats)`: `beats(u,v)` が真なら `u -> v`。各 unordered pair の両方向を一度ずつ呼び、一方だけが真か確認する。コールバックは構築中に向きを変えないこと。`beats(v,v)` は呼ばない。照会回数は `N(N-1)`。
- `Tournament(matrix)`: `std::vector<std::string>` の正方 `0`/`1` 行列から作る。`matrix[u][v]=='1'` が `u -> v`。対角は `0`、異なる二頂点ではちょうど一方が `1` であること。
- `size()`, `beats(u,v)`: 頂点数と辺の向き。`beats(v,v)` は false。
- `out_degree(v)`, `in_degree(v)`: 出次数と入次数。`out_degrees()` は全出次数への const 参照、`in_degrees()` は全入次数のコピーを返す。
- `out_neighbors(v)`, `in_neighbors(v)`: 出近傍・入近傍を頂点番号の昇順で返す。自分自身は含めない。
- `source()`, `sink()`: 入次数 0・出次数 0 の頂点を `std::optional<int>` で返す。存在すればそれぞれ一意。空グラフや該当頂点がない場合は `std::nullopt`。1 頂点ならどちらも 0。
- `flip_edge(u,v)`: 一辺の向きを反転し、両端の次数を更新する。強連結成分のキャッシュを無効にする。自己ループの反転は不可。
- `induced(vertices)`: 指定頂点の誘導トーナメントを独立した値として返す。新しい頂点 `i` は元の `vertices[i]` に対応する。同じ頂点の重複指定は不可。
- `reversed()`: 全辺を反転した独立したトーナメントを返す。頂点番号を保ち、元のグラフは変更しない。

## 解析

- `scc()`: `Decomposition` への const 参照。`id[v]` は頂点の成分番号、`groups[id]` はその成分の頂点列。番号は始点側から終点側の順で、`i < j` なら `groups[i]` の全頂点から `groups[j]` の全頂点に辺がある。成分内は出次数の降順、同次数なら頂点番号順。
- `reachable(u,v)`: `u` から `v` に到達できるか。長さ 0 の路を認め、`reachable(v,v)` は true。
- `is_strongly_connected()`: 非空かつ成分が一つなら true。1 頂点では true、空グラフでは false。
- `is_transitive()`: 推移的トーナメントか。これは非巡回であること、すべての強連結成分が 1 頂点であることと同値。空グラフでも true。
- `topological_order()`: 推移的なら始点側からの唯一のトポロジカル順序を返す。そうでなければ `std::nullopt`。空グラフは値を持つ空列。
- `hamiltonian_path()`: 全頂点を一度ずつ通る有向路。空グラフは空列。
- `path(k)`: **頂点数がちょうど k** の単純有向路を返す。`0 <= k <= N` なら必ず存在する。`k=0` は値を持つ空列、`k>N` は `std::nullopt`。実装は頂点 `0..k-1` の誘導トーナメントのハミルトン路を使う。
- `path_of_length(k)`: **辺数がちょうど k** の単純有向路、つまり頂点数 `k+1` の路を返す。`0 <= k < N` なら必ず存在する。`k>=N` は `std::nullopt`。空グラフに辺数 0 の路はない。
- `shortest_path(s,t)`: 始点・終点を指定した最短有向路を返す。到達不能なら `std::nullopt`、`s==t` なら `{s}`。重みはなく、辺数を最小にする。頂点数を指定する `path(k)` の始点・終点には制約を付けない。
- `directed_triangle()`: 3 頂点の有向閉路があれば `std::array<int,3>` で巡回順を返し、なければ `std::nullopt`。先頭を末尾に繰り返さない。トーナメントでは、3 閉路がないことと推移的であることが同値。
- `cycle(k)`: **頂点数・辺数がともにちょうど k** の単純有向閉路を巡回順で返す。先頭を末尾に繰り返さない。`3 <= k <= N` かつ大きさ k 以上の強連結成分があれば必ず構成できる。それ以外は `std::nullopt`。負の k は `std::invalid_argument`。グラフ全体の強連結性は不要。
- `hamiltonian_cycle()`: ハミルトン閉路が存在すればその巡回順、なければ `std::nullopt`。先頭を末尾に繰り返さない。`N<3` では存在しない。

路・閉路は同じ頂点を二度通らない。辞書順最小の保証はない。単に「長さ」と言うと辺数と頂点数を混同しやすいため、短い名前の `path(k)` は頂点数、`path_of_length(k)` はグラフ理論での長さである辺数を明示している。

経路と閉路は既存の [TournamentHamiltonian](https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html) を利用する。行列を保持せずコールバックだけで求めたい場合は、そちらの自由関数を直接使える。

更新後の最初の `scc`・到達判定・強連結判定・推移性判定などで成分を再計算する。成分の過去の状態を保持するときは `auto snapshot = g.scc();` とコピーする。`const auto&` で受け取った成分やその内部への参照・イテレータは、更新後の再計算をまたいで使わないこと。

負の頂点数・要求する路や閉路の頂点数・長さ、不正な行列・コールバックの向き、自己ループの反転、誘導頂点の重複には `std::invalid_argument`。範囲外の頂点には `std::out_of_range`。行列や誘導頂点列の長さが `int` の最大値を超える場合は `std::length_error`。

```cpp
#include "daily/graph/Tournament.hpp"
#include <cassert>

int main() {
    eez::daily::Tournament g(4); // Initially 0 -> 1 -> 2 -> 3, with all forward edges.
    g.flip_edge(0, 2);          // 0 -> 1 -> 2 -> 0, and each of them beats 3.
    auto snapshot = g.scc();
    assert((snapshot.groups == std::vector<std::vector<int>>{ {0, 1, 2}, {3} }));
    assert(g.reachable(2, 1) && !g.reachable(3, 0));
    assert(!g.is_transitive() && !g.hamiltonian_cycle());
    assert(g.hamiltonian_path().size() == 4);
    assert(g.path(3)->size() == 3);            // Three vertices, two edges.
    assert(g.path_of_length(3)->size() == 4);  // Three edges, four vertices.
    assert(g.path(0)->empty() && !g.path(5));
    assert((g.shortest_path(2, 1) == std::optional<std::vector<int>>{ {2, 0, 1} }));
    assert(!g.shortest_path(3, 0) && g.directed_triangle());
    auto three_cycle = g.cycle(3);
    assert(three_cycle && three_cycle->size() == 3);
    assert(g.beats(three_cycle->back(), three_cycle->front()));
    assert(!g.cycle(2) && !g.cycle(4)); // The largest SCC has only three vertices.
    assert((g.out_neighbors(2) == std::vector<int>{0, 3}));
    assert(!g.source() && g.sink() == 3 && g.reversed().source() == 3);

    auto sub = g.induced({2, 0, 1});
    auto cycle = sub.hamiltonian_cycle();
    assert(cycle && cycle->size() == 3 && sub.beats(cycle->back(), cycle->front()));

    g.flip_edge(2, 0);
    assert(g.is_transitive());
    assert((g.topological_order() == std::optional<std::vector<int>>{ {0, 1, 2, 3} }));
    assert(snapshot.groups.size() == 2); // The saved copy is unchanged.
}
```

## 仕組みと計算量

トーナメントの強連結成分を縮約すると、成分間の辺はすべて同じ向きで、縮約グラフは推移的トーナメントになる。成分 A が成分 B より前なら、A の頂点の出次数は B のどの頂点の出次数よりも大きい。A の頂点は B の全頂点と B より後ろの全頂点に勝つ一方、B の頂点は B 内で高々 `|B|-1` 頂点と後続成分にしか勝てないためである。したがって出次数の降順に頂点を並べれば、各成分は連続区間になる。

この順序の先頭 `k` 頂点の集合を S とすると、出次数の総和は内部辺 `k(k-1)/2` と S から外側への辺の本数の和になる。これが `k(k-1)/2 + k(N-k)` に一致することは、外側から S への辺がないことと同値であり、ちょうど成分の区切りを表す。次数の集計には符号付き 64 bit 整数を使う。成分番号が前なら後ろの成分へ直接辺があるので、到達判定は `id[u] <= id[v]` だけでよい。

`shortest_path` は隣接行列上の BFS で親を記録して復元する。`directed_triangle` はハミルトン路上で、添字の差が最小の逆向き辺 `p[j] -> p[i]` を探す。隣接頂点間の逆向き辺はないため `j-i>=2`。最小性から `p[i] -> p[j-1]` であり、`p[i],p[j-1],p[j]` が 3 閉路になる。逆向き辺が一つもなければすべての辺が前向きで、トーナメントは推移的である。

`cycle(k)` は大きさ k 以上の強連結成分を一つ選び、その内部の 3 閉路から始めて長さを一つずつ増やす。現在の閉路に対して入辺と出辺の両方を持つ外部頂点 v があれば、閉路上に `c[i] -> v -> c[i+1]` となる場所があり、v を挿入できる。

そのような頂点がなければ、外部頂点は閉路全体に勝つ集合 A と閉路全体に負ける集合 B に分かれる。選んだ成分の強連結性から、B の頂点 b から A の頂点 a に向かう辺が存在する。これがなければ、A が非空のとき A には外から到達できず、A が空のときは B から閉路へ到達できない。そこで `c[0],c[1],c[2],...` の c[1] を b,a に置き換える。`c[0] -> b -> a -> c[2]` なので閉路を保ちながら長さが一つ増える。取り除いた頂点は再び外部頂点として扱う。この操作は選んだ強連結成分の頂点を使い切るまで続けられるため、途中で任意の長さ k に達する。単にハミルトン閉路を途中で切り取る方法は使わない。

| 操作 | 時間 |
| --- | --- |
| 各コンストラクタ | `O(N²)` |
| 頂点数・辺の向き・単頂点の次数・辺反転・全出次数への参照 | `O(1)` |
| 全入次数のコピー | `O(N)` |
| 入出近傍・`source()`・`sink()` | `O(N)` |
| 強連結成分の初回構築・更新後の再構築 | `O(N log N)` |
| キャッシュ構築後の `scc()`・到達判定・強連結判定・推移性判定 | `O(1)` |
| トポロジカル順序のコピー | `O(N)`、必要なら成分再構築が加わる |
| ハミルトン路 | `O(N²)` |
| `path(k)`・`path_of_length(k)` | それぞれ `O(k²)`・`O((k+1)²)`。存在しない範囲なら `O(1)` |
| `shortest_path(s,t)`・`directed_triangle()` | 最悪 `O(N²)` |
| ハミルトン閉路 | 最悪 `O(N³)` |
| `cycle(K)` | 最悪 `O(N³)`。選んだ成分の大きさ S に対し `O(N + K S²)`、必要なら成分再構築 `O(N log N)` が加わる |
| `K` 頂点の誘導トーナメント | `O(N + K²)` |
| 全辺を反転したコピー | `O(N²)` |

保持領域は `std::vector<bool>` の行列に `O(N²)` bit、次数と成分に `O(N)` words。成分構築の追加領域は `O(N)`。グラフ自体の構築を含む全体の計算量は `O(N²)` であり、成分再構築の `O(N log N)` は次数を既に保持している場合の計算量。

## 検証

`tests/tournament.cpp` は 0〜6 頂点の全 33,868 トーナメントを列挙し、独立した Floyd–Warshall 到達行列と成分・到達判定を照合する。各グラフでハミルトン路・閉路の頂点重複と辺の向きを検査し、一辺反転後と戻した後のキャッシュも確認する。全要求サイズの路、全頂点対の最短路と独立に求めた距離、3 閉路と全 3 頂点集合の列挙、近傍・始点・終点、二重反転も照合する。`cycle(k)` の全要求長については、最小頂点を始点に固定する独立した部分集合DPによる存在判定と突き合わせ、返された列の長さ・頂点重複・閉路の全辺を検査する。ランダム更新、コピーの独立性、並べ替えを含む誘導部分グラフ、不正入力、3,000 頂点の多数成分・推移的トーナメントも検証する。大きなランダムグラフの最短路は始点ごとに終点を選んで確認する。
