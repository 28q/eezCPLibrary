---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  - icon: ':warning:'
    path: daily/string/FMIndex.hpp
    title: "FM-index\u306B\u3088\u308B\u30D0\u30A4\u30C8\u5217\u306E\u7167\u5408\u3068\
      \u51FA\u73FE\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/string/OrderPreservingMatching.hpp
    title: "\u5927\u5C0F\u95A2\u4FC2\u30FB\u7B49\u53F7\u95A2\u4FC2\u3092\u4FDD\u3064\
      \u9023\u7D9A\u90E8\u5206\u5217\u306E\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/ShortestAbsentSubsequence.hpp
    title: "\u90E8\u5206\u5217\u3068\u3057\u3066\u73FE\u308C\u306A\u3044\u6700\u77ED\
      \u5217"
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
  bundledCode: "#line 2 \"daily/string/FMIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/FMIndex.hpp.html\n\
    #line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\n\nclass StaticBitVector\
    \ {\n    std::size_t n_;\n    std::vector<std::uint64_t> words_;\n    std::vector<std::size_t>\
    \ prefix_;\n\n    static std::uint64_t mask(std::size_t n) {\n        return n\
    \ == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) - 1;\n    }\n\npublic:\n\
    \    explicit StaticBitVector(const std::vector<bool>& bits)\n        : n_(bits.size()),\
    \ words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size() + 1) {\n        for\
    \ (std::size_t i = 0; i < n_; ++i)\n            if (bits[i]) words_[i / 64] |=\
    \ std::uint64_t(1) << (i % 64);\n        for (std::size_t i = 0; i < words_.size();\
    \ ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#line 6 \"daily/string/SuffixIndex.hpp\"\n#include <concepts>\n#line 9 \"daily/string/SuffixIndex.hpp\"\
    \n#include <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/FMIndex.hpp\"\n\
    #include <array>\n#line 11 \"daily/string/FMIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass FMIndex {\n    struct Level {\n        StaticBitVector bits;\n  \
    \      std::size_t zeros;\n        std::size_t step(std::size_t row, bool bit)\
    \ const {\n            return (bit ? zeros : 0) + bits.rank(row, bit);\n     \
    \   }\n    };\n    std::array<std::size_t, 257> less_{};\n    std::vector<Level>\
    \ levels_;\n    StaticBitVector sampled_{std::vector<bool>{}};\n    std::vector<std::size_t>\
    \ values_;\n    std::size_t n_;\n\n    std::size_t rank(unsigned c, std::size_t\
    \ r) const {\n        std::size_t l = 0;\n        unsigned bit = 9;\n        for\
    \ (const auto& level : levels_) {\n            const bool b = (c >> --bit) & 1;\n\
    \            l = level.step(l, b);\n            r = level.step(r, b);\n      \
    \  }\n        return r - l;\n    }\n    std::size_t lf(std::size_t row) const\
    \ {\n        unsigned c = 0;\n        std::size_t first = 0;\n        for (const\
    \ auto& level : levels_) {\n            const bool b = level.bits.get(row);\n\
    \            c = c * 2 + b;\n            first = level.step(first, b);\n     \
    \       row = level.step(row, b);\n        }\n        return less_[c] + (row -\
    \ first);\n    }\npublic:\n    // An implicit distinct sentinel is smaller than\
    \ every possible byte.\n    explicit FMIndex(std::string_view s, std::size_t period\
    \ = 32) : n_(s.size()) {\n        if (!period) throw std::invalid_argument(\"\
    FM sample period must be positive\");\n        const SuffixIndex sa(s);\n    \
    \    std::vector<unsigned short> a(n_ + 1), next(n_ + 1);\n        std::vector<bool>\
    \ marks(n_ + 1), bits(n_ + 1);\n        const auto set = [&](std::size_t row,\
    \ std::size_t pos) {\n            a[row] = pos ? static_cast<unsigned char>(s[pos\
    \ - 1]) + 1u : 0u;\n            ++less_[a[row]];\n            if (pos % period\
    \ == 0) {\n                marks[row] = true;\n                values_.push_back(pos);\n\
    \            }\n        };\n        set(0, n_);\n        const auto order = sa.suffix_array();\n\
    \        for (std::size_t i = 0; i < n_; ++i) set(i + 1, order[i]);\n        sampled_\
    \ = StaticBitVector(marks);\n        for (std::size_t sum = 0; auto& c : less_)\
    \ {\n            const auto count = c;\n            c = sum;\n            sum\
    \ += count;\n        }\n        levels_.reserve(9);\n        for (unsigned bit\
    \ = 9; bit-- > 0;) {\n            std::size_t z = 0;\n            for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n                bits[i] = (a[i] >> bit) & 1;\n\
    \                z += !bits[i];\n            }\n            levels_.push_back({StaticBitVector(bits),\
    \ z});\n            for (std::size_t i = 0, l = 0, r = z; i < a.size(); ++i)\n\
    \                next[bits[i] ? r++ : l++] = a[i];\n            a.swap(next);\n\
    \        }\n    }\n    std::size_t size() const { return n_; }\n    std::pair<std::size_t,\
    \ std::size_t> interval(std::string_view p) const {\n        std::size_t l = 0,\
    \ r = n_ + 1;\n        for (std::size_t i = p.size(); i > 0 && l < r; --i) {\n\
    \            const unsigned c = static_cast<unsigned char>(p[i - 1]) + 1u;\n \
    \           l = less_[c] + rank(c, l);\n            r = less_[c] + rank(c, r);\n\
    \        }\n        return {l, r};\n    }\n    std::size_t count(std::string_view\
    \ p) const {\n        const auto [l, r] = interval(p);\n        return r - l;\n\
    \    }\n    std::size_t locate(std::size_t row) const {\n        if (row > n_)\
    \ throw std::out_of_range(\"FM row outside index\");\n        std::size_t delta\
    \ = 0;\n        while (!sampled_.get(row)) {\n            row = lf(row);\n   \
    \         ++delta;\n        }\n        return values_[sampled_.rank(row)] + delta;\n\
    \    }\n    std::vector<std::size_t> occurrences(std::string_view p) const {\n\
    \        const auto [l, r] = interval(p);\n        std::vector<std::size_t> out;\n\
    \        out.reserve(r - l);\n        for (auto row = l; row < r; ++row) out.push_back(locate(row));\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/OrderPreservingMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/OrderPreservingMatching.hpp.html\n\
    #line 4 \"daily/string/OrderPreservingMatching.hpp\"\n#include <functional>\n\
    #include <iterator>\n#line 7 \"daily/string/OrderPreservingMatching.hpp\"\n#include\
    \ <set>\n#line 9 \"daily/string/OrderPreservingMatching.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Find windows with the same pairwise <, =, > relations as the pattern.\n\
    template<class Text, class Pattern, class Compare = std::less<>>\nstd::vector<std::size_t>\
    \ order_preserving_occurrences(const Text& text, const Pattern& pattern,\n   \
    \                                                    Compare cmp = {}) {\n   \
    \ const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n    \
    \    std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(), out.end(),\
    \ std::size_t{0});\n        return out;\n    }\n    if (m > n) return {};\n  \
    \  struct Bound { std::size_t lower, upper, equal; };\n    std::vector<Bound>\
    \ bounds(m, {m, m, m});\n    const auto less_at = [&](std::size_t i, std::size_t\
    \ j) { return cmp(pattern[i], pattern[j]); };\n    std::set<std::size_t, decltype(less_at)>\
    \ seen(less_at);\n    for (std::size_t i = 0; i < m; ++i) {\n        const auto\
    \ it = seen.lower_bound(i);\n        if (it != seen.end() && !less_at(i, *it))\
    \ {\n            bounds[i].equal = *it;\n        } else {\n            if (it\
    \ != seen.end()) bounds[i].upper = *it;\n            if (it != seen.begin()) bounds[i].lower\
    \ = *std::prev(it);\n            seen.insert(it, i);\n        }\n    }\n    const\
    \ auto fits = [&](const auto& seq, std::size_t i, std::size_t k) {\n        const\
    \ auto [lo, hi, eq] = bounds[k];\n        const auto start = i - k;\n        if\
    \ (eq != m) return !cmp(seq[i], seq[start + eq]) && !cmp(seq[start + eq], seq[i]);\n\
    \        return (lo == m || cmp(seq[start + lo], seq[i])) &&\n               (hi\
    \ == m || cmp(seq[i], seq[start + hi]));\n    };\n    std::vector<std::size_t>\
    \ pi(m), out;\n    for (std::size_t i = 1, k = 0; i < m; ++i) {\n        while\
    \ (k && !fits(pattern, i, k)) k = pi[k - 1];\n        if (fits(pattern, i, k))\
    \ ++k;\n        pi[i] = k;\n    }\n    for (std::size_t i = 0, k = 0; i < n; ++i)\
    \ {\n        while (k && !fits(text, i, k)) k = pi[k - 1];\n        if (fits(text,\
    \ i, k)) ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n\
    \            k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/ShortestAbsentSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubsequence.hpp.html\n\
    #line 8 \"daily/string/ShortestAbsentSubsequence.hpp\"\n#include <optional>\n\
    #line 11 \"daily/string/ShortestAbsentSubsequence.hpp\"\n#include <string>\n#line\
    \ 13 \"daily/string/ShortestAbsentSubsequence.hpp\"\n#include <type_traits>\n\
    #line 16 \"daily/string/ShortestAbsentSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Alphabet is treated as a set. Return nullopt if it is empty.\ntemplate<std::integral\
    \ T, std::integral U, std::size_t E, std::size_t F>\n    requires std::same_as<std::remove_cv_t<T>,\
    \ std::remove_cv_t<U>>\nstd::optional<std::vector<std::remove_cv_t<T>>>\nshortest_absent_subsequence(std::span<T,\
    \ E> text, std::span<U, F> alphabet) {\n    using V = std::remove_cv_t<T>;\n \
    \   const std::size_t n = text.size();\n    if (n == std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"text too large\");\n    std::vector<V> symbols(alphabet.begin(),\
    \ alphabet.end());\n    std::sort(symbols.begin(), symbols.end());\n    symbols.erase(std::unique(symbols.begin(),\
    \ symbols.end()), symbols.end());\n    if (symbols.empty()) return std::nullopt;\n\
    \    std::vector<std::size_t> score(symbols.size()), next(symbols.size());\n \
    \   std::vector<std::size_t> length(n + 1, 1), jump(n + 1), choice(n + 1);\n \
    \   std::set<std::pair<std::size_t, std::size_t>> options;\n    for (std::size_t\
    \ i = 0; i < symbols.size(); ++i) options.emplace_hint(options.end(), 0, i);\n\
    \    for (std::size_t i = n; i > 0; --i) {\n        const auto at = std::lower_bound(symbols.begin(),\
    \ symbols.end(), text[i - 1]);\n        if (at != symbols.end() && *at == text[i\
    \ - 1]) {\n            const auto c = std::size_t(at - symbols.begin());\n   \
    \         options.erase({score[c], c});\n            score[c] = length[i];\n \
    \           next[c] = i;\n            options.emplace(score[c], c);\n        }\n\
    \        const auto [cost, c] = *options.begin();\n        length[i - 1] = cost\
    \ + 1;\n        choice[i - 1] = c;\n        jump[i - 1] = next[c];\n    }\n  \
    \  std::vector<V> out;\n    out.reserve(length.front());\n    for (std::size_t\
    \ i = 0;;) {\n        out.push_back(symbols[choice[i]]);\n        i = jump[i];\n\
    \        if (!i) break;\n    }\n    return out;\n}\n\ninline std::optional<std::string>\n\
    shortest_absent_subsequence(std::string_view text, std::string_view alphabet)\
    \ {\n    std::vector<unsigned char> a(text.begin(), text.end()), b(alphabet.begin(),\
    \ alphabet.end());\n    const auto out = shortest_absent_subsequence(std::span(a),\
    \ std::span(b));\n    if (!out) return std::nullopt;\n    return std::string(out->begin(),\
    \ out->end());\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/SuffixTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SuffixTree.hpp.html\n#line\
    \ 13 \"daily/string/SuffixTree.hpp\"\n\nnamespace eez::daily {\n\nclass SuffixTree\
    \ {\npublic:\n    struct Node {\n        int parent, depth, edge_begin, suffix_start,\
    \ rank_begin, rank_end;\n        std::vector<int> children;\n    };\nprivate:\n\
    \    std::vector<Node> nodes_;\n    std::vector<int> sa_, terminal_;\n    static\
    \ int checked_size(std::size_t n) {\n        if (n > std::size_t(std::numeric_limits<int>::max()\
    \ / 2 - 1))\n            throw std::length_error(\"suffix tree too large\");\n\
    \        return int(n);\n    }\n    void build(const SuffixIndex& index, int n)\
    \ {\n        sa_.reserve(std::size_t(n) + 1);\n        sa_.push_back(n);\n   \
    \     const auto nonempty = index.suffix_array(), lcp = index.adjacent_lcp();\n\
    \        sa_.insert(sa_.end(), nonempty.begin(), nonempty.end());\n        terminal_.resize(std::size_t(n)\
    \ + 1);\n        nodes_.push_back({-1, 0, 0, n, 0, 1, {}});\n        terminal_[n]\
    \ = 0;\n        std::vector<int> path{0};\n        for (int rank = 1; rank <=\
    \ n; ++rank) {\n            const int common = rank >= 2 ? lcp[rank - 2] : 0;\n\
    \            while (nodes_[path.back()].depth > common) path.pop_back();\n   \
    \         int p = path.back();\n            if (nodes_[p].depth < common) {\n\
    \                const int child = nodes_[p].children.back(), mid = int(nodes_.size());\n\
    \                const int edge = nodes_[child].edge_begin, offset = common -\
    \ nodes_[p].depth;\n                nodes_[p].children.back() = mid;\n       \
    \         nodes_[child].parent = mid;\n                nodes_[child].edge_begin\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"tests/daily_text_indices.cpp\"\
    \n#include <climits>\n#line 11 \"tests/daily_text_indices.cpp\"\n#include <queue>\n\
    #include <random>\n#line 17 \"tests/daily_text_indices.cpp\"\nusing namespace\
    \ eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned n, unsigned\
    \ k, unsigned offset = 0) {\n    std::string s(n, '\\0');\n    for (char& c :\
    \ s) c = char(offset + g() % k);\n    return s;\n}\n\nstatic std::vector<int>\
    \ naive_sa(std::string_view s) {\n    std::vector<int> suffixes(s.size() + 1);\n\
    \    std::iota(suffixes.begin(), suffixes.end(), 0);\n    std::sort(suffixes.begin(),\
    \ suffixes.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });\n\
    \    return suffixes;\n}\n\ntemplate<class Compare, class Text, class Pattern>\n\
    static std::vector<std::size_t> naive_opm(const Text& t, const Pattern& p, Compare\
    \ cmp) {\n    std::vector<std::size_t> out;\n    for (std::size_t s = 0; s + p.size()\
    \ <= t.size(); ++s) {\n        bool ok = true;\n        for (std::size_t i = 0;\
    \ i < p.size(); ++i)\n            for (std::size_t j = 0; j < p.size(); ++j)\n\
    \                ok &= cmp(t[s + i], t[s + j]) == cmp(p[i], p[j]);\n        if\
    \ (ok) out.push_back(s);\n    }\n    return out;\n}\n\nstatic std::optional<std::string>\
    \ absent_oracle(std::string_view text, std::string alphabet) {\n    if (alphabet.empty())\
    \ return std::nullopt;\n    std::sort(alphabet.begin(), alphabet.end(), [](unsigned\
    \ char a, unsigned char b) { return a < b; });\n    alphabet.erase(std::unique(alphabet.begin(),\
    \ alphabet.end()), alphabet.end());\n    const auto contained = [&](std::string_view\
    \ s) {\n        std::size_t i = 0;\n        for (char c : text) if (i < s.size()\
    \ && c == s[i]) ++i;\n        return i == s.size();\n    };\n    std::queue<std::string>\
    \ q;\n    q.push(\"\");\n    while (true) {\n        auto s = q.front(); q.pop();\n\
    \        if (!contained(s)) return s;\n        for (char c : alphabet) q.push(s\
    \ + c);\n    }\n}\n\nint main() {\n    std::mt19937 g(167499);\n    for (int t\
    \ = 0; t < 2800; ++t) {\n        const auto s = word(g, g() % 90, 1 + g() % 40,\
    \ t % 2 ? 214 : 0);\n        const auto expected = naive_sa(s);\n        const\
    \ SuffixTree tree(s);\n        const auto sa = tree.suffix_array();\n        assert(std::equal(sa.begin(),\
    \ sa.end(), expected.begin(), expected.end()));\n        const auto ns = tree.nodes();\n\
    \        assert(ns.size() <= 2 * s.size() + 1);\n        for (std::size_t v =\
    \ 0; v < ns.size(); ++v) {\n            const auto& nd = ns[v];\n            std::string\
    \ path;\n            for (int p = int(v); p != 0; p = ns[p].parent) {\n      \
    \          const auto [l, r] = tree.edge(p);\n                assert(0 <= l &&\
    \ l < r && r <= int(s.size()));\n                path.insert(0, s.substr(l, r\
    \ - l));\n                if (p == int(v)) assert(r - l == nd.depth - ns[nd.parent].depth);\n\
    \            }\n            assert(path.size() == std::size_t(nd.depth));\n  \
    \          if (nd.suffix_start >= 0) {\n                assert(tree.suffix_node(nd.suffix_start)\
    \ == int(v));\n                assert(path == s.substr(nd.suffix_start));\n  \
    \          } else assert(nd.children.size() >= 2);\n            for (std::size_t\
    \ i = 1; i < nd.children.size(); ++i)\n                assert(static_cast<unsigned\
    \ char>(s[ns[nd.children[i - 1]].edge_begin]) <\n                       static_cast<unsigned\
    \ char>(s[ns[nd.children[i]].edge_begin]));\n            for (std::size_t k =\
    \ 0; k < expected.size(); ++k) {\n                const bool in = int(k) >= nd.rank_begin\
    \ && int(k) < nd.rank_end;\n                assert(s.substr(expected[k]).starts_with(path)\
    \ == in);\n            }\n        }\n        const FMIndex fm(s, 1 + g() % 120);\n\
    \        for (std::size_t row = 0; row < expected.size(); ++row) assert(fm.locate(row)\
    \ == std::size_t(expected[row]));\n        for (int i = 0; i < 24; ++i) {\n  \
    \          const auto p = i % 2 == 0 || s.empty() ? word(g, g() % 9, 4, t % 2\
    \ ? 214 : 0)\n                                                  : s.substr(g()\
    \ % s.size(), g() % 12);\n            std::vector<std::size_t> hits;\n       \
    \     for (auto j : expected) if (s.substr(j).starts_with(p)) hits.push_back(j);\n\
    \            assert(fm.count(p) == hits.size());\n            assert(fm.occurrences(p)\
    \ == hits);\n        }\n    }\n    for (int t = 0; t < 14000; ++t) {\n       \
    \ const auto a = word(g, g() % 75, 1 + g() % 8, t % 2 ? 240 : 0);\n        const\
    \ auto p = word(g, g() % 30, 1 + g() % 8, t % 2 ? 0 : 240);\n        assert(order_preserving_occurrences(a,\
    \ p) == naive_opm(a, p, std::less<>{}));\n        std::vector<int> x(a.begin(),\
    \ a.end());\n        std::vector<long long> y(p.begin(), p.end());\n        const\
    \ auto cmp = [](auto b, auto c) { return (b & 3) > (c & 3); };\n        assert(order_preserving_occurrences(std::span(x),\
    \ std::span(y), cmp) == naive_opm(x, y, cmp));\n    }\n    for (int t = 0; t <\
    \ 13000; ++t) {\n        const auto a = word(g, g() % 12, 1 + g() % 4, t % 2 ?\
    \ 250 : 0);\n        const auto alpha = word(g, g() % 8, 1 + g() % 4, t % 2 ?\
    \ 250 : 0);\n        assert(shortest_absent_subsequence(a, alpha) == absent_oracle(a,\
    \ alpha));\n    }\n    {\n        const long long a[]{LLONG_MIN, LLONG_MAX, LLONG_MIN},\
    \ alphabet[]{LLONG_MAX, LLONG_MIN, LLONG_MAX};\n        const auto s = shortest_absent_subsequence(std::span(a),\
    \ std::span(alphabet));\n        assert(s && *s == (std::vector<long long>{LLONG_MAX,\
    \ LLONG_MAX}));\n        const SuffixTree tree{std::span(a)};\n        assert(tree.suffix_array()[0]\
    \ == 3 && tree.suffix_array()[1] == 2);\n        assert(!shortest_absent_subsequence(\"\
    abc\", \"\"));\n        constexpr unsigned n = 250000;\n        const std::string\
    \ repeated(n, char(255));\n        const FMIndex fm(repeated, 37);\n        assert(fm.count(std::string(10001,\
    \ char(255))) == 240000);\n        for (unsigned i = 0; i < n; i += 371) assert(fm.locate(i)\
    \ == n - i);\n        const auto absent = shortest_absent_subsequence(repeated,\
    \ repeated.substr(0, 1));\n        assert(absent && absent->size() == repeated.size()\
    \ + 1);\n        const SuffixTree dense(repeated);\n        assert(dense.nodes().size()\
    \ == n + 1 && dense.nodes()[0].rank_end == int(n + 1));\n    }\n}\n"
  code: "#include \"../daily/string/FMIndex.hpp\"\n#include \"../daily/string/OrderPreservingMatching.hpp\"\
    \n#include \"../daily/string/ShortestAbsentSubsequence.hpp\"\n#include \"../daily/string/SuffixTree.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <climits>\n\
    #include <cstddef>\n#include <numeric>\n#include <queue>\n#include <random>\n\
    #include <span>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    using namespace eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned\
    \ n, unsigned k, unsigned offset = 0) {\n    std::string s(n, '\\0');\n    for\
    \ (char& c : s) c = char(offset + g() % k);\n    return s;\n}\n\nstatic std::vector<int>\
    \ naive_sa(std::string_view s) {\n    std::vector<int> suffixes(s.size() + 1);\n\
    \    std::iota(suffixes.begin(), suffixes.end(), 0);\n    std::sort(suffixes.begin(),\
    \ suffixes.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });\n\
    \    return suffixes;\n}\n\ntemplate<class Compare, class Text, class Pattern>\n\
    static std::vector<std::size_t> naive_opm(const Text& t, const Pattern& p, Compare\
    \ cmp) {\n    std::vector<std::size_t> out;\n    for (std::size_t s = 0; s + p.size()\
    \ <= t.size(); ++s) {\n        bool ok = true;\n        for (std::size_t i = 0;\
    \ i < p.size(); ++i)\n            for (std::size_t j = 0; j < p.size(); ++j)\n\
    \                ok &= cmp(t[s + i], t[s + j]) == cmp(p[i], p[j]);\n        if\
    \ (ok) out.push_back(s);\n    }\n    return out;\n}\n\nstatic std::optional<std::string>\
    \ absent_oracle(std::string_view text, std::string alphabet) {\n    if (alphabet.empty())\
    \ return std::nullopt;\n    std::sort(alphabet.begin(), alphabet.end(), [](unsigned\
    \ char a, unsigned char b) { return a < b; });\n    alphabet.erase(std::unique(alphabet.begin(),\
    \ alphabet.end()), alphabet.end());\n    const auto contained = [&](std::string_view\
    \ s) {\n        std::size_t i = 0;\n        for (char c : text) if (i < s.size()\
    \ && c == s[i]) ++i;\n        return i == s.size();\n    };\n    std::queue<std::string>\
    \ q;\n    q.push(\"\");\n    while (true) {\n        auto s = q.front(); q.pop();\n\
    \        if (!contained(s)) return s;\n        for (char c : alphabet) q.push(s\
    \ + c);\n    }\n}\n\nint main() {\n    std::mt19937 g(167499);\n    for (int t\
    \ = 0; t < 2800; ++t) {\n        const auto s = word(g, g() % 90, 1 + g() % 40,\
    \ t % 2 ? 214 : 0);\n        const auto expected = naive_sa(s);\n        const\
    \ SuffixTree tree(s);\n        const auto sa = tree.suffix_array();\n        assert(std::equal(sa.begin(),\
    \ sa.end(), expected.begin(), expected.end()));\n        const auto ns = tree.nodes();\n\
    \        assert(ns.size() <= 2 * s.size() + 1);\n        for (std::size_t v =\
    \ 0; v < ns.size(); ++v) {\n            const auto& nd = ns[v];\n            std::string\
    \ path;\n            for (int p = int(v); p != 0; p = ns[p].parent) {\n      \
    \          const auto [l, r] = tree.edge(p);\n                assert(0 <= l &&\
    \ l < r && r <= int(s.size()));\n                path.insert(0, s.substr(l, r\
    \ - l));\n                if (p == int(v)) assert(r - l == nd.depth - ns[nd.parent].depth);\n\
    \            }\n            assert(path.size() == std::size_t(nd.depth));\n  \
    \          if (nd.suffix_start >= 0) {\n                assert(tree.suffix_node(nd.suffix_start)\
    \ == int(v));\n                assert(path == s.substr(nd.suffix_start));\n  \
    \          } else assert(nd.children.size() >= 2);\n            for (std::size_t\
    \ i = 1; i < nd.children.size(); ++i)\n                assert(static_cast<unsigned\
    \ char>(s[ns[nd.children[i - 1]].edge_begin]) <\n                       static_cast<unsigned\
    \ char>(s[ns[nd.children[i]].edge_begin]));\n            for (std::size_t k =\
    \ 0; k < expected.size(); ++k) {\n                const bool in = int(k) >= nd.rank_begin\
    \ && int(k) < nd.rank_end;\n                assert(s.substr(expected[k]).starts_with(path)\
    \ == in);\n            }\n        }\n        const FMIndex fm(s, 1 + g() % 120);\n\
    \        for (std::size_t row = 0; row < expected.size(); ++row) assert(fm.locate(row)\
    \ == std::size_t(expected[row]));\n        for (int i = 0; i < 24; ++i) {\n  \
    \          const auto p = i % 2 == 0 || s.empty() ? word(g, g() % 9, 4, t % 2\
    \ ? 214 : 0)\n                                                  : s.substr(g()\
    \ % s.size(), g() % 12);\n            std::vector<std::size_t> hits;\n       \
    \     for (auto j : expected) if (s.substr(j).starts_with(p)) hits.push_back(j);\n\
    \            assert(fm.count(p) == hits.size());\n            assert(fm.occurrences(p)\
    \ == hits);\n        }\n    }\n    for (int t = 0; t < 14000; ++t) {\n       \
    \ const auto a = word(g, g() % 75, 1 + g() % 8, t % 2 ? 240 : 0);\n        const\
    \ auto p = word(g, g() % 30, 1 + g() % 8, t % 2 ? 0 : 240);\n        assert(order_preserving_occurrences(a,\
    \ p) == naive_opm(a, p, std::less<>{}));\n        std::vector<int> x(a.begin(),\
    \ a.end());\n        std::vector<long long> y(p.begin(), p.end());\n        const\
    \ auto cmp = [](auto b, auto c) { return (b & 3) > (c & 3); };\n        assert(order_preserving_occurrences(std::span(x),\
    \ std::span(y), cmp) == naive_opm(x, y, cmp));\n    }\n    for (int t = 0; t <\
    \ 13000; ++t) {\n        const auto a = word(g, g() % 12, 1 + g() % 4, t % 2 ?\
    \ 250 : 0);\n        const auto alpha = word(g, g() % 8, 1 + g() % 4, t % 2 ?\
    \ 250 : 0);\n        assert(shortest_absent_subsequence(a, alpha) == absent_oracle(a,\
    \ alpha));\n    }\n    {\n        const long long a[]{LLONG_MIN, LLONG_MAX, LLONG_MIN},\
    \ alphabet[]{LLONG_MAX, LLONG_MIN, LLONG_MAX};\n        const auto s = shortest_absent_subsequence(std::span(a),\
    \ std::span(alphabet));\n        assert(s && *s == (std::vector<long long>{LLONG_MAX,\
    \ LLONG_MAX}));\n        const SuffixTree tree{std::span(a)};\n        assert(tree.suffix_array()[0]\
    \ == 3 && tree.suffix_array()[1] == 2);\n        assert(!shortest_absent_subsequence(\"\
    abc\", \"\"));\n        constexpr unsigned n = 250000;\n        const std::string\
    \ repeated(n, char(255));\n        const FMIndex fm(repeated, 37);\n        assert(fm.count(std::string(10001,\
    \ char(255))) == 240000);\n        for (unsigned i = 0; i < n; i += 371) assert(fm.locate(i)\
    \ == n - i);\n        const auto absent = shortest_absent_subsequence(repeated,\
    \ repeated.substr(0, 1));\n        assert(absent && absent->size() == repeated.size()\
    \ + 1);\n        const SuffixTree dense(repeated);\n        assert(dense.nodes().size()\
    \ == n + 1 && dense.nodes()[0].rank_end == int(n + 1));\n    }\n}\n"
  dependsOn:
  - daily/string/FMIndex.hpp
  - daily/data-structure/StaticBitVector.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/OrderPreservingMatching.hpp
  - daily/string/ShortestAbsentSubsequence.hpp
  - daily/string/SuffixTree.hpp
  isVerificationFile: false
  path: tests/daily_text_indices.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_indices.cpp
layout: document
redirect_from:
- /library/tests/daily_text_indices.cpp
- /library/tests/daily_text_indices.cpp.html
title: tests/daily_text_indices.cpp
---
