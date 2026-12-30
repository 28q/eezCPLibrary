---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/LocalAlphabetRepairs.hpp
    title: "\u540C\u5B57\u9023\u7D9A\u9577\u30FB\u96A3\u63A5\u6587\u5B57\u5236\u7D04\
      \u3068\u8F9E\u66F8\u9806\u7DE8\u96C6"
  - icon: ':warning:'
    path: daily/string/WordFragmentsAndFilters.hpp
    title: "\u8F9E\u66F8\u56DE\u907F\u30FB\u65AD\u7247\u7D44\u7ACB\u30FB\u898F\u5247\
      \u7684\u306A\u6587\u5B57\u5217\u7DE8\u96C6"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/LocalAlphabetRepairs.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAlphabetRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LocalAlphabetRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BinaryRunRepair {\n    std::size_t max_run;\n    std::vector<std::size_t>\
    \ flips;\n};\ninline BinaryRunRepair minimize_binary_max_run(std::string_view\
    \ p, std::size_t k) {\n    for (char c : p)\n        if (c != '0' && c != '1')\n\
    \            throw std::invalid_argument(\"binary string required\");\n    const\
    \ auto n = p.size();\n    if (!n)\n        return {0, {}};\n    std::size_t even\
    \ = 0;\n    for (std::size_t i = 0; i < n; ++i)\n        even += p[i] != char('0'\
    \ + int(i % 2));\n    if (std::min(even, n - even) <= k) {\n        BinaryRunRepair\
    \ out{1, {}};\n        int first = even > n - even;\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            if (p[i] != char('0' + (first ^ int(i % 2))))\n\
    \                out.flips.push_back(i);\n        return out;\n    }\n    auto\
    \ runs = [&](auto visit) {\n        for (std::size_t l = 0; l < n;) {\n      \
    \      auto r = l + 1;\n            while (r < n && p[r] == p[l])\n          \
    \      ++r;\n            visit(l, r);\n            l = r;\n        }\n    };\n\
    \    auto needed = [&](std::size_t b) {\n        std::size_t z = 0;\n        runs([&](auto\
    \ l, auto r) { z += (r - l) / (b + 1); });\n        return z;\n    };\n    std::size_t\
    \ lo = 2, hi = n;\n    while (lo < hi) {\n        auto mid = lo + (hi - lo) /\
    \ 2;\n        if (needed(mid) <= k)\n            hi = mid;\n        else\n   \
    \         lo = mid + 1;\n    }\n    BinaryRunRepair out{lo, {}};\n    runs([&](auto\
    \ l, auto r) {\n        auto num = (r - l) / (lo + 1);\n        for (std::size_t\
    \ t = 1; t <= num; ++t) {\n            auto at = l + t * (lo + 1) - 1;\n     \
    \       out.flips.push_back(at - (at == r - 1));\n        }\n    });\n    return\
    \ out;\n}\n// Take bytes only from the two ends. Quota is a bag, e.g. \"aab\"\
    \ means at least 2 a's and 1 b.\nstruct EndQuotaPlan {\n    std::size_t left,\
    \ right;\n};\ninline std::optional<EndQuotaPlan> minimum_end_quota(std::string_view\
    \ p, std::string_view quota) {\n    std::array<std::size_t, 256> limit{}, now{};\n\
    \    for (unsigned char c : p)\n        ++limit[c];\n    for (unsigned char c\
    \ : quota) {\n        if (!limit[c])\n            return std::nullopt;\n     \
    \   --limit[c];\n    }\n    const auto n = p.size();\n    EndQuotaPlan best{0,\
    \ n};\n    std::size_t l = 0;\n    for (std::size_t r = 0; r < n; ++r) {\n   \
    \     auto c = static_cast<unsigned char>(p[r]);\n        ++now[c];\n        while\
    \ (now[c] > limit[c])\n            --now[static_cast<unsigned char>(p[l++])];\n\
    \        if (r + 1 - l > n - best.left - best.right)\n            best = {l, n\
    \ - 1 - r};\n    }\n    return best;\n}\nstruct TransitionFill {\n    std::int64_t\
    \ cost;\n    std::string word;\n};\ninline TransitionFill fill_directional_transitions(std::string_view\
    \ p, std::int32_t cj, std::int32_t jc) {\n    if (p.size() > std::size_t(INT32_MAX))\n\
    \        throw std::length_error(\"transition length\");\n    auto n = p.size();\n\
    \    if (!n)\n        return {0, {}};\n    std::vector<std::array<unsigned char,\
    \ 2>> par(n);\n    constexpr auto inf = INT64_MAX;\n    std::array<std::int64_t,\
    \ 2> d{0, 0};\n    for (std::size_t i = 0; i < n; ++i) {\n        if (p[i] !=\
    \ 'C' && p[i] != 'J' && p[i] != '?')\n            throw std::invalid_argument(\"\
    C,J,? required\");\n        std::array<std::int64_t, 2> g{inf, inf};\n       \
    \ for (int z = 0; z < 2; ++z)\n            if (p[i] == '?' || p[i] == (z ? 'J'\
    \ : 'C')) {\n                for (int a = 0; a < 2; ++a)\n                   \
    \ if (d[a] != inf) {\n                        auto val = d[a] + ((i && a != z)\
    \ ? (a ? jc : cj) : 0);\n                        if (val < g[z]) {\n         \
    \                   g[z] = val;\n                            par[i][z] = static_cast<unsigned\
    \ char>(a);\n                        }\n                    }\n            }\n\
    \        d = g;\n    }\n    int z = d[1] < d[0];\n    TransitionFill out{d[z],\
    \ std::string(p)};\n    for (auto i = n; i--;) {\n        out.word[i] = z ? 'J'\
    \ : 'C';\n        z = par[i][z];\n    }\n    return out;\n}\n// Valid words do\
    \ not repeat the previous one or two letters. Alphabet is a..a+k-1.\ninline std::optional<std::string>\
    \ next_two_back_distinct(std::string_view p, int k) {\n    if (k < 1 || k > 26)\n\
    \        throw std::invalid_argument(\"alphabet size\");\n    std::string s(p);\n\
    \    auto ok = [&](std::size_t i, int c) { return (!i || s[i - 1] != c) && (i\
    \ < 2 || s[i - 2] != c); };\n    for (std::size_t i = 0; i < s.size(); ++i)\n\
    \        if (s[i] < 'a' || s[i] >= 'a' + k || !ok(i, s[i]))\n            throw\
    \ std::invalid_argument(\"invalid input word\");\n    for (auto i = s.size();\
    \ i--;) {\n        for (int c = p[i] + 1; c < 'a' + k; ++c)\n            if (ok(i,\
    \ c)) {\n                s[i] = static_cast<char>(c);\n                bool possible\
    \ = true;\n                for (auto j = i + 1; j < s.size(); ++j) {\n       \
    \             int x = 'a';\n                    while (x < 'a' + k && !ok(j, x))\n\
    \                        ++x;\n                    if (x == 'a' + k) {\n     \
    \                   possible = false;\n                        break;\n      \
    \              }\n                    s[j] = static_cast<char>(x);\n         \
    \       }\n                if (possible)\n                    return s;\n    \
    \        }\n    }\n    return std::nullopt;\n}\nstruct CaptionRepair {\n    std::size_t\
    \ cost;\n    std::string word;\n};\n// Cost is the number of unit steps along\
    \ a..z. Every final run has length at least three.\ninline std::optional<CaptionRepair>\
    \ minimum_good_caption(std::string_view p, std::size_t cap = 20000000) {\n   \
    \ for (char c : p)\n        if (c < 'a' || c > 'z')\n            throw std::invalid_argument(\"\
    lowercase letters required\");\n    const auto n = p.size();\n    if (!n)\n  \
    \      return CaptionRepair{0, {}};\n    if (n < 3)\n        return std::nullopt;\n\
    \    if (n > cap / 78 || n > std::numeric_limits<std::size_t>::max() / 26)\n \
    \       throw std::length_error(\"caption cap\");\n    const auto inf = 26 * n\
    \ + 1;\n    std::vector<unsigned char> action(n * 78);\n    std::array<std::size_t,\
    \ 78> d, g;\n    for (int a = 0; a < 26; ++a) {\n        d[a * 3] = d[a * 3 +\
    \ 1] = inf;\n        d[a * 3 + 2] = 0;\n    }\n    using P = std::pair<std::size_t,\
    \ int>;\n    P start{};\n    for (auto i = n; i--;) {\n        const int src =\
    \ p[i] - 'a';\n        auto diff = [&](int c) { return std::size_t(c > src ? c\
    \ - src : src - c); };\n        P best{inf, 26}, second{inf, 26};\n        for\
    \ (int a = 0; a < 26; ++a) {\n            P v{std::min(inf, d[a * 3] + diff(a)),\
    \ a};\n            if (v < best) {\n                second = best;\n         \
    \       best = v;\n            } else if (v < second)\n                second\
    \ = v;\n        }\n        if (!i)\n            start = best;\n        for (int\
    \ a = 0; a < 26; ++a)\n            for (int run = 0; run < 3; ++run) {\n     \
    \           auto u = a * 3 + run;\n                P candidate{std::min(inf, d[a\
    \ * 3 + std::min(2, run + 1)] + diff(a)), a};\n                if (run == 2)\n\
    \                    candidate = std::min(candidate, best.second == a ? second\
    \ : best);\n                g[u] = candidate.first;\n                action[i\
    \ * 78 + u] = static_cast<unsigned char>(candidate.second);\n            }\n \
    \       d = g;\n    }\n    CaptionRepair out{start.first, std::string(1, char('a'\
    \ + start.second))};\n    int a = start.second, run = 0;\n    for (std::size_t\
    \ i = 1; i < n; ++i) {\n        int c = action[i * 78 + a * 3 + run];\n      \
    \  out.word.push_back(char('a' + c));\n        run = (a == c) ? std::min(2, run\
    \ + 1) : 0;\n        a = c;\n    }\n    return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/string/WordFragmentsAndFilters.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordFragmentsAndFilters.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordFragmentsAndFilters.hpp.html\n\
    #line 8 \"daily/string/WordFragmentsAndFilters.hpp\"\n#include <map>\n#line 2\
    \ \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #line 10 \"daily/string/AhoCorasick.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ LowercaseAlphabet {\n    int operator()(char c) const { return c >= 'a' && c\
    \ <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26, class Alphabet\
    \ = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma > 0);\n \
    \   using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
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
    \      }\n        prev = best;\n    }\n    return out;\n}\n} // namespace eez::daily\n\
    #line 3 \"tests/fixed_string_operations_10.cpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#line 6 \"tests/fixed_string_operations_10.cpp\"\n#include <set>\n\
    using namespace eez::daily;\nusing S = std::string;\nusing Z = std::size_t;\n\
    std::vector<S> words(S a, int depth) {\n    std::vector<S> v{\"\"}, layer = v;\n\
    \    while (depth-- > 0) {\n        std::vector<S> next;\n        for (const auto\
    \ &s : layer)\n            for (char c : a)\n                next.push_back(s\
    \ + c);\n        v.insert(v.end(), next.begin(), next.end());\n        layer =\
    \ next;\n    }\n    return v;\n}\nZ mxrun(const S &s) {\n    Z best = 0, x = 0;\n\
    \    char last = 0;\n    for (char c : s) {\n        x = c == last ? x + 1 : 1;\n\
    \        last = c;\n        best = std::max(best, x);\n    }\n    return best;\n\
    }\nbool enough(S s, const S &q) {\n    for (char c : q) {\n        auto i = s.find(c);\n\
    \        if (i == S::npos)\n            return false;\n        s.erase(i, 1);\n\
    \    }\n    return true;\n}\nbool caption(const S &s) {\n    for (Z i = 0; i <\
    \ s.size();) {\n        auto j = i + 1;\n        while (j < s.size() && s[j] ==\
    \ s[i])\n            ++j;\n        if (j - i < 3)\n            return false;\n\
    \        i = j;\n    }\n    return true;\n}\nint main() {\n    Z checks = 0;\n\
    \    for (auto &p : words(\"01\", 8)) {\n        auto n = p.size();\n        std::vector<Z>\
    \ want(n + 1, n);\n        for (Z mask = 0; mask < Z(1) << n; ++mask) {\n    \
    \        auto s = p;\n            Z cnt = 0;\n            for (Z i = 0; i < n;\
    \ ++i)\n                if (mask >> i & 1) {\n                    s[i] ^= 1;\n\
    \                    ++cnt;\n                }\n            for (Z k = cnt; k\
    \ <= n; ++k)\n                want[k] = std::min(want[k], mxrun(s));\n       \
    \ }\n        for (Z k = 0; k <= n + 1; ++k) {\n            auto x = minimize_binary_max_run(p,\
    \ k);\n            auto s = p;\n            for (auto pos : x.flips)\n       \
    \         s.at(pos) ^= 1;\n            assert(mxrun(s) == x.max_run && x.flips.size()\
    \ <= k && x.max_run == want[std::min(k, n)]);\n            ++checks;\n       \
    \ }\n    }\n    for (auto &p : words(\"abc\", 5))\n        for (auto &q : words(\"\
    ab\", 3)) {\n            auto x = minimum_end_quota(p, q);\n            Z best\
    \ = p.size() + 1;\n            for (Z i = 0; i <= p.size(); ++i)\n           \
    \     for (Z j = 0; i + j <= p.size(); ++j)\n                    if (enough(p.substr(0,\
    \ i) + p.substr(p.size() - j), q))\n                        best = std::min(best,\
    \ i + j);\n            assert((best <= p.size()) == x.has_value());\n        \
    \    if (x)\n                assert(x->left + x->right == best &&\n          \
    \             enough(p.substr(0, x->left) + p.substr(p.size() - x->right), q));\n\
    \            ++checks;\n        }\n    for (auto &p : words(\"CJ?\", 5))\n   \
    \     for (int a : {-3, 0, 4})\n            for (int b : {-2, 0, 7}) {\n     \
    \           auto x = fill_directional_transitions(p, a, b);\n                auto\
    \ cost = [&](const S &s) {\n                    int z = 0;\n                 \
    \   for (Z i = 1; i < s.size(); ++i)\n                        if (s[i] != s[i\
    \ - 1])\n                            z += (s[i] == 'J') ? a : b;\n           \
    \         return z;\n                };\n                int best = 1000;\n  \
    \              for (Z mask = 0; mask < Z(1) << p.size(); ++mask) {\n         \
    \           auto s = p;\n                    for (Z i = 0; i < s.size(); ++i)\n\
    \                        if (s[i] == '?')\n                            s[i] =\
    \ (mask >> i & 1) ? 'J' : 'C';\n                    best = std::min(best, cost(s));\n\
    \                }\n                assert(best == x.cost && best == cost(x.word));\n\
    \                for (Z i = 0; i < p.size(); ++i)\n                    assert(p[i]\
    \ == '?' || p[i] == x.word[i]);\n                ++checks;\n            }\n  \
    \  for (int k = 1; k <= 4; ++k) {\n        auto all = words(S(\"abcd\").substr(0,\
    \ k), 5);\n        std::map<Z, std::vector<S>> by;\n        for (auto &s : all)\
    \ {\n            bool good = true;\n            for (Z i = 0; i < s.size(); ++i)\n\
    \                for (Z j = 1; j <= 2 && j <= i; ++j)\n                    if\
    \ (s[i] == s[i - j])\n                        good = false;\n            if (good)\n\
    \                by[s.size()].push_back(s);\n        }\n        for (auto &entry\
    \ : by) {\n            auto &v = entry.second;\n            std::sort(v.begin(),\
    \ v.end());\n            for (Z i = 0; i < v.size(); ++i) {\n                std::optional<S>\
    \ w;\n                if (i + 1 < v.size())\n                    w = v[i + 1];\n\
    \                assert(next_two_back_distinct(v[i], k) == w);\n             \
    \   ++checks;\n            }\n        }\n    }\n    auto caps = words(\"abc\"\
    , 7);\n    std::map<Z, std::vector<S>> targets;\n    for (auto &s : caps)\n  \
    \      if (caption(s))\n            targets[s.size()].push_back(s);\n    for (auto\
    \ &p : caps) {\n        std::optional<std::pair<Z, S>> want;\n        for (auto\
    \ &s : targets[p.size()]) {\n            Z d = 0;\n            for (Z i = 0; i\
    \ < s.size(); ++i)\n                d += Z(std::abs(p[i] - s[i]));\n         \
    \   auto val = std::make_pair(d, s);\n            if (!want || val < *want)\n\
    \                want = val;\n        }\n        auto x = minimum_good_caption(p);\n\
    \        assert(x.has_value() == want.has_value());\n        if (x)\n        \
    \    assert(x->word == want->second && x->cost == want->first);\n        ++checks;\n\
    \    }\n    for (auto &p : words(\"ab\", 6))\n        for (int ds = 0; ds < 16;\
    \ ++ds) {\n            std::array<std::string_view, 4> dict0{\"a\", \"bb\", \"\
    aba\", \"aa\"};\n            std::vector<std::string_view> dict;\n           \
    \ for (int j = 0; j < 4; ++j)\n                if (ds >> j & 1)\n            \
    \        dict.push_back(dict0[j]);\n            auto valid = [&](const S &s) {\n\
    \                return std::none_of(dict.begin(), dict.end(), [&](auto t) { return\
    \ s.find(t) != S::npos; });\n            };\n            Z best = 0;\n       \
    \     for (Z m = 0; m < Z(1) << p.size(); ++m) {\n                S s;\n     \
    \           for (Z i = 0; i < p.size(); ++i)\n                    if (m >> i &\
    \ 1)\n                        s += p[i];\n                if (valid(s))\n    \
    \                best = std::max(best, s.size());\n            }\n           \
    \ auto x = delete_forbidden_factors(p, dict);\n            assert(x && x->deletions\
    \ == p.size() - best);\n            S s;\n            for (auto i : x->kept)\n\
    \                s += p.at(i);\n            assert(s.size() == best && valid(s));\n\
    \            ++checks;\n        }\n    for (auto &p : words(\"abc\", 6)) {\n \
    \       Z best = p.size() + 1;\n        for (Z drop = 0; drop <= p.size(); ++drop)\
    \ {\n            auto s = p;\n            if (drop < p.size())\n             \
    \   s.erase(drop, 1);\n            if (s.size() % 2)\n                continue;\n\
    \            for (char a : S(\"abc\"))\n                for (char b : S(\"abc\"\
    )) {\n                    Z z = drop < p.size();\n                    for (Z j\
    \ = 0; j < s.size(); ++j)\n                        z += s[j] != (j % 2 ? b : a);\n\
    \                    best = std::min(best, z);\n                }\n        }\n\
    \        auto x = repair_even_period_two(p);\n        auto s = p;\n        Z z\
    \ = 0;\n        if (x.deleted) {\n            s.erase(*x.deleted, 1);\n      \
    \      ++z;\n        }\n        for (Z j = 0; j < s.size(); ++j)\n           \
    \ z += s[j] != (j % 2 ? x.odd : x.even);\n        assert(z == best && x.edits\
    \ == best && s.size() % 2 == 0);\n        ++checks;\n    }\n    for (int k = 1;\
    \ k <= 3; ++k) {\n        std::vector<S> pool;\n        for (auto &s : words(\"\
    ab\", k))\n            if (int(s.size()) == k)\n                pool.push_back(s);\n\
    \        for (int len = 0; len <= 4; ++len) {\n            Z all = 1;\n      \
    \      for (int i = 0; i < len; ++i)\n                all *= pool.size();\n  \
    \          for (Z mask = 0; mask < all; ++mask) {\n                std::vector<std::string_view>\
    \ g;\n                auto z = mask;\n                for (int i = 0; i < len;\
    \ ++i) {\n                    g.push_back(pool[z % pool.size()]);\n          \
    \          z /= pool.size();\n                }\n                auto perm = g;\n\
    \                std::sort(perm.begin(), perm.end());\n                bool ok\
    \ = false;\n                do {\n                    bool good = true;\n    \
    \                for (Z j = 1; j < perm.size(); ++j)\n                       \
    \ if (perm[j - 1].substr(1) != perm[j].substr(0, k - 1))\n                   \
    \         good = false;\n                    if (good) {\n                   \
    \     ok = true;\n                        break;\n                    }\n    \
    \            } while (std::next_permutation(perm.begin(), perm.end()));\n    \
    \            auto x = assemble_kgrams(g);\n                assert(x.has_value()\
    \ == ok);\n                if (x) {\n                    auto ord = x->order;\n\
    \                    std::sort(ord.begin(), ord.end());\n                    assert(ord.size()\
    \ == g.size());\n                    for (Z i = 0; i < ord.size(); ++i) {\n  \
    \                      assert(ord[i] == i && std::string_view(x->word).substr(i,\
    \ k) == g[x->order[i]]);\n                    }\n                }\n         \
    \       ++checks;\n            }\n        }\n    }\n    for (Z n = 2; n <= 4;\
    \ ++n) {\n        std::vector<S> pool;\n        for (auto &s : words(\"ab\", int(n)))\n\
    \            if (s.size() == n)\n                pool.push_back(s);\n        for\
    \ (auto &p : pool) {\n            std::vector<S> base;\n            for (Z k =\
    \ 1; k < n; ++k) {\n                base.push_back(p.substr(0, k));\n        \
    \        base.push_back(p.substr(n - k));\n            }\n            std::reverse(base.begin(),\
    \ base.end());\n            for (Z mutation = 0; mutation <= base.size(); ++mutation)\
    \ {\n                auto pieces = base;\n                if (mutation < pieces.size())\n\
    \                    pieces[mutation][0] = pieces[mutation][0] == 'a' ? 'b' :\
    \ 'a';\n                std::vector<std::string_view> v(pieces.begin(), pieces.end());\n\
    \                auto x = restore_prefix_suffix_fragments(n, v);\n           \
    \     auto sorted = pieces;\n                std::sort(sorted.begin(), sorted.end());\n\
    \                std::set<S> want;\n                for (auto &s : pool) {\n \
    \                   std::vector<S> bag;\n                    for (Z k = 1; k <\
    \ n; ++k) {\n                        bag.push_back(s.substr(0, k));\n        \
    \                bag.push_back(s.substr(n - k));\n                    }\n    \
    \                std::sort(bag.begin(), bag.end());\n                    if (sorted\
    \ == bag)\n                        want.insert(s);\n                }\n      \
    \          std::set<S> got;\n                for (auto &r : x) {\n           \
    \         got.insert(r.word);\n                    std::set<std::pair<Z, char>>\
    \ used;\n                    for (Z i = 0; i < v.size(); ++i) {\n            \
    \            auto k = v[i].size();\n                        assert(used.emplace(k,\
    \ r.roles[i]).second);\n                        assert(r.roles[i] == 'P' ? v[i]\
    \ == r.word.substr(0, k)\n                                                 : v[i]\
    \ == r.word.substr(n - k));\n                    }\n                }\n      \
    \          assert(want == got && got.size() == x.size());\n                ++checks;\n\
    \            }\n        }\n    }\n    for (auto &p : words(\"abz\", 6))\n    \
    \    for (Z k = 0; k <= p.size() + 1; ++k) {\n            std::optional<S> w;\n\
    \            for (Z m = 0; m < Z(1) << p.size(); ++m) {\n                Z groups\
    \ = 0;\n                auto s = p;\n                for (Z i = 0; i < p.size();\
    \ ++i)\n                    if (m >> i & 1) {\n                        groups\
    \ += !i || !(m >> (i - 1) & 1);\n                        s[i] = s[i] == 'a' ?\
    \ 'z' : char(s[i] - 1);\n                    }\n                if (groups ==\
    \ k && (!w || s < *w))\n                    w = s;\n            }\n          \
    \  auto x = smallest_interval_predecessors(p, k);\n            assert(x.has_value()\
    \ == w.has_value());\n            if (x) {\n                assert(x->word ==\
    \ *w && x->ranges.size() == k);\n                auto s = p;\n               \
    \ Z last = 0;\n                for (auto [l, r] : x->ranges) {\n             \
    \       assert((!last || last < l) && l < r && r <= p.size());\n             \
    \       last = r;\n                    for (Z i = l; i < r; ++i)\n           \
    \             s[i] = s[i] == 'a' ? 'z' : char(s[i] - 1);\n                }\n\
    \                assert(s == *w);\n            }\n            ++checks;\n    \
    \    }\n    assert(!delete_forbidden_factors(\"abc\", {\"\"}));\n    bool limited\
    \ = false;\n    try {\n        (void)minimum_good_caption(\"aaaaa\", 10);\n  \
    \  } catch (const std::length_error &) {\n        limited = true;\n    }\n   \
    \ assert(limited);\n    std::cout << checks << \" independent comparisons passed\\\
    n\";\n}\n"
  code: "#include \"../daily/string/LocalAlphabetRepairs.hpp\"\n#include \"../daily/string/WordFragmentsAndFilters.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing S = std::string;\nusing Z = std::size_t;\nstd::vector<S>\
    \ words(S a, int depth) {\n    std::vector<S> v{\"\"}, layer = v;\n    while (depth--\
    \ > 0) {\n        std::vector<S> next;\n        for (const auto &s : layer)\n\
    \            for (char c : a)\n                next.push_back(s + c);\n      \
    \  v.insert(v.end(), next.begin(), next.end());\n        layer = next;\n    }\n\
    \    return v;\n}\nZ mxrun(const S &s) {\n    Z best = 0, x = 0;\n    char last\
    \ = 0;\n    for (char c : s) {\n        x = c == last ? x + 1 : 1;\n        last\
    \ = c;\n        best = std::max(best, x);\n    }\n    return best;\n}\nbool enough(S\
    \ s, const S &q) {\n    for (char c : q) {\n        auto i = s.find(c);\n    \
    \    if (i == S::npos)\n            return false;\n        s.erase(i, 1);\n  \
    \  }\n    return true;\n}\nbool caption(const S &s) {\n    for (Z i = 0; i < s.size();)\
    \ {\n        auto j = i + 1;\n        while (j < s.size() && s[j] == s[i])\n \
    \           ++j;\n        if (j - i < 3)\n            return false;\n        i\
    \ = j;\n    }\n    return true;\n}\nint main() {\n    Z checks = 0;\n    for (auto\
    \ &p : words(\"01\", 8)) {\n        auto n = p.size();\n        std::vector<Z>\
    \ want(n + 1, n);\n        for (Z mask = 0; mask < Z(1) << n; ++mask) {\n    \
    \        auto s = p;\n            Z cnt = 0;\n            for (Z i = 0; i < n;\
    \ ++i)\n                if (mask >> i & 1) {\n                    s[i] ^= 1;\n\
    \                    ++cnt;\n                }\n            for (Z k = cnt; k\
    \ <= n; ++k)\n                want[k] = std::min(want[k], mxrun(s));\n       \
    \ }\n        for (Z k = 0; k <= n + 1; ++k) {\n            auto x = minimize_binary_max_run(p,\
    \ k);\n            auto s = p;\n            for (auto pos : x.flips)\n       \
    \         s.at(pos) ^= 1;\n            assert(mxrun(s) == x.max_run && x.flips.size()\
    \ <= k && x.max_run == want[std::min(k, n)]);\n            ++checks;\n       \
    \ }\n    }\n    for (auto &p : words(\"abc\", 5))\n        for (auto &q : words(\"\
    ab\", 3)) {\n            auto x = minimum_end_quota(p, q);\n            Z best\
    \ = p.size() + 1;\n            for (Z i = 0; i <= p.size(); ++i)\n           \
    \     for (Z j = 0; i + j <= p.size(); ++j)\n                    if (enough(p.substr(0,\
    \ i) + p.substr(p.size() - j), q))\n                        best = std::min(best,\
    \ i + j);\n            assert((best <= p.size()) == x.has_value());\n        \
    \    if (x)\n                assert(x->left + x->right == best &&\n          \
    \             enough(p.substr(0, x->left) + p.substr(p.size() - x->right), q));\n\
    \            ++checks;\n        }\n    for (auto &p : words(\"CJ?\", 5))\n   \
    \     for (int a : {-3, 0, 4})\n            for (int b : {-2, 0, 7}) {\n     \
    \           auto x = fill_directional_transitions(p, a, b);\n                auto\
    \ cost = [&](const S &s) {\n                    int z = 0;\n                 \
    \   for (Z i = 1; i < s.size(); ++i)\n                        if (s[i] != s[i\
    \ - 1])\n                            z += (s[i] == 'J') ? a : b;\n           \
    \         return z;\n                };\n                int best = 1000;\n  \
    \              for (Z mask = 0; mask < Z(1) << p.size(); ++mask) {\n         \
    \           auto s = p;\n                    for (Z i = 0; i < s.size(); ++i)\n\
    \                        if (s[i] == '?')\n                            s[i] =\
    \ (mask >> i & 1) ? 'J' : 'C';\n                    best = std::min(best, cost(s));\n\
    \                }\n                assert(best == x.cost && best == cost(x.word));\n\
    \                for (Z i = 0; i < p.size(); ++i)\n                    assert(p[i]\
    \ == '?' || p[i] == x.word[i]);\n                ++checks;\n            }\n  \
    \  for (int k = 1; k <= 4; ++k) {\n        auto all = words(S(\"abcd\").substr(0,\
    \ k), 5);\n        std::map<Z, std::vector<S>> by;\n        for (auto &s : all)\
    \ {\n            bool good = true;\n            for (Z i = 0; i < s.size(); ++i)\n\
    \                for (Z j = 1; j <= 2 && j <= i; ++j)\n                    if\
    \ (s[i] == s[i - j])\n                        good = false;\n            if (good)\n\
    \                by[s.size()].push_back(s);\n        }\n        for (auto &entry\
    \ : by) {\n            auto &v = entry.second;\n            std::sort(v.begin(),\
    \ v.end());\n            for (Z i = 0; i < v.size(); ++i) {\n                std::optional<S>\
    \ w;\n                if (i + 1 < v.size())\n                    w = v[i + 1];\n\
    \                assert(next_two_back_distinct(v[i], k) == w);\n             \
    \   ++checks;\n            }\n        }\n    }\n    auto caps = words(\"abc\"\
    , 7);\n    std::map<Z, std::vector<S>> targets;\n    for (auto &s : caps)\n  \
    \      if (caption(s))\n            targets[s.size()].push_back(s);\n    for (auto\
    \ &p : caps) {\n        std::optional<std::pair<Z, S>> want;\n        for (auto\
    \ &s : targets[p.size()]) {\n            Z d = 0;\n            for (Z i = 0; i\
    \ < s.size(); ++i)\n                d += Z(std::abs(p[i] - s[i]));\n         \
    \   auto val = std::make_pair(d, s);\n            if (!want || val < *want)\n\
    \                want = val;\n        }\n        auto x = minimum_good_caption(p);\n\
    \        assert(x.has_value() == want.has_value());\n        if (x)\n        \
    \    assert(x->word == want->second && x->cost == want->first);\n        ++checks;\n\
    \    }\n    for (auto &p : words(\"ab\", 6))\n        for (int ds = 0; ds < 16;\
    \ ++ds) {\n            std::array<std::string_view, 4> dict0{\"a\", \"bb\", \"\
    aba\", \"aa\"};\n            std::vector<std::string_view> dict;\n           \
    \ for (int j = 0; j < 4; ++j)\n                if (ds >> j & 1)\n            \
    \        dict.push_back(dict0[j]);\n            auto valid = [&](const S &s) {\n\
    \                return std::none_of(dict.begin(), dict.end(), [&](auto t) { return\
    \ s.find(t) != S::npos; });\n            };\n            Z best = 0;\n       \
    \     for (Z m = 0; m < Z(1) << p.size(); ++m) {\n                S s;\n     \
    \           for (Z i = 0; i < p.size(); ++i)\n                    if (m >> i &\
    \ 1)\n                        s += p[i];\n                if (valid(s))\n    \
    \                best = std::max(best, s.size());\n            }\n           \
    \ auto x = delete_forbidden_factors(p, dict);\n            assert(x && x->deletions\
    \ == p.size() - best);\n            S s;\n            for (auto i : x->kept)\n\
    \                s += p.at(i);\n            assert(s.size() == best && valid(s));\n\
    \            ++checks;\n        }\n    for (auto &p : words(\"abc\", 6)) {\n \
    \       Z best = p.size() + 1;\n        for (Z drop = 0; drop <= p.size(); ++drop)\
    \ {\n            auto s = p;\n            if (drop < p.size())\n             \
    \   s.erase(drop, 1);\n            if (s.size() % 2)\n                continue;\n\
    \            for (char a : S(\"abc\"))\n                for (char b : S(\"abc\"\
    )) {\n                    Z z = drop < p.size();\n                    for (Z j\
    \ = 0; j < s.size(); ++j)\n                        z += s[j] != (j % 2 ? b : a);\n\
    \                    best = std::min(best, z);\n                }\n        }\n\
    \        auto x = repair_even_period_two(p);\n        auto s = p;\n        Z z\
    \ = 0;\n        if (x.deleted) {\n            s.erase(*x.deleted, 1);\n      \
    \      ++z;\n        }\n        for (Z j = 0; j < s.size(); ++j)\n           \
    \ z += s[j] != (j % 2 ? x.odd : x.even);\n        assert(z == best && x.edits\
    \ == best && s.size() % 2 == 0);\n        ++checks;\n    }\n    for (int k = 1;\
    \ k <= 3; ++k) {\n        std::vector<S> pool;\n        for (auto &s : words(\"\
    ab\", k))\n            if (int(s.size()) == k)\n                pool.push_back(s);\n\
    \        for (int len = 0; len <= 4; ++len) {\n            Z all = 1;\n      \
    \      for (int i = 0; i < len; ++i)\n                all *= pool.size();\n  \
    \          for (Z mask = 0; mask < all; ++mask) {\n                std::vector<std::string_view>\
    \ g;\n                auto z = mask;\n                for (int i = 0; i < len;\
    \ ++i) {\n                    g.push_back(pool[z % pool.size()]);\n          \
    \          z /= pool.size();\n                }\n                auto perm = g;\n\
    \                std::sort(perm.begin(), perm.end());\n                bool ok\
    \ = false;\n                do {\n                    bool good = true;\n    \
    \                for (Z j = 1; j < perm.size(); ++j)\n                       \
    \ if (perm[j - 1].substr(1) != perm[j].substr(0, k - 1))\n                   \
    \         good = false;\n                    if (good) {\n                   \
    \     ok = true;\n                        break;\n                    }\n    \
    \            } while (std::next_permutation(perm.begin(), perm.end()));\n    \
    \            auto x = assemble_kgrams(g);\n                assert(x.has_value()\
    \ == ok);\n                if (x) {\n                    auto ord = x->order;\n\
    \                    std::sort(ord.begin(), ord.end());\n                    assert(ord.size()\
    \ == g.size());\n                    for (Z i = 0; i < ord.size(); ++i) {\n  \
    \                      assert(ord[i] == i && std::string_view(x->word).substr(i,\
    \ k) == g[x->order[i]]);\n                    }\n                }\n         \
    \       ++checks;\n            }\n        }\n    }\n    for (Z n = 2; n <= 4;\
    \ ++n) {\n        std::vector<S> pool;\n        for (auto &s : words(\"ab\", int(n)))\n\
    \            if (s.size() == n)\n                pool.push_back(s);\n        for\
    \ (auto &p : pool) {\n            std::vector<S> base;\n            for (Z k =\
    \ 1; k < n; ++k) {\n                base.push_back(p.substr(0, k));\n        \
    \        base.push_back(p.substr(n - k));\n            }\n            std::reverse(base.begin(),\
    \ base.end());\n            for (Z mutation = 0; mutation <= base.size(); ++mutation)\
    \ {\n                auto pieces = base;\n                if (mutation < pieces.size())\n\
    \                    pieces[mutation][0] = pieces[mutation][0] == 'a' ? 'b' :\
    \ 'a';\n                std::vector<std::string_view> v(pieces.begin(), pieces.end());\n\
    \                auto x = restore_prefix_suffix_fragments(n, v);\n           \
    \     auto sorted = pieces;\n                std::sort(sorted.begin(), sorted.end());\n\
    \                std::set<S> want;\n                for (auto &s : pool) {\n \
    \                   std::vector<S> bag;\n                    for (Z k = 1; k <\
    \ n; ++k) {\n                        bag.push_back(s.substr(0, k));\n        \
    \                bag.push_back(s.substr(n - k));\n                    }\n    \
    \                std::sort(bag.begin(), bag.end());\n                    if (sorted\
    \ == bag)\n                        want.insert(s);\n                }\n      \
    \          std::set<S> got;\n                for (auto &r : x) {\n           \
    \         got.insert(r.word);\n                    std::set<std::pair<Z, char>>\
    \ used;\n                    for (Z i = 0; i < v.size(); ++i) {\n            \
    \            auto k = v[i].size();\n                        assert(used.emplace(k,\
    \ r.roles[i]).second);\n                        assert(r.roles[i] == 'P' ? v[i]\
    \ == r.word.substr(0, k)\n                                                 : v[i]\
    \ == r.word.substr(n - k));\n                    }\n                }\n      \
    \          assert(want == got && got.size() == x.size());\n                ++checks;\n\
    \            }\n        }\n    }\n    for (auto &p : words(\"abz\", 6))\n    \
    \    for (Z k = 0; k <= p.size() + 1; ++k) {\n            std::optional<S> w;\n\
    \            for (Z m = 0; m < Z(1) << p.size(); ++m) {\n                Z groups\
    \ = 0;\n                auto s = p;\n                for (Z i = 0; i < p.size();\
    \ ++i)\n                    if (m >> i & 1) {\n                        groups\
    \ += !i || !(m >> (i - 1) & 1);\n                        s[i] = s[i] == 'a' ?\
    \ 'z' : char(s[i] - 1);\n                    }\n                if (groups ==\
    \ k && (!w || s < *w))\n                    w = s;\n            }\n          \
    \  auto x = smallest_interval_predecessors(p, k);\n            assert(x.has_value()\
    \ == w.has_value());\n            if (x) {\n                assert(x->word ==\
    \ *w && x->ranges.size() == k);\n                auto s = p;\n               \
    \ Z last = 0;\n                for (auto [l, r] : x->ranges) {\n             \
    \       assert((!last || last < l) && l < r && r <= p.size());\n             \
    \       last = r;\n                    for (Z i = l; i < r; ++i)\n           \
    \             s[i] = s[i] == 'a' ? 'z' : char(s[i] - 1);\n                }\n\
    \                assert(s == *w);\n            }\n            ++checks;\n    \
    \    }\n    assert(!delete_forbidden_factors(\"abc\", {\"\"}));\n    bool limited\
    \ = false;\n    try {\n        (void)minimum_good_caption(\"aaaaa\", 10);\n  \
    \  } catch (const std::length_error &) {\n        limited = true;\n    }\n   \
    \ assert(limited);\n    std::cout << checks << \" independent comparisons passed\\\
    n\";\n}"
  dependsOn:
  - daily/string/LocalAlphabetRepairs.hpp
  - daily/string/WordFragmentsAndFilters.hpp
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_10.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:25:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_10.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_10.cpp
- /library/tests/fixed_string_operations_10.cpp.html
title: tests/fixed_string_operations_10.cpp
---
