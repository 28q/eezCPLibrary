---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':heavy_check_mark:'
    path: daily/string/DistinctSubstringIndex.hpp
    title: "\u7570\u306A\u308B\u90E8\u5206\u6587\u5B57\u5217\u306E\u500B\u6570\u30FB\
      \u8F9E\u66F8\u9806\u9806\u4F4D"
  - icon: ':warning:'
    path: daily/string/LZFactorization.hpp
    title: "\u6700\u9577\u306E\u65E2\u51FA\u56E0\u5B50\u3068 LZ77 \u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/MultiStringCommonSubstring.hpp
    title: "K \u672C\u4EE5\u4E0A\u306E\u6587\u5B57\u5217\u306B\u5171\u901A\u3059\u308B\
      \u6700\u9577\u90E8\u5206\u6587\u5B57\u5217"
  - icon: ':warning:'
    path: daily/string/PalindromeRangeIndex.hpp
    title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u6700\u9577\u56DE\u6587"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: daily/string/UniqueSubstringIndex.hpp
    title: "\u533A\u9593\u3092\u8986\u3046\u6700\u77ED\u306E\u4E00\u610F\u90E8\u5206\
      \u6587\u5B57\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DistinctSubstringIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DistinctSubstringIndex.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/DistinctSubstringIndex.hpp\"\
    \n#include <optional>\n#line 14 \"daily/string/DistinctSubstringIndex.hpp\"\n\n\
    namespace eez::daily {\n\nclass DistinctSubstringIndex {\n    SuffixIndex index_;\n\
    \    std::vector<std::uint64_t> sums_{0};\n\n    int before(int rank) const {\n\
    \        return rank ? index_.adjacent_lcp()[rank - 1] : 0;\n    }\n    void build()\
    \ {\n        const auto sa = index_.suffix_array();\n        sums_.reserve(sa.size()\
    \ + 1);\n        // Longer prefixes of this suffix appear here for the first time\
    \ in lexicographic order.\n        for (int r = 0; r < size(); ++r)\n        \
    \    sums_.push_back(sums_.back() + (size() - sa[r] - before(r)));\n    }\n\n\
    public:\n    explicit DistinctSubstringIndex(std::string_view s, bool descending\
    \ = false)\n        : index_(s, descending) { build(); }\n    template<std::integral\
    \ T, std::size_t Extent>\n    explicit DistinctSubstringIndex(std::span<T, Extent>\
    \ s, bool descending = false)\n        : index_(s, descending) { build(); }\n\n\
    \    int size() const { return index_.size(); }\n    std::uint64_t count() const\
    \ { return sums_.back(); }\n\n    // Returns one [l,r) representing the kth distinct\
    \ nonempty substring.\n    std::optional<std::pair<int, int>> kth(std::uint64_t\
    \ k) const {\n        if (k >= count()) return std::nullopt;\n        const int\
    \ r = static_cast<int>(std::upper_bound(sums_.begin(), sums_.end(), k) - sums_.begin()\
    \ - 1);\n        const int start = index_.suffix_array()[r];\n        const auto\
    \ len = before(r) + 1 + static_cast<int>(k - sums_[r]);\n        return std::pair{start,\
    \ start + len};\n    }\n\n    std::uint64_t rank(int l, int r) const {\n     \
    \   if (l < 0 || l >= r || r > size()) throw std::out_of_range(\"nonempty substring\"\
    );\n        const int len = r - l;\n        const auto sa = index_.suffix_array();\n\
    \        int lo = 0, hi = index_.rank(l);\n        while (lo < hi) {\n       \
    \     const int mid = lo + (hi - lo) / 2;\n            if (index_.lce(sa[mid],\
    \ l) >= len) hi = mid;\n            else lo = mid + 1;\n        }\n        return\
    \ sums_[lo] + (len - 1 - before(lo));\n    }\n\n    std::vector<std::uint64_t>\
    \ counts_by_length() const {\n        const auto sa = index_.suffix_array();\n\
    \        std::vector<int> delta(sa.size() + 2);\n        for (int r = 0; r < size();\
    \ ++r) {\n            ++delta[before(r) + 1];\n            --delta[size() - sa[r]\
    \ + 1];\n        }\n        std::vector<std::uint64_t> counts(sa.size() + 1);\n\
    \        int sum = 0;\n        for (int i = 1; i <= size(); ++i) {\n         \
    \   sum += delta[i];\n            counts[i] = static_cast<std::uint64_t>(sum);\n\
    \        }\n        return counts;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/string/LZFactorization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LZFactorization.hpp.html\n\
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
    \    }\n};\n} // namespace eez::daily\n#line 12 \"daily/string/LZFactorization.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PreviousFactor { int source = -1, length\
    \ = 0; };\nstruct LZPhrase { int start, length, source; };\n\nclass LZFactorization\
    \ {\n    SuffixIndex suffix_;\n    RangeExtremumIndex<int> earliest_;\n    std::vector<PreviousFactor>\
    \ overlap_;\n\n    void build() {\n        const auto sa = suffix_.suffix_array();\n\
    \        earliest_ = RangeExtremumIndex<int>(std::vector<int>(sa.begin(), sa.end()));\n\
    \        overlap_.resize(sa.size());\n        auto offer = [&](int p, int source)\
    \ {\n            const int d = suffix_.lce(p, source);\n            if (d > overlap_[p].length)\
    \ overlap_[p] = {source, d};\n        };\n        // Nearest smaller suffix starts\
    \ on both sides suffice: LCP decreases when the rank interval grows.\n       \
    \ std::vector<int> stack;\n        for (int p : sa) {\n            while (!stack.empty()\
    \ && stack.back() > p) {\n                offer(stack.back(), p);\n          \
    \      stack.pop_back();\n            }\n            if (!stack.empty()) offer(p,\
    \ stack.back());\n            stack.push_back(p);\n        }\n    }\n\n    int\
    \ earliest_at_least(int p, int length) const {\n        const auto sa = suffix_.suffix_array();\n\
    \        const int r = suffix_.rank(p);\n        int lo = 0, hi = r;\n       \
    \ while (lo < hi) {\n            const int mid = lo + (hi - lo) / 2;\n       \
    \     if (suffix_.lce(p, sa[mid]) >= length) hi = mid;\n            else lo =\
    \ mid + 1;\n        }\n        const int l = lo;\n        lo = r;\n        hi\
    \ = size() - 1;\n        while (lo < hi) {\n            const int mid = lo + (hi\
    \ - lo) / 2 + 1;\n            if (suffix_.lce(p, sa[mid]) >= length) lo = mid;\n\
    \            else hi = mid - 1;\n        }\n        return *earliest_.extremum(l,\
    \ lo + 1);\n    }\n\npublic:\n    explicit LZFactorization(std::string_view s)\
    \ : suffix_(s) { build(); }\n    template<std::integral T, std::size_t Extent>\n\
    \    explicit LZFactorization(std::span<T, Extent> s) : suffix_(s) { build();\
    \ }\n\n    int size() const { return suffix_.size(); }\n\n    PreviousFactor previous(int\
    \ p, bool allow_overlap = true) const {\n        if (p < 0 || p >= size()) throw\
    \ std::out_of_range(\"factor position\");\n        if (allow_overlap) return overlap_[p];\n\
    \        PreviousFactor best;\n        int lo = 1, hi = std::min(p, size() - p);\n\
    \        while (lo <= hi) {\n            const int mid = lo + (hi - lo) / 2;\n\
    \            const int q = earliest_at_least(p, mid);\n            if (q <= p\
    \ - mid) {\n                best = {q, mid};\n                lo = mid + 1;\n\
    \            } else hi = mid - 1;\n        }\n        return best;\n    }\n\n\
    \    std::vector<LZPhrase> phrases(bool allow_overlap = true) const {\n      \
    \  std::vector<LZPhrase> out;\n        for (int p = 0; p < size();) {\n      \
    \      auto [source, length] = previous(p, allow_overlap);\n            if (!length)\
    \ length = 1;\n            out.push_back({p, length, source});\n            p\
    \ += length;\n        }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/string/MultiStringCommonSubstring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html\n\
    #line 5 \"daily/string/MultiStringCommonSubstring.hpp\"\n#include <deque>\n#line\
    \ 11 \"daily/string/MultiStringCommonSubstring.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct SharedSubstring {\n    int word = 0, start = 0, length = 0;\n};\n\n//\
    \ Counts input word IDs, not the number of occurrences within one word.\ntemplate<class\
    \ Words>\nSharedSubstring longest_shared_substring(const Words& words, int at_least)\
    \ {\n    constexpr auto max = std::size_t(std::numeric_limits<int>::max() - 1);\n\
    \    if (at_least <= 0 || std::size_t(at_least) > words.size()) throw std::out_of_range(\"\
    word threshold\");\n    if (words.size() > max - 255) throw std::length_error(\"\
    too many words\");\n    const int q = static_cast<int>(words.size());\n    std::size_t\
    \ total = words.size();\n    int nonempty = 0;\n    SharedSubstring best;\n  \
    \  for (int i = 0; i < q; ++i) {\n        const std::string_view s = words[i];\n\
    \        if (s.size() > max - total) throw std::length_error(\"combined text too\
    \ large\");\n        total += s.size();\n        if (!s.empty()) ++nonempty;\n\
    \        if (at_least == 1 && s.size() > std::size_t(best.length))\n         \
    \   best = {i, 0, static_cast<int>(s.size())};\n    }\n    if (at_least == 1 ||\
    \ nonempty < at_least) return best;\n\n    std::vector<int> data, owner, starts;\n\
    \    data.reserve(total);\n    owner.reserve(total);\n    starts.reserve(q);\n\
    \    for (int id = 0; id < q; ++id) {\n        starts.push_back(static_cast<int>(data.size()));\n\
    \        for (unsigned char c : std::string_view(words[id])) {\n            data.push_back(q\
    \ + c);\n            owner.push_back(id);\n        }\n        data.push_back(id);\n\
    \        owner.push_back(-1);\n    }\n    const SuffixIndex index{std::span(data)};\n\
    \    const auto sa = index.suffix_array(), adj = index.adjacent_lcp();\n\n   \
    \ std::vector<int> seen(q);\n    int present = 0;\n    std::deque<int> minima;\n\
    \    // Separator suffixes form exactly the first q ranks.\n    for (int l = q,\
    \ r = q; r < index.size(); ++r) {\n        if (l < r) {\n            const int\
    \ edge = r - 1;\n            while (!minima.empty() && adj[minima.back()] >= adj[edge])\
    \ minima.pop_back();\n            minima.push_back(edge);\n        }\n       \
    \ if (++seen[owner[sa[r]]] == 1) ++present;\n        while (present >= at_least)\
    \ {\n            const int len = adj[minima.front()];\n            if (len > best.length)\
    \ {\n                const int p = sa[l], id = owner[p];\n                best\
    \ = {id, p - starts[id], len};\n            }\n            if (--seen[owner[sa[l++]]]\
    \ == 0) --present;\n            if (!minima.empty() && minima.front() < l) minima.pop_front();\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/string/PalindromeRangeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeIndex.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #line 4 \"daily/string/Manacher.hpp\"\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\
    \n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_,\
    \ even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 11 \"daily/string/PalindromeRangeIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PalindromeRangeIndex {\n    using Max = RangeExtremumIndex<int,\
    \ std::greater<int>>;\n    Max odd_, even_;\n\n    static std::pair<int, int>\
    \ best(const Max& radius, int l, int r, bool odd) {\n        const int length\
    \ = r - l;\n        int lo = 0, hi = length / 2 + (odd && length % 2);\n     \
    \   while (lo < hi) {\n            const int k = lo + (hi - lo) / 2 + 1;\n   \
    \         const int a = l + k - odd, b = (r - k) + 1;\n            if (*radius.extremum(a,\
    \ b) >= k) lo = k;\n            else hi = k - 1;\n        }\n        const int\
    \ k = lo;\n        if (!k) return {l, l};\n        lo = l + k - odd;\n       \
    \ hi = r - k;\n        const int first = lo;\n        while (lo < hi) {\n    \
    \        const int mid = lo + (hi - lo) / 2;\n            if (*radius.extremum(first,\
    \ mid + 1) >= k) hi = mid;\n            else lo = mid + 1;\n        }\n      \
    \  return {lo - k + odd, lo + k};\n    }\n\n    void check(int l, int r) const\
    \ {\n        if (l < 0 || l > r || r > size()) throw std::out_of_range(\"palindrome\
    \ range\");\n    }\n\npublic:\n    template<class Seq>\n    explicit PalindromeRangeIndex(const\
    \ Seq& s) {\n        if (std::size_t(s.size()) > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"palindrome index too large\");\n      \
    \  const Manacher m(s);\n        odd_ = Max(std::vector<int>(m.odd().begin(),\
    \ m.odd().end()));\n        even_ = Max(std::vector<int>(m.even().begin(), m.even().end()));\n\
    \    }\n\n    int size() const { return odd_.size(); }\n    std::pair<int, int>\
    \ longest_odd(int l, int r) const { check(l, r); return best(odd_, l, r, true);\
    \ }\n    std::pair<int, int> longest_even(int l, int r) const { check(l, r); return\
    \ best(even_, l, r, false); }\n    std::pair<int, int> longest(int l, int r) const\
    \ {\n        const auto a = longest_odd(l, r), b = longest_even(l, r);\n     \
    \   return a.second - a.first >= b.second - b.first ? a : b;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/string/UniqueSubstringIndex.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/UniqueSubstringIndex.hpp.html\n\
    #line 14 \"daily/string/UniqueSubstringIndex.hpp\"\n\nnamespace eez::daily {\n\
    \nclass UniqueSubstringIndex {\n    int n_;\n    std::vector<int> ends_;\n   \
    \ RangeExtremumIndex<int> shortest_;\n\n    explicit UniqueSubstringIndex(const\
    \ SuffixIndex& index) : n_(index.size()) {\n        const auto adj = index.adjacent_lcp();\n\
    \        std::vector<int> lengths;\n        for (int i = 0; i < n_; ++i) {\n \
    \           const auto r = index.rank(i);\n            const auto len = 1 + std::max(r\
    \ ? adj[r - 1] : 0, r + 1 < n_ ? adj[r] : 0);\n            if (len > n_ - i) break;\n\
    \            ends_.push_back(i + len);\n            lengths.push_back(len);\n\
    \        }\n        shortest_ = RangeExtremumIndex<int>(std::move(lengths));\n\
    \    }\n\npublic:\n    explicit UniqueSubstringIndex(std::string_view s) : UniqueSubstringIndex(SuffixIndex(s))\
    \ {}\n    template<std::integral T, std::size_t Extent>\n    explicit UniqueSubstringIndex(std::span<T,\
    \ Extent> s) : UniqueSubstringIndex(SuffixIndex(s)) {}\n\n    int size() const\
    \ { return n_; }\n\n    std::optional<int> shortest_length_at(int i) const {\n\
    \        if (i < 0 || i >= n_) throw std::out_of_range(\"substring position\"\
    );\n        if (i >= static_cast<int>(ends_.size())) return std::nullopt;\n  \
    \      return ends_[i] - i;\n    }\n\n    std::pair<int, int> shortest_cover(int\
    \ l, int r) const {\n        if (l < 0 || l >= r || r > n_) throw std::out_of_range(\"\
    nonempty cover interval\");\n        const int size = std::min(l + 1, static_cast<int>(ends_.size()));\n\
    \        // Earliest unique endpoints are nondecreasing with the start.\n    \
    \    const int split = static_cast<int>(std::upper_bound(ends_.begin(), ends_.begin()\
    \ + size, r) - ends_.begin());\n        std::pair<int, int> best{0, n_};\n   \
    \     if (split) best = {split - 1, r};\n        if (const auto j = shortest_.arg_extremum(split,\
    \ size)) {\n            const int len = ends_[*j] - *j, current = best.second\
    \ - best.first;\n            if (len < current || (len == current && *j < best.first))\
    \ best = {*j, ends_[*j]};\n        }\n        return best;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 12 \"tests/daily_substring_queries.cpp\"\n#include\
    \ <map>\n#include <random>\n#line 15 \"tests/daily_substring_queries.cpp\"\n#include\
    \ <string>\n#line 19 \"tests/daily_substring_queries.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing namespace std::literals;\n\nvoid check_lz(const std::string&\
    \ s) {\n    const int n = static_cast<int>(s.size());\n    const LZFactorization\
    \ index(s);\n    for (bool overlap : {false, true}) {\n        std::vector<int>\
    \ expect(n);\n        for (int i = 0; i < n; ++i) {\n            for (int j =\
    \ 0; j < i; ++j) {\n                int k = 0;\n                while (i + k <\
    \ n && (overlap || j + k < i) && s[i + k] == s[j + k]) ++k;\n                expect[i]\
    \ = std::max(expect[i], k);\n            }\n            const auto [j, d] = index.previous(i,\
    \ overlap);\n            assert(d == expect[i]);\n            if (!d) assert(j\
    \ == -1);\n            else {\n                assert(0 <= j && j < i && (overlap\
    \ || j + d <= i));\n                assert(s.compare(i, d, s, j, d) == 0);\n \
    \           }\n        }\n        std::string decoded;\n        for (const auto\
    \ [start, len, q] : index.phrases(overlap)) {\n            assert(start == static_cast<int>(decoded.size()));\n\
    \            if (q < 0) {\n                assert(len == 1 && expect[start] ==\
    \ 0);\n                decoded.push_back(s[start]);\n            } else {\n  \
    \              assert(q < start && (overlap || q + len <= start) && len == expect[start]);\n\
    \                for (int k = 0; k < len; ++k) decoded.push_back(decoded.at(q\
    \ + k));\n            }\n        }\n        assert(decoded == s);\n    }\n}\n\n\
    void check_unique_and_distinct(const std::string& s) {\n    const int n = static_cast<int>(s.size());\n\
    \    std::map<std::string, int> counts;\n    for (int l = 0; l < n; ++l)\n   \
    \     for (int r = l + 1; r <= n; ++r) ++counts[s.substr(l, r - l)];\n    const\
    \ DistinctSubstringIndex asc(s), desc(s, true);\n    assert(asc.count() == counts.size()\
    \ && desc.count() == counts.size());\n    assert(!asc.kth(counts.size()) && !desc.kth(counts.size()));\n\
    \    std::vector<std::uint64_t> by_length(n + 1);\n    std::vector<std::string>\
    \ sorted;\n    for (const auto& [word, f] : counts) {\n        (void)f;\n    \
    \    ++by_length[word.size()];\n        sorted.push_back(word);\n    }\n    assert(asc.counts_by_length()\
    \ == by_length && desc.counts_by_length() == by_length);\n    auto check_index\
    \ = [&](const auto& index, const auto& cmp) {\n        std::sort(sorted.begin(),\
    \ sorted.end(), cmp);\n        for (std::size_t i = 0; i < sorted.size(); ++i)\
    \ {\n            const auto [l, r] = *index.kth(i);\n            assert(s.substr(l,\
    \ r - l) == sorted[i]);\n        }\n        for (int l = 0; l < n; ++l) {\n  \
    \          for (int r = l + 1; r <= n; ++r) {\n                const auto word\
    \ = s.substr(l, r - l);\n                const auto want = std::lower_bound(sorted.begin(),\
    \ sorted.end(), word, cmp) - sorted.begin();\n                assert(index.rank(l,\
    \ r) == static_cast<std::uint64_t>(want));\n            }\n        }\n    };\n\
    \    check_index(asc, std::less<std::string>{});\n    check_index(desc, [](const\
    \ auto& a, const auto& b) {\n        return std::lexicographical_compare(a.begin(),\
    \ a.end(), b.begin(), b.end(), std::greater<char>{});\n    });\n\n    const UniqueSubstringIndex\
    \ uniq(s);\n    for (int l = 0; l < n; ++l) {\n        int len = 0;\n        for\
    \ (int size = 1; size <= n - l; ++size)\n            if (counts.at(s.substr(l,\
    \ size)) == 1) { len = size; break; }\n        assert(uniq.shortest_length_at(l).value_or(0)\
    \ == len);\n        for (int r = l + 1; r <= n; ++r) {\n            std::pair<int,\
    \ int> best{0, n};\n            for (int a = 0; a <= l; ++a) {\n             \
    \   for (int b = r; b <= n; ++b) {\n                    if (counts.at(s.substr(a,\
    \ b - a)) == 1 &&\n                        (b - a < best.second - best.first ||\
    \ (b - a == best.second - best.first && a < best.first)))\n                  \
    \      best = {a, b};\n                }\n            }\n            assert(uniq.shortest_cover(l,\
    \ r) == best);\n        }\n    }\n}\n\nvoid check_palindrome(const std::string&\
    \ s) {\n    const PalindromeRangeIndex index(s);\n    const int n = static_cast<int>(s.size());\n\
    \    for (int l = 0; l <= n; ++l) {\n        for (int r = l; r <= n; ++r) {\n\
    \            std::pair<int, int> best[2]{{l, l}, {l, l}};\n            for (int\
    \ a = l; a < r; ++a) {\n                for (int b = a + 1; b <= r; ++b) {\n \
    \                   const auto v = std::string_view(s).substr(a, b - a);\n   \
    \                 if (!std::equal(v.begin(), v.end(), v.rbegin())) continue;\n\
    \                    auto& x = best[(b - a) % 2];\n                    if (b -\
    \ a > x.second - x.first) x = {a, b};\n                }\n            }\n    \
    \        assert(index.longest_even(l, r) == best[0] && index.longest_odd(l, r)\
    \ == best[1]);\n            const auto win = best[0].second - best[0].first >\
    \ best[1].second - best[1].first ? best[0] : best[1];\n            assert(index.longest(l,\
    \ r) == win);\n        }\n    }\n}\n\nvoid check_multi() {\n    std::mt19937 rng(16374958);\n\
    \    for (int t = 0; t < 3000; ++t) {\n        const int q = 1 + rng() % 7;\n\
    \        std::vector<std::string> words(q);\n        std::map<std::string, unsigned>\
    \ mask;\n        for (int id = 0; id < q; ++id) {\n            auto& s = words[id];\n\
    \            s.resize(rng() % 11);\n            for (auto& c : s) c = static_cast<char>(rng()\
    \ % 4 == 0 ? 255 : rng() % 3);\n            if (id && t % 4 == 0) s = words[0];\n\
    \            for (std::size_t i = 0; i < s.size(); ++i)\n                for (std::size_t\
    \ j = i + 1; j <= s.size(); ++j) mask[s.substr(i, j - i)] |= 1U << id;\n     \
    \   }\n        for (int k = 1; k <= q; ++k) {\n            int len = 0;\n    \
    \        for (const auto& [w, m] : mask) if (std::popcount(m) >= k) len = std::max(len,\
    \ static_cast<int>(w.size()));\n            const auto [id, start, got] = longest_shared_substring(words,\
    \ k);\n            assert(got == len && id >= 0 && id < q && start >= 0 && start\
    \ + got <= static_cast<int>(words[id].size()));\n            if (got) assert(std::popcount(mask.at(words[id].substr(start,\
    \ got))) >= k);\n        }\n    }\n    const std::vector<std::string> long_words{std::string(30000,\
    \ 'x'), std::string(40000, 'x'), std::string(50000, 'y')};\n    assert(longest_shared_substring(long_words,\
    \ 2).length == 30000);\n    assert(longest_shared_substring(long_words, 3).length\
    \ == 0);\n}\n\nint main() {\n    for (int n = 0, nwords = 1; n <= 7; ++n, nwords\
    \ *= 3) {\n        for (int x = 0; x < nwords; ++x) {\n            std::string\
    \ s(n, 'a');\n            int t = x;\n            for (auto& c : s) { c += t %\
    \ 3; t /= 3; }\n            check_lz(s);\n            check_unique_and_distinct(s);\n\
    \            check_palindrome(s);\n        }\n    }\n    check_multi();\n    const\
    \ std::vector<int> s{9, -3, 9, -3, 9};\n    const LZFactorization lz{std::span(s)};\n\
    \    const DistinctSubstringIndex index{std::span(s)};\n    const UniqueSubstringIndex\
    \ uniq{std::span(s)};\n    const PalindromeRangeIndex pal(s);\n    assert(lz.previous(2).length\
    \ == 3 && lz.previous(2, false).length == 2);\n    assert(index.count() == 9 &&\
    \ uniq.shortest_cover(2, 3).second - uniq.shortest_cover(2, 3).first == 3);\n\
    \    assert((pal.longest(1, 5) == std::pair{1, 4}));\n\n    constexpr int n =\
    \ 200000;\n    const std::string same(n, 'x');\n    const LZFactorization copies(same);\n\
    \    const UniqueSubstringIndex one(same);\n    const DistinctSubstringIndex distinct(same);\n\
    \    const PalindromeRangeIndex ranges(same);\n    assert(distinct.count() ==\
    \ n && copies.previous(1).length == n - 1);\n    for (int i = 1; i < n; i += 1001)\
    \ {\n        assert(copies.previous(i, false).length == std::min(i, n - i));\n\
    \        assert((one.shortest_cover(i, i + 1) == std::pair{0, n}));\n        assert((ranges.longest(i,\
    \ n) == std::pair{i, n}));\n    }\n}\n"
  code: "#include \"../daily/string/DistinctSubstringIndex.hpp\"\n#include \"../daily/string/LZFactorization.hpp\"\
    \n#include \"../daily/string/MultiStringCommonSubstring.hpp\"\n#include \"../daily/string/PalindromeRangeIndex.hpp\"\
    \n#include \"../daily/string/UniqueSubstringIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <bit>\n#include <functional>\n#include <cstddef>\n\
    #include <cstdint>\n#include <map>\n#include <random>\n#include <span>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing namespace std::literals;\n\nvoid check_lz(const\
    \ std::string& s) {\n    const int n = static_cast<int>(s.size());\n    const\
    \ LZFactorization index(s);\n    for (bool overlap : {false, true}) {\n      \
    \  std::vector<int> expect(n);\n        for (int i = 0; i < n; ++i) {\n      \
    \      for (int j = 0; j < i; ++j) {\n                int k = 0;\n           \
    \     while (i + k < n && (overlap || j + k < i) && s[i + k] == s[j + k]) ++k;\n\
    \                expect[i] = std::max(expect[i], k);\n            }\n        \
    \    const auto [j, d] = index.previous(i, overlap);\n            assert(d ==\
    \ expect[i]);\n            if (!d) assert(j == -1);\n            else {\n    \
    \            assert(0 <= j && j < i && (overlap || j + d <= i));\n           \
    \     assert(s.compare(i, d, s, j, d) == 0);\n            }\n        }\n     \
    \   std::string decoded;\n        for (const auto [start, len, q] : index.phrases(overlap))\
    \ {\n            assert(start == static_cast<int>(decoded.size()));\n        \
    \    if (q < 0) {\n                assert(len == 1 && expect[start] == 0);\n \
    \               decoded.push_back(s[start]);\n            } else {\n         \
    \       assert(q < start && (overlap || q + len <= start) && len == expect[start]);\n\
    \                for (int k = 0; k < len; ++k) decoded.push_back(decoded.at(q\
    \ + k));\n            }\n        }\n        assert(decoded == s);\n    }\n}\n\n\
    void check_unique_and_distinct(const std::string& s) {\n    const int n = static_cast<int>(s.size());\n\
    \    std::map<std::string, int> counts;\n    for (int l = 0; l < n; ++l)\n   \
    \     for (int r = l + 1; r <= n; ++r) ++counts[s.substr(l, r - l)];\n    const\
    \ DistinctSubstringIndex asc(s), desc(s, true);\n    assert(asc.count() == counts.size()\
    \ && desc.count() == counts.size());\n    assert(!asc.kth(counts.size()) && !desc.kth(counts.size()));\n\
    \    std::vector<std::uint64_t> by_length(n + 1);\n    std::vector<std::string>\
    \ sorted;\n    for (const auto& [word, f] : counts) {\n        (void)f;\n    \
    \    ++by_length[word.size()];\n        sorted.push_back(word);\n    }\n    assert(asc.counts_by_length()\
    \ == by_length && desc.counts_by_length() == by_length);\n    auto check_index\
    \ = [&](const auto& index, const auto& cmp) {\n        std::sort(sorted.begin(),\
    \ sorted.end(), cmp);\n        for (std::size_t i = 0; i < sorted.size(); ++i)\
    \ {\n            const auto [l, r] = *index.kth(i);\n            assert(s.substr(l,\
    \ r - l) == sorted[i]);\n        }\n        for (int l = 0; l < n; ++l) {\n  \
    \          for (int r = l + 1; r <= n; ++r) {\n                const auto word\
    \ = s.substr(l, r - l);\n                const auto want = std::lower_bound(sorted.begin(),\
    \ sorted.end(), word, cmp) - sorted.begin();\n                assert(index.rank(l,\
    \ r) == static_cast<std::uint64_t>(want));\n            }\n        }\n    };\n\
    \    check_index(asc, std::less<std::string>{});\n    check_index(desc, [](const\
    \ auto& a, const auto& b) {\n        return std::lexicographical_compare(a.begin(),\
    \ a.end(), b.begin(), b.end(), std::greater<char>{});\n    });\n\n    const UniqueSubstringIndex\
    \ uniq(s);\n    for (int l = 0; l < n; ++l) {\n        int len = 0;\n        for\
    \ (int size = 1; size <= n - l; ++size)\n            if (counts.at(s.substr(l,\
    \ size)) == 1) { len = size; break; }\n        assert(uniq.shortest_length_at(l).value_or(0)\
    \ == len);\n        for (int r = l + 1; r <= n; ++r) {\n            std::pair<int,\
    \ int> best{0, n};\n            for (int a = 0; a <= l; ++a) {\n             \
    \   for (int b = r; b <= n; ++b) {\n                    if (counts.at(s.substr(a,\
    \ b - a)) == 1 &&\n                        (b - a < best.second - best.first ||\
    \ (b - a == best.second - best.first && a < best.first)))\n                  \
    \      best = {a, b};\n                }\n            }\n            assert(uniq.shortest_cover(l,\
    \ r) == best);\n        }\n    }\n}\n\nvoid check_palindrome(const std::string&\
    \ s) {\n    const PalindromeRangeIndex index(s);\n    const int n = static_cast<int>(s.size());\n\
    \    for (int l = 0; l <= n; ++l) {\n        for (int r = l; r <= n; ++r) {\n\
    \            std::pair<int, int> best[2]{{l, l}, {l, l}};\n            for (int\
    \ a = l; a < r; ++a) {\n                for (int b = a + 1; b <= r; ++b) {\n \
    \                   const auto v = std::string_view(s).substr(a, b - a);\n   \
    \                 if (!std::equal(v.begin(), v.end(), v.rbegin())) continue;\n\
    \                    auto& x = best[(b - a) % 2];\n                    if (b -\
    \ a > x.second - x.first) x = {a, b};\n                }\n            }\n    \
    \        assert(index.longest_even(l, r) == best[0] && index.longest_odd(l, r)\
    \ == best[1]);\n            const auto win = best[0].second - best[0].first >\
    \ best[1].second - best[1].first ? best[0] : best[1];\n            assert(index.longest(l,\
    \ r) == win);\n        }\n    }\n}\n\nvoid check_multi() {\n    std::mt19937 rng(16374958);\n\
    \    for (int t = 0; t < 3000; ++t) {\n        const int q = 1 + rng() % 7;\n\
    \        std::vector<std::string> words(q);\n        std::map<std::string, unsigned>\
    \ mask;\n        for (int id = 0; id < q; ++id) {\n            auto& s = words[id];\n\
    \            s.resize(rng() % 11);\n            for (auto& c : s) c = static_cast<char>(rng()\
    \ % 4 == 0 ? 255 : rng() % 3);\n            if (id && t % 4 == 0) s = words[0];\n\
    \            for (std::size_t i = 0; i < s.size(); ++i)\n                for (std::size_t\
    \ j = i + 1; j <= s.size(); ++j) mask[s.substr(i, j - i)] |= 1U << id;\n     \
    \   }\n        for (int k = 1; k <= q; ++k) {\n            int len = 0;\n    \
    \        for (const auto& [w, m] : mask) if (std::popcount(m) >= k) len = std::max(len,\
    \ static_cast<int>(w.size()));\n            const auto [id, start, got] = longest_shared_substring(words,\
    \ k);\n            assert(got == len && id >= 0 && id < q && start >= 0 && start\
    \ + got <= static_cast<int>(words[id].size()));\n            if (got) assert(std::popcount(mask.at(words[id].substr(start,\
    \ got))) >= k);\n        }\n    }\n    const std::vector<std::string> long_words{std::string(30000,\
    \ 'x'), std::string(40000, 'x'), std::string(50000, 'y')};\n    assert(longest_shared_substring(long_words,\
    \ 2).length == 30000);\n    assert(longest_shared_substring(long_words, 3).length\
    \ == 0);\n}\n\nint main() {\n    for (int n = 0, nwords = 1; n <= 7; ++n, nwords\
    \ *= 3) {\n        for (int x = 0; x < nwords; ++x) {\n            std::string\
    \ s(n, 'a');\n            int t = x;\n            for (auto& c : s) { c += t %\
    \ 3; t /= 3; }\n            check_lz(s);\n            check_unique_and_distinct(s);\n\
    \            check_palindrome(s);\n        }\n    }\n    check_multi();\n    const\
    \ std::vector<int> s{9, -3, 9, -3, 9};\n    const LZFactorization lz{std::span(s)};\n\
    \    const DistinctSubstringIndex index{std::span(s)};\n    const UniqueSubstringIndex\
    \ uniq{std::span(s)};\n    const PalindromeRangeIndex pal(s);\n    assert(lz.previous(2).length\
    \ == 3 && lz.previous(2, false).length == 2);\n    assert(index.count() == 9 &&\
    \ uniq.shortest_cover(2, 3).second - uniq.shortest_cover(2, 3).first == 3);\n\
    \    assert((pal.longest(1, 5) == std::pair{1, 4}));\n\n    constexpr int n =\
    \ 200000;\n    const std::string same(n, 'x');\n    const LZFactorization copies(same);\n\
    \    const UniqueSubstringIndex one(same);\n    const DistinctSubstringIndex distinct(same);\n\
    \    const PalindromeRangeIndex ranges(same);\n    assert(distinct.count() ==\
    \ n && copies.previous(1).length == n - 1);\n    for (int i = 1; i < n; i += 1001)\
    \ {\n        assert(copies.previous(i, false).length == std::min(i, n - i));\n\
    \        assert((one.shortest_cover(i, i + 1) == std::pair{0, n}));\n        assert((ranges.longest(i,\
    \ n) == std::pair{i, n}));\n    }\n}\n"
  dependsOn:
  - daily/string/DistinctSubstringIndex.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/LZFactorization.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  - daily/string/MultiStringCommonSubstring.hpp
  - daily/string/PalindromeRangeIndex.hpp
  - daily/string/Manacher.hpp
  - daily/string/UniqueSubstringIndex.hpp
  isVerificationFile: false
  path: tests/daily_substring_queries.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_substring_queries.cpp
layout: document
redirect_from:
- /library/tests/daily_substring_queries.cpp
- /library/tests/daily_substring_queries.cpp.html
title: tests/daily_substring_queries.cpp
---
