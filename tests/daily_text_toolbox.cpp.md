---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AffineGapAlignment.hpp
    title: "\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\u30D7\u8CBB\u7528\u3067\u306E\
      \u5927\u57DF\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
  - icon: ':warning:'
    path: daily/string/BurrowsWheelerTransform.hpp
    title: "Burrows\u2013Wheeler\u5909\u63DB\u3068\u9006\u5909\u63DB"
  - icon: ':warning:'
    path: daily/string/ParameterizedMatching.hpp
    title: "\u8A18\u53F7\u306E\u4E00\u5BFE\u4E00\u7F6E\u63DB\u3067\u4E00\u81F4\u3059\
      \u308B\u9023\u7D9A\u90E8\u5206\u5217\u306E\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/ShortestCommonSuperstring.hpp
    title: "\u6700\u77ED\u5171\u901A\u8D85\u6587\u5B57\u5217"
  - icon: ':warning:'
    path: daily/string/SubstringConcatenation.hpp
    title: "\u90E8\u5206\u5217\u533A\u9593\u3092\u3064\u306A\u3044\u3060\u4EEE\u60F3\
      \u5217\u306E\u6BD4\u8F03"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/AffineGapAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class AlignmentColumn { pair, first_only, second_only\
    \ };\nstruct AffineGapCosts {\n    std::uint64_t mismatch, open, extend;\n};\n\
    struct AffineGapAlignment {\n    std::uint64_t cost;\n    std::vector<AlignmentColumn>\
    \ columns;\n};\n\n// A consecutive gap of length l costs open+(l-1)*extend.\n\
    inline AffineGapAlignment affine_gap_alignment(std::string_view a, std::string_view\
    \ b,\n                                               AffineGapCosts c, bool traceback\
    \ = true) {\n    using U = std::uint64_t;\n    using Row = std::array<U, 3>;\n\
    \    constexpr U inf = std::numeric_limits<U>::max();\n    const std::size_t n\
    \ = a.size(), m = b.size();\n    const U max_cost = std::max({c.mismatch, c.open,\
    \ c.extend});\n    if (n == std::numeric_limits<std::size_t>::max() || m == std::numeric_limits<std::size_t>::max()\
    \ ||\n        (max_cost && (n > (inf - 1) / max_cost || m > (inf - 1) / max_cost\
    \ - n)))\n        throw std::length_error(\"affine alignment length/cost overflow\"\
    );\n    std::vector<unsigned char> table;\n    if (traceback) {\n        if (n\
    \ + 1 > table.max_size() / (m + 1))\n            throw std::length_error(\"affine\
    \ alignment trace too large\");\n        table.resize((n + 1) * (m + 1));\n  \
    \  }\n    const Row unreachable{inf, inf, inf};\n    std::vector<Row> prev(m +\
    \ 1, unreachable), cur = prev;\n    const auto add = [&](U v, U x) { return v\
    \ == inf ? inf : v + x; };\n    for (std::size_t i = 0; i <= n; ++i) {\n     \
    \   for (std::size_t j = 0; j <= m; ++j) {\n            if (!i && !j) {\n    \
    \            cur[0] = {0, inf, inf};\n                continue;\n            }\n\
    \            unsigned char code = 0;\n            for (unsigned state = 0; state\
    \ < 3; ++state) {\n                cur[j][state] = inf;\n                if ((state\
    \ != 2 && !i) || (state != 1 && !j)) continue;\n                const Row& src\
    \ = state == 0 ? prev[j - 1] : state == 1 ? prev[j] : cur[j - 1];\n          \
    \      for (unsigned from = 0; from < 3; ++from) {\n                    const\
    \ U delta = state == 0 ? (a[i - 1] == b[j - 1] ? 0 : c.mismatch)\n           \
    \                                    : from == state ? c.extend : c.open;\n  \
    \                  if (const U x = add(src[from], delta); x < cur[j][state]) {\n\
    \                        cur[j][state] = x;\n                        code = static_cast<unsigned\
    \ char>((code & ~(3u << (2 * state))) | (from << (2 * state)));\n            \
    \        }\n                }\n            }\n            if (traceback) table[i\
    \ * (m + 1) + j] = code;\n        }\n        cur.swap(prev);\n    }\n    const\
    \ auto best = std::min_element(prev[m].begin(), prev[m].end());\n    AffineGapAlignment\
    \ out{*best, {}};\n    if (traceback) {\n        unsigned state = unsigned(best\
    \ - prev[m].begin());\n        for (std::size_t i = n, j = m; i || j;) {\n   \
    \         const auto from = (table[i * (m + 1) + j] >> (2 * state)) & 3u;\n  \
    \          out.columns.push_back(static_cast<AlignmentColumn>(state));\n     \
    \       if (state != 2) --i;\n            if (state != 1) --j;\n            state\
    \ = from;\n        }\n        std::reverse(out.columns.begin(), out.columns.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/BurrowsWheelerTransform.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/BurrowsWheelerTransform.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#line 5 \"daily/string/SuffixIndex.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 10 \"daily/string/SuffixIndex.hpp\"\n#include <numeric>\n#include <span>\n\
    #line 14 \"daily/string/SuffixIndex.hpp\"\n#include <utility>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 8 \"daily/string/BurrowsWheelerTransform.hpp\"\
    \n#include <string>\n#line 11 \"daily/string/BurrowsWheelerTransform.hpp\"\n\n\
    namespace eez::daily {\n\nstruct BurrowsWheelerTransform {\n    std::string last;\n\
    \    std::size_t primary; // Position of the removed sentinel in the full last\
    \ column.\n};\n\ninline BurrowsWheelerTransform burrows_wheeler_transform(std::string_view\
    \ s) {\n    if (s.empty()) return {{}, 0};\n    const SuffixIndex index(s);\n\
    \    BurrowsWheelerTransform out{{}, 0};\n    out.last.reserve(s.size());\n  \
    \  out.last.push_back(s.back()); // The sentinel-only suffix sorts first.\n  \
    \  const auto sa = index.suffix_array();\n    for (std::size_t i = 0; i < sa.size();\
    \ ++i)\n        if (sa[i]) out.last.push_back(s[sa[i] - 1]);\n        else out.primary\
    \ = i + 1;\n    return out;\n}\n\ninline std::string inverse_burrows_wheeler(const\
    \ BurrowsWheelerTransform& t) {\n    const std::size_t n = t.last.size();\n  \
    \  if (t.primary > n || n == std::numeric_limits<std::size_t>::max())\n      \
    \  throw std::invalid_argument(\"invalid Burrows-Wheeler primary row\");\n   \
    \ std::array<std::size_t, 256> count{};\n    for (unsigned char c : t.last) ++count[c];\n\
    \    for (std::size_t i = 0, sum = 1; i < count.size(); ++i) {\n        const\
    \ auto add = count[i];\n        count[i] = sum;\n        sum += add;\n    }\n\
    \    const auto last = [&](std::size_t i) { return t.last[i - (i > t.primary)];\
    \ };\n    std::vector<std::size_t> lf(n + 1);\n    for (std::size_t i = 0; i <=\
    \ n; ++i)\n        if (i != t.primary) lf[i] = count[static_cast<unsigned char>(last(i))]++;\n\
    \    std::string out(n, '\\0');\n    std::size_t row = t.primary;\n    for (std::size_t\
    \ i = n; i > 0; --i) {\n        row = lf[row];\n        if (row == t.primary)\
    \ throw std::invalid_argument(\"Burrows-Wheeler data has multiple cycles\");\n\
    \        out[i - 1] = last(row);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/ParameterizedMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ParameterizedMatching.hpp.html\n\
    #line 5 \"daily/string/ParameterizedMatching.hpp\"\n#include <map>\n#line 9 \"\
    daily/string/ParameterizedMatching.hpp\"\n#include <type_traits>\n#line 11 \"\
    daily/string/ParameterizedMatching.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ parameterized_matching_detail {\ninline std::vector<std::size_t> previous(std::string_view\
    \ s) {\n    std::array<std::size_t, 256> pos{};\n    std::vector<std::size_t>\
    \ out(s.size());\n    for (std::size_t i = 0; i < s.size(); ++i) {\n        auto&\
    \ p = pos[static_cast<unsigned char>(s[i])];\n        out[i] = p ? i + 1 - p :\
    \ 0;\n        p = i + 1;\n    }\n    return out;\n}\n\ntemplate<class T, std::size_t\
    \ E>\nstd::vector<std::size_t> previous(std::span<T, E> s) {\n    std::map<std::remove_cv_t<T>,\
    \ std::size_t> pos;\n    std::vector<std::size_t> out(s.size());\n    for (std::size_t\
    \ i = 0; i < s.size(); ++i) {\n        auto [p, is_new] = pos.try_emplace(s[i],\
    \ i);\n        if (!is_new) {\n            out[i] = i - p->second;\n         \
    \   p->second = i;\n        }\n    }\n    return out;\n}\n} // namespace parameterized_matching_detail\n\
    \n// Matches equality patterns, not the actual symbol values.\ntemplate<class\
    \ Text, class Pattern>\nstd::vector<std::size_t> parameterized_occurrences(const\
    \ Text& text, const Pattern& pattern) {\n    const std::size_t n = text.size(),\
    \ m = pattern.size();\n    if (!m) {\n        std::vector<std::size_t> out(n +\
    \ 1);\n        std::iota(out.begin(), out.end(), std::size_t{0});\n        return\
    \ out;\n    }\n    if (m > n) return {};\n    const auto p = parameterized_matching_detail::previous(pattern);\n\
    \    const auto t = parameterized_matching_detail::previous(text);\n    const\
    \ auto ok = [&](std::size_t k, std::size_t d) {\n        return p[k] == 0 ? (d\
    \ == 0 || d > k) : p[k] == d;\n    };\n    std::vector<std::size_t> pi(m), out;\n\
    \    for (std::size_t i = 1, k = 0; i < m; ++i) {\n        while (k && !ok(k,\
    \ p[i])) k = pi[k - 1];\n        if (ok(k, p[i])) ++k;\n        pi[i] = k;\n \
    \   }\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k && !ok(k,\
    \ t[i])) k = pi[k - 1];\n        if (ok(k, t[i])) ++k;\n        if (k == m) {\n\
    \            out.push_back(i + 1 - m);\n            k = pi[k - 1];\n        }\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/ShortestCommonSuperstring.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/ShortestCommonSuperstring.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 6 \"daily/string/PrefixFunction.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> prefix_function(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> pi(n);\n    for (std::size_t i =\
    \ 1; i < n; ++i) {\n        auto k = pi[i - 1];\n        while (k && !(s[i] ==\
    \ s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n        pi[i] = k;\n\
    \    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\nstd::vector<std::size_t>\
    \ kmp_occurrences(const Text& text, const Pattern& pattern) {\n    const std::size_t\
    \ n = text.size(), m = pattern.size();\n    if (!m) {\n        std::vector<std::size_t>\
    \ out(n + 1);\n        std::iota(out.begin(), out.end(), std::size_t{0});\n  \
    \      return out;\n    }\n    if (m > n) return {};\n    const auto pi = eez::daily::prefix_function(pattern);\n\
    \    std::vector<std::size_t> out;\n    for (std::size_t i = 0, k = 0; i < n;\
    \ ++i) {\n        while (k && !(text[i] == pattern[k])) k = pi[k - 1];\n     \
    \   if (text[i] == pattern[k]) ++k;\n        if (k == m) {\n            out.push_back(i\
    \ + 1 - m);\n            k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\
    \n} // namespace eez::daily\n#line 13 \"daily/string/ShortestCommonSuperstring.hpp\"\
    \n\nnamespace eez::daily {\n\n// One shortest byte string containing all words.\
    \ Equal-length answers need not\n// be lexicographically smallest. At most 18\
    \ words may remain after elimination.\ninline std::string shortest_common_superstring(std::span<const\
    \ std::string_view> words) {\n    const auto scan = [](std::string_view text,\
    \ std::string_view p, const auto& pi) {\n        std::size_t k = 0;\n        for\
    \ (char c : text) {\n            while (k && c != p[k]) k = pi[k - 1];\n     \
    \       if (c == p[k] && ++k == p.size()) return std::pair{true, k};\n       \
    \ }\n        return std::pair{false, k};\n    };\n    std::vector<std::string_view>\
    \ s;\n    std::size_t sum = 0;\n    for (std::size_t i = 0; i < words.size();\
    \ ++i) {\n        if (words[i].empty()) continue;\n        const auto pi = prefix_function(words[i]);\n\
    \        bool redundant = false;\n        for (std::size_t j = 0; j < words.size()\
    \ && !redundant; ++j)\n            if (words[j].size() > words[i].size() ||\n\
    \                (j < i && words[j].size() == words[i].size()))\n            \
    \    redundant = scan(words[j], words[i], pi).first;\n        if (redundant) continue;\n\
    \        if (s.size() == 18 || words[i].size() >= std::size_t(std::numeric_limits<int>::max())\
    \ - sum)\n            throw std::length_error(\"shortest common superstring too\
    \ large\");\n        s.push_back(words[i]);\n        sum += words[i].size();\n\
    \    }\n    if (s.empty()) return {};\n    const unsigned k = unsigned(s.size()),\
    \ full = (1u << k) - 1;\n    std::vector<std::vector<int>> append(k, std::vector<int>(k));\n\
    \    for (unsigned j = 0; j < k; ++j) {\n        const auto pi = prefix_function(s[j]);\n\
    \        for (unsigned i = 0; i < k; ++i)\n            if (i != j) append[i][j]\
    \ = int(s[j].size() - scan(s[i], s[j], pi).second);\n    }\n    constexpr auto\
    \ inf = std::numeric_limits<int>::max();\n    std::vector<int> dp((std::size_t(full)\
    \ + 1) * k, inf);\n    const auto at = [&](unsigned mask, unsigned i) -> int&\
    \ { return dp[std::size_t(mask) * k + i]; };\n    for (unsigned i = 0; i < k;\
    \ ++i) at(1u << i, i) = int(s[i].size());\n    for (unsigned mask = 1; mask <=\
    \ full; ++mask)\n        for (unsigned a = mask; a; a &= a - 1) {\n          \
    \  unsigned i = std::countr_zero(a);\n            for (unsigned b = full ^ mask;\
    \ b; b &= b - 1) {\n                unsigned j = std::countr_zero(b);\n      \
    \          auto& v = at(mask | (1u << j), j);\n                v = std::min(v,\
    \ at(mask, i) + append[i][j]);\n            }\n        }\n    unsigned last =\
    \ 0;\n    for (unsigned i = 1; i < k; ++i)\n        if (at(full, i) < at(full,\
    \ last)) last = i;\n    std::vector<unsigned> path{last};\n    for (unsigned mask\
    \ = full; mask & (mask - 1);) {\n        const auto next = mask ^ (1u << last);\n\
    \        for (unsigned a = next; a; a &= a - 1) {\n            const unsigned\
    \ i = std::countr_zero(a);\n            if (at(next, i) + append[i][last] == at(mask,\
    \ last)) {\n                path.push_back(i);\n                last = i;\n  \
    \              break;\n            }\n        }\n        mask = next;\n    }\n\
    \    std::string result(s[path.back()]);\n    for (unsigned i = unsigned(path.size())\
    \ - 1; i > 0; --i) {\n        const unsigned a = path[i], b = path[i - 1];\n \
    \       result.append(s[b].substr(s[b].size() - append[a][b]));\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/string/SubstringConcatenation.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SubstringConcatenation.hpp.html\n\
    #line 12 \"daily/string/SubstringConcatenation.hpp\"\n\nnamespace eez::daily {\n\
    \nclass SubstringConcatenation {\n    SuffixIndex index_;\npublic:\n    using\
    \ Interval = std::pair<int, int>;\n    struct Result { std::size_t lcp; int order;\
    \ };\n\n    explicit SubstringConcatenation(std::string_view s, bool descending\
    \ = false)\n        : index_(s, descending) {}\n    template<std::integral T,\
    \ std::size_t E>\n    explicit SubstringConcatenation(std::span<T, E> s, bool\
    \ descending = false)\n        : index_(s, descending) {}\n\n    Result compare(std::span<const\
    \ Interval> a, std::span<const Interval> b) const {\n        const auto check\
    \ = [&](std::span<const Interval> xs) {\n            std::size_t total = 0;\n\
    \            for (const auto& [l, r] : xs) {\n                if (l < 0 || r <\
    \ l || r > index_.size())\n                    throw std::out_of_range(\"invalid\
    \ concatenation interval\");\n                if (std::size_t(r - l) > std::numeric_limits<std::size_t>::max()\
    \ - total)\n                    throw std::length_error(\"virtual concatenation\
    \ too long\");\n                total += r - l;\n            }\n        };\n \
    \       check(a); check(b);\n        std::size_t i = 0, j = 0, lcp = 0;\n    \
    \    int x = 0, y = 0;\n        while (true) {\n            while (i < a.size()\
    \ && x == a[i].second - a[i].first) { ++i; x = 0; }\n            while (j < b.size()\
    \ && y == b[j].second - b[j].first) { ++j; y = 0; }\n            if (i == a.size()\
    \ || j == b.size())\n                return {lcp, (i != a.size()) - (j != b.size())};\n\
    \            const auto [l, r] = a[i];\n            const auto [s, t] = b[j];\n\
    \            const int cap = std::min(r - l - x, t - s - y);\n            const\
    \ int len = std::min(cap, index_.lce(l + x, s + y));\n            lcp += len;\n\
    \            if (len != cap)\n                return {lcp, index_.rank(l + x)\
    \ < index_.rank(s + y) ? -1 : 1};\n            x += len;\n            y += len;\n\
    \        }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"tests/daily_text_toolbox.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_text_toolbox.cpp\"\n#include <random>\n\
    #line 15 \"tests/daily_text_toolbox.cpp\"\nusing namespace eez::daily;\n\nstatic\
    \ std::string word(std::mt19937& g, unsigned n, unsigned alphabet, bool high =\
    \ false) {\n    std::string s(n, '\\0');\n    for (char& c : s) c = char((high\
    \ ? 250 : 0) + g() % alphabet);\n    return s;\n}\n\nstatic std::uint64_t alignment_oracle(std::string_view\
    \ a, std::string_view b, AffineGapCosts c,\n                                 \
    \     AlignmentColumn prev = AlignmentColumn::pair) {\n    using C = AlignmentColumn;\n\
    \    if (a.empty() && b.empty()) return 0;\n    std::uint64_t result = std::numeric_limits<std::uint64_t>::max();\n\
    \    if (!a.empty() && !b.empty()) result = std::min(result,\n        (a.front()\
    \ == b.front() ? 0 : c.mismatch) + alignment_oracle(a.substr(1), b.substr(1),\
    \ c, C::pair));\n    if (!a.empty()) result = std::min(result, (prev == C::first_only\
    \ ? c.extend : c.open) +\n        alignment_oracle(a.substr(1), b, c, C::first_only));\n\
    \    if (!b.empty()) result = std::min(result, (prev == C::second_only ? c.extend\
    \ : c.open) +\n        alignment_oracle(a, b.substr(1), c, C::second_only));\n\
    \    return result;\n}\n\nstatic BurrowsWheelerTransform bwt_oracle(std::string_view\
    \ s) {\n    std::vector<std::vector<int>> rotations;\n    std::vector<int> v;\n\
    \    for (unsigned char c : s) v.push_back(c + 1);\n    v.push_back(0);\n    for\
    \ (std::size_t i = 0; i < v.size(); ++i) {\n        rotations.push_back(v);\n\
    \        std::rotate(v.begin(), v.begin() + 1, v.end());\n    }\n    std::sort(rotations.begin(),\
    \ rotations.end());\n    BurrowsWheelerTransform result{{}, 0};\n    for (std::size_t\
    \ i = 0; i < rotations.size(); ++i)\n        if (int p = rotations[i].back())\
    \ result.last.push_back(char(p - 1));\n        else result.primary = i;\n    return\
    \ result;\n}\n\nstatic std::vector<std::size_t> match_oracle(std::string_view\
    \ t, std::string_view p) {\n    std::vector<std::size_t> out;\n    if (p.size()\
    \ > t.size()) return out;\n    for (std::size_t k = 0; k <= t.size() - p.size();\
    \ ++k) {\n        bool ok = true;\n        for (std::size_t i = 0; i < p.size();\
    \ ++i)\n            for (std::size_t j = 0; j < i; ++j)\n                if ((p[i]\
    \ == p[j]) != (t[k + i] == t[k + j])) ok = false;\n        if (ok) out.push_back(k);\n\
    \    }\n    return out;\n}\n\nstatic bool contains_all(std::string_view s, std::span<const\
    \ std::string_view> w) {\n    return std::all_of(w.begin(), w.end(), [&](auto\
    \ t) { return s.find(t) != s.npos; });\n}\n\nstatic std::size_t superstring_oracle(std::span<const\
    \ std::string_view> w) {\n    for (unsigned n = 0; n <= 12; ++n)\n        for\
    \ (unsigned mask = 0; mask < (1u << n); ++mask) {\n            std::string s(n,\
    \ '\\0');\n            for (unsigned i = 0; i < n; ++i) s[i] = (mask >> i) & 1;\n\
    \            if (contains_all(s, w)) return n;\n        }\n    assert(false);\n\
    \    return 0;\n}\n\nint main() {\n    std::mt19937 g(118250);\n    for (int t\
    \ = 0; t < 1000; ++t) {\n        const auto a = word(g, g() % 6, 4), b = word(g,\
    \ g() % 6, 4);\n        const AffineGapCosts c{g() % 11, g() % 11, g() % 11};\n\
    \        const auto result = affine_gap_alignment(a, b, c);\n        assert(result.cost\
    \ == alignment_oracle(a, b, c));\n        const auto score = affine_gap_alignment(a,\
    \ b, c, false);\n        assert(score.cost == result.cost && score.columns.empty());\n\
    \        std::size_t i = 0, j = 0;\n        std::uint64_t cost = 0;\n        auto\
    \ prev = AlignmentColumn::pair;\n        for (auto col : result.columns) {\n \
    \           if (col == AlignmentColumn::pair) {\n                assert(i < a.size()\
    \ && j < b.size());\n                if (a[i++] != b[j++]) cost += c.mismatch;\n\
    \            } else {\n                if (col == AlignmentColumn::first_only)\
    \ assert(i++ < a.size());\n                else assert(j++ < b.size());\n    \
    \            cost += col == prev ? c.extend : c.open;\n            }\n       \
    \     prev = col;\n        }\n        assert(i == a.size() && j == b.size() &&\
    \ cost == result.cost);\n    }\n    for (int t = 0; t < 2500; ++t) {\n       \
    \ const auto s = word(g, g() % 32, 6, t % 2 != 0);\n        const auto a = burrows_wheeler_transform(s),\
    \ b = bwt_oracle(s);\n        assert(a.primary == b.primary && a.last == b.last);\n\
    \        assert(inverse_burrows_wheeler(a) == s);\n    }\n    for (unsigned n\
    \ = 0; n <= 9; ++n) {\n        for (unsigned mask = 0; mask < (1u << n); ++mask)\
    \ {\n            std::string last(n, '\\0');\n            for (unsigned i = 0;\
    \ i < n; ++i) last[i] = char(mask >> i & 1);\n            for (unsigned row =\
    \ 0; row <= n; ++row) {\n                try {\n                    const auto\
    \ inv = inverse_burrows_wheeler({last, row});\n                    const auto\
    \ r = burrows_wheeler_transform(inv);\n                    assert(r.primary ==\
    \ row && r.last == last);\n                } catch (const std::invalid_argument&)\
    \ {}\n            }\n        }\n    }\n    for (int size = 0; size <= 9; ++size)\n\
    \        for (unsigned mask = 0; mask < (1u << size); ++mask) {\n            std::string\
    \ s(size, '\\0');\n            for (int i = 0; i < size; ++i) s[i] = char(mask\
    \ >> i & 1);\n            for (unsigned n = 0; n <= 5; ++n) for (unsigned m =\
    \ 0; m < (1u << n); ++m) {\n                std::string p(n, '\\0');\n       \
    \         for (unsigned i = 0; i < n; ++i) p[i] = char(254 + (m >> i & 1));\n\
    \                assert(parameterized_occurrences(s, p) == match_oracle(s, p));\n\
    \            }\n        }\n    for (int t = 0; t < 6500; ++t) {\n        const\
    \ auto s = word(g, g() % 51, 5, t % 2 != 0), p = word(g, g() % 15, 5, t % 2 ==\
    \ 0);\n        const auto expected = match_oracle(s, p);\n        assert(parameterized_occurrences(s,\
    \ p) == expected);\n        std::vector<int> v(s.begin(), s.end());\n        std::vector<long\
    \ long> z(p.begin(), p.end());\n        assert(parameterized_occurrences(std::span(v),\
    \ std::span(z)) == expected);\n    }\n    for (int t = 0; t < 800; ++t) {\n  \
    \      std::vector<std::string> words(g() % 5);\n        std::vector<std::string_view>\
    \ views;\n        for (auto& s : words) s = word(g, g() % 4, 2);\n        for\
    \ (const auto& s : words) views.push_back(s);\n        const auto answer = shortest_common_superstring(views);\n\
    \        assert(contains_all(answer, views) && answer.size() == superstring_oracle(views));\n\
    \    }\n    for (int t = 0; t < 3000; ++t) {\n        const auto s = word(g, g()\
    \ % 75, 4, t % 2 != 0);\n        const auto pieces = [&](std::vector<SubstringConcatenation::Interval>&\
    \ xs) {\n            std::string out;\n            for (auto& [l, r] : xs) {\n\
    \                l = int(g() % (s.size() + 1)); r = int(g() % (s.size() + 1));\n\
    \                if (l > r) std::swap(l, r);\n                out.append(s, l,\
    \ r - l);\n            }\n            return out;\n        };\n        std::vector<SubstringConcatenation::Interval>\
    \ l(g() % 12), r(g() % 12);\n        const auto a = pieces(l), b = pieces(r);\n\
    \        const auto same = std::mismatch(a.begin(), a.end(), b.begin(), b.end());\n\
    \        const auto lcp = std::size_t(same.first - a.begin());\n        for (bool\
    \ descending : {false, true}) {\n            const SubstringConcatenation index(s,\
    \ descending);\n            const int expected = (same.first != a.end() && same.second\
    \ != b.end())\n                ? ((static_cast<unsigned char>(*same.first) > static_cast<unsigned\
    \ char>(*same.second)) ? 1 : -1)\n                    * (descending ? -1 : 1)\n\
    \                : (a.size() > b.size()) - (a.size() < b.size());\n          \
    \  const auto answer = index.compare(l, r);\n            assert(answer.lcp ==\
    \ lcp && answer.order == expected);\n        }\n    }\n    {\n        const std::string\
    \ s(300000, char(255));\n        const auto result = burrows_wheeler_transform(s);\n\
    \        assert(result.primary == s.size() && result.last == s);\n        assert(inverse_burrows_wheeler(result)\
    \ == s);\n        assert(parameterized_occurrences(s, std::string(1000, char(0))).size()\
    \ == 299001);\n        const SubstringConcatenation index(s);\n        std::vector<SubstringConcatenation::Interval>\
    \ long_list(10000, {0, int(s.size())});\n        const auto long_output = index.compare(long_list,\
    \ long_list);\n        assert(long_output.lcp == 10000 * s.size() && long_output.order\
    \ == 0);\n    }\n    {\n        bool bad = false;\n        try { (void)inverse_burrows_wheeler({\"\
    aaa\", 0}); }\n        catch (const std::invalid_argument&) { bad = true; }\n\
    \        assert(bad);\n        bad = false;\n        try { (void)affine_gap_alignment(\"\
    a\", \"b\", {0, std::numeric_limits<std::uint64_t>::max(), 0}); }\n        catch\
    \ (const std::length_error&) { bad = true; }\n        assert(bad);\n    }\n}\n"
  code: "#include \"../daily/string/AffineGapAlignment.hpp\"\n#include \"../daily/string/BurrowsWheelerTransform.hpp\"\
    \n#include \"../daily/string/ParameterizedMatching.hpp\"\n#include \"../daily/string/ShortestCommonSuperstring.hpp\"\
    \n#include \"../daily/string/SubstringConcatenation.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <span>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    using namespace eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned\
    \ n, unsigned alphabet, bool high = false) {\n    std::string s(n, '\\0');\n \
    \   for (char& c : s) c = char((high ? 250 : 0) + g() % alphabet);\n    return\
    \ s;\n}\n\nstatic std::uint64_t alignment_oracle(std::string_view a, std::string_view\
    \ b, AffineGapCosts c,\n                                      AlignmentColumn\
    \ prev = AlignmentColumn::pair) {\n    using C = AlignmentColumn;\n    if (a.empty()\
    \ && b.empty()) return 0;\n    std::uint64_t result = std::numeric_limits<std::uint64_t>::max();\n\
    \    if (!a.empty() && !b.empty()) result = std::min(result,\n        (a.front()\
    \ == b.front() ? 0 : c.mismatch) + alignment_oracle(a.substr(1), b.substr(1),\
    \ c, C::pair));\n    if (!a.empty()) result = std::min(result, (prev == C::first_only\
    \ ? c.extend : c.open) +\n        alignment_oracle(a.substr(1), b, c, C::first_only));\n\
    \    if (!b.empty()) result = std::min(result, (prev == C::second_only ? c.extend\
    \ : c.open) +\n        alignment_oracle(a, b.substr(1), c, C::second_only));\n\
    \    return result;\n}\n\nstatic BurrowsWheelerTransform bwt_oracle(std::string_view\
    \ s) {\n    std::vector<std::vector<int>> rotations;\n    std::vector<int> v;\n\
    \    for (unsigned char c : s) v.push_back(c + 1);\n    v.push_back(0);\n    for\
    \ (std::size_t i = 0; i < v.size(); ++i) {\n        rotations.push_back(v);\n\
    \        std::rotate(v.begin(), v.begin() + 1, v.end());\n    }\n    std::sort(rotations.begin(),\
    \ rotations.end());\n    BurrowsWheelerTransform result{{}, 0};\n    for (std::size_t\
    \ i = 0; i < rotations.size(); ++i)\n        if (int p = rotations[i].back())\
    \ result.last.push_back(char(p - 1));\n        else result.primary = i;\n    return\
    \ result;\n}\n\nstatic std::vector<std::size_t> match_oracle(std::string_view\
    \ t, std::string_view p) {\n    std::vector<std::size_t> out;\n    if (p.size()\
    \ > t.size()) return out;\n    for (std::size_t k = 0; k <= t.size() - p.size();\
    \ ++k) {\n        bool ok = true;\n        for (std::size_t i = 0; i < p.size();\
    \ ++i)\n            for (std::size_t j = 0; j < i; ++j)\n                if ((p[i]\
    \ == p[j]) != (t[k + i] == t[k + j])) ok = false;\n        if (ok) out.push_back(k);\n\
    \    }\n    return out;\n}\n\nstatic bool contains_all(std::string_view s, std::span<const\
    \ std::string_view> w) {\n    return std::all_of(w.begin(), w.end(), [&](auto\
    \ t) { return s.find(t) != s.npos; });\n}\n\nstatic std::size_t superstring_oracle(std::span<const\
    \ std::string_view> w) {\n    for (unsigned n = 0; n <= 12; ++n)\n        for\
    \ (unsigned mask = 0; mask < (1u << n); ++mask) {\n            std::string s(n,\
    \ '\\0');\n            for (unsigned i = 0; i < n; ++i) s[i] = (mask >> i) & 1;\n\
    \            if (contains_all(s, w)) return n;\n        }\n    assert(false);\n\
    \    return 0;\n}\n\nint main() {\n    std::mt19937 g(118250);\n    for (int t\
    \ = 0; t < 1000; ++t) {\n        const auto a = word(g, g() % 6, 4), b = word(g,\
    \ g() % 6, 4);\n        const AffineGapCosts c{g() % 11, g() % 11, g() % 11};\n\
    \        const auto result = affine_gap_alignment(a, b, c);\n        assert(result.cost\
    \ == alignment_oracle(a, b, c));\n        const auto score = affine_gap_alignment(a,\
    \ b, c, false);\n        assert(score.cost == result.cost && score.columns.empty());\n\
    \        std::size_t i = 0, j = 0;\n        std::uint64_t cost = 0;\n        auto\
    \ prev = AlignmentColumn::pair;\n        for (auto col : result.columns) {\n \
    \           if (col == AlignmentColumn::pair) {\n                assert(i < a.size()\
    \ && j < b.size());\n                if (a[i++] != b[j++]) cost += c.mismatch;\n\
    \            } else {\n                if (col == AlignmentColumn::first_only)\
    \ assert(i++ < a.size());\n                else assert(j++ < b.size());\n    \
    \            cost += col == prev ? c.extend : c.open;\n            }\n       \
    \     prev = col;\n        }\n        assert(i == a.size() && j == b.size() &&\
    \ cost == result.cost);\n    }\n    for (int t = 0; t < 2500; ++t) {\n       \
    \ const auto s = word(g, g() % 32, 6, t % 2 != 0);\n        const auto a = burrows_wheeler_transform(s),\
    \ b = bwt_oracle(s);\n        assert(a.primary == b.primary && a.last == b.last);\n\
    \        assert(inverse_burrows_wheeler(a) == s);\n    }\n    for (unsigned n\
    \ = 0; n <= 9; ++n) {\n        for (unsigned mask = 0; mask < (1u << n); ++mask)\
    \ {\n            std::string last(n, '\\0');\n            for (unsigned i = 0;\
    \ i < n; ++i) last[i] = char(mask >> i & 1);\n            for (unsigned row =\
    \ 0; row <= n; ++row) {\n                try {\n                    const auto\
    \ inv = inverse_burrows_wheeler({last, row});\n                    const auto\
    \ r = burrows_wheeler_transform(inv);\n                    assert(r.primary ==\
    \ row && r.last == last);\n                } catch (const std::invalid_argument&)\
    \ {}\n            }\n        }\n    }\n    for (int size = 0; size <= 9; ++size)\n\
    \        for (unsigned mask = 0; mask < (1u << size); ++mask) {\n            std::string\
    \ s(size, '\\0');\n            for (int i = 0; i < size; ++i) s[i] = char(mask\
    \ >> i & 1);\n            for (unsigned n = 0; n <= 5; ++n) for (unsigned m =\
    \ 0; m < (1u << n); ++m) {\n                std::string p(n, '\\0');\n       \
    \         for (unsigned i = 0; i < n; ++i) p[i] = char(254 + (m >> i & 1));\n\
    \                assert(parameterized_occurrences(s, p) == match_oracle(s, p));\n\
    \            }\n        }\n    for (int t = 0; t < 6500; ++t) {\n        const\
    \ auto s = word(g, g() % 51, 5, t % 2 != 0), p = word(g, g() % 15, 5, t % 2 ==\
    \ 0);\n        const auto expected = match_oracle(s, p);\n        assert(parameterized_occurrences(s,\
    \ p) == expected);\n        std::vector<int> v(s.begin(), s.end());\n        std::vector<long\
    \ long> z(p.begin(), p.end());\n        assert(parameterized_occurrences(std::span(v),\
    \ std::span(z)) == expected);\n    }\n    for (int t = 0; t < 800; ++t) {\n  \
    \      std::vector<std::string> words(g() % 5);\n        std::vector<std::string_view>\
    \ views;\n        for (auto& s : words) s = word(g, g() % 4, 2);\n        for\
    \ (const auto& s : words) views.push_back(s);\n        const auto answer = shortest_common_superstring(views);\n\
    \        assert(contains_all(answer, views) && answer.size() == superstring_oracle(views));\n\
    \    }\n    for (int t = 0; t < 3000; ++t) {\n        const auto s = word(g, g()\
    \ % 75, 4, t % 2 != 0);\n        const auto pieces = [&](std::vector<SubstringConcatenation::Interval>&\
    \ xs) {\n            std::string out;\n            for (auto& [l, r] : xs) {\n\
    \                l = int(g() % (s.size() + 1)); r = int(g() % (s.size() + 1));\n\
    \                if (l > r) std::swap(l, r);\n                out.append(s, l,\
    \ r - l);\n            }\n            return out;\n        };\n        std::vector<SubstringConcatenation::Interval>\
    \ l(g() % 12), r(g() % 12);\n        const auto a = pieces(l), b = pieces(r);\n\
    \        const auto same = std::mismatch(a.begin(), a.end(), b.begin(), b.end());\n\
    \        const auto lcp = std::size_t(same.first - a.begin());\n        for (bool\
    \ descending : {false, true}) {\n            const SubstringConcatenation index(s,\
    \ descending);\n            const int expected = (same.first != a.end() && same.second\
    \ != b.end())\n                ? ((static_cast<unsigned char>(*same.first) > static_cast<unsigned\
    \ char>(*same.second)) ? 1 : -1)\n                    * (descending ? -1 : 1)\n\
    \                : (a.size() > b.size()) - (a.size() < b.size());\n          \
    \  const auto answer = index.compare(l, r);\n            assert(answer.lcp ==\
    \ lcp && answer.order == expected);\n        }\n    }\n    {\n        const std::string\
    \ s(300000, char(255));\n        const auto result = burrows_wheeler_transform(s);\n\
    \        assert(result.primary == s.size() && result.last == s);\n        assert(inverse_burrows_wheeler(result)\
    \ == s);\n        assert(parameterized_occurrences(s, std::string(1000, char(0))).size()\
    \ == 299001);\n        const SubstringConcatenation index(s);\n        std::vector<SubstringConcatenation::Interval>\
    \ long_list(10000, {0, int(s.size())});\n        const auto long_output = index.compare(long_list,\
    \ long_list);\n        assert(long_output.lcp == 10000 * s.size() && long_output.order\
    \ == 0);\n    }\n    {\n        bool bad = false;\n        try { (void)inverse_burrows_wheeler({\"\
    aaa\", 0}); }\n        catch (const std::invalid_argument&) { bad = true; }\n\
    \        assert(bad);\n        bad = false;\n        try { (void)affine_gap_alignment(\"\
    a\", \"b\", {0, std::numeric_limits<std::uint64_t>::max(), 0}); }\n        catch\
    \ (const std::length_error&) { bad = true; }\n        assert(bad);\n    }\n}\n"
  dependsOn:
  - daily/string/AffineGapAlignment.hpp
  - daily/string/BurrowsWheelerTransform.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/ParameterizedMatching.hpp
  - daily/string/ShortestCommonSuperstring.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/SubstringConcatenation.hpp
  isVerificationFile: false
  path: tests/daily_text_toolbox.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_toolbox.cpp
layout: document
redirect_from:
- /library/tests/daily_text_toolbox.cpp
- /library/tests/daily_text_toolbox.cpp.html
title: tests/daily_text_toolbox.cpp
---
