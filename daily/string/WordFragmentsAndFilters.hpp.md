---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_10.cpp
    title: tests/fixed_string_operations_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordFragmentsAndFilters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordFragmentsAndFilters.hpp
  bundledCode: "#line 2 \"daily/string/WordFragmentsAndFilters.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordFragmentsAndFilters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordFragmentsAndFilters.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n#line 2 \"daily/string/AhoCorasick.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n#line\
    \ 10 \"daily/string/AhoCorasick.hpp\"\n\nnamespace eez::daily {\n\nstruct LowercaseAlphabet\
    \ {\n    int operator()(char c) const { return c >= 'a' && c <= 'z' ? c - 'a'\
    \ : -1; }\n};\n\ntemplate<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>\n\
    class AhoCorasick {\n    static_assert(Sigma > 0);\n    using Size = std::size_t;\n\
    \    static constexpr auto none = std::numeric_limits<Size>::max();\n    struct\
    \ Node {\n        std::array<int, Sigma> next{};\n        int parent = 0, failure\
    \ = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet alphabet_;\n\
    \    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_, bfs_{0};\n\
    \    std::vector<Size> lengths_, next_id_;\n\n    void check(int v) const {\n\
    \        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton state\"\
    );\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 16 \"daily/string/WordFragmentsAndFilters.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct AvoidFactorDeletion {\n    std::size_t deletions;\n\
    \    std::vector<std::size_t> kept;\n};\n// Delete positions so that no member\
    \ of the literal lowercase dictionary occurs as a factor.\ninline std::optional<AvoidFactorDeletion>\
    \ delete_forbidden_factors(std::string_view p,\n                             \
    \                                      const std::vector<std::string_view> &dict,\n\
    \                                                                   std::size_t\
    \ cap = 3000000) {\n    for (char c : p)\n        if (c < 'a' || c > 'z')\n  \
    \          throw std::invalid_argument(\"lowercase letters required\");\n    AhoCorasick\
    \ ac(dict);\n    auto w = std::size_t(ac.states());\n    std::vector<bool> bad(w);\n\
    \    for (std::size_t i = 0; i < dict.size(); ++i)\n        bad[ac.terminal_state(i)]\
    \ = true;\n    if (bad[0])\n        return std::nullopt;\n    for (int a : ac.bfs_order())\n\
    \        if (a)\n            bad[a] = bad[a] || bad[ac.failure(a)];\n    const\
    \ auto n = p.size();\n    if (n > cap / w)\n        throw std::length_error(\"\
    factor filter cap\");\n    std::vector<bool> keep(n * w);\n    std::vector<std::size_t>\
    \ d(w), next(w);\n    for (auto i = n; i--;) {\n        for (std::size_t a = 0;\
    \ a < w; ++a) {\n            auto b = ac.advance(static_cast<int>(a), p[i]);\n\
    \            next[a] = 1 + d[a];\n            if (!bad[b] && d[b] <= next[a])\
    \ {\n                next[a] = d[b];\n                keep[i * w + a] = true;\n\
    \            }\n        }\n        d.swap(next);\n    }\n    AvoidFactorDeletion\
    \ out{d[0], {}};\n    int state = 0;\n    for (std::size_t i = 0; i < n; ++i)\n\
    \        if (keep[i * w + std::size_t(state)]) {\n            out.kept.push_back(i);\n\
    \            state = ac.advance(state, p[i]);\n        }\n    return out;\n}\n\
    struct ParityWordRepair {\n    std::size_t edits;\n    std::optional<std::size_t>\
    \ deleted;\n    char even, odd;\n};\n// Delete at most one position and substitute\
    \ any letters to obtain an even-length 2-periodic word.\ninline ParityWordRepair\
    \ repair_even_period_two(std::string_view p) {\n    std::array<std::array<std::size_t,\
    \ 26>, 2> left{}, right{};\n    auto n = p.size();\n    for (std::size_t i = 0;\
    \ i < n; ++i) {\n        if (p[i] < 'a' || p[i] > 'z')\n            throw std::invalid_argument(\"\
    lowercase letters required\");\n        ++right[i % 2][p[i] - 'a'];\n    }\n \
    \   ParityWordRepair best{n + 1, std::nullopt, 'a', 'a'};\n    auto eval = [&](std::optional<std::size_t>\
    \ drop) {\n        std::size_t saved = 0;\n        std::array<int, 2> letters{};\n\
    \        for (int t = 0; t < 2; ++t) {\n            std::size_t mx = 0;\n    \
    \        for (int c = 0; c < 26; ++c) {\n                auto z = left[t][c] +\
    \ right[t ^ (drop.has_value() ? 1 : 0)][c];\n                if (z > mx) {\n \
    \                   mx = z;\n                    letters[t] = c;\n           \
    \     }\n            }\n            saved += mx;\n        }\n        if (n - saved\
    \ < best.edits)\n            best = {n - saved, drop, char('a' + letters[0]),\
    \ char('a' + letters[1])};\n    };\n    if (n % 2 == 0)\n        eval(std::nullopt);\n\
    \    else\n        for (std::size_t i = 0; i < n; ++i) {\n            auto c =\
    \ p[i] - 'a';\n            --right[i % 2][c];\n            eval(i);\n        \
    \    ++left[i % 2][c];\n        }\n    return best;\n}\nstruct FactorAssembly\
    \ {\n    std::string word;\n    std::vector<std::size_t> order;\n};\n// Assemble\
    \ all equal-length fragments as consecutive length-k windows, each copy exactly\
    \ once.\ninline std::optional<FactorAssembly> assemble_kgrams(const std::vector<std::string_view>\
    \ &grams) {\n    if (grams.empty())\n        return FactorAssembly{};\n    const\
    \ auto k = grams[0].size();\n    if (!k)\n        throw std::invalid_argument(\"\
    nonempty fragments required\");\n    using Edge = std::pair<std::size_t, std::size_t>;\n\
    \    std::map<std::string_view, std::size_t> ids;\n    std::vector<std::vector<Edge>>\
    \ adj;\n    std::vector<std::size_t> in;\n    auto id = [&](std::string_view s)\
    \ {\n        auto [it, fresh] = ids.emplace(s, ids.size());\n        if (fresh)\
    \ {\n            adj.emplace_back();\n            in.push_back(0);\n        }\n\
    \        return it->second;\n    };\n    for (std::size_t i = 0; i < grams.size();\
    \ ++i) {\n        auto g = grams[i];\n        if (g.size() != k)\n           \
    \ throw std::invalid_argument(\"fragment lengths differ\");\n        auto a =\
    \ id(g.substr(0, k - 1)), b = id(g.substr(1));\n        adj[a].emplace_back(b,\
    \ i);\n        ++in[b];\n    }\n    std::size_t plus = 0, minus = 0, start = id(grams[0].substr(0,\
    \ k - 1));\n    for (std::size_t a = 0; a < in.size(); ++a) {\n        auto out\
    \ = adj[a].size();\n        if (out == in[a])\n            continue;\n       \
    \ if (out > in[a] && out - in[a] == 1) {\n            ++plus;\n            start\
    \ = a;\n        } else if (in[a] > out && in[a] - out == 1)\n            ++minus;\n\
    \        else\n            return std::nullopt;\n    }\n    if (plus != minus\
    \ || plus > 1)\n        return std::nullopt;\n    const auto none = grams.size();\n\
    \    std::vector<Edge> st{{start, none}};\n    FactorAssembly result;\n    while\
    \ (!st.empty()) {\n        auto [u, e] = st.back();\n        if (adj[u].empty())\
    \ {\n            st.pop_back();\n            if (e != none)\n                result.order.push_back(e);\n\
    \        } else {\n            auto v = adj[u].back();\n            adj[u].pop_back();\n\
    \            st.push_back(v);\n        }\n    }\n    if (result.order.size() !=\
    \ none)\n        return std::nullopt;\n    std::reverse(result.order.begin(),\
    \ result.order.end());\n    result.word = grams[result.order[0]].substr(0, k -\
    \ 1);\n    for (auto e : result.order)\n        result.word += grams[e].back();\n\
    \    return result;\n}\nstruct PrefixSuffixLabeling {\n    std::string word, roles;\n\
    };\n// All nonempty proper prefixes/suffixes of one n-byte word were shuffled.\n\
    inline std::vector<PrefixSuffixLabeling>\nrestore_prefix_suffix_fragments(std::size_t\
    \ n, const std::vector<std::string_view> &pieces) {\n    if (n < 2)\n        throw\
    \ std::invalid_argument(\"word length must be at least two\");\n    if (pieces.size()\
    \ % 2 || pieces.size() / 2 != n - 1)\n        return {};\n    std::vector<std::array<std::size_t,\
    \ 2>> by(n);\n    std::vector<unsigned char> num(n);\n    for (std::size_t i =\
    \ 0; i < pieces.size(); ++i) {\n        auto j = pieces[i].size();\n        if\
    \ (!j || j >= n || num[j] == 2)\n            return {};\n        by[j][num[j]++]\
    \ = i;\n    }\n    auto x = by[n - 1][0], y = by[n - 1][1];\n    std::vector<PrefixSuffixLabeling>\
    \ out;\n    for (int t = 0; t < 2; ++t) {\n        std::string s(pieces[x]);\n\
    \        s += pieces[y].back();\n        std::swap(x, y);\n        if (!out.empty()\
    \ && out[0].word == s)\n            continue;\n        std::string roles(pieces.size(),\
    \ 'S');\n        bool good = true;\n        std::string_view v = s;\n        for\
    \ (std::size_t k = 1; k < n; ++k) {\n            auto [a, b] = by[k];\n      \
    \      if (pieces[a] == v.substr(0, k) && pieces[b] == v.substr(n - k)) {\n  \
    \              roles[a] = 'P';\n            } else if (pieces[b] == v.substr(0,\
    \ k) && pieces[a] == v.substr(n - k)) {\n                roles[b] = 'P';\n   \
    \         } else {\n                good = false;\n                break;\n  \
    \          }\n        }\n        if (good)\n            out.push_back({std::move(s),\
    \ std::move(roles)});\n    }\n    return out;\n}\nstruct PredecessorIntervals\
    \ {\n    std::string word;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ ranges;\n};\n// Choose exactly k maximal nonempty disjoint blocks separated\
    \ by at least one untouched letter.\ninline std::optional<PredecessorIntervals>\
    \ smallest_interval_predecessors(std::string_view p, std::size_t k) {\n    const\
    \ auto n = p.size();\n    for (char c : p)\n        if (c < 'a' || c > 'z')\n\
    \            throw std::invalid_argument(\"lowercase letters required\");\n  \
    \  if (k > n / 2 + n % 2)\n        return std::nullopt;\n    PredecessorIntervals\
    \ out{std::string(p), {}};\n    std::size_t used = 0;\n    bool prev = false;\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        bool best = p[i] != 'a';\n\
    \        auto feasible = [&](bool x) {\n            auto groups = used + (x &&\
    \ !prev), rem = n - i - 1;\n            auto more = rem / 2 + (rem % 2 && !x);\n\
    \            return groups <= k && k - groups <= more;\n        };\n        if\
    \ (!feasible(best))\n            best = !best;\n        if (best) {\n        \
    \    if (!prev) {\n                out.ranges.emplace_back(i, i + 1);\n      \
    \          ++used;\n            } else\n                out.ranges.back().second\
    \ = i + 1;\n            out.word[i] = p[i] == 'a' ? 'z' : char(p[i] - 1);\n  \
    \      }\n        prev = best;\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordFragmentsAndFilters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordFragmentsAndFilters.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n#include \"AhoCorasick.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct AvoidFactorDeletion {\n    std::size_t deletions;\n\
    \    std::vector<std::size_t> kept;\n};\n// Delete positions so that no member\
    \ of the literal lowercase dictionary occurs as a factor.\ninline std::optional<AvoidFactorDeletion>\
    \ delete_forbidden_factors(std::string_view p,\n                             \
    \                                      const std::vector<std::string_view> &dict,\n\
    \                                                                   std::size_t\
    \ cap = 3000000) {\n    for (char c : p)\n        if (c < 'a' || c > 'z')\n  \
    \          throw std::invalid_argument(\"lowercase letters required\");\n    AhoCorasick\
    \ ac(dict);\n    auto w = std::size_t(ac.states());\n    std::vector<bool> bad(w);\n\
    \    for (std::size_t i = 0; i < dict.size(); ++i)\n        bad[ac.terminal_state(i)]\
    \ = true;\n    if (bad[0])\n        return std::nullopt;\n    for (int a : ac.bfs_order())\n\
    \        if (a)\n            bad[a] = bad[a] || bad[ac.failure(a)];\n    const\
    \ auto n = p.size();\n    if (n > cap / w)\n        throw std::length_error(\"\
    factor filter cap\");\n    std::vector<bool> keep(n * w);\n    std::vector<std::size_t>\
    \ d(w), next(w);\n    for (auto i = n; i--;) {\n        for (std::size_t a = 0;\
    \ a < w; ++a) {\n            auto b = ac.advance(static_cast<int>(a), p[i]);\n\
    \            next[a] = 1 + d[a];\n            if (!bad[b] && d[b] <= next[a])\
    \ {\n                next[a] = d[b];\n                keep[i * w + a] = true;\n\
    \            }\n        }\n        d.swap(next);\n    }\n    AvoidFactorDeletion\
    \ out{d[0], {}};\n    int state = 0;\n    for (std::size_t i = 0; i < n; ++i)\n\
    \        if (keep[i * w + std::size_t(state)]) {\n            out.kept.push_back(i);\n\
    \            state = ac.advance(state, p[i]);\n        }\n    return out;\n}\n\
    struct ParityWordRepair {\n    std::size_t edits;\n    std::optional<std::size_t>\
    \ deleted;\n    char even, odd;\n};\n// Delete at most one position and substitute\
    \ any letters to obtain an even-length 2-periodic word.\ninline ParityWordRepair\
    \ repair_even_period_two(std::string_view p) {\n    std::array<std::array<std::size_t,\
    \ 26>, 2> left{}, right{};\n    auto n = p.size();\n    for (std::size_t i = 0;\
    \ i < n; ++i) {\n        if (p[i] < 'a' || p[i] > 'z')\n            throw std::invalid_argument(\"\
    lowercase letters required\");\n        ++right[i % 2][p[i] - 'a'];\n    }\n \
    \   ParityWordRepair best{n + 1, std::nullopt, 'a', 'a'};\n    auto eval = [&](std::optional<std::size_t>\
    \ drop) {\n        std::size_t saved = 0;\n        std::array<int, 2> letters{};\n\
    \        for (int t = 0; t < 2; ++t) {\n            std::size_t mx = 0;\n    \
    \        for (int c = 0; c < 26; ++c) {\n                auto z = left[t][c] +\
    \ right[t ^ (drop.has_value() ? 1 : 0)][c];\n                if (z > mx) {\n \
    \                   mx = z;\n                    letters[t] = c;\n           \
    \     }\n            }\n            saved += mx;\n        }\n        if (n - saved\
    \ < best.edits)\n            best = {n - saved, drop, char('a' + letters[0]),\
    \ char('a' + letters[1])};\n    };\n    if (n % 2 == 0)\n        eval(std::nullopt);\n\
    \    else\n        for (std::size_t i = 0; i < n; ++i) {\n            auto c =\
    \ p[i] - 'a';\n            --right[i % 2][c];\n            eval(i);\n        \
    \    ++left[i % 2][c];\n        }\n    return best;\n}\nstruct FactorAssembly\
    \ {\n    std::string word;\n    std::vector<std::size_t> order;\n};\n// Assemble\
    \ all equal-length fragments as consecutive length-k windows, each copy exactly\
    \ once.\ninline std::optional<FactorAssembly> assemble_kgrams(const std::vector<std::string_view>\
    \ &grams) {\n    if (grams.empty())\n        return FactorAssembly{};\n    const\
    \ auto k = grams[0].size();\n    if (!k)\n        throw std::invalid_argument(\"\
    nonempty fragments required\");\n    using Edge = std::pair<std::size_t, std::size_t>;\n\
    \    std::map<std::string_view, std::size_t> ids;\n    std::vector<std::vector<Edge>>\
    \ adj;\n    std::vector<std::size_t> in;\n    auto id = [&](std::string_view s)\
    \ {\n        auto [it, fresh] = ids.emplace(s, ids.size());\n        if (fresh)\
    \ {\n            adj.emplace_back();\n            in.push_back(0);\n        }\n\
    \        return it->second;\n    };\n    for (std::size_t i = 0; i < grams.size();\
    \ ++i) {\n        auto g = grams[i];\n        if (g.size() != k)\n           \
    \ throw std::invalid_argument(\"fragment lengths differ\");\n        auto a =\
    \ id(g.substr(0, k - 1)), b = id(g.substr(1));\n        adj[a].emplace_back(b,\
    \ i);\n        ++in[b];\n    }\n    std::size_t plus = 0, minus = 0, start = id(grams[0].substr(0,\
    \ k - 1));\n    for (std::size_t a = 0; a < in.size(); ++a) {\n        auto out\
    \ = adj[a].size();\n        if (out == in[a])\n            continue;\n       \
    \ if (out > in[a] && out - in[a] == 1) {\n            ++plus;\n            start\
    \ = a;\n        } else if (in[a] > out && in[a] - out == 1)\n            ++minus;\n\
    \        else\n            return std::nullopt;\n    }\n    if (plus != minus\
    \ || plus > 1)\n        return std::nullopt;\n    const auto none = grams.size();\n\
    \    std::vector<Edge> st{{start, none}};\n    FactorAssembly result;\n    while\
    \ (!st.empty()) {\n        auto [u, e] = st.back();\n        if (adj[u].empty())\
    \ {\n            st.pop_back();\n            if (e != none)\n                result.order.push_back(e);\n\
    \        } else {\n            auto v = adj[u].back();\n            adj[u].pop_back();\n\
    \            st.push_back(v);\n        }\n    }\n    if (result.order.size() !=\
    \ none)\n        return std::nullopt;\n    std::reverse(result.order.begin(),\
    \ result.order.end());\n    result.word = grams[result.order[0]].substr(0, k -\
    \ 1);\n    for (auto e : result.order)\n        result.word += grams[e].back();\n\
    \    return result;\n}\nstruct PrefixSuffixLabeling {\n    std::string word, roles;\n\
    };\n// All nonempty proper prefixes/suffixes of one n-byte word were shuffled.\n\
    inline std::vector<PrefixSuffixLabeling>\nrestore_prefix_suffix_fragments(std::size_t\
    \ n, const std::vector<std::string_view> &pieces) {\n    if (n < 2)\n        throw\
    \ std::invalid_argument(\"word length must be at least two\");\n    if (pieces.size()\
    \ % 2 || pieces.size() / 2 != n - 1)\n        return {};\n    std::vector<std::array<std::size_t,\
    \ 2>> by(n);\n    std::vector<unsigned char> num(n);\n    for (std::size_t i =\
    \ 0; i < pieces.size(); ++i) {\n        auto j = pieces[i].size();\n        if\
    \ (!j || j >= n || num[j] == 2)\n            return {};\n        by[j][num[j]++]\
    \ = i;\n    }\n    auto x = by[n - 1][0], y = by[n - 1][1];\n    std::vector<PrefixSuffixLabeling>\
    \ out;\n    for (int t = 0; t < 2; ++t) {\n        std::string s(pieces[x]);\n\
    \        s += pieces[y].back();\n        std::swap(x, y);\n        if (!out.empty()\
    \ && out[0].word == s)\n            continue;\n        std::string roles(pieces.size(),\
    \ 'S');\n        bool good = true;\n        std::string_view v = s;\n        for\
    \ (std::size_t k = 1; k < n; ++k) {\n            auto [a, b] = by[k];\n      \
    \      if (pieces[a] == v.substr(0, k) && pieces[b] == v.substr(n - k)) {\n  \
    \              roles[a] = 'P';\n            } else if (pieces[b] == v.substr(0,\
    \ k) && pieces[a] == v.substr(n - k)) {\n                roles[b] = 'P';\n   \
    \         } else {\n                good = false;\n                break;\n  \
    \          }\n        }\n        if (good)\n            out.push_back({std::move(s),\
    \ std::move(roles)});\n    }\n    return out;\n}\nstruct PredecessorIntervals\
    \ {\n    std::string word;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ ranges;\n};\n// Choose exactly k maximal nonempty disjoint blocks separated\
    \ by at least one untouched letter.\ninline std::optional<PredecessorIntervals>\
    \ smallest_interval_predecessors(std::string_view p, std::size_t k) {\n    const\
    \ auto n = p.size();\n    for (char c : p)\n        if (c < 'a' || c > 'z')\n\
    \            throw std::invalid_argument(\"lowercase letters required\");\n  \
    \  if (k > n / 2 + n % 2)\n        return std::nullopt;\n    PredecessorIntervals\
    \ out{std::string(p), {}};\n    std::size_t used = 0;\n    bool prev = false;\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        bool best = p[i] != 'a';\n\
    \        auto feasible = [&](bool x) {\n            auto groups = used + (x &&\
    \ !prev), rem = n - i - 1;\n            auto more = rem / 2 + (rem % 2 && !x);\n\
    \            return groups <= k && k - groups <= more;\n        };\n        if\
    \ (!feasible(best))\n            best = !best;\n        if (best) {\n        \
    \    if (!prev) {\n                out.ranges.emplace_back(i, i + 1);\n      \
    \          ++used;\n            } else\n                out.ranges.back().second\
    \ = i + 1;\n            out.word[i] = p[i] == 'a' ? 'z' : char(p[i] - 1);\n  \
    \      }\n        prev = best;\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: daily/string/WordFragmentsAndFilters.hpp
  requiredBy:
  - tests/fixed_string_operations_10.cpp
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordFragmentsAndFilters.hpp
layout: document
title: "\u8F9E\u66F8\u56DE\u907F\u30FB\u65AD\u7247\u7D44\u7ACB\u30FB\u898F\u5247\u7684\
  \u306A\u6587\u5B57\u5217\u7DE8\u96C6"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="text-delete-forbidden-factors"></a>

## 辞書語が現れない列への最少削除

英小文字列と禁止語辞書に対し、削除後に禁止語が連続部分文字列として現れない最少削除数を求める。

- **API:** `delete_forbidden_factors(p,dict,cap=3000000)`。空の禁止語があると不可能。削除で新たに連結される文字間にも制約が及ぶ。表超過は length_error。
- **根拠:** Aho–Corasick の終端とその失敗辺の子孫を禁止状態とする。各位置で削除か、安全な状態への遷移を選ぶ。
- **計算量:** 総辞書長 $L$、状態数 $S$ として $O(L+26S+NS)$ 時間・$O(26S+NS)$ 空間（空語を含む辞書の入力処理は語数分）。

<a id="text-even-parities-one-erase"></a>

## 高々1文字削除と一点置換による偶数長周期2の列変換

英小文字列に対し、高々1回の削除と位置置換で偶数長かつ偶数位置・奇数位置がそれぞれ同字の列にする。

- **API:** `repair_even_period_two(p)`。2個の代表文字が等しくてもよい。削除も置換も1手。
- **根拠:** 奇数長はちょうど1削除する。削除より右だけ偶奇が反転するので、左右の出現数を合算し各偶奇で最頻文字を残す。
- **計算量:** 英字数 $A=26$ として $O(AN)$ 時間・$O(A)$ 補助空間。

<a id="text-assemble-fixed-length-factors"></a>

## 固定長の全部分文字列の多重集合から文字列を復元

同じ長さの断片の多重集合に対し、連続する窓がその多重集合に一致する列を1つ復元する。

- **API:** `assemble_kgrams(grams)`。空の入力は空列。長さの異なる断片・空断片は invalid_argument。同じ断片も添字で区別する。
- **根拠:** 各断片の先頭と末尾の $K-1$ 文字を頂点、断片を有向辺とみなす。全辺を通るオイラー路が必要十分。
- **計算量:** 断片数 $F$・長さ $K$ に対し $O(FK\log(F+1))$ 時間、出力含め $O(F+K)$ 空間。

<a id="text-reconstruct-prefix-suffix-bag"></a>

## 全ての真接頭辞・真接尾辞の多重集合から文字列を復元

長さ n の文字列の全ての非空真接頭辞・真接尾辞の多重集合が与えられる。多重集合を実現する元文字列を全て求める。

- **API:** `restore_prefix_suffix_fragments(n,pieces)`。$n\ge2$、解は高々2語。ラベルが複数通りなら各語につき1例。
- **根拠:** 長さ $n-1$ の2片のうち一方は接頭辞、他方は接尾辞。2方向の候補を作り、全長の断片の対が一致するか確認する。
- **計算量:** 断片文字数の和を $L$ として $O(L+n)$ 時間、$O(n)$ 補助空間。

<a id="text-k-separated-letter-decrements"></a>

## 指定個数の区間で文字を一つ下げる

英小文字列に対し、間を1文字以上空けたちょうど k 個の非空区間の文字を1つ前の文字に変えて辞書順最小の列を求める。

- **API:** `smallest_interval_predecessors(p,k)`。a の前は z。区間内は全て1段だけ下げる。
- **根拠:** 各位置で辞書順に有利な選択をまず試す。未処理部分で追加可能な区間数は、直前が選択済みかによって決まる最大値までの任意の個数。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordFragmentsAndFilters.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::delete_forbidden_factors("ababa",{"aba"});assert(x&&x->deletions==1); }
    { auto x=eez::daily::repair_even_period_two("abxab");assert(x.edits==1&&x.deleted==2); }
    { auto x=eez::daily::assemble_kgrams({"ab","bc","cd"});assert(x&&x->word=="abcd"); }
    { auto x=eez::daily::restore_prefix_suffix_fragments(3,{"a","bc","ab","c"});assert(x.size()==1&&x[0].word=="abc"); }
    { auto x=eez::daily::smallest_interval_predecessors("abca",1);assert(x&&x->word=="aaba"); }
}
~~~
