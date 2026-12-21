---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/string/ApproximateDictionary.hpp
    title: "\u7DE8\u96C6\u8DDD\u96E2\u306E\u4E0A\u9650\u3067\u8F9E\u66F8\u8A9E\u3092\
      \u63A2\u3059"
  - icon: ':warning:'
    path: daily/string/PackedBinaryHamming.hpp
    title: "\u66F4\u65B0\u3067\u304D\u308B\u30D3\u30C3\u30C8\u5217\u306E\u533A\u9593\
      \u30CF\u30DF\u30F3\u30B0\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/string/PrefixCoverIndex.hpp
    title: "\u6587\u5B57\u5217\u5168\u4F53\u3092\u8986\u3046\u63A5\u982D\u8F9E\u306E\
      \u9577\u3055"
  - icon: ':warning:'
    path: daily/string/PrefixSuffixPairs.hpp
    title: "\u4EE5\u524D\u306E\u8A9E\u304C\u63A5\u982D\u8F9E\u304B\u3064\u63A5\u5C3E\
      \u8F9E\u306B\u306A\u308B\u7D44"
  - icon: ':warning:'
    path: daily/string/RepeatedSubstringProfile.hpp
    title: "\u51FA\u73FE\u6570\u306E\u4E0B\u9650\u3054\u3068\u306E\u6700\u9577\u90E8\
      \u5206\u6587\u5B57\u5217"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ApproximateDictionary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ApproximateDictionary.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass ApproximateDictionary {\n\
    \    struct Node {\n        std::vector<std::pair<unsigned char, std::size_t>>\
    \ children;\n        std::vector<std::size_t> words;\n    };\n    std::vector<Node>\
    \ nodes_{1};\npublic:\n    struct Hit { std::size_t id, distance; };\n    explicit\
    \ ApproximateDictionary(std::span<const std::string_view> words) {\n        std::vector<std::size_t>\
    \ ids(words.size()), path{0};\n        std::iota(ids.begin(), ids.end(), std::size_t{0});\n\
    \        std::sort(ids.begin(), ids.end(), [&](auto x, auto y) {\n           \
    \ return words[x] == words[y] ? x < y : words[x] < words[y];\n        });\n  \
    \      std::string_view previous;\n        for (auto i : ids) {\n            const\
    \ auto w = words[i];\n            std::size_t l = 0;\n            while (l < w.size()\
    \ && l < previous.size() && w[l] == previous[l]) ++l;\n            path.resize(l\
    \ + 1);\n            for (; l < w.size(); ++l) {\n                const auto child\
    \ = nodes_.size();\n                nodes_[path.back()].children.emplace_back(static_cast<unsigned\
    \ char>(w[l]), child);\n                nodes_.emplace_back();\n             \
    \   path.push_back(child);\n            }\n            nodes_[path.back()].words.push_back(i);\n\
    \            previous = w;\n        }\n    }\n    template<class Visit>\n    void\
    \ for_each_within(std::string_view pattern, std::size_t limit, Visit visit) const\
    \ {\n        using I = std::size_t;\n        struct Frame { I node, depth, lo,\
    \ next = 0; std::vector<I> row; };\n        constexpr auto max = std::numeric_limits<I>::max();\n\
    \        const I m = pattern.size(), cap = limit == max ? max : limit + 1;\n \
    \       if (m == max) throw std::length_error(\"approximate dictionary pattern\
    \ too long\");\n        const auto inc = [&](I v, bool a) { return a && v != cap\
    \ ? v + 1 : v; };\n        std::vector<Frame> stack;\n        std::vector<I> base(std::min(limit,\
    \ m) + 1);\n        std::iota(base.begin(), base.end(), I{0});\n        stack.push_back({0,\
    \ 0, 0, 0, std::move(base)});\n        const auto emit = [&](const Frame& frame)\
    \ {\n            if (m - frame.lo >= frame.row.size() || frame.row[m - frame.lo]\
    \ > limit) return;\n            for (auto id : nodes_[frame.node].words) visit(Hit{id,\
    \ frame.row[m - frame.lo]});\n        };\n        emit(stack.back());\n      \
    \  while (!stack.empty()) {\n            auto& a = stack.back();\n           \
    \ const auto& children = nodes_[a.node].children;\n            if (a.next == children.size())\
    \ { stack.pop_back(); continue; }\n            const auto [x, v] = children[a.next++];\n\
    \            const I d = a.depth + 1, lo = d > limit ? d - limit : 0;\n      \
    \      if (lo > m) continue;\n            const I hi = d >= m || limit >= m -\
    \ d ? m : d + limit;\n            std::vector<I> row(hi - lo + 1, cap);\n    \
    \        const auto prev = [&](I j) {\n                return j >= a.lo && j -\
    \ a.lo < a.row.size() ? a.row[j - a.lo] : cap;\n            };\n            bool\
    \ live = false;\n            for (I j = lo; j <= hi; ++j) {\n                I\
    \ score = j ? std::min(inc(prev(j), true),\n                                 \
    \      inc(prev(j - 1), x != static_cast<unsigned char>(pattern[j - 1])))\n  \
    \                          : d;\n                if (j > lo) score = std::min(score,\
    \ inc(row[j - lo - 1], true));\n                row[j - lo] = score;\n       \
    \         live |= score <= limit;\n            }\n            if (!live) continue;\n\
    \            stack.push_back({v, d, lo, 0, std::move(row)});\n            emit(stack.back());\n\
    \        }\n    }\n\n    std::vector<Hit> within(std::string_view pattern, std::size_t\
    \ limit) const {\n        std::vector<Hit> result;\n        for_each_within(pattern,\
    \ limit, [&](Hit hit) { result.push_back(hit); });\n        return result;\n \
    \   }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PackedBinaryHamming.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html\n\
    #line 4 \"daily/string/PackedBinaryHamming.hpp\"\n#include <bit>\n#line 6 \"daily/string/PackedBinaryHamming.hpp\"\
    \n#include <cstdint>\n#include <optional>\n#line 11 \"daily/string/PackedBinaryHamming.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PackedBinaryHamming {\n    using U = std::uint64_t;\n\
    \    std::size_t n_;\n    std::vector<U> a_;\n    void check(std::size_t p, std::size_t\
    \ len) const {\n        if (p > n_ || len > n_ - p) throw std::out_of_range(\"\
    packed binary substring\");\n    }\n    U block(std::size_t p) const {\n     \
    \   const std::size_t i = p / 64;\n        const auto offset = p % 64;\n     \
    \   const auto hi = offset && i + 1 < a_.size() ? a_[i + 1] << (64 - offset) :\
    \ U{0};\n        return (a_[i] >> offset) | hi;\n    }\n    template<class Visit>\n\
    \    void scan(std::size_t l, const PackedBinaryHamming& other, std::size_t r,\
    \ std::size_t len,\n              Visit visit) const {\n        check(l, len);\n\
    \        other.check(r, len);\n        for (std::size_t at = 0; at < len;) {\n\
    \            const std::size_t take = std::min<std::size_t>(len - at, 64);\n \
    \           U diff = block(l + at) ^ other.block(r + at);\n            if (take\
    \ != 64) diff &= (U{1} << take) - 1;\n            if (diff && !visit(at, diff))\
    \ return;\n            at += take;\n        }\n    }\npublic:\n    explicit PackedBinaryHamming(std::size_t\
    \ n, bool bit = false)\n        : n_(n), a_(n / 64 + (n % 64 != 0), bit ? ~U{0}\
    \ : U{0}) {}\n    explicit PackedBinaryHamming(std::string_view s) : PackedBinaryHamming(s.size())\
    \ {\n        for (std::size_t i = 0; i < s.size(); ++i)\n            if (s[i]\
    \ == '1') set(i, true);\n            else if (s[i] != '0') throw std::invalid_argument(\"\
    expected binary digit\");\n    }\n    std::size_t size() const { return n_; }\n\
    \    bool get(std::size_t p) const { check(p, 1); return (a_[p / 64] >> (p % 64))\
    \ & 1; }\n    void set(std::size_t p, bool bit) {\n        check(p, 1);\n    \
    \    U& x = a_[p / 64];\n        const U mask = U{1} << (p % 64);\n        if\
    \ (bit) x |= mask;\n        else x &= ~mask;\n    }\n    void flip(std::size_t\
    \ p) { check(p, 1); a_[p / 64] ^= U{1} << (p % 64); }\n    std::size_t distance(std::size_t\
    \ l, const PackedBinaryHamming& other, std::size_t r,\n                      \
    \   std::size_t len) const {\n        std::size_t sum = 0;\n        scan(l, other,\
    \ r, len, [&](std::size_t, U x) { sum += std::popcount(x); return true; });\n\
    \        return sum;\n    }\n    std::optional<std::size_t> first_mismatch(std::size_t\
    \ l, const PackedBinaryHamming& other,\n                                     \
    \          std::size_t r, std::size_t len) const {\n        std::optional<std::size_t>\
    \ result;\n        scan(l, other, r, len, [&](std::size_t i, U x) { result = i\
    \ + std::countr_zero(x); return false; });\n        return result;\n    }\n  \
    \  std::vector<std::size_t> mismatches(std::size_t l, const PackedBinaryHamming&\
    \ other,\n                                       std::size_t r, std::size_t len)\
    \ const {\n        std::vector<std::size_t> result;\n        scan(l, other, r,\
    \ len, [&](std::size_t i, U x) {\n            while (x) { result.push_back(i +\
    \ std::countr_zero(x)); x &= x - 1; }\n            return true;\n        });\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixCoverIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixCoverIndex.hpp.html\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #line 6 \"daily/string/ZAlgorithm.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> z(n);\n    if (!n) return z;\n \
    \   z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {\n     \
    \   if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (z[i] < n - i\
    \ && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i] > r) {\n          \
    \  l = i;\n            r = i + z[i];\n        }\n    }\n    return z;\n}\n\n}\
    \ // namespace eez::daily\n#line 8 \"daily/string/PrefixCoverIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// A cover is a prefix whose complete occurrences cover the\
    \ whole text.\nclass PrefixCoverIndex {\n    std::vector<std::size_t> z_, lengths_;\n\
    public:\n    template<class Seq>\n    explicit PrefixCoverIndex(const Seq& s)\
    \ : z_(z_algorithm(s)) {\n        const auto n = z_.size();\n        if (!n) {\
    \ lengths_.push_back(0); return; }\n        std::vector<std::size_t> first(n,\
    \ n), link(n, n), prev(n + 1), next(n);\n        for (std::size_t i = 1; i < n;\
    \ ++i) {\n            link[i] = first[z_[i]];\n            first[z_[i]] = i;\n\
    \            prev[i] = i - 1;\n        }\n        prev[n] = n - 1;\n        for\
    \ (std::size_t i = 0; i < n; ++i) next[i] = i + 1;\n        std::size_t largest\
    \ = 1;\n        for (std::size_t k = 1; k <= n; ++k) {\n            for (std::size_t\
    \ i = first[k - 1]; i < n; i = link[i]) {\n                const auto l = prev[i],\
    \ r = next[i];\n                largest = std::max(largest, r - l);\n        \
    \        next[l] = r;\n                prev[r] = l;\n            }\n         \
    \   if (largest <= k) lengths_.push_back(k);\n        }\n    }\n    std::span<const\
    \ std::size_t> cover_lengths() const { return lengths_; }\n    std::size_t shortest_cover()\
    \ const { return lengths_.front(); }\n    bool is_cover(std::size_t length) const\
    \ {\n        return std::binary_search(lengths_.begin(), lengths_.end(), length);\n\
    \    }\n    std::vector<std::size_t> occurrences(std::size_t length) const {\n\
    \        std::vector<std::size_t> out;\n        for (std::size_t i = 0; i < z_.size();\
    \ ++i)\n            if (z_[i] >= length) out.push_back(i);\n        if (!length)\
    \ out.push_back(z_.size());\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/PrefixSuffixPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixSuffixPairs.hpp.html\n\
    #line 5 \"daily/string/PrefixSuffixPairs.hpp\"\n#include <functional>\n#line 9\
    \ \"daily/string/PrefixSuffixPairs.hpp\"\n#include <unordered_map>\n#line 11 \"\
    daily/string/PrefixSuffixPairs.hpp\"\n\nnamespace eez::daily {\n\nstruct PrefixSuffixPairInfo\
    \ {\n    std::size_t count = 0;\n    std::optional<std::size_t> earliest;\n};\n\
    \ninline std::vector<PrefixSuffixPairInfo> prefix_suffix_pairs(std::span<const\
    \ std::string_view> words) {\n    struct Key {\n        std::size_t parent;\n\
    \        unsigned pair;\n        bool operator==(const Key&) const = default;\n\
    \    };\n    struct Hash {\n        std::size_t operator()(Key k) const {\n  \
    \          return std::hash<std::size_t>{}(k.parent) ^\n                (std::hash<unsigned>{}(k.pair)\
    \ + std::size_t(0x9e3779b9u) + (k.parent << 6) + (k.parent >> 2));\n        }\n\
    \    };\n    std::unordered_map<Key, std::size_t, Hash> child;\n    std::vector<PrefixSuffixPairInfo>\
    \ terminal(1), results;\n    results.reserve(words.size());\n    for (std::size_t\
    \ i = 0; i < words.size(); ++i) {\n        auto one = terminal[0];\n        std::size_t\
    \ v = 0;\n        const auto s = words[i];\n        for (std::size_t j = 0; j\
    \ < s.size(); ++j) {\n            const auto a = static_cast<unsigned char>(s[j]),\
    \ b = static_cast<unsigned char>(s[s.size() - 1 - j]);\n            const auto\
    \ [it, fresh] = child.try_emplace(Key{v, (unsigned(a) << 8) | b}, terminal.size());\n\
    \            v = it->second;\n            if (fresh) terminal.emplace_back();\n\
    \            one.count += terminal[v].count;\n            if (terminal[v].earliest\
    \ && (!one.earliest || *terminal[v].earliest < *one.earliest))\n             \
    \   one.earliest = terminal[v].earliest;\n        }\n        results.push_back(one);\n\
    \        ++terminal[v].count;\n        if (!terminal[v].earliest) terminal[v].earliest\
    \ = i;\n    }\n    return results;\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/string/RepeatedSubstringProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubstringProfile.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/string/SuffixIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\n\
    #line 6 \"daily/string/SuffixIndex.hpp\"\n#include <concepts>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 16 \"daily/string/RepeatedSubstringProfile.hpp\"\
    \n\nnamespace eez::daily {\n\nclass RepeatedSubstringProfile {\n    struct Candidate\
    \ { int rank = 0, length = 0; };\n    std::vector<int> suffixes_;\n    std::vector<Candidate>\
    \ best_;\n    static void improve(Candidate& a, Candidate b) {\n        if (b.length\
    \ > a.length || (b.length == a.length && b.rank < a.rank)) a = b;\n    }\n   \
    \ void build(const SuffixIndex& idx) {\n        const int n = idx.size();\n  \
    \      const auto sa = idx.suffix_array(), lcp = idx.adjacent_lcp();\n       \
    \ suffixes_.assign(sa.begin(), sa.end());\n        best_.resize(std::size_t(n)\
    \ + 1);\n        if (!n) return;\n        best_[1] = {idx.rank(0), n};\n     \
    \   std::vector<int> edges(lcp.size()), left(n);\n        std::iota(edges.begin(),\
    \ edges.end(), 0);\n        std::iota(left.begin(), left.end(), 0);\n        std::sort(edges.begin(),\
    \ edges.end(), [&](int a, int b) { return lcp[a] > lcp[b]; });\n        UnionFind\
    \ dsu(static_cast<std::uint32_t>(n));\n        for (int i : edges) {\n       \
    \     if (!lcp[i]) break;\n            const int a = dsu.leader(i), b = dsu.leader(i\
    \ + 1);\n            if (a == b) continue;\n            const int start = std::min(left[a],\
    \ left[b]);\n            dsu.merge(a, b);\n            left[dsu.leader(a)] = start;\n\
    \            improve(best_[dsu.size(a)], {start, lcp[i]});\n        }\n      \
    \  for (int k = n; k > 1; --k) improve(best_[k - 1], best_[k]);\n    }\npublic:\n\
    \    explicit RepeatedSubstringProfile(std::string_view s) { build(SuffixIndex(s));\
    \ }\n    template<std::integral T, std::size_t E>\n    explicit RepeatedSubstringProfile(std::span<T,\
    \ E> s) { build(SuffixIndex(s)); }\n\n    // Lexicographically smallest longest\
    \ nonempty substring with at least k occurrences.\n    std::optional<std::pair<int,\
    \ int>> query(std::size_t k) const {\n        if (!k) throw std::invalid_argument(\"\
    at least one occurrence required\");\n        if (k >= best_.size() || !best_[k].length)\
    \ return std::nullopt;\n        const auto [rank, len] = best_[k];\n        const\
    \ int start = suffixes_[rank];\n        return std::pair{start, start + len};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 7 \"tests/daily_text_cover_and_fuzzy.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_text_cover_and_fuzzy.cpp\"\n#include\
    \ <map>\n#line 13 \"tests/daily_text_cover_and_fuzzy.cpp\"\n#include <random>\n\
    #line 15 \"tests/daily_text_cover_and_fuzzy.cpp\"\n#include <string>\n#line 19\
    \ \"tests/daily_text_cover_and_fuzzy.cpp\"\nusing namespace eez::daily;\n\nstatic\
    \ std::string word(std::mt19937& g, unsigned n, unsigned k, unsigned base = 0)\
    \ {\n    std::string s(n, '\\0');\n    for (char& c : s) c = char(base + g() %\
    \ k);\n    return s;\n}\n\nstatic void covers(std::string_view s) {\n    const\
    \ PrefixCoverIndex index(s);\n    std::vector<std::size_t> lengths;\n    if (s.empty())\
    \ lengths.push_back(0);\n    for (std::size_t k = 1; k <= s.size(); ++k) {\n \
    \       std::vector<bool> used(s.size());\n        std::vector<std::size_t> where;\n\
    \        for (std::size_t i = 0; i + k <= s.size(); ++i) if (s.substr(i, k) ==\
    \ s.substr(0, k)) {\n            where.push_back(i);\n            for (std::size_t\
    \ p = i; p < i + k; ++p) used[p] = true;\n        }\n        const bool good =\
    \ std::all_of(used.begin(), used.end(), [](bool x) { return x; });\n        if\
    \ (good) lengths.push_back(k);\n        assert(good == index.is_cover(k));\n \
    \       assert(where == index.occurrences(k));\n    }\n    assert(std::equal(lengths.begin(),\
    \ lengths.end(), index.cover_lengths().begin(), index.cover_lengths().end()));\n\
    \    assert(index.shortest_cover() == lengths.front());\n}\n\nstatic std::size_t\
    \ distance(std::string_view a, std::string_view b) {\n    std::vector<std::vector<std::size_t>>\
    \ dp(a.size() + 1, std::vector<std::size_t>(b.size() + 1));\n    std::iota(dp[0].begin(),\
    \ dp[0].end(), std::size_t{0});\n    for (std::size_t i = 1; i <= a.size(); ++i)\
    \ {\n        dp[i][0] = i;\n        for (std::size_t j = 1; j <= b.size(); ++j)\n\
    \            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j\
    \ - 1] + (a[i-1] != b[j-1])});\n    }\n    return dp.back().back();\n}\n\nint\
    \ main() {\n    std::mt19937 g(6902328);\n    for (unsigned n = 0; n <= 12; ++n)\n\
    \        for (unsigned mask = 0; mask < (1u << n); ++mask) {\n            std::string\
    \ s(n, '\\0');\n            for (unsigned j = 0; j < n; ++j) s[j] = char(mask\
    \ >> j & 1);\n            covers(s);\n        }\n    for (int t = 0; t < 2300;\
    \ ++t) {\n        const auto s = word(g, g() % 44, g() % 6 + 1, t % 2 ? 247 :\
    \ 0);\n        covers(s);\n        const RepeatedSubstringProfile index(s);\n\
    \        std::map<std::string_view, std::size_t> freq;\n        const std::string_view\
    \ v(s);\n        for (std::size_t i = 0; i < s.size(); ++i)\n            for (std::size_t\
    \ j = i + 1; j <= s.size(); ++j) ++freq[v.substr(i, j - i)];\n        for (std::size_t\
    \ k = 1; k <= s.size() + 1; ++k) {\n            std::optional<std::string_view>\
    \ chosen;\n            for (const auto& [key, count] : freq)\n               \
    \ if (count >= k && (!chosen || key.size() > chosen->size())) chosen = key;\n\
    \            const auto got = index.query(k);\n            assert(got.has_value()\
    \ == chosen.has_value());\n            if (got) assert(v.substr(got->first, got->second\
    \ - got->first) == *chosen);\n        }\n    }\n    for (int t = 0; t < 3500;\
    \ ++t) {\n        std::vector<std::string> words(g() % 40);\n        std::vector<std::string_view>\
    \ view;\n        const unsigned base = t % 2 ? 250 : 0;\n        for (auto& w\
    \ : words) { w = word(g, g() % 11, 4, base); view.emplace_back(w); }\n       \
    \ const auto got = prefix_suffix_pairs(view);\n        for (std::size_t i = 0;\
    \ i < words.size(); ++i) {\n            std::size_t n = 0;\n            std::optional<std::size_t>\
    \ first;\n            for (std::size_t j = 0; j < i; ++j)\n                if\
    \ (view[i].starts_with(view[j]) && view[i].ends_with(view[j])) {\n           \
    \         if (!n) first = j;\n                    ++n;\n                }\n  \
    \          assert(got[i].count == n && got[i].earliest == first);\n        }\n\
    \        const ApproximateDictionary dict(view);\n        const auto p = word(g,\
    \ g() % 17, 4, base);\n        for (auto cap : {std::size_t(g() % 8), std::size_t(g()\
    \ % 3), std::numeric_limits<std::size_t>::max()}) {\n            auto got = dict.within(p,\
    \ cap);\n            std::vector<std::pair<std::size_t, std::size_t>> expected,\
    \ actual;\n            for (std::size_t i = 0; i < words.size(); ++i) {\n    \
    \            const auto d = distance(view[i], p);\n                if (d <= cap)\
    \ expected.emplace_back(i, d);\n            }\n            std::sort(expected.begin(),\
    \ expected.end(), [&](const auto& a, const auto& b) {\n                return\
    \ view[a.first] == view[b.first] ? a.first < b.first : view[a.first] < view[b.first];\n\
    \            });\n            for (auto [id, d] : got) actual.emplace_back(id,\
    \ d);\n            assert(actual == expected);\n        }\n    }\n    for (int\
    \ t = 0; t < 800; ++t) {\n        auto a = word(g, g() % 400, 2, '0'), b = word(g,\
    \ g() % 400, 2, '0');\n        PackedBinaryHamming pa(a), pb(b);\n        for\
    \ (int rep = 0; rep < 109; ++rep) {\n            auto& s = rep % 2 ? a : b;\n\
    \            auto& x = rep % 2 ? pa : pb;\n            if (!s.empty() && rep %\
    \ 3 != 0) {\n                const auto i = g() % s.size();\n                if\
    \ (rep % 11) { x.flip(i); s[i] = s[i] == '0' ? '1' : '0'; }\n                else\
    \ { s[i] = char('0' + g() % 2); x.set(i, s[i] == '1'); }\n                assert(x.get(i)\
    \ == (s[i] == '1'));\n            }\n            const auto& other = rep % 7 ?\
    \ b : a;\n            const auto& y = rep % 7 ? pb : pa;\n            const auto\
    \ l = g() % (a.size() + 1), r = g() % (other.size() + 1);\n            const auto\
    \ n = g() % (1 + std::min(a.size() - l, other.size() - r));\n            std::vector<std::size_t>\
    \ mismatch;\n            for (std::size_t k = 0; k < n; ++k) if (a[l + k] != other[r\
    \ + k]) mismatch.push_back(k);\n            assert(pa.distance(l, y, r, n) ==\
    \ mismatch.size());\n            assert(pa.mismatches(l, y, r, n) == mismatch);\n\
    \            const auto first = pa.first_mismatch(l, y, r, n);\n            assert(first.has_value()\
    \ == !mismatch.empty());\n            if (first) assert(*first == mismatch.front());\n\
    \        }\n    }\n    {\n        const std::string text(240000, 'a');\n     \
    \   const auto view = std::string_view(text);\n        const PrefixCoverIndex\
    \ covers(view);\n        assert(covers.cover_lengths().size() == text.size() &&\
    \ covers.shortest_cover() == 1);\n        const RepeatedSubstringProfile repeated(view);\n\
    \        const auto answer = repeated.query(text.size() - 1);\n        assert(answer\
    \ && answer->second - answer->first == 2);\n        const std::string_view words[]{view,\
    \ view, view.substr(1)};\n        const ApproximateDictionary dict(words);\n \
    \       const auto got = dict.within(view, 1);\n        assert(got.size() == 3\
    \ && got[0].id == 2 && got[0].distance == 1 && got[2].distance == 0);\n      \
    \  PackedBinaryHamming x(3000000, true), y(3000050);\n        assert(x.distance(17,\
    \ y, 37, 2999983) == 2999983);\n        assert(x.first_mismatch(17, y, 37, 2999983)\
    \ == 0);\n    }\n}\n"
  code: "#include \"../daily/string/ApproximateDictionary.hpp\"\n#include \"../daily/string/PackedBinaryHamming.hpp\"\
    \n#include \"../daily/string/PrefixCoverIndex.hpp\"\n#include \"../daily/string/PrefixSuffixPairs.hpp\"\
    \n#include \"../daily/string/RepeatedSubstringProfile.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#include <span>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\nusing\
    \ namespace eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned n,\
    \ unsigned k, unsigned base = 0) {\n    std::string s(n, '\\0');\n    for (char&\
    \ c : s) c = char(base + g() % k);\n    return s;\n}\n\nstatic void covers(std::string_view\
    \ s) {\n    const PrefixCoverIndex index(s);\n    std::vector<std::size_t> lengths;\n\
    \    if (s.empty()) lengths.push_back(0);\n    for (std::size_t k = 1; k <= s.size();\
    \ ++k) {\n        std::vector<bool> used(s.size());\n        std::vector<std::size_t>\
    \ where;\n        for (std::size_t i = 0; i + k <= s.size(); ++i) if (s.substr(i,\
    \ k) == s.substr(0, k)) {\n            where.push_back(i);\n            for (std::size_t\
    \ p = i; p < i + k; ++p) used[p] = true;\n        }\n        const bool good =\
    \ std::all_of(used.begin(), used.end(), [](bool x) { return x; });\n        if\
    \ (good) lengths.push_back(k);\n        assert(good == index.is_cover(k));\n \
    \       assert(where == index.occurrences(k));\n    }\n    assert(std::equal(lengths.begin(),\
    \ lengths.end(), index.cover_lengths().begin(), index.cover_lengths().end()));\n\
    \    assert(index.shortest_cover() == lengths.front());\n}\n\nstatic std::size_t\
    \ distance(std::string_view a, std::string_view b) {\n    std::vector<std::vector<std::size_t>>\
    \ dp(a.size() + 1, std::vector<std::size_t>(b.size() + 1));\n    std::iota(dp[0].begin(),\
    \ dp[0].end(), std::size_t{0});\n    for (std::size_t i = 1; i <= a.size(); ++i)\
    \ {\n        dp[i][0] = i;\n        for (std::size_t j = 1; j <= b.size(); ++j)\n\
    \            dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j\
    \ - 1] + (a[i-1] != b[j-1])});\n    }\n    return dp.back().back();\n}\n\nint\
    \ main() {\n    std::mt19937 g(6902328);\n    for (unsigned n = 0; n <= 12; ++n)\n\
    \        for (unsigned mask = 0; mask < (1u << n); ++mask) {\n            std::string\
    \ s(n, '\\0');\n            for (unsigned j = 0; j < n; ++j) s[j] = char(mask\
    \ >> j & 1);\n            covers(s);\n        }\n    for (int t = 0; t < 2300;\
    \ ++t) {\n        const auto s = word(g, g() % 44, g() % 6 + 1, t % 2 ? 247 :\
    \ 0);\n        covers(s);\n        const RepeatedSubstringProfile index(s);\n\
    \        std::map<std::string_view, std::size_t> freq;\n        const std::string_view\
    \ v(s);\n        for (std::size_t i = 0; i < s.size(); ++i)\n            for (std::size_t\
    \ j = i + 1; j <= s.size(); ++j) ++freq[v.substr(i, j - i)];\n        for (std::size_t\
    \ k = 1; k <= s.size() + 1; ++k) {\n            std::optional<std::string_view>\
    \ chosen;\n            for (const auto& [key, count] : freq)\n               \
    \ if (count >= k && (!chosen || key.size() > chosen->size())) chosen = key;\n\
    \            const auto got = index.query(k);\n            assert(got.has_value()\
    \ == chosen.has_value());\n            if (got) assert(v.substr(got->first, got->second\
    \ - got->first) == *chosen);\n        }\n    }\n    for (int t = 0; t < 3500;\
    \ ++t) {\n        std::vector<std::string> words(g() % 40);\n        std::vector<std::string_view>\
    \ view;\n        const unsigned base = t % 2 ? 250 : 0;\n        for (auto& w\
    \ : words) { w = word(g, g() % 11, 4, base); view.emplace_back(w); }\n       \
    \ const auto got = prefix_suffix_pairs(view);\n        for (std::size_t i = 0;\
    \ i < words.size(); ++i) {\n            std::size_t n = 0;\n            std::optional<std::size_t>\
    \ first;\n            for (std::size_t j = 0; j < i; ++j)\n                if\
    \ (view[i].starts_with(view[j]) && view[i].ends_with(view[j])) {\n           \
    \         if (!n) first = j;\n                    ++n;\n                }\n  \
    \          assert(got[i].count == n && got[i].earliest == first);\n        }\n\
    \        const ApproximateDictionary dict(view);\n        const auto p = word(g,\
    \ g() % 17, 4, base);\n        for (auto cap : {std::size_t(g() % 8), std::size_t(g()\
    \ % 3), std::numeric_limits<std::size_t>::max()}) {\n            auto got = dict.within(p,\
    \ cap);\n            std::vector<std::pair<std::size_t, std::size_t>> expected,\
    \ actual;\n            for (std::size_t i = 0; i < words.size(); ++i) {\n    \
    \            const auto d = distance(view[i], p);\n                if (d <= cap)\
    \ expected.emplace_back(i, d);\n            }\n            std::sort(expected.begin(),\
    \ expected.end(), [&](const auto& a, const auto& b) {\n                return\
    \ view[a.first] == view[b.first] ? a.first < b.first : view[a.first] < view[b.first];\n\
    \            });\n            for (auto [id, d] : got) actual.emplace_back(id,\
    \ d);\n            assert(actual == expected);\n        }\n    }\n    for (int\
    \ t = 0; t < 800; ++t) {\n        auto a = word(g, g() % 400, 2, '0'), b = word(g,\
    \ g() % 400, 2, '0');\n        PackedBinaryHamming pa(a), pb(b);\n        for\
    \ (int rep = 0; rep < 109; ++rep) {\n            auto& s = rep % 2 ? a : b;\n\
    \            auto& x = rep % 2 ? pa : pb;\n            if (!s.empty() && rep %\
    \ 3 != 0) {\n                const auto i = g() % s.size();\n                if\
    \ (rep % 11) { x.flip(i); s[i] = s[i] == '0' ? '1' : '0'; }\n                else\
    \ { s[i] = char('0' + g() % 2); x.set(i, s[i] == '1'); }\n                assert(x.get(i)\
    \ == (s[i] == '1'));\n            }\n            const auto& other = rep % 7 ?\
    \ b : a;\n            const auto& y = rep % 7 ? pb : pa;\n            const auto\
    \ l = g() % (a.size() + 1), r = g() % (other.size() + 1);\n            const auto\
    \ n = g() % (1 + std::min(a.size() - l, other.size() - r));\n            std::vector<std::size_t>\
    \ mismatch;\n            for (std::size_t k = 0; k < n; ++k) if (a[l + k] != other[r\
    \ + k]) mismatch.push_back(k);\n            assert(pa.distance(l, y, r, n) ==\
    \ mismatch.size());\n            assert(pa.mismatches(l, y, r, n) == mismatch);\n\
    \            const auto first = pa.first_mismatch(l, y, r, n);\n            assert(first.has_value()\
    \ == !mismatch.empty());\n            if (first) assert(*first == mismatch.front());\n\
    \        }\n    }\n    {\n        const std::string text(240000, 'a');\n     \
    \   const auto view = std::string_view(text);\n        const PrefixCoverIndex\
    \ covers(view);\n        assert(covers.cover_lengths().size() == text.size() &&\
    \ covers.shortest_cover() == 1);\n        const RepeatedSubstringProfile repeated(view);\n\
    \        const auto answer = repeated.query(text.size() - 1);\n        assert(answer\
    \ && answer->second - answer->first == 2);\n        const std::string_view words[]{view,\
    \ view, view.substr(1)};\n        const ApproximateDictionary dict(words);\n \
    \       const auto got = dict.within(view, 1);\n        assert(got.size() == 3\
    \ && got[0].id == 2 && got[0].distance == 1 && got[2].distance == 0);\n      \
    \  PackedBinaryHamming x(3000000, true), y(3000050);\n        assert(x.distance(17,\
    \ y, 37, 2999983) == 2999983);\n        assert(x.first_mismatch(17, y, 37, 2999983)\
    \ == 0);\n    }\n}\n"
  dependsOn:
  - daily/string/ApproximateDictionary.hpp
  - daily/string/PackedBinaryHamming.hpp
  - daily/string/PrefixCoverIndex.hpp
  - daily/string/ZAlgorithm.hpp
  - daily/string/PrefixSuffixPairs.hpp
  - daily/string/RepeatedSubstringProfile.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/daily_text_cover_and_fuzzy.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_cover_and_fuzzy.cpp
layout: document
redirect_from:
- /library/tests/daily_text_cover_and_fuzzy.cpp
- /library/tests/daily_text_cover_and_fuzzy.cpp.html
title: tests/daily_text_cover_and_fuzzy.cpp
---
