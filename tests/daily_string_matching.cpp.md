---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/HammingMatching.hpp
    title: "\u4E0D\u4E00\u81F4\u6570\u4E0A\u9650\u4ED8\u304D\u306E\u90E8\u5206\u6587\
      \u5B57\u5217\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/LexicographicSubsequence.hpp
    title: "\u9577\u3055\u6307\u5B9A\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\
      \u5927\u90E8\u5206\u5217"
  - icon: ':warning:'
    path: daily/string/StringSetLCP.hpp
    title: "\u6587\u5B57\u5217\u96C6\u5408\u306E\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u3068\u63A5\u982D\u8F9E\u30B0\u30EB\u30FC\u30D7"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':heavy_check_mark:'
    path: daily/string/WildcardMatching.hpp
    title: "\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u4ED8\u304D\u306E\u5B8C\u5168\
      \u4E00\u81F4"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/HammingMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#line 8 \"daily/string/SuffixIndex.hpp\"\
    \n#include <cstdint>\n#line 10 \"daily/string/SuffixIndex.hpp\"\n#include <numeric>\n\
    #include <span>\n#line 16 \"daily/string/SuffixIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n    std::vector<int>\
    \ sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n    std::vector<std::vector<int>>\
    \ top;\n\n    static int checked_size(std::size_t n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/HammingMatching.hpp\"\
    \n#include <optional>\n#line 11 \"daily/string/HammingMatching.hpp\"\n#include\
    \ <string>\n#line 14 \"daily/string/HammingMatching.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass HammingIndex {\n    SuffixIndex index_;\n\n    template<class Visit>\n\
    \    std::optional<int> scan(int a, int b, int length, int limit, Visit&& visit)\
    \ const {\n        if (a < 0 || b < 0 || length < 0 || a > size() - length ||\
    \ b > size() - length || limit < 0)\n            throw std::out_of_range(\"substring\
    \ or mismatch limit\");\n        int count = 0;\n        for (int k = 0; k < length;)\
    \ {\n            const auto equal = index_.lce(a + k, b + k);\n            if\
    \ (equal >= length - k) break;\n            k += equal;\n            if (count\
    \ == limit) return std::nullopt;\n            ++count;\n            visit(k++);\n\
    \        }\n        return count;\n    }\n\npublic:\n    explicit HammingIndex(std::string_view\
    \ s) : index_(s) {}\n    template<std::integral T, std::size_t Extent>\n    explicit\
    \ HammingIndex(std::span<T, Extent> s) : index_(s) {}\n    int size() const {\
    \ return index_.size(); }\n    std::optional<int> distance_at_most(int a, int\
    \ b, int length, int limit) const {\n        return scan(a, b, length, limit,\
    \ [](int) {});\n    }\n    std::optional<std::vector<int>> mismatch_positions(int\
    \ a, int b, int length, int limit) const {\n        std::vector<int> out;\n  \
    \      if (!scan(a, b, length, limit, [&](int k) { out.push_back(k); })) return\
    \ std::nullopt;\n        return out;\n    }\n};\n\ninline std::vector<int> hamming_matches(std::string_view\
    \ text, std::string_view pattern, int limit) {\n    if (limit < 0) throw std::out_of_range(\"\
    mismatch limit\");\n    const auto n = text.size(), m = pattern.size();\n    if\
    \ (m > n) return {};\n    constexpr std::size_t max = std::numeric_limits<int>::max()\
    \ - 1;\n    if (n > max) throw std::length_error(\"text too large\");\n    if\
    \ (std::size_t(limit) >= m) {\n        std::vector<int> out(n - m + 1);\n    \
    \    std::iota(out.begin(), out.end(), 0);\n        return out;\n    }\n    if\
    \ (m > max - n) throw std::length_error(\"combined text and pattern too large\"\
    );\n    std::string joined(text);\n    joined.append(pattern);\n    const HammingIndex\
    \ index(joined);\n    std::vector<int> out;\n    for (auto i = 0; i <= static_cast<int>(n\
    \ - m); ++i)\n        if (index.distance_at_most(i, static_cast<int>(n), static_cast<int>(m),\
    \ limit)) out.push_back(i);\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/string/LexicographicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 8 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <functional>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <type_traits>\n#line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class ExtremumTie { earliest, latest };\n\n\
    template<class T, class Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\n\
    class RangeExtremumIndex {\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ a byte type instead of vector<bool>\");\n    static constexpr int block = 64;\n\
    \    std::vector<T> values_;\n    [[no_unique_address]] Compare compare_;\n  \
    \  std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>> top_;\n\
    \n    // If equivalent, wins from the first/second range give the requested stable\
    \ tie,\n    // even when two sparse intervals overlap: the common part selects\
    \ identically.\n    int pick(int a, int b) const {\n        if constexpr (Tie\
    \ == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 9 \"daily/string/LexicographicSubsequence.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq, class Less = std::less<>>\n\
    std::optional<std::vector<std::size_t>> lexicographic_subsequence_indices(\n \
    \   const Seq& s, std::size_t k, Less less = {}) {\n    const std::size_t n =\
    \ s.size();\n    if (k > n) return std::nullopt;\n    std::vector<std::size_t>\
    \ chosen;\n    chosen.reserve(k);\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        while (!chosen.empty() && k - chosen.size() < n - i && less(s[i], s[chosen.back()]))\n\
    \            chosen.pop_back();\n        if (chosen.size() < k) chosen.push_back(i);\n\
    \    }\n    return chosen;\n}\n\ntemplate<class T, class Less = std::less<T>>\n\
    class LexicographicSubsequenceIndex {\n    RangeExtremumIndex<T, Less> extrema_;\n\
    \npublic:\n    explicit LexicographicSubsequenceIndex(std::vector<T> s, Less less\
    \ = {})\n        : extrema_(std::move(s), std::move(less)) {}\n\n    int size()\
    \ const { return extrema_.size(); }\n\n    std::optional<std::vector<int>> choose(int\
    \ l, int r, int k) const {\n        if (l < 0 || l > r || r > size() || k < 0\
    \ || k > r - l) return std::nullopt;\n        std::vector<int> out;\n        out.reserve(k);\n\
    \        for (; k > 0; --k) {\n            const int pos = *extrema_.arg_extremum(l,\
    \ r - k + 1);\n            out.push_back(pos);\n            l = pos + 1;\n   \
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/string/StringSetLCP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StringSetLCP.hpp.html\n\
    #line 12 \"daily/string/StringSetLCP.hpp\"\n\nnamespace eez::daily {\n\n// LCP\
    \ between words in an immutable indexed collection (not suffixes of one word).\n\
    class StringSetLCP {\n    std::vector<int> order_, rank_;\n    std::vector<std::size_t>\
    \ lengths_;\n    RangeExtremumIndex<std::size_t> adjacent_;\n\n    void check(int\
    \ id) const {\n        if (id < 0 || id >= size()) throw std::out_of_range(\"\
    word ID\");\n    }\n\npublic:\n    template<class Words, class Less = std::less<>>\n\
    \    explicit StringSetLCP(const Words& words, Less less = {}) {\n        if (words.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    too many words\");\n        const int n = static_cast<int>(words.size());\n  \
    \      order_.resize(n);\n        rank_.resize(n);\n        lengths_.resize(n);\n\
    \        std::iota(order_.begin(), order_.end(), 0);\n        auto prefix = [&](int\
    \ a, int b) {\n            const auto& s = words[a];\n            const auto&\
    \ t = words[b];\n            const std::size_t sn = s.size(), tn = t.size();\n\
    \            std::size_t k = 0;\n            while (k < sn && k < tn && !less(s[k],\
    \ t[k]) && !less(t[k], s[k])) ++k;\n            return k;\n        };\n      \
    \  for (int i = 0; i < n; ++i) lengths_[i] = words[i].size();\n        std::sort(order_.begin(),\
    \ order_.end(), [&](int a, int b) {\n            const auto k = prefix(a, b);\n\
    \            if (k == lengths_[a] && k == lengths_[b]) return a < b;\n       \
    \     if (k == lengths_[a] || k == lengths_[b]) return k == lengths_[a];\n   \
    \         return less(words[a][k], words[b][k]);\n        });\n        std::vector<std::size_t>\
    \ near;\n        for (int r = 0; r < n; ++r) {\n            const int id = order_[r];\n\
    \            rank_[id] = r;\n            if (r) near.push_back(prefix(order_[r\
    \ - 1], id));\n        }\n        adjacent_ = RangeExtremumIndex<std::size_t>(std::move(near));\n\
    \    }\n\n    int size() const { return static_cast<int>(order_.size()); }\n \
    \   const std::vector<int>& order() const { return order_; }\n    int rank(int\
    \ id) const { check(id); return rank_[id]; }\n    std::size_t lcp(int a, int b)\
    \ const {\n        check(a);\n        check(b);\n        if (a == b) return lengths_[a];\n\
    \        const int x = rank_[a], y = rank_[b];\n        return *adjacent_.extremum(std::min(x,\
    \ y), std::max(x, y));\n    }\n\n    std::pair<int, int> prefix_rank_range(int\
    \ id, std::size_t length) const {\n        const int r = rank(id);\n        if\
    \ (length > lengths_[id]) throw std::out_of_range(\"prefix length\");\n      \
    \  if (!length) return {0, size()};\n        int lo = 0, hi = r;\n        while\
    \ (lo < hi) {\n            const int mid = lo + (hi - lo) / 2;\n            if\
    \ (lcp(id, order_[mid]) >= length) hi = mid;\n            else lo = mid + 1;\n\
    \        }\n        const int left = lo;\n        lo = r;\n        hi = size()\
    \ - 1;\n        while (lo < hi) {\n            const int mid = lo + (hi - lo)\
    \ / 2 + 1;\n            if (lcp(id, order_[mid]) >= length) lo = mid;\n      \
    \      else hi = mid - 1;\n        }\n        return {left, lo + 1};\n    }\n\
    };\n\n} // namespace eez::daily\n#line 2 \"daily/string/WildcardMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/WildcardMatching.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 11 \"daily/string/WildcardMatching.hpp\"\n\nnamespace\
    \ eez::daily {\n\nenum class WildcardSide { both, pattern_only };\n\n// Returns\
    \ one bit per possible alignment, including all N+1 boundaries for an empty pattern.\n\
    inline std::vector<bool> wildcard_matches(std::string_view text, std::string_view\
    \ pattern,\n                                          char wildcard = '?', WildcardSide\
    \ side = WildcardSide::both) {\n    const auto n = text.size(), m = pattern.size();\n\
    \    if (!m) return std::vector<bool>(n + 1, true);\n    if (m > n) return {};\n\
    \    std::vector<bool> answer(n - m + 1, true);\n    const auto is_text_wild =\
    \ [&](char c) { return side == WildcardSide::both && c == wildcard; };\n    if\
    \ (std::min(m, answer.size()) <= 8) {\n        for (std::size_t i = 0; i < answer.size();\
    \ ++i)\n            for (std::size_t j = 0; j < m; ++j)\n                if (pattern[j]\
    \ != wildcard && !is_text_wild(text[i + j]) && text[i + j] != pattern[j]) {\n\
    \                    answer[i] = false;\n                    break;\n        \
    \        }\n        return answer;\n    }\n    if (m > ntt998::max_size || n >\
    \ ntt998::max_size - (m - 1))\n        throw std::length_error(\"wildcard convolution\
    \ is too large\");\n\n    std::array<int, 256> code;\n    code.fill(-1);\n   \
    \ int sigma = 0;\n    const auto encode = [&](unsigned char c) {\n        if (code[c]\
    \ < 0) code[c] = sigma++;\n        return code[c];\n    };\n    std::vector<int>\
    \ a(n), b(m), ak(n), bk(m);\n    for (std::size_t i = 0; i < n; ++i)\n       \
    \ if ((ak[i] = !is_text_wild(text[i]))) a[i] = encode(static_cast<unsigned char>(text[i]));\n\
    \    for (std::size_t i = 0; i < m; ++i)\n        if ((bk[m - 1 - i] = pattern[i]\
    \ != wildcard)) b[m - 1 - i] = encode(static_cast<unsigned char>(pattern[i]));\n\
    \    if (sigma <= 1) return answer;\n    const bool a_known = std::all_of(ak.begin(),\
    \ ak.end(), [](int x) { return x != 0; });\n    const bool b_known = std::all_of(bk.begin(),\
    \ bk.end(), [](int x) { return x != 0; });\n    const bool split = std::uint64_t(sigma\
    \ - 1) * (sigma - 1) * m >= ntt998::mod;\n    // Each digit has mismatch score\
    \ at most 15^2*m. Under the NTT size bound and m<=n it is < mod.\n    for (int\
    \ shift = 0; shift <= (split ? 4 : 0); shift += 4) {\n        std::vector<int>\
    \ x(n), y(m), xx(n), yy(m);\n        for (std::size_t i = 0; i < n; ++i) {\n \
    \           x[i] = split ? (a[i] >> shift) & 15 : a[i];\n            xx[i] = x[i]\
    \ * x[i];\n        }\n        for (std::size_t i = 0; i < m; ++i) {\n        \
    \    y[i] = split ? (b[i] >> shift) & 15 : b[i];\n            yy[i] = y[i] * y[i];\n\
    \        }\n        std::vector<std::int64_t> score(answer.size());\n        const\
    \ auto apply = [&](const std::vector<int>& u, const std::vector<int>& v, int mul)\
    \ {\n            const auto c = ntt998::convolution_mod(u, v);\n            for\
    \ (std::size_t i = 0; i < score.size(); ++i) score[i] += std::int64_t(mul) * c[i\
    \ + m - 1];\n        };\n        apply(x, y, -2);\n        if (!b_known) apply(xx,\
    \ bk, 1);\n        else {\n            std::int64_t win = 0;\n            for\
    \ (std::size_t j = 0; j < m; ++j) win += xx[j];\n            for (std::size_t\
    \ i = 0; i < score.size(); ++i) {\n                score[i] += win;\n        \
    \        if (i + 1 < score.size()) win += xx[i + m] - xx[i];\n            }\n\
    \        }\n        if (!a_known) apply(ak, yy, 1);\n        else {\n        \
    \    std::int64_t sum = 0;\n            for (int z : yy) sum += z;\n         \
    \   for (auto& z : score) z += sum;\n        }\n        for (std::size_t i = 0;\
    \ i < score.size(); ++i)\n            answer[i] = answer[i] && score[i] % ntt998::mod\
    \ == 0;\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 7 \"\
    tests/daily_string_matching.cpp\"\n#include <cassert>\n#line 12 \"tests/daily_string_matching.cpp\"\
    \n#include <random>\n#line 15 \"tests/daily_string_matching.cpp\"\n#include <tuple>\n\
    #line 17 \"tests/daily_string_matching.cpp\"\n\nusing namespace eez::daily;\n\n\
    struct ByteAlphabet { int operator()(char c) const { return static_cast<unsigned\
    \ char>(c); } };\n\nvoid check_aho(std::mt19937& rng) {\n    using Match = std::tuple<std::size_t,\
    \ std::size_t, std::size_t>;\n    for (int t = 0; t < 4000; ++t) {\n        std::vector<std::string>\
    \ p(rng() % 24);\n        for (auto& w : p) {\n            w.resize(rng() % 8);\n\
    \            for (auto& c : w) c = 'a' + rng() % 4;\n        }\n        std::string\
    \ s(rng() % 55, 'a');\n        for (auto& c : s) c = 'a' + rng() % 4;\n      \
    \  const AhoCorasick<> ac(p);\n        std::vector<Match> expected, found;\n \
    \       std::vector<std::size_t> counts(p.size());\n        for (std::size_t end\
    \ = 0; end <= s.size(); ++end)\n            for (std::size_t id = 0; id < p.size();\
    \ ++id)\n                if (end >= p[id].size() && s.compare(end - p[id].size(),\
    \ p[id].size(), p[id]) == 0) {\n                    expected.emplace_back(id,\
    \ end - p[id].size(), end);\n                    ++counts[id];\n             \
    \   }\n        ac.for_each_match(s, [&](auto i, auto l, auto r) { found.emplace_back(i,\
    \ l, r); });\n        std::sort(expected.begin(), expected.end());\n        std::sort(found.begin(),\
    \ found.end());\n        assert(found == expected && ac.occurrence_counts(s) ==\
    \ counts);\n        for (std::size_t id = 0; id < p.size(); ++id) {\n        \
    \    int state = 0;\n            for (char c : p[id]) state = ac.advance(state,\
    \ c);\n            assert(state == ac.terminal_state(id));\n        }\n    }\n\
    \    const std::string data{\"a\\0\\xff\\0\", 4};\n    const AhoCorasick<256,\
    \ ByteAlphabet> ac(std::vector<std::string>{data.substr(1, 1), data.substr(2,\
    \ 2), \"\"});\n    assert((ac.occurrence_counts(data) == std::vector<std::size_t>{2,\
    \ 1, 5}));\n    std::vector<std::string> p;\n    for (std::size_t len = 0; len\
    \ < 1000; ++len) p.emplace_back(len, 'a');\n    const AhoCorasick<> long_ac(p);\n\
    \    const auto all = long_ac.occurrence_counts(std::string(100000, 'a'));\n \
    \   for (std::size_t id = 0; id < all.size(); ++id) assert(all[id] == 100001 -\
    \ id);\n}\n\nvoid check_wildcard(std::mt19937& rng) {\n    const auto marker =\
    \ static_cast<char>(255);\n    for (int t = 0; t < 2500; ++t) {\n        const\
    \ std::size_t n = rng() % 181, m = rng() % 152;\n        std::string s(n, 0),\
    \ p(m, 0);\n        const int alphabet = t % 3 == 0 ? 256 : 6;\n        for (char&\
    \ c : s) c = rng() % 4 ? static_cast<char>(rng() % alphabet) : marker;\n     \
    \   for (char& c : p) c = rng() % 4 ? static_cast<char>(rng() % alphabet) : marker;\n\
    \        if (n >= m && t % 2 == 0) {\n            const auto at = rng() % (n -\
    \ m + 1);\n            for (std::size_t i = 0; i < m; ++i) if (p[i] != marker\
    \ && rng() % 3) s[at + i] = p[i];\n        }\n        for (const auto side : {WildcardSide::both,\
    \ WildcardSide::pattern_only}) {\n            const auto got = wildcard_matches(s,\
    \ p, marker, side);\n            assert(got.size() == (n < m ? 0 : n - m + 1));\n\
    \            for (std::size_t i = 0; i < got.size(); ++i) {\n                bool\
    \ ok = true;\n                for (std::size_t j = 0; j < m; ++j)\n          \
    \          ok &= p[j] == marker || (side == WildcardSide::both && s[i + j] ==\
    \ marker) || s[i + j] == p[j];\n                assert(got[i] == ok);\n      \
    \      }\n        }\n    }\n    // Unsplit squared-difference score is exactly\
    \ the NTT modulus at position 0.\n    std::string alphabet;\n    for (int c =\
    \ 0; c < 255; ++c) alphabet += static_cast<char>(c);\n    const auto prem = 998244353U\
    \ % (254U * 254U);\n    const auto pquo = 998244353U / (254U * 254U);\n    const\
    \ std::string p = alphabet + std::string(pquo, static_cast<char>(254)) + std::string(prem,\
    \ '\\1');\n    const std::string s = alphabet + std::string(pquo + prem, '\\0')\
    \ + p;\n    const auto got = wildcard_matches(s, p, marker);\n    assert(!got.front()\
    \ && got.back());\n}\n\nvoid check_lcp(std::mt19937& rng) {\n    for (int t =\
    \ 0; t < 1200; ++t) {\n        std::vector<std::vector<int>> s(rng() % 32);\n\
    \        for (auto& w : s) {\n            w.resize(rng() % 13);\n            for\
    \ (auto& x : w) x = static_cast<int>(rng() % 5) - 2;\n        }\n        if (s.size()\
    \ >= 4) { s[1] = s[0]; s[3] = s[2]; }\n        const auto cmp = std::greater<int>{};\n\
    \        const StringSetLCP index(s, cmp);\n        std::vector<int> order(s.size());\n\
    \        std::iota(order.begin(), order.end(), 0);\n        std::stable_sort(order.begin(),\
    \ order.end(), [&](int a, int b) {\n            return std::lexicographical_compare(s[a].begin(),\
    \ s[a].end(), s[b].begin(), s[b].end(), cmp);\n        });\n        assert(index.size()\
    \ == static_cast<int>(s.size()) && index.order() == order);\n        for (int\
    \ a = 0; a < index.size(); ++a) {\n            assert(order[index.rank(a)] ==\
    \ a);\n            for (int b = 0; b < index.size(); ++b) {\n                const\
    \ auto it = std::mismatch(s[a].begin(), s[a].end(), s[b].begin(), s[b].end());\n\
    \                assert(index.lcp(a, b) == static_cast<std::size_t>(it.first -\
    \ s[a].begin()));\n            }\n            for (std::size_t k = 0; k <= s[a].size();\
    \ ++k) {\n                const auto [l, r] = index.prefix_rank_range(a, k);\n\
    \                for (int x = 0; x < index.size(); ++x) {\n                  \
    \  const auto& w = s[order[x]];\n                    const bool expected = w.size()\
    \ >= k && std::equal(s[a].begin(), s[a].begin() + k, w.begin());\n           \
    \         assert((l <= x && x < r) == expected);\n                }\n        \
    \    }\n        }\n    }\n}\n\nvoid check_lex() {\n    for (std::size_t n = 0,\
    \ nwords = 1; n <= 6; ++n, nwords *= 3) {\n        for (std::size_t code = 0;\
    \ code < nwords; ++code) {\n            std::vector<int> s(n);\n            auto\
    \ x = code;\n            for (auto& v : s) { v = static_cast<int>(x % 3); x /=\
    \ 3; }\n            const auto check = [&](auto less) {\n                const\
    \ LexicographicSubsequenceIndex index(s, less);\n                const auto value_less\
    \ = [&](const auto& a, const auto& b) {\n                    return std::lexicographical_compare(a.begin(),\
    \ a.end(), b.begin(), b.end(), less);\n                };\n                for\
    \ (std::size_t l = 0; l <= n; ++l) {\n                    for (std::size_t r =\
    \ l; r <= n; ++r) {\n                        std::vector<std::vector<int>> best_positions(r\
    \ - l + 1), best_values(r - l + 1);\n                        for (std::size_t\
    \ mask = 1; mask < (1U << (r - l)); ++mask) {\n                            std::vector<int>\
    \ pos, values;\n                            for (std::size_t i = l; i < r; ++i)\
    \ if ((mask >> (i - l)) & 1U) {\n                                pos.push_back(static_cast<int>(i));\n\
    \                                values.push_back(s[i]);\n                   \
    \         }\n                            const auto k = pos.size();\n        \
    \                    if (best_positions[k].empty() || value_less(values, best_values[k])\
    \ ||\n                                (values == best_values[k] && pos < best_positions[k]))\
    \ {\n                                best_positions[k] = std::move(pos);\n   \
    \                             best_values[k] = std::move(values);\n          \
    \                  }\n                        }\n                        for (std::size_t\
    \ k = 0; k <= r - l; ++k) {\n                            assert(index.choose(l,\
    \ r, k) == best_positions[k]);\n                            if (l == 0 && r ==\
    \ n) {\n                                const std::vector<std::size_t> want(best_positions[k].begin(),\
    \ best_positions[k].end());\n                                assert(lexicographic_subsequence_indices(s,\
    \ k, less) == want);\n                            }\n                        }\n\
    \                        assert(!index.choose(l, r, r - l + 1));\n           \
    \         }\n                }\n            };\n            check(std::less<int>{});\
    \ check(std::greater<int>{});\n        }\n    }\n}\n\nvoid check_hamming(std::mt19937&\
    \ rng) {\n    for (int t = 0; t < 2000; ++t) {\n        std::string s(rng() %\
    \ 50, 'a'), p(rng() % 35, 'a');\n        for (char& c : s) c = static_cast<char>(rng()\
    \ % 3);\n        for (char& c : p) c = static_cast<char>(rng() % 3);\n       \
    \ const HammingIndex index(s);\n        for (int q = 0; q < 30; ++q) {\n     \
    \       const auto a = rng() % (s.size() + 1), b = rng() % (s.size() + 1);\n \
    \           const auto len = rng() % (s.size() + 1 - std::max(a, b));\n      \
    \      const auto cap = rng() % (len + 1);\n            std::vector<int> want;\n\
    \            for (std::size_t k = 0; k < len; ++k) if (s[a + k] != s[b + k]) want.push_back(k);\n\
    \            const auto positions = index.mismatch_positions(a, b, len, cap);\n\
    \            const auto distance = index.distance_at_most(a, b, len, cap);\n \
    \           if (want.size() > cap) assert(!positions && !distance);\n        \
    \    else assert(positions == want && distance == static_cast<int>(want.size()));\n\
    \        }\n        const auto limit = rng() % (p.size() + 1);\n        std::vector<int>\
    \ want;\n        for (std::size_t i = 0; i + p.size() <= s.size(); ++i) {\n  \
    \          std::size_t diff = 0;\n            for (std::size_t j = 0; j < p.size();\
    \ ++j) diff += s[i + j] != p[j];\n            if (diff <= limit) want.push_back(i);\n\
    \        }\n        assert(hamming_matches(s, p, limit) == want);\n    }\n   \
    \ const std::vector<int> s(100001, -7);\n    const HammingIndex index{std::span(s)};\n\
    \    assert(index.distance_at_most(0, 1, 100000, 0) == 0);\n}\n\nint main() {\n\
    \    std::mt19937 rng(0x57482164);\n    check_aho(rng);\n    check_wildcard(rng);\n\
    \    check_lcp(rng);\n    check_lex();\n    check_hamming(rng);\n}\n"
  code: "#include \"../daily/string/AhoCorasick.hpp\"\n#include \"../daily/string/HammingMatching.hpp\"\
    \n#include \"../daily/string/LexicographicSubsequence.hpp\"\n#include \"../daily/string/StringSetLCP.hpp\"\
    \n#include \"../daily/string/WildcardMatching.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n#include\
    \ <numeric>\n#include <random>\n#include <span>\n#include <string>\n#include <tuple>\n\
    #include <vector>\n\nusing namespace eez::daily;\n\nstruct ByteAlphabet { int\
    \ operator()(char c) const { return static_cast<unsigned char>(c); } };\n\nvoid\
    \ check_aho(std::mt19937& rng) {\n    using Match = std::tuple<std::size_t, std::size_t,\
    \ std::size_t>;\n    for (int t = 0; t < 4000; ++t) {\n        std::vector<std::string>\
    \ p(rng() % 24);\n        for (auto& w : p) {\n            w.resize(rng() % 8);\n\
    \            for (auto& c : w) c = 'a' + rng() % 4;\n        }\n        std::string\
    \ s(rng() % 55, 'a');\n        for (auto& c : s) c = 'a' + rng() % 4;\n      \
    \  const AhoCorasick<> ac(p);\n        std::vector<Match> expected, found;\n \
    \       std::vector<std::size_t> counts(p.size());\n        for (std::size_t end\
    \ = 0; end <= s.size(); ++end)\n            for (std::size_t id = 0; id < p.size();\
    \ ++id)\n                if (end >= p[id].size() && s.compare(end - p[id].size(),\
    \ p[id].size(), p[id]) == 0) {\n                    expected.emplace_back(id,\
    \ end - p[id].size(), end);\n                    ++counts[id];\n             \
    \   }\n        ac.for_each_match(s, [&](auto i, auto l, auto r) { found.emplace_back(i,\
    \ l, r); });\n        std::sort(expected.begin(), expected.end());\n        std::sort(found.begin(),\
    \ found.end());\n        assert(found == expected && ac.occurrence_counts(s) ==\
    \ counts);\n        for (std::size_t id = 0; id < p.size(); ++id) {\n        \
    \    int state = 0;\n            for (char c : p[id]) state = ac.advance(state,\
    \ c);\n            assert(state == ac.terminal_state(id));\n        }\n    }\n\
    \    const std::string data{\"a\\0\\xff\\0\", 4};\n    const AhoCorasick<256,\
    \ ByteAlphabet> ac(std::vector<std::string>{data.substr(1, 1), data.substr(2,\
    \ 2), \"\"});\n    assert((ac.occurrence_counts(data) == std::vector<std::size_t>{2,\
    \ 1, 5}));\n    std::vector<std::string> p;\n    for (std::size_t len = 0; len\
    \ < 1000; ++len) p.emplace_back(len, 'a');\n    const AhoCorasick<> long_ac(p);\n\
    \    const auto all = long_ac.occurrence_counts(std::string(100000, 'a'));\n \
    \   for (std::size_t id = 0; id < all.size(); ++id) assert(all[id] == 100001 -\
    \ id);\n}\n\nvoid check_wildcard(std::mt19937& rng) {\n    const auto marker =\
    \ static_cast<char>(255);\n    for (int t = 0; t < 2500; ++t) {\n        const\
    \ std::size_t n = rng() % 181, m = rng() % 152;\n        std::string s(n, 0),\
    \ p(m, 0);\n        const int alphabet = t % 3 == 0 ? 256 : 6;\n        for (char&\
    \ c : s) c = rng() % 4 ? static_cast<char>(rng() % alphabet) : marker;\n     \
    \   for (char& c : p) c = rng() % 4 ? static_cast<char>(rng() % alphabet) : marker;\n\
    \        if (n >= m && t % 2 == 0) {\n            const auto at = rng() % (n -\
    \ m + 1);\n            for (std::size_t i = 0; i < m; ++i) if (p[i] != marker\
    \ && rng() % 3) s[at + i] = p[i];\n        }\n        for (const auto side : {WildcardSide::both,\
    \ WildcardSide::pattern_only}) {\n            const auto got = wildcard_matches(s,\
    \ p, marker, side);\n            assert(got.size() == (n < m ? 0 : n - m + 1));\n\
    \            for (std::size_t i = 0; i < got.size(); ++i) {\n                bool\
    \ ok = true;\n                for (std::size_t j = 0; j < m; ++j)\n          \
    \          ok &= p[j] == marker || (side == WildcardSide::both && s[i + j] ==\
    \ marker) || s[i + j] == p[j];\n                assert(got[i] == ok);\n      \
    \      }\n        }\n    }\n    // Unsplit squared-difference score is exactly\
    \ the NTT modulus at position 0.\n    std::string alphabet;\n    for (int c =\
    \ 0; c < 255; ++c) alphabet += static_cast<char>(c);\n    const auto prem = 998244353U\
    \ % (254U * 254U);\n    const auto pquo = 998244353U / (254U * 254U);\n    const\
    \ std::string p = alphabet + std::string(pquo, static_cast<char>(254)) + std::string(prem,\
    \ '\\1');\n    const std::string s = alphabet + std::string(pquo + prem, '\\0')\
    \ + p;\n    const auto got = wildcard_matches(s, p, marker);\n    assert(!got.front()\
    \ && got.back());\n}\n\nvoid check_lcp(std::mt19937& rng) {\n    for (int t =\
    \ 0; t < 1200; ++t) {\n        std::vector<std::vector<int>> s(rng() % 32);\n\
    \        for (auto& w : s) {\n            w.resize(rng() % 13);\n            for\
    \ (auto& x : w) x = static_cast<int>(rng() % 5) - 2;\n        }\n        if (s.size()\
    \ >= 4) { s[1] = s[0]; s[3] = s[2]; }\n        const auto cmp = std::greater<int>{};\n\
    \        const StringSetLCP index(s, cmp);\n        std::vector<int> order(s.size());\n\
    \        std::iota(order.begin(), order.end(), 0);\n        std::stable_sort(order.begin(),\
    \ order.end(), [&](int a, int b) {\n            return std::lexicographical_compare(s[a].begin(),\
    \ s[a].end(), s[b].begin(), s[b].end(), cmp);\n        });\n        assert(index.size()\
    \ == static_cast<int>(s.size()) && index.order() == order);\n        for (int\
    \ a = 0; a < index.size(); ++a) {\n            assert(order[index.rank(a)] ==\
    \ a);\n            for (int b = 0; b < index.size(); ++b) {\n                const\
    \ auto it = std::mismatch(s[a].begin(), s[a].end(), s[b].begin(), s[b].end());\n\
    \                assert(index.lcp(a, b) == static_cast<std::size_t>(it.first -\
    \ s[a].begin()));\n            }\n            for (std::size_t k = 0; k <= s[a].size();\
    \ ++k) {\n                const auto [l, r] = index.prefix_rank_range(a, k);\n\
    \                for (int x = 0; x < index.size(); ++x) {\n                  \
    \  const auto& w = s[order[x]];\n                    const bool expected = w.size()\
    \ >= k && std::equal(s[a].begin(), s[a].begin() + k, w.begin());\n           \
    \         assert((l <= x && x < r) == expected);\n                }\n        \
    \    }\n        }\n    }\n}\n\nvoid check_lex() {\n    for (std::size_t n = 0,\
    \ nwords = 1; n <= 6; ++n, nwords *= 3) {\n        for (std::size_t code = 0;\
    \ code < nwords; ++code) {\n            std::vector<int> s(n);\n            auto\
    \ x = code;\n            for (auto& v : s) { v = static_cast<int>(x % 3); x /=\
    \ 3; }\n            const auto check = [&](auto less) {\n                const\
    \ LexicographicSubsequenceIndex index(s, less);\n                const auto value_less\
    \ = [&](const auto& a, const auto& b) {\n                    return std::lexicographical_compare(a.begin(),\
    \ a.end(), b.begin(), b.end(), less);\n                };\n                for\
    \ (std::size_t l = 0; l <= n; ++l) {\n                    for (std::size_t r =\
    \ l; r <= n; ++r) {\n                        std::vector<std::vector<int>> best_positions(r\
    \ - l + 1), best_values(r - l + 1);\n                        for (std::size_t\
    \ mask = 1; mask < (1U << (r - l)); ++mask) {\n                            std::vector<int>\
    \ pos, values;\n                            for (std::size_t i = l; i < r; ++i)\
    \ if ((mask >> (i - l)) & 1U) {\n                                pos.push_back(static_cast<int>(i));\n\
    \                                values.push_back(s[i]);\n                   \
    \         }\n                            const auto k = pos.size();\n        \
    \                    if (best_positions[k].empty() || value_less(values, best_values[k])\
    \ ||\n                                (values == best_values[k] && pos < best_positions[k]))\
    \ {\n                                best_positions[k] = std::move(pos);\n   \
    \                             best_values[k] = std::move(values);\n          \
    \                  }\n                        }\n                        for (std::size_t\
    \ k = 0; k <= r - l; ++k) {\n                            assert(index.choose(l,\
    \ r, k) == best_positions[k]);\n                            if (l == 0 && r ==\
    \ n) {\n                                const std::vector<std::size_t> want(best_positions[k].begin(),\
    \ best_positions[k].end());\n                                assert(lexicographic_subsequence_indices(s,\
    \ k, less) == want);\n                            }\n                        }\n\
    \                        assert(!index.choose(l, r, r - l + 1));\n           \
    \         }\n                }\n            };\n            check(std::less<int>{});\
    \ check(std::greater<int>{});\n        }\n    }\n}\n\nvoid check_hamming(std::mt19937&\
    \ rng) {\n    for (int t = 0; t < 2000; ++t) {\n        std::string s(rng() %\
    \ 50, 'a'), p(rng() % 35, 'a');\n        for (char& c : s) c = static_cast<char>(rng()\
    \ % 3);\n        for (char& c : p) c = static_cast<char>(rng() % 3);\n       \
    \ const HammingIndex index(s);\n        for (int q = 0; q < 30; ++q) {\n     \
    \       const auto a = rng() % (s.size() + 1), b = rng() % (s.size() + 1);\n \
    \           const auto len = rng() % (s.size() + 1 - std::max(a, b));\n      \
    \      const auto cap = rng() % (len + 1);\n            std::vector<int> want;\n\
    \            for (std::size_t k = 0; k < len; ++k) if (s[a + k] != s[b + k]) want.push_back(k);\n\
    \            const auto positions = index.mismatch_positions(a, b, len, cap);\n\
    \            const auto distance = index.distance_at_most(a, b, len, cap);\n \
    \           if (want.size() > cap) assert(!positions && !distance);\n        \
    \    else assert(positions == want && distance == static_cast<int>(want.size()));\n\
    \        }\n        const auto limit = rng() % (p.size() + 1);\n        std::vector<int>\
    \ want;\n        for (std::size_t i = 0; i + p.size() <= s.size(); ++i) {\n  \
    \          std::size_t diff = 0;\n            for (std::size_t j = 0; j < p.size();\
    \ ++j) diff += s[i + j] != p[j];\n            if (diff <= limit) want.push_back(i);\n\
    \        }\n        assert(hamming_matches(s, p, limit) == want);\n    }\n   \
    \ const std::vector<int> s(100001, -7);\n    const HammingIndex index{std::span(s)};\n\
    \    assert(index.distance_at_most(0, 1, 100000, 0) == 0);\n}\n\nint main() {\n\
    \    std::mt19937 rng(0x57482164);\n    check_aho(rng);\n    check_wildcard(rng);\n\
    \    check_lcp(rng);\n    check_lex();\n    check_hamming(rng);\n}\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  - daily/string/HammingMatching.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/LexicographicSubsequence.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  - daily/string/StringSetLCP.hpp
  - daily/string/WildcardMatching.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/daily_string_matching.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_string_matching.cpp
layout: document
redirect_from:
- /library/tests/daily_string_matching.cpp
- /library/tests/daily_string_matching.cpp.html
title: tests/daily_string_matching.cpp
---
