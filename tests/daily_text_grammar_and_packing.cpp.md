---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/GappedPattern.hpp
    title: "\u6587\u5B57\u30D6\u30ED\u30C3\u30AF\u3092\u6307\u5B9A\u7BC4\u56F2\u306E\
      \u9593\u9694\u3067\u3064\u306A\u3050\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/GrammarPatternOccurrences.hpp
    title: "\u9023\u7D50\u6587\u6CD5\u3067\u5727\u7E2E\u3055\u308C\u305F\u5217\u306E\
      \u30D1\u30BF\u30FC\u30F3\u51FA\u73FE\u6570"
  - icon: ':warning:'
    path: daily/string/PeriodicWordComparison.hpp
    title: "\u53CD\u5FA9\u3067\u8868\u3057\u305F2\u5217\u306E\u53B3\u5BC6\u306A\u8F9E\
      \u66F8\u9806\u6BD4\u8F03"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/WeightedPatternPacking.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u8F9E\u66F8\u30D1\u30BF\u30FC\u30F3\u306E\
      \u6700\u5927\u91CD\u307F\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/GappedPattern.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GappedPattern.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/string/GappedPattern.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/string/GappedPattern.hpp\"\n#include <optional>\n\
    #include <span>\n#line 13 \"daily/string/GappedPattern.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>\n\
    class GappedPattern {\npublic:\n    struct Gap { std::size_t min, max; };\n  \
    \  using Interval = std::pair<std::size_t, std::size_t>;\n    struct Result {\n\
    \        std::vector<std::size_t> ends;\n        std::optional<std::vector<Interval>>\
    \ earliest_ending;\n    };\nprivate:\n    static std::span<const std::string_view>\
    \ checked(std::span<const std::string_view> blocks,\n                        \
    \                              std::span<const Gap> gaps) {\n        if (blocks.empty()\
    \ || gaps.size() != blocks.size() - 1)\n            throw std::invalid_argument(\"\
    gapped pattern length\");\n        for (auto b : blocks) if (b.empty()) throw\
    \ std::invalid_argument(\"empty literal block\");\n        for (const auto& g\
    \ : gaps) if (g.min > g.max) throw std::invalid_argument(\"inverted gap\");\n\
    \        return blocks;\n    }\n    AhoCorasick<Sigma, Alphabet> aho_;\n    std::vector<Gap>\
    \ gaps_;\n    std::size_t k_;\npublic:\n    GappedPattern(std::span<const std::string_view>\
    \ blocks, std::span<const Gap> gaps, Alphabet alphabet = {})\n        : aho_(checked(blocks,\
    \ gaps), std::move(alphabet)), gaps_(gaps.begin(), gaps.end()), k_(blocks.size())\
    \ {}\n    Result analyze(std::string_view text) const {\n        using I = std::size_t;\n\
    \        constexpr auto none = std::numeric_limits<I>::max();\n        std::vector<std::vector<Interval>>\
    \ hits(k_);\n        aho_.for_each_match(text, [&](I id, I l, I r) { hits[id].emplace_back(l,\
    \ r); });\n        std::vector<std::vector<I>> parents(k_);\n        for (I i\
    \ = 1; i < k_; ++i) {\n            const auto [lo, hi] = gaps_[i - 1];\n     \
    \       const auto& prev = hits[i - 1];\n            I j = 0;\n            auto&\
    \ reach = parents[i];\n            reach.resize(hits[i].size(), none);\n     \
    \       for (I x = 0; x < hits[i].size(); ++x) {\n                const auto l\
    \ = hits[i][x].first;\n                if (l < lo) continue;\n               \
    \ const I from = l < hi ? 0 : l - hi, to = l - lo;\n                while (j <\
    \ prev.size() && (prev[j].second < from || (i > 1 && parents[i - 1][j] == none)))\
    \ ++j;\n                if (j < prev.size() && prev[j].second <= to) reach[x]\
    \ = j;\n            }\n        }\n        Result result;\n        for (I x = 0;\
    \ x < hits.back().size(); ++x) {\n            if (k_ > 1 && parents.back()[x]\
    \ == none) continue;\n            result.ends.push_back(hits.back()[x].second);\n\
    \            if (result.earliest_ending) continue;\n            auto& lists =\
    \ result.earliest_ending.emplace(k_);\n            I at = x;\n            for\
    \ (I j = k_; j > 0; --j) {\n                lists[j - 1] = hits[j - 1][at];\n\
    \                if (j > 1) at = parents[j - 1][at];\n            }\n        }\n\
    \        return result;\n    }\n};\n\nstruct GappedByteAlphabet {\n    unsigned\
    \ char operator()(char c) const { return static_cast<unsigned char>(c); }\n};\n\
    using ByteGappedPattern = GappedPattern<256, GappedByteAlphabet>;\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/GrammarPatternOccurrences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/GrammarPatternOccurrences.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 7 \"daily/string/GrammarPatternOccurrences.hpp\"\n#include <cstdint>\n#line\
    \ 12 \"daily/string/GrammarPatternOccurrences.hpp\"\n\nnamespace eez::daily {\n\
    \nclass GrammarPatternOccurrences {\npublic:\n    using NodeId = std::size_t;\n\
    \    struct Count {\n        std::uint64_t value = 0;\n        bool overflow =\
    \ false;\n        friend bool operator==(Count, Count) = default;\n    };\n  \
    \  struct StateResult { std::size_t state; Count matches; };\nprivate:\n    struct\
    \ Edge { std::size_t next; bool emits; };\n    using Effect = std::vector<StateResult>;\n\
    \    std::vector<std::array<Edge, 256>> step_;\n    std::vector<Effect> nodes_;\n\
    \    bool empty_pattern_;\n    static Count add(Count a, Count b) {\n        constexpr\
    \ auto max = std::numeric_limits<std::uint64_t>::max();\n        if (a.overflow\
    \ || b.overflow || b.value > max - a.value) return {max, true};\n        return\
    \ {a.value + b.value, false};\n    }\n    Effect identity() const {\n        Effect\
    \ out(step_.size());\n        for (std::size_t i = 0; i < out.size(); ++i) out[i]\
    \ = {i, {}};\n        return out;\n    }\n    static Effect compose(const Effect&\
    \ a, const Effect& b) {\n        Effect out(a.size());\n        for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n            const auto x = a[i], y = b[x.state];\n\
    \            out[i] = {y.state, add(x.matches, y.matches)};\n        }\n     \
    \   return out;\n    }\n    NodeId add_node(Effect effect) {\n        nodes_.push_back(std::move(effect));\n\
    \        return nodes_.size() - 1;\n    }\npublic:\n    explicit GrammarPatternOccurrences(std::string_view\
    \ p)\n        : step_(std::max<std::size_t>(p.size(), 1)), empty_pattern_(p.empty())\
    \ {\n        if (p.empty()) {\n            step_[0].fill({0, true});\n       \
    \     return;\n        }\n        const auto pi = prefix_function(p);\n      \
    \  for (std::size_t k = 0; k < p.size(); ++k)\n            for (unsigned c = 0;\
    \ c < 256; ++c) {\n                if (static_cast<unsigned char>(p[k]) == c)\n\
    \                    step_[k][c] = k + 1 == p.size() ? Edge{pi.back(), true} :\
    \ Edge{k + 1, false};\n                else step_[k][c] = k ? step_[pi[k - 1]][c]\
    \ : Edge{0, false};\n            }\n    }\n    std::size_t states() const { return\
    \ step_.size(); }\n    NodeId literal(std::string_view s) {\n        auto out\
    \ = identity();\n        for (auto& x : out) for (unsigned char c : s) {\n   \
    \         const auto edge = step_[x.state][c];\n            x.state = edge.next;\n\
    \            if (edge.emits) x.matches = add(x.matches, {1, false});\n       \
    \ }\n        return add_node(std::move(out));\n    }\n    NodeId concat(NodeId\
    \ left, NodeId right) {\n        return add_node(compose(nodes_.at(left), nodes_.at(right)));\n\
    \    }\n    NodeId repeat(NodeId node, std::uint64_t copies) {\n        auto x\
    \ = nodes_.at(node);\n        auto out = identity();\n        for (; copies; copies\
    \ >>= 1) {\n            if (copies & 1) out = compose(out, x);\n            if\
    \ (copies > 1) x = compose(x, x);\n        }\n        return add_node(std::move(out));\n\
    \    }\n    StateResult apply(NodeId node, std::size_t state) const {\n      \
    \  return nodes_.at(node).at(state);\n    }\n    Count occurrences(NodeId node)\
    \ const {\n        return add(apply(node, 0).matches, {empty_pattern_ ? std::uint64_t{1}\
    \ : std::uint64_t{0}, false});\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/string/PeriodicWordComparison.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PeriodicWordComparison.hpp.html\n\
    #line 10 \"daily/string/PeriodicWordComparison.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct PeriodicWordComparison { std::uint64_t lcp; int order; };\n\n// Compare\
    \ a repeated copies_a times with b repeated copies_b times, without expansion.\n\
    inline PeriodicWordComparison compare_periodic_words(std::string_view a, std::uint64_t\
    \ copies_a,\n                                                       std::string_view\
    \ b, std::uint64_t copies_b) {\n    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \    const auto length = [&](std::size_t n, std::uint64_t k) -> std::uint64_t\
    \ {\n        if (k && n > max / k) throw std::length_error(\"periodic word length\
    \ exceeds uint64_t\");\n        return std::uint64_t(n) * k;\n    };\n    const\
    \ auto n = length(a.size(), copies_a), m = length(b.size(), copies_b);\n    const\
    \ auto smaller = std::min(n, m);\n    if (!smaller || a == b) return {smaller,\
    \ (n > m) - (n < m)};\n    const auto p = std::uint64_t(a.size()), q = std::uint64_t(b.size());\n\
    \    const auto effective = p - std::gcd(p, q);\n    // Fine-Wilf: at this many\
    \ equal symbols the two infinite periodic words coincide.\n    const auto limit\
    \ = effective > max - q ? smaller : std::min(smaller, effective + q);\n    std::size_t\
    \ i = 0, j = 0;\n    for (std::uint64_t k = 0; k < limit; ++k) {\n        const\
    \ auto x = static_cast<unsigned char>(a[i]), y = static_cast<unsigned char>(b[j]);\n\
    \        if (x != y) return {k, x < y ? -1 : 1};\n        if (++i == a.size())\
    \ i = 0;\n        if (++j == b.size()) j = 0;\n    }\n    return {smaller, (n\
    \ > m) - (n < m)};\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/WeightedPatternPacking.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/WeightedPatternPacking.hpp.html\n\
    #line 13 \"daily/string/WeightedPatternPacking.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<std::size_t Sigma = 26, class Alphabet = LowercaseAlphabet>\nclass\
    \ WeightedPatternPacking {\npublic:\n    struct Match { std::size_t word, begin,\
    \ end; };\n    struct Result { std::uint64_t weight; std::vector<Match> matches;\
    \ };\nprivate:\n    static std::span<const std::string_view> checked(std::span<const\
    \ std::string_view> words,\n                                                 \
    \     std::span<const std::uint64_t> weights) {\n        if (words.size() != weights.size())\
    \ throw std::invalid_argument(\"pattern packing weight count\");\n        for\
    \ (auto w : words) if (w.empty()) throw std::invalid_argument(\"empty packing\
    \ pattern\");\n        return words;\n    }\n    AhoCorasick<Sigma, Alphabet>\
    \ aho_;\n    std::vector<std::uint64_t> weights_;\npublic:\n    WeightedPatternPacking(std::span<const\
    \ std::string_view> words, std::span<const std::uint64_t> weights,\n         \
    \                  Alphabet alphabet = {})\n        : aho_(checked(words, weights),\
    \ std::move(alphabet)), weights_(weights.begin(), weights.end()) {}\n\n    Result\
    \ maximize(std::string_view text, std::size_t gap = 0) const {\n        using\
    \ I = std::size_t;\n        if (text.size() == std::numeric_limits<I>::max())\
    \ throw std::length_error(\"packing text too large\");\n        const auto n =\
    \ text.size();\n        std::vector<std::uint64_t> best(n + 1);\n        std::vector<Match>\
    \ take(n + 1);\n        I reached = 0;\n        const auto advance = [&](I r)\
    \ {\n            while (reached < r) {\n                best[reached + 1] = best[reached];\n\
    \                ++reached;\n            }\n        };\n        aho_.for_each_match(text,\
    \ [&](I id, I l, I r) {\n            advance(r);\n            const auto v = best[l\
    \ < gap ? 0 : l - gap], w = weights_[id];\n            if (w > std::numeric_limits<std::uint64_t>::max()\
    \ - v)\n                throw std::overflow_error(\"packing optimum exceeds uint64_t\"\
    );\n            if (v + w > best[r]) {\n                best[r] = v + w;\n   \
    \             take[r] = {id, l, r};\n            }\n        });\n        advance(n);\n\
    \        Result out{best[n], {}};\n        for (I r = n; r;) {\n            const\
    \ auto pick = take[r];\n            if (!pick.end) { --r; continue; }\n      \
    \      out.matches.push_back(pick);\n            r = pick.begin < gap ? 0 : pick.begin\
    \ - gap;\n        }\n        std::reverse(out.matches.begin(), out.matches.end());\n\
    \        return out;\n    }\n};\n\nstruct PackingByteAlphabet {\n    unsigned\
    \ char operator()(char c) const { return static_cast<unsigned char>(c); }\n};\n\
    using ByteWeightedPatternPacking = WeightedPatternPacking<256, PackingByteAlphabet>;\n\
    \n} // namespace eez::daily\n#line 6 \"tests/daily_text_grammar_and_packing.cpp\"\
    \n#include <cassert>\n#line 11 \"tests/daily_text_grammar_and_packing.cpp\"\n\
    #include <random>\n#include <set>\n#include <string>\n#line 17 \"tests/daily_text_grammar_and_packing.cpp\"\
    \nusing namespace eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned\
    \ n, unsigned d, unsigned offset = 0) {\n    std::string s(n, '\\0');\n    for\
    \ (auto& c : s) c = char(offset + g() % d);\n    return s;\n}\nstatic std::size_t\
    \ count(std::string_view text, std::string_view p) {\n    std::size_t n = 0;\n\
    \    for (std::size_t i = 0; i + p.size() <= text.size(); ++i) n += text.substr(i).starts_with(p);\n\
    \    return n;\n}\nstatic std::size_t state(std::string_view text, std::string_view\
    \ p) {\n    for (std::size_t k = p.size(); k > 0; --k) if (text.ends_with(p.substr(0,\
    \ k - 1))) return k - 1;\n    return 0;\n}\nstatic std::set<std::size_t> all_ends(std::string_view\
    \ text, std::span<const std::string_view> blocks,\n                          \
    \           std::span<const ByteGappedPattern::Gap> gaps) {\n    std::set<std::size_t>\
    \ ends;\n    const auto dfs = [&](auto&& self, std::size_t id, std::size_t last)\
    \ -> void {\n        if (id == blocks.size()) { ends.insert(last); return; }\n\
    \        for (std::size_t i = last; i + blocks[id].size() <= text.size(); ++i)\
    \ {\n            if (id && (i - last < gaps[id - 1].min || i - last > gaps[id\
    \ - 1].max)) continue;\n            if (text.substr(i).starts_with(blocks[id]))\
    \ self(self, id + 1, i + blocks[id].size());\n        }\n    };\n    dfs(dfs,\
    \ 0, 0);\n    return ends;\n}\nstatic std::uint64_t packing_oracle(std::string_view\
    \ text, std::span<const std::string_view> words,\n                           \
    \          std::span<const std::uint64_t> weights, std::size_t gap) {\n    std::vector<std::uint64_t>\
    \ best(text.size() + 1);\n    for (std::size_t i = text.size(); i-- > 0;) {\n\
    \        best[i] = best[i + 1];\n        for (std::size_t j = 0; j < words.size();\
    \ ++j) if (text.substr(i).starts_with(words[j])) {\n            const auto r =\
    \ i + words[j].size();\n            const auto k = r + std::min(text.size() -\
    \ r, gap);\n            best[i] = std::max(best[i], weights[j] + best[k]);\n \
    \       }\n    }\n    return best[0];\n}\n\nint main() {\n    std::mt19937 g(713679);\n\
    \    for (int t = 0; t < 2600; ++t) {\n        const unsigned base = t % 2 ? 250\
    \ : 0;\n        const auto p = word(g, g() % 8, 4, base);\n        GrammarPatternOccurrences\
    \ compressed(p);\n        std::vector<std::pair<GrammarPatternOccurrences::NodeId,\
    \ std::string>> nodes;\n        for (int i = 0; i < 55; ++i) {\n            const\
    \ auto literal = [&] {\n                const auto s = word(g, g() % 14, 4, base);\n\
    \                nodes.emplace_back(compressed.literal(s), s);\n            };\n\
    \            if (nodes.empty() || g() % 4 == 0) literal();\n            else if\
    \ (g() % 2 == 0) {\n                const auto& [a, s] = nodes[g() % nodes.size()];\n\
    \                const auto& [b, q] = nodes[g() % nodes.size()];\n           \
    \     if (s.size() + q.size() <= 510) {\n                    const auto joined\
    \ = s + q;\n                    nodes.emplace_back(compressed.concat(a, b), joined);\n\
    \                } else literal();\n            } else {\n                const\
    \ auto& [a, s] = nodes[g() % nodes.size()];\n                const unsigned times\
    \ = g() % 8;\n                if (s.size() * times <= 510) {\n               \
    \     std::string u;\n                    for (unsigned k = 0; k < times; ++k)\
    \ u += s;\n                    nodes.emplace_back(compressed.repeat(a, times),\
    \ std::move(u));\n                } else literal();\n            }\n         \
    \   const auto& [id, expanded] = nodes.back();\n            assert(compressed.occurrences(id)\
    \ == (GrammarPatternOccurrences::Count{count(expanded, p), false}));\n       \
    \     const auto k = g() % compressed.states();\n            const auto pref =\
    \ p.substr(0, k);\n            const auto act = compressed.apply(id, k);\n   \
    \         assert(act.matches == (GrammarPatternOccurrences::Count{count(pref +\
    \ expanded, p) - (p.empty() ? 1 : 0), false}));\n            assert(act.state\
    \ == state(pref + expanded, p));\n        }\n    }\n    {\n        constexpr auto\
    \ max = std::numeric_limits<std::uint64_t>::max();\n        for (std::string_view\
    \ p : {\"aa\", \"\", \"b\"}) {\n            GrammarPatternOccurrences index(p);\n\
    \            const auto x = index.literal(\"a\"), huge = index.repeat(x, max);\n\
    \            const auto r = index.occurrences(huge);\n            if (p == \"\
    aa\") assert(r == (GrammarPatternOccurrences::Count{max - 1, false}));\n     \
    \       if (p == \"\") {\n                assert(r == (GrammarPatternOccurrences::Count{max,\
    \ true}));\n                assert(index.apply(huge, 0).matches == (GrammarPatternOccurrences::Count{max,\
    \ false}));\n            }\n            if (p == \"b\") assert(r == (GrammarPatternOccurrences::Count{0,\
    \ false}));\n        }\n        GrammarPatternOccurrences yes(\"a\");\n      \
    \  const auto x = yes.literal(\"a\"), y = yes.repeat(x, max);\n        assert(yes.occurrences(y)\
    \ == (GrammarPatternOccurrences::Count{max, false}));\n        assert(yes.occurrences(yes.concat(y,\
    \ x)).overflow);\n    }\n    for (int t = 0; t < 9300; ++t) {\n        const unsigned\
    \ base = t % 2 ? 250 : 0;\n        const auto s = word(g, g() % 26, 1 + g() %\
    \ 4, base);\n        std::vector<std::string> words(1 + g() % 7);\n        std::vector<std::string_view>\
    \ view;\n        for (auto& w : words) { w = word(g, 1 + g() % 5, 4, base); view.push_back(w);\
    \ }\n        std::vector<ByteGappedPattern::Gap> gaps(view.size() - 1);\n    \
    \    for (auto& gap : gaps) {\n            gap.min = g() % 5;\n            gap.max\
    \ = gap.min + g() % 6;\n            if (g() % 7 == 0) gap.max = std::numeric_limits<std::size_t>::max();\n\
    \        }\n        const ByteGappedPattern pattern(view, gaps);\n        const\
    \ auto result = pattern.analyze(s);\n        const auto expected = all_ends(s,\
    \ view, gaps);\n        assert(std::equal(result.ends.begin(), result.ends.end(),\
    \ expected.begin(), expected.end()));\n        assert(result.earliest_ending.has_value()\
    \ == !expected.empty());\n        if (result.earliest_ending) {\n            const\
    \ auto& v = *result.earliest_ending;\n            assert(v.size() == view.size()\
    \ && v.back().second == *expected.begin());\n            for (std::size_t i =\
    \ 0; i < v.size(); ++i) {\n                const auto [l, r] = v[i];\n       \
    \         assert(r <= s.size() && l <= r && s.substr(l, r - l) == view[i]);\n\
    \                if (i) assert(l >= v[i - 1].second && l - v[i - 1].second >=\
    \ gaps[i - 1].min &&\n                              l - v[i - 1].second <= gaps[i\
    \ - 1].max);\n            }\n        }\n        std::vector<std::uint64_t> weights(view.size());\n\
    \        for (auto& v : weights) v = g() % 51;\n        const auto gap = t % 11\
    \ ? g() % 8 : std::numeric_limits<std::size_t>::max();\n        const auto packed\
    \ = ByteWeightedPatternPacking(view, weights).maximize(s, gap);\n        assert(packed.weight\
    \ == packing_oracle(s, view, weights, gap));\n        std::uint64_t total = 0;\n\
    \        std::size_t last = 0;\n        for (std::size_t j = 0; j < packed.matches.size();\
    \ ++j) {\n            const auto [id, l, r] = packed.matches[j];\n           \
    \ assert(r <= s.size() && l <= r && s.substr(l, r - l) == view[id]);\n       \
    \     assert(!j || (l >= last && l - last >= gap));\n            last = r;\n \
    \           total += weights[id];\n        }\n        assert(total == packed.weight);\n\
    \    }\n    {\n        const std::string_view words[]{\"a\"};\n        const std::uint64_t\
    \ costs[]{std::numeric_limits<std::uint64_t>::max()};\n        const WeightedPatternPacking\
    \ pack(words, costs);\n        assert(pack.maximize(\"aa\", 1).weight == costs[0]);\n\
    \        bool bad = false;\n        try { (void)pack.maximize(\"aa\"); }\n   \
    \     catch (const std::overflow_error&) { bad = true; }\n        assert(bad);\n\
    \        const std::string s(200000, 'a');\n        const std::string_view target[]{\"\
    aaa\", \"aa\", \"aaa\"};\n        const GappedPattern<>::Gap gaps[] = {{1, 3},\
    \ {0, 2}};\n        const auto r = GappedPattern(target, gaps).analyze(s);\n \
    \       assert(r.ends.front() == 9 && r.ends.back() == s.size() && r.ends.size()\
    \ == s.size() - 8);\n    }\n    for (int t = 0; t < 16000; ++t) {\n        const\
    \ auto a = word(g, g() % 15, 1 + g() % 4, t % 2 ? 250 : 0);\n        const auto\
    \ b = word(g, g() % 20, 1 + g() % 5, t % 2 ? 250 : 0);\n        const auto i =\
    \ g() % 15, j = g() % 15;\n        std::string x, y;\n        for (std::size_t\
    \ k = 0; k < i; ++k) x += a;\n        for (std::size_t k = 0; k < j; ++k) y +=\
    \ b;\n        const auto same = std::mismatch(x.begin(), x.end(), y.begin(), y.end());\n\
    \        const auto got = compare_periodic_words(a, i, b, j);\n        assert(got.lcp\
    \ == std::size_t(same.first - x.begin()) && got.order == (x > y) - (x < y));\n\
    \    }\n    {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        const auto c = compare_periodic_words(\"ab\", max / 2, \"abab\", max\
    \ / 4);\n        assert(c.lcp == (max / 4) * 4 && c.order == 1);\n        const\
    \ auto z = compare_periodic_words(\"a\", max, \"aa\", max / 2);\n        assert(z.lcp\
    \ == max - 1 && z.order == 1);\n        bool bad = false;\n        try { (void)compare_periodic_words(\"\
    ab\", max, \"\", 0); }\n        catch (const std::length_error&) { bad = true;\
    \ }\n        assert(bad);\n    }\n}\n"
  code: "#include \"../daily/string/GappedPattern.hpp\"\n#include \"../daily/string/GrammarPatternOccurrences.hpp\"\
    \n#include \"../daily/string/PeriodicWordComparison.hpp\"\n#include \"../daily/string/WeightedPatternPacking.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <set>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\nusing\
    \ namespace eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned n,\
    \ unsigned d, unsigned offset = 0) {\n    std::string s(n, '\\0');\n    for (auto&\
    \ c : s) c = char(offset + g() % d);\n    return s;\n}\nstatic std::size_t count(std::string_view\
    \ text, std::string_view p) {\n    std::size_t n = 0;\n    for (std::size_t i\
    \ = 0; i + p.size() <= text.size(); ++i) n += text.substr(i).starts_with(p);\n\
    \    return n;\n}\nstatic std::size_t state(std::string_view text, std::string_view\
    \ p) {\n    for (std::size_t k = p.size(); k > 0; --k) if (text.ends_with(p.substr(0,\
    \ k - 1))) return k - 1;\n    return 0;\n}\nstatic std::set<std::size_t> all_ends(std::string_view\
    \ text, std::span<const std::string_view> blocks,\n                          \
    \           std::span<const ByteGappedPattern::Gap> gaps) {\n    std::set<std::size_t>\
    \ ends;\n    const auto dfs = [&](auto&& self, std::size_t id, std::size_t last)\
    \ -> void {\n        if (id == blocks.size()) { ends.insert(last); return; }\n\
    \        for (std::size_t i = last; i + blocks[id].size() <= text.size(); ++i)\
    \ {\n            if (id && (i - last < gaps[id - 1].min || i - last > gaps[id\
    \ - 1].max)) continue;\n            if (text.substr(i).starts_with(blocks[id]))\
    \ self(self, id + 1, i + blocks[id].size());\n        }\n    };\n    dfs(dfs,\
    \ 0, 0);\n    return ends;\n}\nstatic std::uint64_t packing_oracle(std::string_view\
    \ text, std::span<const std::string_view> words,\n                           \
    \          std::span<const std::uint64_t> weights, std::size_t gap) {\n    std::vector<std::uint64_t>\
    \ best(text.size() + 1);\n    for (std::size_t i = text.size(); i-- > 0;) {\n\
    \        best[i] = best[i + 1];\n        for (std::size_t j = 0; j < words.size();\
    \ ++j) if (text.substr(i).starts_with(words[j])) {\n            const auto r =\
    \ i + words[j].size();\n            const auto k = r + std::min(text.size() -\
    \ r, gap);\n            best[i] = std::max(best[i], weights[j] + best[k]);\n \
    \       }\n    }\n    return best[0];\n}\n\nint main() {\n    std::mt19937 g(713679);\n\
    \    for (int t = 0; t < 2600; ++t) {\n        const unsigned base = t % 2 ? 250\
    \ : 0;\n        const auto p = word(g, g() % 8, 4, base);\n        GrammarPatternOccurrences\
    \ compressed(p);\n        std::vector<std::pair<GrammarPatternOccurrences::NodeId,\
    \ std::string>> nodes;\n        for (int i = 0; i < 55; ++i) {\n            const\
    \ auto literal = [&] {\n                const auto s = word(g, g() % 14, 4, base);\n\
    \                nodes.emplace_back(compressed.literal(s), s);\n            };\n\
    \            if (nodes.empty() || g() % 4 == 0) literal();\n            else if\
    \ (g() % 2 == 0) {\n                const auto& [a, s] = nodes[g() % nodes.size()];\n\
    \                const auto& [b, q] = nodes[g() % nodes.size()];\n           \
    \     if (s.size() + q.size() <= 510) {\n                    const auto joined\
    \ = s + q;\n                    nodes.emplace_back(compressed.concat(a, b), joined);\n\
    \                } else literal();\n            } else {\n                const\
    \ auto& [a, s] = nodes[g() % nodes.size()];\n                const unsigned times\
    \ = g() % 8;\n                if (s.size() * times <= 510) {\n               \
    \     std::string u;\n                    for (unsigned k = 0; k < times; ++k)\
    \ u += s;\n                    nodes.emplace_back(compressed.repeat(a, times),\
    \ std::move(u));\n                } else literal();\n            }\n         \
    \   const auto& [id, expanded] = nodes.back();\n            assert(compressed.occurrences(id)\
    \ == (GrammarPatternOccurrences::Count{count(expanded, p), false}));\n       \
    \     const auto k = g() % compressed.states();\n            const auto pref =\
    \ p.substr(0, k);\n            const auto act = compressed.apply(id, k);\n   \
    \         assert(act.matches == (GrammarPatternOccurrences::Count{count(pref +\
    \ expanded, p) - (p.empty() ? 1 : 0), false}));\n            assert(act.state\
    \ == state(pref + expanded, p));\n        }\n    }\n    {\n        constexpr auto\
    \ max = std::numeric_limits<std::uint64_t>::max();\n        for (std::string_view\
    \ p : {\"aa\", \"\", \"b\"}) {\n            GrammarPatternOccurrences index(p);\n\
    \            const auto x = index.literal(\"a\"), huge = index.repeat(x, max);\n\
    \            const auto r = index.occurrences(huge);\n            if (p == \"\
    aa\") assert(r == (GrammarPatternOccurrences::Count{max - 1, false}));\n     \
    \       if (p == \"\") {\n                assert(r == (GrammarPatternOccurrences::Count{max,\
    \ true}));\n                assert(index.apply(huge, 0).matches == (GrammarPatternOccurrences::Count{max,\
    \ false}));\n            }\n            if (p == \"b\") assert(r == (GrammarPatternOccurrences::Count{0,\
    \ false}));\n        }\n        GrammarPatternOccurrences yes(\"a\");\n      \
    \  const auto x = yes.literal(\"a\"), y = yes.repeat(x, max);\n        assert(yes.occurrences(y)\
    \ == (GrammarPatternOccurrences::Count{max, false}));\n        assert(yes.occurrences(yes.concat(y,\
    \ x)).overflow);\n    }\n    for (int t = 0; t < 9300; ++t) {\n        const unsigned\
    \ base = t % 2 ? 250 : 0;\n        const auto s = word(g, g() % 26, 1 + g() %\
    \ 4, base);\n        std::vector<std::string> words(1 + g() % 7);\n        std::vector<std::string_view>\
    \ view;\n        for (auto& w : words) { w = word(g, 1 + g() % 5, 4, base); view.push_back(w);\
    \ }\n        std::vector<ByteGappedPattern::Gap> gaps(view.size() - 1);\n    \
    \    for (auto& gap : gaps) {\n            gap.min = g() % 5;\n            gap.max\
    \ = gap.min + g() % 6;\n            if (g() % 7 == 0) gap.max = std::numeric_limits<std::size_t>::max();\n\
    \        }\n        const ByteGappedPattern pattern(view, gaps);\n        const\
    \ auto result = pattern.analyze(s);\n        const auto expected = all_ends(s,\
    \ view, gaps);\n        assert(std::equal(result.ends.begin(), result.ends.end(),\
    \ expected.begin(), expected.end()));\n        assert(result.earliest_ending.has_value()\
    \ == !expected.empty());\n        if (result.earliest_ending) {\n            const\
    \ auto& v = *result.earliest_ending;\n            assert(v.size() == view.size()\
    \ && v.back().second == *expected.begin());\n            for (std::size_t i =\
    \ 0; i < v.size(); ++i) {\n                const auto [l, r] = v[i];\n       \
    \         assert(r <= s.size() && l <= r && s.substr(l, r - l) == view[i]);\n\
    \                if (i) assert(l >= v[i - 1].second && l - v[i - 1].second >=\
    \ gaps[i - 1].min &&\n                              l - v[i - 1].second <= gaps[i\
    \ - 1].max);\n            }\n        }\n        std::vector<std::uint64_t> weights(view.size());\n\
    \        for (auto& v : weights) v = g() % 51;\n        const auto gap = t % 11\
    \ ? g() % 8 : std::numeric_limits<std::size_t>::max();\n        const auto packed\
    \ = ByteWeightedPatternPacking(view, weights).maximize(s, gap);\n        assert(packed.weight\
    \ == packing_oracle(s, view, weights, gap));\n        std::uint64_t total = 0;\n\
    \        std::size_t last = 0;\n        for (std::size_t j = 0; j < packed.matches.size();\
    \ ++j) {\n            const auto [id, l, r] = packed.matches[j];\n           \
    \ assert(r <= s.size() && l <= r && s.substr(l, r - l) == view[id]);\n       \
    \     assert(!j || (l >= last && l - last >= gap));\n            last = r;\n \
    \           total += weights[id];\n        }\n        assert(total == packed.weight);\n\
    \    }\n    {\n        const std::string_view words[]{\"a\"};\n        const std::uint64_t\
    \ costs[]{std::numeric_limits<std::uint64_t>::max()};\n        const WeightedPatternPacking\
    \ pack(words, costs);\n        assert(pack.maximize(\"aa\", 1).weight == costs[0]);\n\
    \        bool bad = false;\n        try { (void)pack.maximize(\"aa\"); }\n   \
    \     catch (const std::overflow_error&) { bad = true; }\n        assert(bad);\n\
    \        const std::string s(200000, 'a');\n        const std::string_view target[]{\"\
    aaa\", \"aa\", \"aaa\"};\n        const GappedPattern<>::Gap gaps[] = {{1, 3},\
    \ {0, 2}};\n        const auto r = GappedPattern(target, gaps).analyze(s);\n \
    \       assert(r.ends.front() == 9 && r.ends.back() == s.size() && r.ends.size()\
    \ == s.size() - 8);\n    }\n    for (int t = 0; t < 16000; ++t) {\n        const\
    \ auto a = word(g, g() % 15, 1 + g() % 4, t % 2 ? 250 : 0);\n        const auto\
    \ b = word(g, g() % 20, 1 + g() % 5, t % 2 ? 250 : 0);\n        const auto i =\
    \ g() % 15, j = g() % 15;\n        std::string x, y;\n        for (std::size_t\
    \ k = 0; k < i; ++k) x += a;\n        for (std::size_t k = 0; k < j; ++k) y +=\
    \ b;\n        const auto same = std::mismatch(x.begin(), x.end(), y.begin(), y.end());\n\
    \        const auto got = compare_periodic_words(a, i, b, j);\n        assert(got.lcp\
    \ == std::size_t(same.first - x.begin()) && got.order == (x > y) - (x < y));\n\
    \    }\n    {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        const auto c = compare_periodic_words(\"ab\", max / 2, \"abab\", max\
    \ / 4);\n        assert(c.lcp == (max / 4) * 4 && c.order == 1);\n        const\
    \ auto z = compare_periodic_words(\"a\", max, \"aa\", max / 2);\n        assert(z.lcp\
    \ == max - 1 && z.order == 1);\n        bool bad = false;\n        try { (void)compare_periodic_words(\"\
    ab\", max, \"\", 0); }\n        catch (const std::length_error&) { bad = true;\
    \ }\n        assert(bad);\n    }\n}\n"
  dependsOn:
  - daily/string/GappedPattern.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/GrammarPatternOccurrences.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/PeriodicWordComparison.hpp
  - daily/string/WeightedPatternPacking.hpp
  isVerificationFile: false
  path: tests/daily_text_grammar_and_packing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_grammar_and_packing.cpp
layout: document
redirect_from:
- /library/tests/daily_text_grammar_and_packing.cpp
- /library/tests/daily_text_grammar_and_packing.cpp.html
title: tests/daily_text_grammar_and_packing.cpp
---
