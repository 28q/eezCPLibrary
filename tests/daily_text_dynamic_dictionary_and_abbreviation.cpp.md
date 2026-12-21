---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/DynamicDictionaryOccurrences.hpp
    title: "\u672A\u767B\u9332\u8A9E\u3092\u8FFD\u52A0\u30FB\u524A\u9664\u3067\u304D\
      \u308B\u8F9E\u66F8\u306E\u90E8\u5206\u6587\u5B57\u5217\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/LexicographicConcatenationView.hpp
    title: "\u9023\u7D50\u7D50\u679C\u3092\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\
      \u5927\u306B\u3059\u308B\u4E26\u3073\u3068\u4EEE\u60F3\u9023\u7D50\u306E\u53C2\
      \u7167"
  - icon: ':warning:'
    path: daily/string/MinimumUniqueAbbreviation.hpp
    title: "\u540C\u3058\u9577\u3055\u306E\u4ED6\u306E\u8A9E\u3068\u533A\u5225\u3067\
      \u304D\u308B\u6700\u77ED\u7565\u8A18"
  - icon: ':warning:'
    path: daily/string/ShortestAbsentSubstring.hpp
    title: "\u9023\u7D9A\u90E8\u5206\u6587\u5B57\u5217\u3068\u3057\u3066\u73FE\u308C\
      \u306A\u3044\u6700\u77ED\u8A9E"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: daily/string/SuffixTree.hpp
    title: "\u5727\u7E2E\u63A5\u5C3E\u8F9E\u6728\u306E\u8FBA\u3068\u63A5\u5C3E\u8F9E\
      \u7BC4\u56F2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DynamicDictionaryOccurrences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicDictionaryOccurrences.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <cstdint>\n#line 7 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <memory>\n#line 9 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <string>\n#line 11 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n#include <unordered_map>\n#line 14 \"daily/string/DynamicDictionaryOccurrences.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<std::size_t Sigma = 26, class Alphabet\
    \ = LowercaseAlphabet>\nclass DynamicDictionaryOccurrences {\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    using U = std::uint64_t;\n    using I = std::size_t;\n    struct\
    \ Wide {\n        U low = 0, high = 0;\n        void add(U x) { low += x; high\
    \ += low < x; }\n    };\n    struct Bucket {\n        std::vector<std::string>\
    \ words;\n        AhoCorasick<Sigma, Alphabet> index;\n        std::vector<U>\
    \ suffix_count;\n        Bucket(std::vector<std::string> w, const Alphabet& alphabet)\n\
    \            : words(std::move(w)), index(words, alphabet), suffix_count(index.states())\
    \ {\n            for (I i = 0; i < words.size(); ++i) ++suffix_count[index.terminal_state(i)];\n\
    \            for (int v : index.bfs_order()) if (v) suffix_count[v] += suffix_count[index.failure(v)];\n\
    \        }\n    };\n    struct Forest {\n        std::vector<std::unique_ptr<Bucket>>\
    \ slots;\n        I events = 0;\n        void push(std::string_view word, const\
    \ Alphabet& alphabet) {\n            if (events == std::numeric_limits<I>::max())\
    \ throw std::length_error(\"dictionary history too large\");\n            I k\
    \ = 0, len = 1;\n            while (k < slots.size() && slots[k]) len += slots[k++]->words.size();\n\
    \            std::vector<std::string> merged;\n            merged.reserve(len);\n\
    \            merged.emplace_back(word);\n            for (I j = 0; j < k; ++j)\n\
    \                merged.insert(merged.end(), slots[j]->words.begin(), slots[j]->words.end());\n\
    \            auto next = std::make_unique<Bucket>(std::move(merged), alphabet);\n\
    \            if (k == slots.size()) slots.emplace_back();\n            for (I\
    \ i = 0; i < k; ++i) slots[i].reset();\n            slots[k] = std::move(next);\n\
    \            ++events;\n        }\n        Wide query(std::string_view text) const\
    \ {\n            Wide total;\n            for (const auto& bucket : slots) if\
    \ (bucket) {\n                int state = 0;\n                for (char ch : text)\
    \ {\n                    state = bucket->index.advance(state, ch);\n         \
    \           total.add(bucket->suffix_count[state]);\n                }\n     \
    \       }\n            return total;\n        }\n    };\n    Alphabet alphabet_;\n\
    \    Forest added_, removed_;\n    std::unordered_map<std::string, I> live_;\n\
    \    void validate(std::string_view text) const {\n        for (char c : text)\n\
    \            if (static_cast<std::size_t>(alphabet_(c)) >= Sigma)\n          \
    \      throw std::invalid_argument(\"character outside alphabet\");\n    }\npublic:\n\
    \    explicit DynamicDictionaryOccurrences(Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {}\n    void insert(std::string_view word) {\n        if (word.empty()) throw\
    \ std::invalid_argument(\"empty dictionary word\");\n        validate(word);\n\
    \        const auto [it, fresh] = live_.try_emplace(std::string(word), 0);\n \
    \       try {\n            added_.push(it->first, alphabet_);\n        } catch\
    \ (...) {\n            if (fresh) live_.erase(it);\n            throw;\n     \
    \   }\n        ++it->second;\n    }\n    bool erase(std::string_view word) {\n\
    \        const auto it = live_.find(std::string(word));\n        if (it == live_.end())\
    \ return false;\n        removed_.push(it->first, alphabet_);\n        if (!--it->second)\
    \ live_.erase(it);\n        return true;\n    }\n    U count(std::string_view\
    \ text) const {\n        validate(text);\n        const auto a = added_.query(text),\
    \ b = removed_.query(text);\n        const U high = a.high - b.high - (a.low <\
    \ b.low);\n        if (high) throw std::overflow_error(\"active occurrence count\
    \ exceeds uint64_t\");\n        return a.low - b.low;\n    }\n    // Discard historical\
    \ insertions/deletions; no change to the active multiset.\n    void compact()\
    \ {\n        Forest next;\n        for (const auto& [word, copies] : live_)\n\
    \            for (I i = 0; i < copies; ++i) next.push(word, alphabet_);\n    \
    \    added_ = std::move(next);\n        removed_ = Forest{};\n    }\n};\n\nstruct\
    \ DynamicDictionaryByteAlphabet {\n    unsigned char operator()(char ch) const\
    \ { return static_cast<unsigned char>(ch); }\n};\nusing ByteDynamicDictionaryOccurrences\
    \ = DynamicDictionaryOccurrences<256, DynamicDictionaryByteAlphabet>;\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/string/LexicographicConcatenationView.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicConcatenationView.hpp.html\n\
    #include <algorithm>\n#line 6 \"daily/string/LexicographicConcatenationView.hpp\"\
    \n#include <numeric>\n#include <span>\n#line 13 \"daily/string/LexicographicConcatenationView.hpp\"\
    \n\nnamespace eez::daily {\n\nclass LexicographicConcatenationView {\n    std::vector<std::string_view>\
    \ words_;\n    std::vector<std::size_t> order_, offsets_;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> groups_;\n\n    static int compare(std::string_view a, std::string_view\
    \ b) {\n        if (a.empty() || b.empty()) return (!a.empty()) - (!b.empty());\n\
    \        for (std::size_t i = 0; i < a.size() + b.size(); ++i) {\n           \
    \ const auto x = static_cast<unsigned char>(i < a.size() ? a[i] : b[i - a.size()]);\n\
    \            const auto y = static_cast<unsigned char>(i < b.size() ? b[i] : a[i\
    \ - b.size()]);\n            if (x != y) return x < y ? -1 : 1;\n        }\n \
    \       return 0;\n    }\n    std::size_t word_at(std::size_t pos) const {\n \
    \       return std::size_t(std::upper_bound(offsets_.begin(), offsets_.end(),\
    \ pos) - offsets_.begin() - 1);\n    }\npublic:\n    explicit LexicographicConcatenationView(std::span<const\
    \ std::string_view> words, bool descending = false)\n        : words_(words.begin(),\
    \ words.end()), order_(words.size()) {\n        std::size_t sum = 0;\n       \
    \ for (auto s : words_) {\n            if (s.size() > std::numeric_limits<std::size_t>::max()\
    \ - sum)\n                throw std::length_error(\"concatenation length overflow\"\
    );\n            sum += s.size();\n        }\n        std::iota(order_.begin(),\
    \ order_.end(), std::size_t{0});\n        std::sort(order_.begin(), order_.end(),\
    \ [&](auto i, auto j) {\n            if (i == j) return false;\n            const\
    \ auto a = words_[i], b = words_[j];\n            const int cmp = compare(a, b);\n\
    \            if (!cmp) return i < j;\n            return descending && !a.empty()\
    \ && !b.empty() ? cmp > 0 : cmp < 0;\n        });\n        offsets_.push_back(0);\n\
    \        for (auto i : order_) offsets_.push_back(offsets_.back() + words_[i].size());\n\
    \        for (std::size_t l = 0; l < order_.size();) {\n            auto r = l\
    \ + 1;\n            while (r < order_.size() && compare(words_[order_[l]], words_[order_[r]])\
    \ == 0) ++r;\n            groups_.emplace_back(l, r);\n            l = r;\n  \
    \      }\n    }\n    std::size_t size() const { return offsets_.back(); }\n  \
    \  std::span<const std::size_t> order() const { return order_; }\n    std::span<const\
    \ std::pair<std::size_t, std::size_t>> groups() const { return groups_; }\n  \
    \  unsigned char at(std::size_t pos) const {\n        if (pos >= size()) throw\
    \ std::out_of_range(\"concatenation position\");\n        const auto i = word_at(pos);\n\
    \        return static_cast<unsigned char>(words_[order_[i]][pos - offsets_[i]]);\n\
    \    }\n    std::string slice(std::size_t l, std::size_t r) const {\n        if\
    \ (l > r || r > size()) throw std::out_of_range(\"concatenation range\");\n  \
    \      std::string s;\n        if (l == r) return s;\n        s.reserve(r - l);\n\
    \        for (std::size_t i = word_at(l); l < r; ++i) {\n            const auto\
    \ end = std::min(r, offsets_[i + 1]);\n            s.append(words_[order_[i]].substr(l\
    \ - offsets_[i], end - l));\n            l = end;\n        }\n        return s;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/MinimumUniqueAbbreviation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/MinimumUniqueAbbreviation.hpp.html\n\
    #line 6 \"daily/string/MinimumUniqueAbbreviation.hpp\"\n#include <optional>\n\
    #line 13 \"daily/string/MinimumUniqueAbbreviation.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct UniqueAbbreviation {\n    std::uint32_t keep_mask;\n    std::string\
    \ text;\n};\n\n// Decimal omitted-run lengths count by digits, literal bytes count\
    \ by one.\ninline std::optional<UniqueAbbreviation> minimum_unique_abbreviation(\n\
    \    std::string_view target, std::span<const std::string_view> dictionary) {\n\
    \    const auto n = target.size();\n    if (n > 22) throw std::length_error(\"\
    unique abbreviation target length exceeds 22\");\n    const auto full = (std::uint32_t{1}\
    \ << n) - 1;\n    std::vector<std::uint32_t> constraints;\n    for (auto word\
    \ : dictionary) if (word.size() == n) {\n        std::uint32_t diff = 0;\n   \
    \     for (std::size_t i = 0; i < n; ++i)\n            if (word[i] != target[i])\
    \ diff |= std::uint32_t{1} << i;\n        if (!diff) return std::nullopt;\n  \
    \      constraints.push_back(diff);\n    }\n    if (constraints.empty()) return\
    \ UniqueAbbreviation{0, n ? std::to_string(n) : std::string{}};\n    std::vector<unsigned\
    \ char> bad(std::size_t(full) + 1);\n    for (auto d : constraints) bad[d] = 1;\n\
    \    for (std::uint32_t step = 1; step <= full; step <<= 1)\n        for (std::uint32_t\
    \ mask = 0; mask <= full; mask += 2 * step)\n            for (std::uint32_t i\
    \ = 0; i < step; ++i) bad[mask + step + i] |= bad[mask + i];\n    std::size_t\
    \ best = std::numeric_limits<std::size_t>::max();\n    std::uint32_t keep = full;\n\
    \    for (std::uint32_t m = 0; m <= full; ++m) if (!bad[full ^ m]) {\n       \
    \ std::size_t cost = 0, run = 0;\n        for (std::size_t i = 0; i < n; ++i)\n\
    \            if (m >> i & 1) {\n                cost += 1 + (run != 0) + (run\
    \ >= 10);\n                run = 0;\n            } else ++run;\n        cost +=\
    \ (run != 0) + (run >= 10);\n        if (cost < best) { best = cost; keep = m;\
    \ }\n    }\n    std::string text;\n    text.reserve(best);\n    std::size_t run\
    \ = 0;\n    for (std::size_t i = 0; i < n; ++i)\n        if (keep >> i & 1) {\n\
    \            if (run) text += std::to_string(run);\n            text += target[i];\n\
    \            run = 0;\n        } else ++run;\n    if (run) text += std::to_string(run);\n\
    \    return UniqueAbbreviation{keep, std::move(text)};\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/string/ShortestAbsentSubstring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubstring.hpp.html\n\
    #line 2 \"daily/string/SuffixTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#line 5 \"daily/string/SuffixIndex.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 16 \"daily/string/SuffixIndex.hpp\"\n\nnamespace eez::daily {\n\nclass SuffixIndex\
    \ {\n    static constexpr int block=64;\n    std::vector<int> sa_,rank_,lcp_;\n\
    \    std::vector<std::uint64_t> masks;\n    std::vector<std::vector<int>> top;\n\
    \n    static int checked_size(std::size_t n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"suffix index too large\");\n        return\
    \ int(n);\n    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/string/SuffixTree.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixTree {\npublic:\n    struct Node {\n\
    \        int parent, depth, edge_begin, suffix_start, rank_begin, rank_end;\n\
    \        std::vector<int> children;\n    };\nprivate:\n    std::vector<Node> nodes_;\n\
    \    std::vector<int> sa_, terminal_;\n    static int checked_size(std::size_t\
    \ n) {\n        if (n > std::size_t(std::numeric_limits<int>::max() / 2 - 1))\n\
    \            throw std::length_error(\"suffix tree too large\");\n        return\
    \ int(n);\n    }\n    void build(const SuffixIndex& index, int n) {\n        sa_.reserve(std::size_t(n)\
    \ + 1);\n        sa_.push_back(n);\n        const auto nonempty = index.suffix_array(),\
    \ lcp = index.adjacent_lcp();\n        sa_.insert(sa_.end(), nonempty.begin(),\
    \ nonempty.end());\n        terminal_.resize(std::size_t(n) + 1);\n        nodes_.push_back({-1,\
    \ 0, 0, n, 0, 1, {}});\n        terminal_[n] = 0;\n        std::vector<int> path{0};\n\
    \        for (int rank = 1; rank <= n; ++rank) {\n            const int common\
    \ = rank >= 2 ? lcp[rank - 2] : 0;\n            while (nodes_[path.back()].depth\
    \ > common) path.pop_back();\n            int p = path.back();\n            if\
    \ (nodes_[p].depth < common) {\n                const int child = nodes_[p].children.back(),\
    \ mid = int(nodes_.size());\n                const int edge = nodes_[child].edge_begin,\
    \ offset = common - nodes_[p].depth;\n                nodes_[p].children.back()\
    \ = mid;\n                nodes_[child].parent = mid;\n                nodes_[child].edge_begin\
    \ += offset;\n                nodes_.push_back({p, common, edge, -1, n + 1, 0,\
    \ {child}});\n                p = mid;\n                path.push_back(mid);\n\
    \            }\n            const int start = sa_[rank], leaf = int(nodes_.size());\n\
    \            const int edge = start + nodes_[p].depth;\n            nodes_[p].children.push_back(leaf);\n\
    \            nodes_.push_back({p, n - start, edge, start, rank, rank + 1, {}});\n\
    \            path.push_back(leaf);\n            terminal_[start] = leaf;\n   \
    \     }\n        std::vector<int> order{0};\n        for (std::size_t p = 0; p\
    \ < order.size(); ++p)\n            for (int child : nodes_[order[p]].children)\
    \ order.push_back(child);\n        for (std::size_t i = order.size(); i > 1; --i)\
    \ {\n            const auto& node = nodes_[order[i - 1]];\n            auto& parent\
    \ = nodes_[node.parent];\n            parent.rank_begin = std::min(parent.rank_begin,\
    \ node.rank_begin);\n            parent.rank_end = std::max(parent.rank_end, node.rank_end);\n\
    \        }\n    }\npublic:\n    explicit SuffixTree(std::string_view s) {\n  \
    \      const int n = checked_size(s.size());\n        build(SuffixIndex(s), n);\n\
    \    }\n    template<std::integral T, std::size_t E>\n    explicit SuffixTree(std::span<T,\
    \ E> s) {\n        const int n = checked_size(s.size());\n        build(SuffixIndex(s),\
    \ n);\n    }\n    std::span<const Node> nodes() const { return nodes_; }\n   \
    \ std::span<const int> suffix_array() const { return sa_; }\n    int suffix_node(int\
    \ pos) const { return terminal_.at(pos); }\n    std::pair<int, int> edge(int v)\
    \ const {\n        const auto& x = nodes_.at(v);\n        if (v == 0) return {0,\
    \ 0};\n        return {x.edge_begin, x.edge_begin + (x.depth - nodes_[x.parent].depth)};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/string/ShortestAbsentSubstring.hpp\"\
    \n\nnamespace eez::daily {\n\n// Among the shortest absent words, take the smallest\
    \ in unsigned-byte order.\ninline std::optional<std::string> shortest_absent_substring(std::string_view\
    \ text,\n                                                            std::string_view\
    \ alphabet) {\n    std::array<bool, 256> present{};\n    std::vector<unsigned\
    \ char> letters;\n    for (unsigned char c : alphabet) present[c] = true;\n  \
    \  for (unsigned c = 0; c < 256; ++c) if (present[c]) letters.push_back(static_cast<unsigned\
    \ char>(c));\n    if (letters.empty()) return std::nullopt;\n    if (letters.size()\
    \ == 1) {\n        std::size_t longest = 0, run = 0;\n        for (unsigned char\
    \ c : text) {\n            run = c == letters.front() ? run + 1 : 0;\n       \
    \     longest = std::max(longest, run);\n        }\n        if (longest == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"absent word too long\");\n        return std::string(longest\
    \ + 1, static_cast<char>(letters.front()));\n    }\n    const SuffixTree tree(text);\n\
    \    const auto nodes = tree.nodes();\n    struct Path { int node; std::size_t\
    \ parent; unsigned char byte; };\n    std::vector<Path> q{{0, 0, 0}};\n    for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n        const int v = q[i].node;\n\
    \        const auto [l, r] = tree.edge(v);\n        const auto lacking = [&](unsigned\
    \ char c) {\n            std::string s(1, static_cast<char>(c));\n           \
    \ for (std::size_t j = i; j; j = q[j].parent) s.push_back(static_cast<char>(q[j].byte));\n\
    \            std::reverse(s.begin(), s.end());\n            return s;\n      \
    \  };\n        if (r - l > 1) {\n            const auto required = static_cast<unsigned\
    \ char>(text[l + 1]);\n            return lacking(letters[letters.front() == required]);\n\
    \        }\n        const auto& children = nodes[v].children;\n        std::size_t\
    \ j = 0;\n        const auto next = [&](int u) { return static_cast<unsigned char>(text[nodes[u].edge_begin]);\
    \ };\n        for (auto c : letters) {\n            while (j < children.size()\
    \ && next(children[j]) < c) ++j;\n            if (j == children.size() || next(children[j])\
    \ != c) return lacking(c);\n            q.push_back({children[j++], i, c});\n\
    \        }\n    }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n\
    #line 6 \"tests/daily_text_dynamic_dictionary_and_abbreviation.cpp\"\n#include\
    \ <cassert>\n#line 9 \"tests/daily_text_dynamic_dictionary_and_abbreviation.cpp\"\
    \n#include <map>\n#line 12 \"tests/daily_text_dynamic_dictionary_and_abbreviation.cpp\"\
    \n#include <random>\n#line 17 \"tests/daily_text_dynamic_dictionary_and_abbreviation.cpp\"\
    \nusing namespace eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned\
    \ n, unsigned k, unsigned base = 0) {\n    std::string s(n, '\\0');\n    for (auto&\
    \ c : s) c = char(base + g() % k);\n    return s;\n}\n\nstatic std::uint64_t count(std::string_view\
    \ text, const std::map<std::string, std::size_t>& active) {\n    std::uint64_t\
    \ out = 0;\n    for (const auto& [word, k] : active)\n        for (std::size_t\
    \ i = 0; i + word.size() <= text.size(); ++i)\n            if (text.substr(i,\
    \ word.size()) == word) out += k;\n    return out;\n}\n\nstatic std::optional<std::string>\
    \ missing(std::string_view text, std::string alpha) {\n    const auto unsigned_less\
    \ = [](unsigned char a, unsigned char b) { return a < b; };\n    std::sort(alpha.begin(),\
    \ alpha.end(), unsigned_less);\n    alpha.erase(std::unique(alpha.begin(), alpha.end()),\
    \ alpha.end());\n    if (alpha.empty()) return std::nullopt;\n    std::vector<std::string>\
    \ q{\"\"};\n    for (std::size_t j = 0; j < q.size(); ++j) {\n        if (text.find(q[j])\
    \ == std::string_view::npos) return q[j];\n        const auto w = q[j];\n    \
    \    for (char c : alpha) q.push_back(w + c);\n    }\n    return std::nullopt;\n\
    }\n\nstatic std::string stringify(std::string_view target, std::uint32_t keep)\
    \ {\n    std::string out;\n    for (std::size_t j = 0; j < target.size();) {\n\
    \        if (keep >> j & 1) out += target[j++];\n        else {\n            const\
    \ auto start = j++;\n            while (j < target.size() && !(keep >> j & 1))\
    \ ++j;\n            out += std::to_string(j - start);\n        }\n    }\n    return\
    \ out;\n}\n\nstatic std::optional<UniqueAbbreviation> abbrev_oracle(std::string_view\
    \ text,\n                                                       std::span<const\
    \ std::string_view> words) {\n    std::optional<UniqueAbbreviation> best;\n  \
    \  for (std::uint32_t keep = 0; keep < (1u << text.size()); ++keep) {\n      \
    \  bool works = true;\n        for (auto w : words) if (w.size() == text.size())\
    \ {\n            bool distinct = false;\n            for (std::size_t j = 0; j\
    \ < text.size(); ++j)\n                if ((keep >> j & 1) && text[j] != w[j])\
    \ distinct = true;\n            if (!distinct) { works = false; break; }\n   \
    \     }\n        if (works) {\n            auto w = stringify(text, keep);\n \
    \           if (!best || w.size() < best->text.size()) best = UniqueAbbreviation{keep,\
    \ std::move(w)};\n        }\n    }\n    return best;\n}\n\nint main() {\n    std::mt19937\
    \ g(381902);\n    for (int t = 0; t < 780; ++t) {\n        const unsigned offset\
    \ = t % 2 ? 250 : 0;\n        ByteDynamicDictionaryOccurrences dict;\n       \
    \ std::map<std::string, std::size_t> active;\n        for (int step = 0; step\
    \ < 122; ++step) {\n            auto w = word(g, 1 + g() % 5, 3, offset);\n  \
    \          if (g() % 3 == 0) {\n                const auto it = active.find(w);\n\
    \                assert(dict.erase(w) == (it != active.end()));\n            \
    \    if (it != active.end() && !--it->second) active.erase(it);\n            }\
    \ else {\n                dict.insert(w);\n                ++active[w];\n    \
    \        }\n            if (step % 29 == 0) dict.compact();\n            const\
    \ auto text = word(g, g() % 27, 3, offset);\n            assert(dict.count(text)\
    \ == count(text, active));\n        }\n    }\n    {\n        DynamicDictionaryOccurrences\
    \ dict;\n        const std::string text(100000, 'a');\n        for (int k = 0;\
    \ k < 20000; ++k) dict.insert(\"aaaa\");\n        assert(dict.count(text) == 1999940000);\n\
    \        for (int k = 0; k < 19999; ++k) assert(dict.erase(\"aaaa\"));\n     \
    \   assert(dict.count(text) == 99997);\n        dict.compact();\n        assert(dict.count(text)\
    \ == 99997);\n    }\n    for (int t = 0; t < 14500; ++t) {\n        const unsigned\
    \ base = t % 2 ? 249 : 0;\n        const auto s = word(g, g() % 30, g() % 6 +\
    \ 1, base), a = word(g, g() % 9, g() % 6 + 1, base);\n        assert(shortest_absent_substring(s,\
    \ a) == missing(s, a));\n    }\n    for (int t = 0; t < 4200; ++t) {\n       \
    \ const auto target = word(g, g() % 10, 4, t % 2 ? '0' : 250);\n        std::vector<std::string>\
    \ words(g() % 11);\n        std::vector<std::string_view> view;\n        for (auto&\
    \ w : words) {\n            w = word(g, g() % 3 ? target.size() : g() % 11, 4,\
    \ t % 2 ? '0' : 250);\n            view.emplace_back(w);\n        }\n        const\
    \ auto actual = minimum_unique_abbreviation(target, view), expected = abbrev_oracle(target,\
    \ view);\n        assert(actual.has_value() == expected.has_value());\n      \
    \  if (actual) assert(actual->keep_mask == expected->keep_mask && actual->text\
    \ == expected->text);\n    }\n    {\n        const std::string target(22, 'a'),\
    \ different = \"b\" + target.substr(1);\n        const std::string_view words[]{different};\n\
    \        const auto best = minimum_unique_abbreviation(target, words);\n     \
    \   assert(best && best->keep_mask == 1 && best->text == \"a21\");\n    }\n  \
    \  for (int t = 0; t < 2600; ++t) {\n        std::vector<std::string> words(g()\
    \ % 8);\n        std::vector<std::string_view> view;\n        for (auto& w : words)\
    \ { w = word(g, g() % 7, 4, t % 2 ? 250 : 0); view.emplace_back(w); }\n      \
    \  std::vector<std::size_t> p(words.size());\n        std::iota(p.begin(), p.end(),\
    \ 0);\n        std::optional<std::string> low, high;\n        do {\n         \
    \   std::string s;\n            for (auto i : p) s += words[i];\n            if\
    \ (!low || s < *low) low = s;\n            if (!high || s > *high) high = s;\n\
    \        } while (std::next_permutation(p.begin(), p.end()));\n        for (const\
    \ bool descending : {false, true}) {\n            const LexicographicConcatenationView\
    \ index(view, descending);\n            const auto& s = descending ? *high : *low;\n\
    \            assert(index.size() == s.size() && index.slice(0, index.size()) ==\
    \ s);\n            for (std::size_t i = 0; i < s.size(); ++i) assert(index.at(i)\
    \ == static_cast<unsigned char>(s[i]));\n            for (int j = 0; j < 10; ++j)\
    \ {\n                auto a = g() % (s.size() + 1), b = g() % (s.size() + 1);\n\
    \                if (a > b) std::swap(a, b);\n                assert(index.slice(a,\
    \ b) == s.substr(a, b - a));\n            }\n            const auto order = index.order();\n\
    \            std::size_t end = 0;\n            for (const auto& [l, r] : index.groups())\
    \ {\n                assert(l == end && l < r && r <= order.size());\n       \
    \         for (std::size_t j = l + 1; j < r; ++j) {\n                    const\
    \ auto a = order[j - 1], b = order[j];\n                    assert(a < b && words[a]\
    \ + words[b] == words[b] + words[a]);\n                    assert(words[a].empty()\
    \ == words[b].empty());\n                }\n                end = r;\n       \
    \     }\n            assert(end == words.size());\n        }\n    }\n    {\n \
    \       const std::string s(240000, char(250));\n        const auto absent = shortest_absent_substring(s,\
    \ s.substr(0, 1));\n        assert(absent && absent->size() == 240001);\n    \
    \    const std::string_view alpha[]{s, s};\n        const LexicographicConcatenationView\
    \ concat(alpha);\n        assert(concat.size() == 480000 && concat.slice(239999,\
    \ 240002) == s.substr(0, 3));\n    }\n}\n"
  code: "#include \"../daily/string/DynamicDictionaryOccurrences.hpp\"\n#include \"\
    ../daily/string/LexicographicConcatenationView.hpp\"\n#include \"../daily/string/MinimumUniqueAbbreviation.hpp\"\
    \n#include \"../daily/string/ShortestAbsentSubstring.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nstatic std::string word(std::mt19937& g, unsigned n, unsigned k, unsigned base\
    \ = 0) {\n    std::string s(n, '\\0');\n    for (auto& c : s) c = char(base +\
    \ g() % k);\n    return s;\n}\n\nstatic std::uint64_t count(std::string_view text,\
    \ const std::map<std::string, std::size_t>& active) {\n    std::uint64_t out =\
    \ 0;\n    for (const auto& [word, k] : active)\n        for (std::size_t i = 0;\
    \ i + word.size() <= text.size(); ++i)\n            if (text.substr(i, word.size())\
    \ == word) out += k;\n    return out;\n}\n\nstatic std::optional<std::string>\
    \ missing(std::string_view text, std::string alpha) {\n    const auto unsigned_less\
    \ = [](unsigned char a, unsigned char b) { return a < b; };\n    std::sort(alpha.begin(),\
    \ alpha.end(), unsigned_less);\n    alpha.erase(std::unique(alpha.begin(), alpha.end()),\
    \ alpha.end());\n    if (alpha.empty()) return std::nullopt;\n    std::vector<std::string>\
    \ q{\"\"};\n    for (std::size_t j = 0; j < q.size(); ++j) {\n        if (text.find(q[j])\
    \ == std::string_view::npos) return q[j];\n        const auto w = q[j];\n    \
    \    for (char c : alpha) q.push_back(w + c);\n    }\n    return std::nullopt;\n\
    }\n\nstatic std::string stringify(std::string_view target, std::uint32_t keep)\
    \ {\n    std::string out;\n    for (std::size_t j = 0; j < target.size();) {\n\
    \        if (keep >> j & 1) out += target[j++];\n        else {\n            const\
    \ auto start = j++;\n            while (j < target.size() && !(keep >> j & 1))\
    \ ++j;\n            out += std::to_string(j - start);\n        }\n    }\n    return\
    \ out;\n}\n\nstatic std::optional<UniqueAbbreviation> abbrev_oracle(std::string_view\
    \ text,\n                                                       std::span<const\
    \ std::string_view> words) {\n    std::optional<UniqueAbbreviation> best;\n  \
    \  for (std::uint32_t keep = 0; keep < (1u << text.size()); ++keep) {\n      \
    \  bool works = true;\n        for (auto w : words) if (w.size() == text.size())\
    \ {\n            bool distinct = false;\n            for (std::size_t j = 0; j\
    \ < text.size(); ++j)\n                if ((keep >> j & 1) && text[j] != w[j])\
    \ distinct = true;\n            if (!distinct) { works = false; break; }\n   \
    \     }\n        if (works) {\n            auto w = stringify(text, keep);\n \
    \           if (!best || w.size() < best->text.size()) best = UniqueAbbreviation{keep,\
    \ std::move(w)};\n        }\n    }\n    return best;\n}\n\nint main() {\n    std::mt19937\
    \ g(381902);\n    for (int t = 0; t < 780; ++t) {\n        const unsigned offset\
    \ = t % 2 ? 250 : 0;\n        ByteDynamicDictionaryOccurrences dict;\n       \
    \ std::map<std::string, std::size_t> active;\n        for (int step = 0; step\
    \ < 122; ++step) {\n            auto w = word(g, 1 + g() % 5, 3, offset);\n  \
    \          if (g() % 3 == 0) {\n                const auto it = active.find(w);\n\
    \                assert(dict.erase(w) == (it != active.end()));\n            \
    \    if (it != active.end() && !--it->second) active.erase(it);\n            }\
    \ else {\n                dict.insert(w);\n                ++active[w];\n    \
    \        }\n            if (step % 29 == 0) dict.compact();\n            const\
    \ auto text = word(g, g() % 27, 3, offset);\n            assert(dict.count(text)\
    \ == count(text, active));\n        }\n    }\n    {\n        DynamicDictionaryOccurrences\
    \ dict;\n        const std::string text(100000, 'a');\n        for (int k = 0;\
    \ k < 20000; ++k) dict.insert(\"aaaa\");\n        assert(dict.count(text) == 1999940000);\n\
    \        for (int k = 0; k < 19999; ++k) assert(dict.erase(\"aaaa\"));\n     \
    \   assert(dict.count(text) == 99997);\n        dict.compact();\n        assert(dict.count(text)\
    \ == 99997);\n    }\n    for (int t = 0; t < 14500; ++t) {\n        const unsigned\
    \ base = t % 2 ? 249 : 0;\n        const auto s = word(g, g() % 30, g() % 6 +\
    \ 1, base), a = word(g, g() % 9, g() % 6 + 1, base);\n        assert(shortest_absent_substring(s,\
    \ a) == missing(s, a));\n    }\n    for (int t = 0; t < 4200; ++t) {\n       \
    \ const auto target = word(g, g() % 10, 4, t % 2 ? '0' : 250);\n        std::vector<std::string>\
    \ words(g() % 11);\n        std::vector<std::string_view> view;\n        for (auto&\
    \ w : words) {\n            w = word(g, g() % 3 ? target.size() : g() % 11, 4,\
    \ t % 2 ? '0' : 250);\n            view.emplace_back(w);\n        }\n        const\
    \ auto actual = minimum_unique_abbreviation(target, view), expected = abbrev_oracle(target,\
    \ view);\n        assert(actual.has_value() == expected.has_value());\n      \
    \  if (actual) assert(actual->keep_mask == expected->keep_mask && actual->text\
    \ == expected->text);\n    }\n    {\n        const std::string target(22, 'a'),\
    \ different = \"b\" + target.substr(1);\n        const std::string_view words[]{different};\n\
    \        const auto best = minimum_unique_abbreviation(target, words);\n     \
    \   assert(best && best->keep_mask == 1 && best->text == \"a21\");\n    }\n  \
    \  for (int t = 0; t < 2600; ++t) {\n        std::vector<std::string> words(g()\
    \ % 8);\n        std::vector<std::string_view> view;\n        for (auto& w : words)\
    \ { w = word(g, g() % 7, 4, t % 2 ? 250 : 0); view.emplace_back(w); }\n      \
    \  std::vector<std::size_t> p(words.size());\n        std::iota(p.begin(), p.end(),\
    \ 0);\n        std::optional<std::string> low, high;\n        do {\n         \
    \   std::string s;\n            for (auto i : p) s += words[i];\n            if\
    \ (!low || s < *low) low = s;\n            if (!high || s > *high) high = s;\n\
    \        } while (std::next_permutation(p.begin(), p.end()));\n        for (const\
    \ bool descending : {false, true}) {\n            const LexicographicConcatenationView\
    \ index(view, descending);\n            const auto& s = descending ? *high : *low;\n\
    \            assert(index.size() == s.size() && index.slice(0, index.size()) ==\
    \ s);\n            for (std::size_t i = 0; i < s.size(); ++i) assert(index.at(i)\
    \ == static_cast<unsigned char>(s[i]));\n            for (int j = 0; j < 10; ++j)\
    \ {\n                auto a = g() % (s.size() + 1), b = g() % (s.size() + 1);\n\
    \                if (a > b) std::swap(a, b);\n                assert(index.slice(a,\
    \ b) == s.substr(a, b - a));\n            }\n            const auto order = index.order();\n\
    \            std::size_t end = 0;\n            for (const auto& [l, r] : index.groups())\
    \ {\n                assert(l == end && l < r && r <= order.size());\n       \
    \         for (std::size_t j = l + 1; j < r; ++j) {\n                    const\
    \ auto a = order[j - 1], b = order[j];\n                    assert(a < b && words[a]\
    \ + words[b] == words[b] + words[a]);\n                    assert(words[a].empty()\
    \ == words[b].empty());\n                }\n                end = r;\n       \
    \     }\n            assert(end == words.size());\n        }\n    }\n    {\n \
    \       const std::string s(240000, char(250));\n        const auto absent = shortest_absent_substring(s,\
    \ s.substr(0, 1));\n        assert(absent && absent->size() == 240001);\n    \
    \    const std::string_view alpha[]{s, s};\n        const LexicographicConcatenationView\
    \ concat(alpha);\n        assert(concat.size() == 480000 && concat.slice(239999,\
    \ 240002) == s.substr(0, 3));\n    }\n}\n"
  dependsOn:
  - daily/string/DynamicDictionaryOccurrences.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/LexicographicConcatenationView.hpp
  - daily/string/MinimumUniqueAbbreviation.hpp
  - daily/string/ShortestAbsentSubstring.hpp
  - daily/string/SuffixTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
layout: document
redirect_from:
- /library/tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
- /library/tests/daily_text_dynamic_dictionary_and_abbreviation.cpp.html
title: tests/daily_text_dynamic_dictionary_and_abbreviation.cpp
---
