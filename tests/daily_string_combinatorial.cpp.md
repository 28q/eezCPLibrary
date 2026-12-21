---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MultisetPermutation.hpp
    title: "\u91CD\u8907\u3092\u542B\u3080\u9806\u5217\u306E\u500B\u6570\u30FB\u9806\
      \u4F4D\u30FB\u9078\u629E"
  - icon: ':warning:'
    path: daily/string/EditDistance.hpp
    title: "\u7DE8\u96C6\u8DDD\u96E2\u3068\u7DE8\u96C6\u624B\u9806"
  - icon: ':heavy_check_mark:'
    path: daily/string/LyndonFactorization.hpp
    title: "Lyndon \u5206\u89E3\u3068\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u5DE1\u56DE\
      \u30B7\u30D5\u30C8"
  - icon: ':warning:'
    path: daily/string/PrefixTrie.hpp
    title: "\u63A5\u982D\u8F9E\u30C8\u30E9\u30A4\uFF08\u591A\u91CD\u96C6\u5408\u30FB\
      \u9806\u4F4D\uFF09"
  - icon: ':warning:'
    path: daily/string/SubsequenceIndex.hpp
    title: "\u90E8\u5206\u5217\u306E\u524D\u5F8C\u63A2\u7D22\u3068\u57CB\u3081\u8FBC\
      \u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MultisetPermutation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MultisetPermutation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct CappedPermutationCount {\n\
    \    std::uint64_t value;\n    bool exceeds; // true iff the exact result is strictly\
    \ larger than the cap\n};\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ MultisetPermutation {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n\
    \    static constexpr U max = std::numeric_limits<U>::max();\n    Less less_;\n\
    \    std::vector<T> keys_;\n    std::vector<Size> counts_;\n    Size n_;\n\n \
    \   static CappedPermutationCount ways(const std::vector<Size>& counts, U cap)\
    \ {\n        if (!cap) return {0, true};\n        U result = 1;\n        Size\
    \ seen = 0;\n        for (const auto c : counts) {\n            const auto n =\
    \ seen + c, k = std::min(c, seen);\n            const auto limit = cap / result;\n\
    \            U comb = 1;\n            for (Size i = 1; i <= k; ++i) {\n      \
    \          const auto num = n - i + 1, g = std::gcd(num, i);\n               \
    \ // After cancellation, the remaining denominator divides the previous binomial.\n\
    \                comb /= i / g;\n                if (comb > limit / (num / g))\
    \ return {cap, true};\n                comb *= num / g;\n            }\n     \
    \       result *= comb;\n            seen = n;\n        }\n        return {result,\
    \ false};\n    }\n\npublic:\n    explicit MultisetPermutation(std::vector<T> pool,\
    \ Less less = {})\n        : less_(std::move(less)), n_(pool.size()) {\n     \
    \   std::sort(pool.begin(), pool.end(), less_);\n        for (auto&& x : pool)\
    \ {\n            if (keys_.empty() || less_(keys_.back(), x)) {\n            \
    \    keys_.push_back(std::move(x));\n                counts_.push_back(1);\n \
    \           } else ++counts_.back();\n        }\n    }\n\n    CappedPermutationCount\
    \ count(U cap = max) const { return ways(counts_, cap); }\n\n    std::optional<std::vector<T>>\
    \ kth(U k) const {\n        auto counts = counts_;\n        std::vector<T> out;\n\
    \        out.reserve(n_);\n        while (out.size() < n_) {\n            bool\
    \ found = false;\n            for (Size j = 0; j < keys_.size(); ++j) {\n    \
    \            if (!counts[j]) continue;\n                --counts[j];\n       \
    \         const auto block = ways(counts, k);\n                if (block.exceeds)\
    \ {\n                    out.push_back(keys_[j]);\n                    found =\
    \ true;\n                    break;\n                }\n                k -= block.value;\n\
    \                ++counts[j];\n            }\n            if (!found) return std::nullopt;\n\
    \        }\n        if (k) return std::nullopt; // empty pool also has exactly\
    \ one permutation\n        return out;\n    }\n\n    template<class Seq>\n   \
    \ std::optional<CappedPermutationCount> rank(const Seq& seq, U cap = max) const\
    \ {\n        if (seq.size() != n_) return std::nullopt;\n        auto counts =\
    \ counts_;\n        CappedPermutationCount out{0, false};\n        for (const\
    \ auto& x : seq) {\n            const auto it = std::lower_bound(keys_.begin(),\
    \ keys_.end(), x, less_);\n            if (it == keys_.end() || less_(x, *it))\
    \ return std::nullopt;\n            const auto i = static_cast<Size>(it - keys_.begin());\n\
    \            if (!counts[i]) return std::nullopt;\n            for (Size j = 0;\
    \ !out.exceeds && j < i; ++j) {\n                if (!counts[j]) continue;\n \
    \               --counts[j];\n                const auto block = ways(counts,\
    \ cap - out.value);\n                ++counts[j];\n                out.value +=\
    \ block.value;\n                out.exceeds = block.exceeds;\n            }\n\
    \            --counts[i];\n        }\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/EditDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EditDistance.hpp.html\n\
    #line 8 \"daily/string/EditDistance.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ A, class B>\nstd::size_t edit_distance(const A& a, const B& b) {\n    const\
    \ std::size_t n = a.size(), m = b.size();\n    if (!n || !m) return std::max(n,\
    \ m);\n    std::vector<std::size_t> row(m + 1);\n    std::iota(row.begin(), row.end(),\
    \ std::size_t{0});\n    for (std::size_t i = 0; i < n; ++i) {\n        auto diag\
    \ = row[0]++;\n        for (std::size_t j = 0; j < m; ++j) {\n            const\
    \ auto above = row[j + 1];\n            row[j + 1] = std::min({above + 1, row[j]\
    \ + 1, diag + !(a[i] == b[j])});\n            diag = above;\n        }\n    }\n\
    \    return row.back();\n}\n\ntemplate<class A, class B>\nstd::optional<std::size_t>\
    \ edit_distance_at_most(const A& a, const B& b, std::size_t limit) {\n    const\
    \ std::size_t n = a.size(), m = b.size();\n    if (std::max(n, m) - std::min(n,\
    \ m) > limit) return std::nullopt;\n    if (!n || !m) return std::max(n, m);\n\
    \    if (limit >= std::max(n, m)) return edit_distance(a, b);\n    const auto\
    \ bad = limit + 1, width = limit >= m / 2 ? m + 1 : 2 * limit + 1;\n    const\
    \ auto plus = [bad](std::size_t x, bool cost) { return x < bad ? x + cost : bad;\
    \ };\n    std::vector<std::size_t> prev(width, bad), row(width, bad);\n    std::size_t\
    \ lo = 0, hi = std::min(m, limit);\n    for (std::size_t j = 0; j <= hi; ++j)\
    \ prev[j] = j;\n    for (std::size_t i = 1; i <= n; ++i) {\n        const auto\
    \ nl = i - std::min(i, limit);\n        const auto nr = i >= m ? m : i + std::min(limit,\
    \ m - i);\n        auto old = [&](std::size_t j) { return j < lo || hi < j ? bad\
    \ : prev[j - lo]; };\n        for (std::size_t j = nl; j <= nr; ++j) {\n     \
    \       if (!j) row[0] = i;\n            else row[j - nl] = std::min({\n     \
    \           plus(old(j), true),\n                plus(j == nl ? bad : row[j -\
    \ nl - 1], true),\n                plus(old(j - 1), !(a[i - 1] == b[j - 1]))\n\
    \            });\n        }\n        prev.swap(row);\n        lo = nl;\n     \
    \   hi = nr;\n    }\n    const auto ans = prev[m - lo];\n    if (ans > limit)\
    \ return std::nullopt;\n    return ans;\n}\n\nenum class EditOp { Match, Replace,\
    \ Erase, Insert };\nstruct EditAlignment {\n    std::size_t distance;\n    std::vector<EditOp>\
    \ operations;\n};\n\ntemplate<class A, class B>\nEditAlignment edit_alignment(const\
    \ A& a, const B& b) {\n    const std::size_t n = a.size(), m = b.size();\n   \
    \ std::vector<std::vector<std::size_t>> dp(n + 1, std::vector<std::size_t>(m +\
    \ 1));\n    std::iota(dp[0].begin(), dp[0].end(), std::size_t{0});\n    for (std::size_t\
    \ i = 1; i <= n; ++i) {\n        dp[i][0] = i;\n        for (std::size_t j = 1;\
    \ j <= m; ++j) {\n            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j -\
    \ 1] + 1,\n                                 dp[i - 1][j - 1] + !(a[i - 1] == b[j\
    \ - 1])});\n        }\n    }\n    EditAlignment out{dp[n][m], {}};\n    for (auto\
    \ i = n, j = m; i || j;) {\n        if (i && j) {\n            const bool match\
    \ = a[i - 1] == b[j - 1];\n            if (dp[i][j] == dp[i - 1][j - 1] + !match)\
    \ {\n                out.operations.push_back(match ? EditOp::Match : EditOp::Replace);\n\
    \                --i;\n                --j;\n                continue;\n     \
    \       }\n        }\n        if (i && dp[i][j] == dp[i - 1][j] + 1) {\n     \
    \       out.operations.push_back(EditOp::Erase);\n            --i;\n        }\
    \ else {\n            out.operations.push_back(EditOp::Insert);\n            --j;\n\
    \        }\n    }\n    std::reverse(out.operations.begin(), out.operations.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/LyndonFactorization.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html\n\
    #line 6 \"daily/string/LyndonFactorization.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class Seq, class Less = std::less<>>\nstd::vector<std::size_t> lyndon_factor_boundaries(const\
    \ Seq& s, Less less = {}) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ cuts{0};\n    for (std::size_t i = 0; i < n;) {\n        auto j = i + 1, k =\
    \ i;\n        while (j < n && !less(s[j], s[k])) {\n            k = less(s[k],\
    \ s[j]) ? i : k + 1;\n            ++j;\n        }\n        const auto len = j\
    \ - k;\n        while (i <= k) {\n            i += len;\n            cuts.push_back(i);\n\
    \        }\n    }\n    return cuts;\n}\n\nstruct CyclicRotation {\n    std::size_t\
    \ start = 0;\n    std::size_t period = 0;\n};\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nCyclicRotation minimal_cyclic_rotation(const Seq& s, Less less\
    \ = {}) {\n    const std::size_t n = s.size();\n    const auto at = [&](std::size_t\
    \ i) -> decltype(auto) { return s[i < n ? i : i - n]; };\n    CyclicRotation out;\n\
    \    // Duval's algorithm on the virtual concatenation S + S.\n    for (std::size_t\
    \ i = 0; i < n;) {\n        out.start = i;\n        auto j = i + 1, k = i;\n \
    \       while (j < n + n && !less(at(j), at(k))) {\n            k = less(at(k),\
    \ at(j)) ? i : k + 1;\n            ++j;\n        }\n        out.period = j - k;\n\
    \        while (i <= k) i += out.period;\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/PrefixTrie.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixTrie.hpp.html\n\
    #line 5 \"daily/string/PrefixTrie.hpp\"\n#include <map>\n#line 9 \"daily/string/PrefixTrie.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T = char, class Less = std::less<T>>\n\
    class PrefixTrie {\n    using Size = std::size_t;\n    struct Node {\n       \
    \ std::map<T, Size, Less> child;\n        Size total = 0, ends = 0;\n        explicit\
    \ Node(const Less& less) : child(less) {}\n    };\n    Less less_;\n    std::vector<Node>\
    \ nodes_;\n    std::vector<Size> free_;\n\n    Size allocate() {\n        if (free_.empty())\
    \ {\n            nodes_.emplace_back(less_);\n            return nodes_.size()\
    \ - 1;\n        }\n        // Pruned nodes have no children and both counters\
    \ are zero.\n        const auto v = free_.back();\n        free_.pop_back();\n\
    \        return v;\n    }\n\n    template<class Seq>\n    std::optional<Size>\
    \ find(const Seq& word) const {\n        Size v = 0;\n        for (const auto&\
    \ x : word) {\n            const auto it = nodes_[v].child.find(x);\n        \
    \    if (it == nodes_[v].child.end()) return std::nullopt;\n            v = it->second;\n\
    \        }\n        return v;\n    }\n\npublic:\n    explicit PrefixTrie(Less\
    \ less = {}) : less_(std::move(less)) { nodes_.emplace_back(less_); }\n    Size\
    \ size() const { return nodes_[0].total; }\n\n    template<class Seq>\n    void\
    \ insert(const Seq& word) {\n        Size v = 0;\n        ++nodes_[v].total;\n\
    \        for (const auto& x : word) {\n            auto it = nodes_[v].child.find(x);\n\
    \            if (it == nodes_[v].child.end()) {\n                const auto u\
    \ = allocate();\n                nodes_[v].child.emplace(x, u);\n            \
    \    v = u;\n            } else v = it->second;\n            ++nodes_[v].total;\n\
    \        }\n        ++nodes_[v].ends;\n    }\n\n    template<class Seq>\n    bool\
    \ erase(const Seq& word) {\n        std::vector<Size> path{0};\n        for (const\
    \ auto& x : word) {\n            const auto& child = nodes_[path.back()].child;\n\
    \            const auto it = child.find(x);\n            if (it == child.end())\
    \ return false;\n            path.push_back(it->second);\n        }\n        auto&\
    \ ends = nodes_[path.back()].ends;\n        if (!ends) return false;\n       \
    \ --ends;\n        for (auto v : path) --nodes_[v].total;\n        for (Size i\
    \ = path.size() - 1; i && !nodes_[path[i]].total; --i) {\n            nodes_[path[i\
    \ - 1]].child.erase(word[i - 1]);\n            free_.push_back(path[i]);\n   \
    \     }\n        return true;\n    }\n\n    template<class Seq>\n    Size count(const\
    \ Seq& word) const {\n        const auto v = find(word);\n        return v ? nodes_[*v].ends\
    \ : 0;\n    }\n\n    template<class Seq>\n    Size count_prefix(const Seq& prefix)\
    \ const {\n        const auto v = find(prefix);\n        return v ? nodes_[*v].total\
    \ : 0;\n    }\n\n    template<class Seq>\n    std::optional<Size> longest_prefix_length(const\
    \ Seq& text) const {\n        std::optional<Size> ans;\n        if (nodes_[0].ends)\
    \ ans = 0;\n        Size v = 0, len = 0;\n        for (const auto& x : text) {\n\
    \            const auto it = nodes_[v].child.find(x);\n            if (it == nodes_[v].child.end())\
    \ break;\n            v = it->second;\n            ++len;\n            if (nodes_[v].ends)\
    \ ans = len;\n        }\n        return ans;\n    }\n\n    template<class Seq>\n\
    \    Size order_of_key(const Seq& word) const {\n        Size v = 0, ans = 0;\n\
    \        for (const auto& x : word) {\n            ans += nodes_[v].ends;\n  \
    \          const auto& child = nodes_[v].child;\n            const auto stop =\
    \ child.lower_bound(x);\n            for (auto it = child.begin(); it != stop;\
    \ ++it) ans += nodes_[it->second].total;\n            if (stop == child.end()\
    \ || less_(x, stop->first)) return ans;\n            v = stop->second;\n     \
    \   }\n        return ans;\n    }\n\n    std::optional<std::vector<T>> kth(Size\
    \ k) const {\n        if (k >= size()) return std::nullopt;\n        std::vector<T>\
    \ out;\n        Size v = 0;\n        while (k >= nodes_[v].ends) {\n         \
    \   k -= nodes_[v].ends;\n            for (const auto& [x, u] : nodes_[v].child)\
    \ {\n                if (k < nodes_[u].total) {\n                    out.push_back(x);\n\
    \                    v = u;\n                    break;\n                }\n \
    \               k -= nodes_[u].total;\n            }\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/SubsequenceIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceIndex.hpp.html\n\
    #line 4 \"daily/string/SubsequenceIndex.hpp\"\n#include <cassert>\n#line 9 \"\
    daily/string/SubsequenceIndex.hpp\"\n#include <type_traits>\n#line 12 \"daily/string/SubsequenceIndex.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ SubsequenceIndex {\n    using Size = std::size_t;\n    Size n_;\n    std::map<T,\
    \ std::vector<Size>, Less> positions_;\n\npublic:\n    template<class Seq>\n \
    \   explicit SubsequenceIndex(const Seq& text, Less less = {})\n        : n_(text.size()),\
    \ positions_(std::move(less)) {\n        for (Size i = 0; i < n_; ++i) positions_[text[i]].push_back(i);\n\
    \    }\n\n    Size size() const { return n_; }\n\n    std::optional<Size> next(Size\
    \ from, const T& x) const {\n        assert(from <= n_);\n        const auto it\
    \ = positions_.find(x);\n        if (it == positions_.end()) return std::nullopt;\n\
    \        const auto& v = it->second;\n        const auto p = std::lower_bound(v.begin(),\
    \ v.end(), from);\n        if (p == v.end()) return std::nullopt;\n        return\
    \ *p;\n    }\n\n    std::optional<Size> prev(Size before, const T& x) const {\n\
    \        assert(before <= n_);\n        const auto it = positions_.find(x);\n\
    \        if (it == positions_.end()) return std::nullopt;\n        const auto&\
    \ v = it->second;\n        const auto p = std::lower_bound(v.begin(), v.end(),\
    \ before);\n        if (p == v.begin()) return std::nullopt;\n        return *(p\
    \ - 1);\n    }\n\n    template<class Seq>\n    std::optional<std::vector<Size>>\
    \ earliest(const Seq& pattern, Size l, Size r) const {\n        assert(l <= r\
    \ && r <= n_);\n        if (pattern.size() > r - l) return std::nullopt;\n   \
    \     std::vector<Size> out;\n        out.reserve(pattern.size());\n        for\
    \ (const auto& x : pattern) {\n            const auto p = next(l, x);\n      \
    \      if (!p || *p >= r) return std::nullopt;\n            out.push_back(*p);\n\
    \            l = *p + 1;\n        }\n        return out;\n    }\n\n    template<class\
    \ Seq>\n    std::optional<std::vector<Size>> latest(const Seq& pattern, Size l,\
    \ Size r) const {\n        assert(l <= r && r <= n_);\n        if (pattern.size()\
    \ > r - l) return std::nullopt;\n        std::vector<Size> out(pattern.size());\n\
    \        for (Size i = out.size(); i > 0; --i) {\n            const auto p = prev(r,\
    \ pattern[i - 1]);\n            if (!p || *p < l) return std::nullopt;\n     \
    \       out[i - 1] = r = *p;\n        }\n        return out;\n    }\n};\n\ntemplate<class\
    \ Seq, class Less = std::less<std::remove_cvref_t<decltype(std::declval<const\
    \ Seq&>()[0])>>>\nSubsequenceIndex(const Seq&, Less = {}) -> SubsequenceIndex<std::remove_cvref_t<decltype(std::declval<const\
    \ Seq&>()[0])>, Less>;\n\n} // namespace eez::daily\n#line 7 \"tests/daily_string_combinatorial.cpp\"\
    \n#include <array>\n#line 11 \"tests/daily_string_combinatorial.cpp\"\n#include\
    \ <deque>\n#line 16 \"tests/daily_string_combinatorial.cpp\"\n#include <random>\n\
    #include <set>\n#include <string>\n#include <string_view>\n#line 21 \"tests/daily_string_combinatorial.cpp\"\
    \n\nusing namespace eez::daily;\nusing namespace std::literals;\n\nvoid words(std::vector<std::string>&\
    \ out, std::size_t max, std::string_view alphabet, std::string s = {}) {\n   \
    \ out.push_back(s);\n    if (s.size() == max) return;\n    for (auto c : alphabet)\
    \ words(out, max, alphabet, s + c);\n}\n\nvoid check_lyndon() {\n    std::vector<std::string>\
    \ all;\n    words(all, 8, \"abc\"sv);\n    for (const auto& s : all) {\n     \
    \   auto check = [&](auto less) {\n            const auto n = s.size();\n    \
    \        auto lt = [&](std::string_view a, std::string_view b) {\n           \
    \     return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(),\
    \ less);\n            };\n            const auto cuts = lyndon_factor_boundaries(s,\
    \ less);\n            assert(cuts.front() == 0 && cuts.back() == n);\n       \
    \     std::string_view prev;\n            for (std::size_t i = 1; i < cuts.size();\
    \ ++i) {\n                assert(cuts[i - 1] < cuts[i]);\n                const\
    \ auto w = std::string_view(s).substr(cuts[i - 1], cuts[i] - cuts[i - 1]);\n \
    \               for (std::size_t p = 1; p < w.size(); ++p) assert(lt(w, w.substr(p)));\n\
    \                if (i > 1) assert(!lt(prev, w));\n                prev = w;\n\
    \            }\n            const auto got = minimal_cyclic_rotation(s, less);\n\
    \            std::size_t best = 0, period = n;\n            const auto doubled\
    \ = s + s;\n            const auto view = std::string_view(doubled);\n       \
    \     for (std::size_t p = 1; p < n; ++p) {\n                if (lt(view.substr(p,\
    \ n), view.substr(best, n))) best = p;\n                if (period == n && view.substr(p,\
    \ n) == view.substr(0, n)) period = p;\n            }\n            assert(got.start\
    \ == best && got.period == period);\n        };\n        check(std::less<char>{});\n\
    \        check(std::greater<char>{});\n    }\n    const std::string same(500000,\
    \ 'x');\n    const auto got = minimal_cyclic_rotation(same);\n    assert(got.start\
    \ == 0 && got.period == 1);\n    assert(lyndon_factor_boundaries(same).size()\
    \ == same.size() + 1);\n}\n\nvoid check_trie() {\n    std::vector<std::string>\
    \ all;\n    words(all, 7, \"abc\"sv);\n    PrefixTrie trie;\n    std::multiset<std::string>\
    \ ref;\n    std::mt19937 rng(66341927);\n    for (int t = 0; t < 18000; ++t) {\n\
    \        const auto& word = all[rng() % all.size()];\n        if (rng() % 3 ==\
    \ 0) { trie.insert(word); ref.insert(word); }\n        else {\n            const\
    \ auto it = ref.find(word);\n            assert(trie.erase(word) == (it != ref.end()));\n\
    \            if (it != ref.end()) ref.erase(it);\n        }\n        const auto&\
    \ p = all[rng() % all.size()];\n        std::size_t count = 0;\n        std::optional<std::size_t>\
    \ longest;\n        for (const auto& x : ref) {\n            count += x.starts_with(p);\n\
    \            if (p.starts_with(x) && (!longest || x.size() > *longest)) longest\
    \ = x.size();\n        }\n        assert(trie.size() == ref.size() && trie.count(p)\
    \ == ref.count(p));\n        assert(trie.count_prefix(p) == count && trie.longest_prefix_length(p)\
    \ == longest);\n        assert(trie.order_of_key(p) == static_cast<std::size_t>(std::distance(ref.begin(),\
    \ ref.lower_bound(p))));\n        assert(!trie.kth(trie.size()));\n        if\
    \ (!ref.empty()) {\n            const auto k = rng() % ref.size();\n         \
    \   const auto got = trie.kth(k);\n            const auto& want = *std::next(ref.begin(),\
    \ k);\n            assert(got && std::string(got->begin(), got->end()) == want);\n\
    \        }\n    }\n    PrefixTrie<int, std::greater<int>> rev;\n    rev.insert(std::vector{1,\
    \ 2});\n    rev.insert(std::vector{1});\n    rev.insert(std::vector{2});\n   \
    \ rev.insert(std::vector<int>{});\n    assert(rev.count_prefix(std::vector{1})\
    \ == 2);\n    assert((rev.kth(0) == std::vector<int>{}));\n    assert((rev.kth(1)\
    \ == std::vector{2}));\n    assert((rev.kth(2) == std::vector{1}));\n    assert((rev.kth(3)\
    \ == std::vector{1, 2}));\n    PrefixTrie large;\n    for (char c : \"ab\"sv)\
    \ {\n        const std::string s(200000, c);\n        large.insert(s);\n     \
    \   assert(large.kth(0)->size() == s.size() && large.erase(s));\n        assert(!large.kth(0)\
    \ && !large.longest_prefix_length(s));\n    }\n}\n\nvoid check_subsequence() {\n\
    \    std::vector<std::string> texts, patterns;\n    words(texts, 7, \"ab\"sv);\n\
    \    words(patterns, 4, \"abc\"sv);\n    for (const auto& s : texts) {\n     \
    \   const SubsequenceIndex index(s);\n        for (std::size_t d = 0; d <= s.size();\
    \ ++d) {\n            for (char c : \"abc\"sv) {\n                const auto p\
    \ = s.find(c, d);\n                const auto q = d ? s.rfind(c, d - 1) : std::string::npos;\n\
    \                assert(index.next(d, c) == (p == std::string::npos ? std::nullopt\
    \ : std::optional{p}));\n                assert(index.prev(d, c) == (q == std::string::npos\
    \ ? std::nullopt : std::optional{q}));\n            }\n        }\n        for\
    \ (std::size_t l = 0; l <= s.size(); ++l) {\n            for (std::size_t r =\
    \ l; r <= s.size(); ++r) {\n                using V = std::vector<std::size_t>;\n\
    \                std::map<std::string, std::pair<V, V>> extrema;\n           \
    \     for (std::size_t mask = 0; mask < (1U << (r - l)); ++mask) {\n         \
    \           V pos;\n                    std::string sub;\n                   \
    \ for (std::size_t i = l; i < r; ++i) if ((mask >> (i - l)) & 1U) {\n        \
    \                pos.push_back(i);\n                        sub += s[i];\n   \
    \                 }\n                    auto [it, inserted] = extrema.try_emplace(sub,\
    \ pos, pos);\n                    if (!inserted) {\n                        it->second.first\
    \ = std::min(it->second.first, pos);\n                        it->second.second\
    \ = std::max(it->second.second, pos);\n                    }\n               \
    \ }\n                for (const auto& p : patterns) {\n                    const\
    \ auto it = extrema.find(p);\n                    const auto a = index.earliest(p,\
    \ l, r), b = index.latest(p, l, r);\n                    if (it == extrema.end())\
    \ assert(!a && !b);\n                    else assert(a == it->second.first &&\
    \ b == it->second.second);\n                }\n            }\n        }\n    }\n\
    \    const SubsequenceIndex i(std::vector{-10, 20, -10, 20}, std::greater<int>{});\n\
    \    assert((i.latest(std::vector{-10, 20}, 1, 4) == std::vector<std::size_t>{2,3}));\n\
    }\n\nvoid check_edit() {\n    std::vector<std::string> all;\n    words(all, 5,\
    \ \"ab\"sv);\n    for (const auto& a : all) {\n        // BFS in the explicit\
    \ graph of short words, one edge per single edit.\n        std::map<std::string,\
    \ std::size_t> d{{a, 0}};\n        std::deque<std::string> q{a};\n        while\
    \ (!q.empty()) {\n            const auto x = q.front();\n            q.pop_front();\n\
    \            const auto push = [&](std::string y) {\n                if (d.emplace(y,\
    \ d.at(x) + 1).second) q.push_back(std::move(y));\n            };\n          \
    \  for (std::size_t i = 0; i < x.size(); ++i) {\n                auto y = x;\n\
    \                y[i] = y[i] == 'a' ? 'b' : 'a';\n                push(std::move(y));\n\
    \                push(x.substr(0, i) + x.substr(i + 1));\n            }\n    \
    \        if (x.size() < 5) {\n                for (std::size_t i = 0; i <= x.size();\
    \ ++i)\n                    for (char c : \"ab\"sv) push(x.substr(0, i) + c +\
    \ x.substr(i));\n            }\n        }\n        for (const auto& b : all) {\n\
    \            const auto expected = d.at(b);\n            assert(edit_distance(a,\
    \ b) == expected);\n            for (std::size_t k = 0; k < 7; ++k) {\n      \
    \          assert(edit_distance_at_most(a, b, k) ==\n                       (expected\
    \ > k ? std::nullopt : std::optional{expected}));\n            }\n           \
    \ const auto actual = edit_alignment(a, b);\n            assert(actual.distance\
    \ == expected);\n            std::size_t i = 0, j = 0, cost = 0;\n           \
    \ for (const auto op : actual.operations) {\n                if (op == EditOp::Match\
    \ || op == EditOp::Replace) {\n                    assert(i < a.size() && j <\
    \ b.size() && (a[i] == b[j]) == (op == EditOp::Match));\n                    cost\
    \ += op == EditOp::Replace;\n                    ++i;\n                    ++j;\n\
    \                } else if (op == EditOp::Erase) {\n                    assert(i\
    \ < a.size());\n                    ++i;\n                    ++cost;\n      \
    \          } else {\n                    assert(j < b.size());\n             \
    \       ++j;\n                    ++cost;\n                }\n            }\n\
    \            assert(i == a.size() && j == b.size() && cost == expected);\n   \
    \     }\n    }\n    const std::string s(200000, 'a');\n    auto b = s;\n    b[100001]\
    \ = 'b';\n    assert(!edit_distance_at_most(s, b, 0));\n    assert(edit_distance_at_most(s,\
    \ b, 1) == 1);\n    assert(edit_distance_at_most(s, b + \"c\", 2) == 2);\n}\n\n\
    void check_perm() {\n    std::mt19937 rng(781237);\n    for (int t = 0; t < 200;\
    \ ++t) {\n        std::vector<int> a(rng() % 9);\n        for (auto& x : a) x\
    \ = static_cast<int>(rng() % 4) - 2;\n        auto check = [&](auto cmp) {\n \
    \           const MultisetPermutation perm(a, cmp);\n            auto s = a;\n\
    \            std::sort(s.begin(), s.end(), cmp);\n            std::uint64_t k\
    \ = 0;\n            do {\n                const auto rank = perm.rank(s);\n  \
    \              assert(rank && rank->value == k && !rank->exceeds && perm.kth(k)\
    \ == s);\n                const auto cap = k / 2;\n                const auto\
    \ small = perm.rank(s, cap);\n                assert(small && small->value ==\
    \ cap && small->exceeds == (k != 0));\n                ++k;\n            } while\
    \ (std::next_permutation(s.begin(), s.end(), cmp));\n            assert(!perm.kth(k));\n\
    \            assert(!perm.count(k).exceeds && perm.count(k).value == k);\n   \
    \         assert(perm.count(k - 1).exceeds && perm.count(k - 1).value == k - 1);\n\
    \            assert(perm.count(0).exceeds && perm.count(0).value == 0);\n    \
    \        auto bad = a;\n            bad.push_back(100);\n            assert(!perm.rank(bad));\n\
    \            if (!a.empty()) { bad.pop_back(); bad[0] = 100; assert(!perm.rank(bad,\
    \ 0)); }\n        };\n        check(std::less<int>{});\n        check(std::greater<int>{});\n\
    \    }\n\n    using Big = __uint128_t;\n    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \    std::array<Big, 35> fac;\n    fac[0] = 1;\n    for (std::size_t i = 1; i\
    \ < fac.size(); ++i) fac[i] = fac[i - 1] * i;\n    for (int t = 0; t < 500; ++t)\
    \ {\n        std::vector<int> s(20 + rng() % 15);\n        for (auto& x : s) x\
    \ = static_cast<int>(rng() % 18);\n        std::array<std::size_t, 18> counts{};\n\
    \        for (int x : s) ++counts[x];\n        auto exact = [&]() {\n        \
    \    Big ans = fac[std::accumulate(counts.begin(), counts.end(), std::size_t{0})];\n\
    \            for (auto v : counts) ans /= fac[v];\n            return ans;\n \
    \       };\n        const MultisetPermutation p(s);\n        const auto total\
    \ = exact();\n        const auto count = p.count();\n        assert(count.exceeds\
    \ == (total > max) && count.value == std::min(total, Big(max)));\n        std::uint64_t\
    \ k = t % 2 == 0 ? max : (static_cast<std::uint64_t>(rng()) << 32) | rng();\n\
    \        const auto answer = p.kth(k);\n        if (Big(k) >= total) { assert(!answer);\
    \ continue; }\n        assert(answer && answer->size() == s.size());\n       \
    \ Big want_rank = 0;\n        for (int x : *answer) {\n            assert(counts[x]);\n\
    \            for (int j = 0; j < x; ++j) if (counts[j]) {\n                --counts[j];\n\
    \                want_rank += exact();\n                ++counts[j];\n       \
    \     }\n            --counts[x];\n        }\n        assert(want_rank == k);\n\
    \        const auto rank = p.rank(*answer);\n        assert(rank && !rank->exceeds\
    \ && rank->value == k);\n    }\n}\n\nint main() {\n    check_lyndon();\n    check_trie();\n\
    \    check_subsequence();\n    check_edit();\n    check_perm();\n}\n"
  code: "#include \"../daily/algorithm/MultisetPermutation.hpp\"\n#include \"../daily/string/EditDistance.hpp\"\
    \n#include \"../daily/string/LyndonFactorization.hpp\"\n#include \"../daily/string/PrefixTrie.hpp\"\
    \n#include \"../daily/string/SubsequenceIndex.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #include <random>\n#include <set>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing namespace std::literals;\n\
    \nvoid words(std::vector<std::string>& out, std::size_t max, std::string_view\
    \ alphabet, std::string s = {}) {\n    out.push_back(s);\n    if (s.size() ==\
    \ max) return;\n    for (auto c : alphabet) words(out, max, alphabet, s + c);\n\
    }\n\nvoid check_lyndon() {\n    std::vector<std::string> all;\n    words(all,\
    \ 8, \"abc\"sv);\n    for (const auto& s : all) {\n        auto check = [&](auto\
    \ less) {\n            const auto n = s.size();\n            auto lt = [&](std::string_view\
    \ a, std::string_view b) {\n                return std::lexicographical_compare(a.begin(),\
    \ a.end(), b.begin(), b.end(), less);\n            };\n            const auto\
    \ cuts = lyndon_factor_boundaries(s, less);\n            assert(cuts.front() ==\
    \ 0 && cuts.back() == n);\n            std::string_view prev;\n            for\
    \ (std::size_t i = 1; i < cuts.size(); ++i) {\n                assert(cuts[i -\
    \ 1] < cuts[i]);\n                const auto w = std::string_view(s).substr(cuts[i\
    \ - 1], cuts[i] - cuts[i - 1]);\n                for (std::size_t p = 1; p < w.size();\
    \ ++p) assert(lt(w, w.substr(p)));\n                if (i > 1) assert(!lt(prev,\
    \ w));\n                prev = w;\n            }\n            const auto got =\
    \ minimal_cyclic_rotation(s, less);\n            std::size_t best = 0, period\
    \ = n;\n            const auto doubled = s + s;\n            const auto view =\
    \ std::string_view(doubled);\n            for (std::size_t p = 1; p < n; ++p)\
    \ {\n                if (lt(view.substr(p, n), view.substr(best, n))) best = p;\n\
    \                if (period == n && view.substr(p, n) == view.substr(0, n)) period\
    \ = p;\n            }\n            assert(got.start == best && got.period == period);\n\
    \        };\n        check(std::less<char>{});\n        check(std::greater<char>{});\n\
    \    }\n    const std::string same(500000, 'x');\n    const auto got = minimal_cyclic_rotation(same);\n\
    \    assert(got.start == 0 && got.period == 1);\n    assert(lyndon_factor_boundaries(same).size()\
    \ == same.size() + 1);\n}\n\nvoid check_trie() {\n    std::vector<std::string>\
    \ all;\n    words(all, 7, \"abc\"sv);\n    PrefixTrie trie;\n    std::multiset<std::string>\
    \ ref;\n    std::mt19937 rng(66341927);\n    for (int t = 0; t < 18000; ++t) {\n\
    \        const auto& word = all[rng() % all.size()];\n        if (rng() % 3 ==\
    \ 0) { trie.insert(word); ref.insert(word); }\n        else {\n            const\
    \ auto it = ref.find(word);\n            assert(trie.erase(word) == (it != ref.end()));\n\
    \            if (it != ref.end()) ref.erase(it);\n        }\n        const auto&\
    \ p = all[rng() % all.size()];\n        std::size_t count = 0;\n        std::optional<std::size_t>\
    \ longest;\n        for (const auto& x : ref) {\n            count += x.starts_with(p);\n\
    \            if (p.starts_with(x) && (!longest || x.size() > *longest)) longest\
    \ = x.size();\n        }\n        assert(trie.size() == ref.size() && trie.count(p)\
    \ == ref.count(p));\n        assert(trie.count_prefix(p) == count && trie.longest_prefix_length(p)\
    \ == longest);\n        assert(trie.order_of_key(p) == static_cast<std::size_t>(std::distance(ref.begin(),\
    \ ref.lower_bound(p))));\n        assert(!trie.kth(trie.size()));\n        if\
    \ (!ref.empty()) {\n            const auto k = rng() % ref.size();\n         \
    \   const auto got = trie.kth(k);\n            const auto& want = *std::next(ref.begin(),\
    \ k);\n            assert(got && std::string(got->begin(), got->end()) == want);\n\
    \        }\n    }\n    PrefixTrie<int, std::greater<int>> rev;\n    rev.insert(std::vector{1,\
    \ 2});\n    rev.insert(std::vector{1});\n    rev.insert(std::vector{2});\n   \
    \ rev.insert(std::vector<int>{});\n    assert(rev.count_prefix(std::vector{1})\
    \ == 2);\n    assert((rev.kth(0) == std::vector<int>{}));\n    assert((rev.kth(1)\
    \ == std::vector{2}));\n    assert((rev.kth(2) == std::vector{1}));\n    assert((rev.kth(3)\
    \ == std::vector{1, 2}));\n    PrefixTrie large;\n    for (char c : \"ab\"sv)\
    \ {\n        const std::string s(200000, c);\n        large.insert(s);\n     \
    \   assert(large.kth(0)->size() == s.size() && large.erase(s));\n        assert(!large.kth(0)\
    \ && !large.longest_prefix_length(s));\n    }\n}\n\nvoid check_subsequence() {\n\
    \    std::vector<std::string> texts, patterns;\n    words(texts, 7, \"ab\"sv);\n\
    \    words(patterns, 4, \"abc\"sv);\n    for (const auto& s : texts) {\n     \
    \   const SubsequenceIndex index(s);\n        for (std::size_t d = 0; d <= s.size();\
    \ ++d) {\n            for (char c : \"abc\"sv) {\n                const auto p\
    \ = s.find(c, d);\n                const auto q = d ? s.rfind(c, d - 1) : std::string::npos;\n\
    \                assert(index.next(d, c) == (p == std::string::npos ? std::nullopt\
    \ : std::optional{p}));\n                assert(index.prev(d, c) == (q == std::string::npos\
    \ ? std::nullopt : std::optional{q}));\n            }\n        }\n        for\
    \ (std::size_t l = 0; l <= s.size(); ++l) {\n            for (std::size_t r =\
    \ l; r <= s.size(); ++r) {\n                using V = std::vector<std::size_t>;\n\
    \                std::map<std::string, std::pair<V, V>> extrema;\n           \
    \     for (std::size_t mask = 0; mask < (1U << (r - l)); ++mask) {\n         \
    \           V pos;\n                    std::string sub;\n                   \
    \ for (std::size_t i = l; i < r; ++i) if ((mask >> (i - l)) & 1U) {\n        \
    \                pos.push_back(i);\n                        sub += s[i];\n   \
    \                 }\n                    auto [it, inserted] = extrema.try_emplace(sub,\
    \ pos, pos);\n                    if (!inserted) {\n                        it->second.first\
    \ = std::min(it->second.first, pos);\n                        it->second.second\
    \ = std::max(it->second.second, pos);\n                    }\n               \
    \ }\n                for (const auto& p : patterns) {\n                    const\
    \ auto it = extrema.find(p);\n                    const auto a = index.earliest(p,\
    \ l, r), b = index.latest(p, l, r);\n                    if (it == extrema.end())\
    \ assert(!a && !b);\n                    else assert(a == it->second.first &&\
    \ b == it->second.second);\n                }\n            }\n        }\n    }\n\
    \    const SubsequenceIndex i(std::vector{-10, 20, -10, 20}, std::greater<int>{});\n\
    \    assert((i.latest(std::vector{-10, 20}, 1, 4) == std::vector<std::size_t>{2,3}));\n\
    }\n\nvoid check_edit() {\n    std::vector<std::string> all;\n    words(all, 5,\
    \ \"ab\"sv);\n    for (const auto& a : all) {\n        // BFS in the explicit\
    \ graph of short words, one edge per single edit.\n        std::map<std::string,\
    \ std::size_t> d{{a, 0}};\n        std::deque<std::string> q{a};\n        while\
    \ (!q.empty()) {\n            const auto x = q.front();\n            q.pop_front();\n\
    \            const auto push = [&](std::string y) {\n                if (d.emplace(y,\
    \ d.at(x) + 1).second) q.push_back(std::move(y));\n            };\n          \
    \  for (std::size_t i = 0; i < x.size(); ++i) {\n                auto y = x;\n\
    \                y[i] = y[i] == 'a' ? 'b' : 'a';\n                push(std::move(y));\n\
    \                push(x.substr(0, i) + x.substr(i + 1));\n            }\n    \
    \        if (x.size() < 5) {\n                for (std::size_t i = 0; i <= x.size();\
    \ ++i)\n                    for (char c : \"ab\"sv) push(x.substr(0, i) + c +\
    \ x.substr(i));\n            }\n        }\n        for (const auto& b : all) {\n\
    \            const auto expected = d.at(b);\n            assert(edit_distance(a,\
    \ b) == expected);\n            for (std::size_t k = 0; k < 7; ++k) {\n      \
    \          assert(edit_distance_at_most(a, b, k) ==\n                       (expected\
    \ > k ? std::nullopt : std::optional{expected}));\n            }\n           \
    \ const auto actual = edit_alignment(a, b);\n            assert(actual.distance\
    \ == expected);\n            std::size_t i = 0, j = 0, cost = 0;\n           \
    \ for (const auto op : actual.operations) {\n                if (op == EditOp::Match\
    \ || op == EditOp::Replace) {\n                    assert(i < a.size() && j <\
    \ b.size() && (a[i] == b[j]) == (op == EditOp::Match));\n                    cost\
    \ += op == EditOp::Replace;\n                    ++i;\n                    ++j;\n\
    \                } else if (op == EditOp::Erase) {\n                    assert(i\
    \ < a.size());\n                    ++i;\n                    ++cost;\n      \
    \          } else {\n                    assert(j < b.size());\n             \
    \       ++j;\n                    ++cost;\n                }\n            }\n\
    \            assert(i == a.size() && j == b.size() && cost == expected);\n   \
    \     }\n    }\n    const std::string s(200000, 'a');\n    auto b = s;\n    b[100001]\
    \ = 'b';\n    assert(!edit_distance_at_most(s, b, 0));\n    assert(edit_distance_at_most(s,\
    \ b, 1) == 1);\n    assert(edit_distance_at_most(s, b + \"c\", 2) == 2);\n}\n\n\
    void check_perm() {\n    std::mt19937 rng(781237);\n    for (int t = 0; t < 200;\
    \ ++t) {\n        std::vector<int> a(rng() % 9);\n        for (auto& x : a) x\
    \ = static_cast<int>(rng() % 4) - 2;\n        auto check = [&](auto cmp) {\n \
    \           const MultisetPermutation perm(a, cmp);\n            auto s = a;\n\
    \            std::sort(s.begin(), s.end(), cmp);\n            std::uint64_t k\
    \ = 0;\n            do {\n                const auto rank = perm.rank(s);\n  \
    \              assert(rank && rank->value == k && !rank->exceeds && perm.kth(k)\
    \ == s);\n                const auto cap = k / 2;\n                const auto\
    \ small = perm.rank(s, cap);\n                assert(small && small->value ==\
    \ cap && small->exceeds == (k != 0));\n                ++k;\n            } while\
    \ (std::next_permutation(s.begin(), s.end(), cmp));\n            assert(!perm.kth(k));\n\
    \            assert(!perm.count(k).exceeds && perm.count(k).value == k);\n   \
    \         assert(perm.count(k - 1).exceeds && perm.count(k - 1).value == k - 1);\n\
    \            assert(perm.count(0).exceeds && perm.count(0).value == 0);\n    \
    \        auto bad = a;\n            bad.push_back(100);\n            assert(!perm.rank(bad));\n\
    \            if (!a.empty()) { bad.pop_back(); bad[0] = 100; assert(!perm.rank(bad,\
    \ 0)); }\n        };\n        check(std::less<int>{});\n        check(std::greater<int>{});\n\
    \    }\n\n    using Big = __uint128_t;\n    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \    std::array<Big, 35> fac;\n    fac[0] = 1;\n    for (std::size_t i = 1; i\
    \ < fac.size(); ++i) fac[i] = fac[i - 1] * i;\n    for (int t = 0; t < 500; ++t)\
    \ {\n        std::vector<int> s(20 + rng() % 15);\n        for (auto& x : s) x\
    \ = static_cast<int>(rng() % 18);\n        std::array<std::size_t, 18> counts{};\n\
    \        for (int x : s) ++counts[x];\n        auto exact = [&]() {\n        \
    \    Big ans = fac[std::accumulate(counts.begin(), counts.end(), std::size_t{0})];\n\
    \            for (auto v : counts) ans /= fac[v];\n            return ans;\n \
    \       };\n        const MultisetPermutation p(s);\n        const auto total\
    \ = exact();\n        const auto count = p.count();\n        assert(count.exceeds\
    \ == (total > max) && count.value == std::min(total, Big(max)));\n        std::uint64_t\
    \ k = t % 2 == 0 ? max : (static_cast<std::uint64_t>(rng()) << 32) | rng();\n\
    \        const auto answer = p.kth(k);\n        if (Big(k) >= total) { assert(!answer);\
    \ continue; }\n        assert(answer && answer->size() == s.size());\n       \
    \ Big want_rank = 0;\n        for (int x : *answer) {\n            assert(counts[x]);\n\
    \            for (int j = 0; j < x; ++j) if (counts[j]) {\n                --counts[j];\n\
    \                want_rank += exact();\n                ++counts[j];\n       \
    \     }\n            --counts[x];\n        }\n        assert(want_rank == k);\n\
    \        const auto rank = p.rank(*answer);\n        assert(rank && !rank->exceeds\
    \ && rank->value == k);\n    }\n}\n\nint main() {\n    check_lyndon();\n    check_trie();\n\
    \    check_subsequence();\n    check_edit();\n    check_perm();\n}\n"
  dependsOn:
  - daily/algorithm/MultisetPermutation.hpp
  - daily/string/EditDistance.hpp
  - daily/string/LyndonFactorization.hpp
  - daily/string/PrefixTrie.hpp
  - daily/string/SubsequenceIndex.hpp
  isVerificationFile: false
  path: tests/daily_string_combinatorial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_string_combinatorial.cpp
layout: document
redirect_from:
- /library/tests/daily_string_combinatorial.cpp
- /library/tests/daily_string_combinatorial.cpp.html
title: tests/daily_string_combinatorial.cpp
---
