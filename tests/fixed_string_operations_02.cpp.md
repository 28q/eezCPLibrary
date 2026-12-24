---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ConstrainedWordErases.hpp
    title: "\u9078\u3079\u308B\u4F4D\u7F6E\u306B\u5236\u7D04\u306E\u3042\u308B\u6587\
      \u5B57\u524A\u9664\u30FB\u7F6E\u63DB"
  - icon: ':warning:'
    path: daily/string/FixedWordBuildAndRewrite.hpp
    title: "\u5168\u6587\u8907\u88FD\u30FB\u4E00\u62EC\u6607\u683C\u30FB\u30ED\u30B0\
      \u5FA9\u5143\u306A\u3069\u306E\u6587\u5B57\u5217\u69CB\u7BC9"
  - icon: ':heavy_check_mark:'
    path: daily/string/MultiStringCommonSubstring.hpp
    title: "K \u672C\u4EE5\u4E0A\u306E\u6587\u5B57\u5217\u306B\u5171\u901A\u3059\u308B\
      \u6700\u9577\u90E8\u5206\u6587\u5B57\u5217"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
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
  bundledCode: "#line 2 \"daily/string/ConstrainedWordErases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordErases.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Minimum unit deletions making a SINGLE prescribed word cease to be a\
    \ subsequence.\n// Updating only states whose literal equals P[i] also works when\
    \ Q has repeated bytes.\ninline std::optional<std::size_t> break_literal_subsequence(std::string_view\
    \ p,std::string_view q) {\n    if(q.empty())return std::nullopt;\n    if(p.size()<q.size())return\
    \ 0;\n    std::array<std::vector<std::size_t>,256> states;\n    for(std::size_t\
    \ j=0;j<q.size();++j)states[static_cast<unsigned char>(q[j])].push_back(j);\n\
    \    const auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>\
    \ dp(q.size(),inf);dp[0]=0;\n    for(unsigned char c:p){\n        for(auto it=states[c].rbegin();it!=states[c].rend();++it)\
    \ {\n            const auto j=*it;\n            if(dp[j]==inf)continue;\n    \
    \        if(j+1<q.size())dp[j+1]=std::min(dp[j+1],dp[j]);\n            ++dp[j];\
    \ // forbid the match by deleting P[i]\n        }\n    }\n    return *std::min_element(dp.begin(),dp.end());\n\
    }\nstruct HistogramPatch {std::size_t left;std::string replacement;};\n// Replace\
    \ one interval by an equally long literal to match Q's histogram.\ninline std::optional<HistogramPatch>\
    \ histogram_patch(std::string_view p,std::string_view q) {\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    std::array<std::size_t,256> a{},b{};\n    for(unsigned char\
    \ c:p)++a[c];\n    for(unsigned char c:q)++b[c];\n    std::size_t over=0;\n  \
    \  for(unsigned c=0;c<256;++c)over+=a[c]>b[c];\n    if(!over)return HistogramPatch{0,{}};\n\
    \    std::size_t lo=0,start=0,len=p.size();\n    for(std::size_t r=0;r<p.size();++r)\
    \ {\n        auto c=static_cast<unsigned char>(p[r]);\n        if(--a[c]==b[c])--over;\n\
    \        while(!over) {\n            if(r-lo+1<len){start=lo;len=r-lo+1;}\n  \
    \          auto d=static_cast<unsigned char>(p[lo++]);\n            if(a[d]++==b[d])++over;\n\
    \        }\n    }\n    a.fill(0);\n    for(std::size_t i=0;i<p.size();++i)if(i<start||i>=start+len)++a[static_cast<unsigned\
    \ char>(p[i])];\n    std::string replacement;\n    for(unsigned c=0;c<256;++c)replacement.append(b[c]-a[c],static_cast<char>(c));\n\
    \    return HistogramPatch{start,std::move(replacement)};\n}\n// One move removes\
    \ a nonempty uniform prefix and nonempty uniform suffix of the\n// SAME byte.\
    \ They cannot overlap. Returns an interval of minimum residual length.\ninline\
    \ std::pair<std::size_t,std::size_t> equal_end_peel(std::string_view p) {\n  \
    \  std::size_t l=0,r=p.size();\n    while(r-l>=2 && p[l]==p[r-1]){\n        char\
    \ c=p[l];\n        while(l<r && p[l]==c)++l;\n        while(l<r && p[r-1]==c)--r;\n\
    \    }\n    return {l,r};\n}\n// In one move erase any TWO surviving positions\
    \ carrying DIFFERENT bytes.\n// Pair indices refer to the original P; each appears\
    \ at most once.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ erase_unlike_pairs(\n        std::string_view p,std::string_view q) {\n    if(p.size()<q.size()\
    \ || (p.size()-q.size())%2)return std::nullopt;\n    std::array<std::vector<std::size_t>,256>\
    \ buckets;\n    std::size_t j=0,n=(p.size()-q.size())/2;\n    for(std::size_t\
    \ i=0;i<p.size();++i) {\n        if(j<q.size() && p[i]==q[j])++j;\n        else\
    \ buckets[static_cast<unsigned char>(p[i])].push_back(i);\n    }\n    if(j!=q.size())return\
    \ std::nullopt;\n    std::vector<std::size_t> flat;\n    for(const auto& b:buckets)\
    \ {\n        if(b.size()>n)return std::nullopt;\n        flat.insert(flat.end(),b.begin(),b.end());\n\
    \    }\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n    for(std::size_t\
    \ i=0;i<n;++i)out.emplace_back(flat[i],flat[i+n]);\n    return out;\n}\nstruct\
    \ StarErase {std::string word; std::vector<std::size_t> erased;};\n// At each\
    \ '*' erase it and an occurrence of the smallest byte to its left.\n// Choose\
    \ ties to obtain the lexicographically smallest final byte string.\ninline std::optional<StarErase>\
    \ star_erase_minimum(std::string_view p) {\n    std::array<std::vector<std::size_t>,256>\
    \ loc;\n    std::set<unsigned> active;\n    std::vector<bool> dead(p.size());\n\
    \    StarErase out;\n    for(std::size_t i=0;i<p.size();i++){\n        unsigned\
    \ char c=p[i];\n        if(c!='*'){if(loc[c].empty())active.insert(c);loc[c].push_back(i);continue;}\n\
    \        if(active.empty())return std::nullopt;\n        auto it=active.begin();auto&\
    \ xs=loc[*it];\n        dead[i]=dead[xs.back()]=true;out.erased.push_back(xs.back());xs.pop_back();\n\
    \        if(xs.empty())active.erase(it);\n    }\n    for(std::size_t i=0;i<p.size();++i)if(!dead[i])out.word.push_back(p[i]);\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/FixedWordBuildAndRewrite.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/FixedWordBuildAndRewrite.hpp.html\n\
    #line 5 \"daily/string/FixedWordBuildAndRewrite.hpp\"\n#include <bitset>\n#line\
    \ 2 \"daily/string/MultiStringCommonSubstring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#line 5 \"daily/string/SuffixIndex.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 8 \"daily/string/SuffixIndex.hpp\"\n#include <cstdint>\n#line 10 \"daily/string/SuffixIndex.hpp\"\
    \n#include <numeric>\n#include <span>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/MultiStringCommonSubstring.hpp\"\
    \n#include <deque>\n#line 11 \"daily/string/MultiStringCommonSubstring.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct SharedSubstring {\n    int word = 0, start\
    \ = 0, length = 0;\n};\n\n// Counts input word IDs, not the number of occurrences\
    \ within one word.\ntemplate<class Words>\nSharedSubstring longest_shared_substring(const\
    \ Words& words, int at_least) {\n    constexpr auto max = std::size_t(std::numeric_limits<int>::max()\
    \ - 1);\n    if (at_least <= 0 || std::size_t(at_least) > words.size()) throw\
    \ std::out_of_range(\"word threshold\");\n    if (words.size() > max - 255) throw\
    \ std::length_error(\"too many words\");\n    const int q = static_cast<int>(words.size());\n\
    \    std::size_t total = words.size();\n    int nonempty = 0;\n    SharedSubstring\
    \ best;\n    for (int i = 0; i < q; ++i) {\n        const std::string_view s =\
    \ words[i];\n        if (s.size() > max - total) throw std::length_error(\"combined\
    \ text too large\");\n        total += s.size();\n        if (!s.empty()) ++nonempty;\n\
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
    daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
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
    \n} // namespace eez::daily\n#line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #line 6 \"daily/string/ZAlgorithm.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> z(n);\n    if (!n) return z;\n \
    \   z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {\n     \
    \   if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (z[i] < n - i\
    \ && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i] > r) {\n          \
    \  l = i;\n            r = i + z[i];\n        }\n    }\n    return z;\n}\n\n}\
    \ // namespace eez::daily\n#line 17 \"daily/string/FixedWordBuildAndRewrite.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct AlphabetRaise { unsigned char from,to; };\n\
    // Each listed move raises precisely the eligible positions that still need a\
    \ greater byte.\ninline std::optional<std::vector<AlphabetRaise>> subset_raises(std::string_view\
    \ p,std::string_view q) {\n    if(p.size()!=q.size()) return std::nullopt;\n \
    \   std::array<std::bitset<256>,256> wants{};\n    for(std::size_t i=0;i<p.size();i++){\n\
    \        unsigned char a=p[i],b=q[i];\n        if(a>b) return std::nullopt;\n\
    \        if(a<b) wants[a].set(b);\n    }\n    std::vector<AlphabetRaise> out;\n\
    \    for(unsigned a=0;a<255;++a) {\n        if(wants[a].none()) continue;\n  \
    \      unsigned b=a+1;while(!wants[a].test(b))++b;\n        out.push_back({static_cast<unsigned\
    \ char>(a),static_cast<unsigned char>(b)});\n        wants[a].reset(b);\n    \
    \    wants[b]|=wants[a];\n    }\n    return out;\n}\n// Lowercase 26-letter alphabet.\
    \ At tick t (1-based), shift one never-used\n// position forward by t letters,\
    \ wrapping; ticks may remain unused.\ninline std::optional<std::vector<std::size_t>>\
    \ scheduled_letter_shifts(std::string_view p,std::string_view q) {\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    std::array<std::size_t,26> count{};\n    std::vector<std::size_t>\
    \ ticks(p.size());\n    for(std::size_t i=0;i<p.size();i++) {\n        if(p[i]<'a'||p[i]>'z'||q[i]<'a'||q[i]>'z')return\
    \ std::nullopt;\n        const unsigned d=(q[i]-p[i]+26)%26;\n        if(d) {\n\
    \           if(count[d]>(std::numeric_limits<std::size_t>::max()-d)/26)\n    \
    \           throw std::overflow_error(\"required shift tick exceeds size_t\");\n\
    \           ticks[i]=26*(count[d]++)+d;\n        }\n    }\n    return ticks;\n\
    }\nstruct EchoBuild {char op; char byte;}; // '+' : append byte; '*' : duplicate\
    \ the whole word.\ninline std::optional<std::vector<EchoBuild>> whole_echo_build(std::string_view\
    \ p,std::string_view q) {\n    if(!q.starts_with(p))return std::nullopt;\n   \
    \ const auto n=q.size(),start=p.size();\n    if(n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"word length\");\n    const auto z=z_algorithm(q);\n    const\
    \ auto inf=std::numeric_limits<std::size_t>::max();\n    std::vector<std::size_t>\
    \ cost(n+1,inf);\n    std::vector<char> move(n+1,'+');\n    cost[start]=0;\n \
    \   for(std::size_t i=start;i<n;++i) {\n       if(cost[i]+1<cost[i+1]){cost[i+1]=cost[i]+1;move[i+1]='+';}\n\
    \       if(i && i<=n-i && z[i]>=i && cost[i]+1<cost[2*i]){cost[2*i]=cost[i]+1;move[2*i]='*';}\n\
    \    }\n    std::vector<EchoBuild> out;\n    for(auto i=n;i>start;) {\n      \
    \  const char m=move[i];\n        if(m=='*'){out.push_back({'*',0});i/=2;}\n \
    \       else {out.push_back({'+',q[i-1]});--i;}\n    }\n    std::reverse(out.begin(),out.end());\
    \ return out;\n}\nstruct EliminationLog {std::string initial,order;};\n// Record\
    \ the current word, erase all occurrences of the next byte, repeat until empty.\n\
    // Each distinct byte of the initial word occurs exactly once in the unknown order.\n\
    inline std::optional<EliminationLog> reconstruct_elimination_log(std::string_view\
    \ log) {\n    std::array<std::size_t,256> count{};\n    std::string order;\n \
    \   for(auto i=log.size();i--;) {\n        unsigned char c=log[i];\n        if(count[c]++==0)order.push_back(log[i]);\n\
    \    }\n    std::reverse(order.begin(),order.end());\n    std::size_t n=0;\n \
    \   for(std::size_t i=0;i<order.size();++i) {\n       const auto f=count[static_cast<unsigned\
    \ char>(order[i])];\n       if(f%(i+1)) return std::nullopt;\n       n+=f/(i+1);\n\
    \    }\n    std::string initial(log.substr(0,n)),s=initial;\n    std::size_t at=0;\n\
    \    for(char c:order){\n        if(!log.substr(at).starts_with(s))return std::nullopt;\n\
    \        at+=s.size();\n        s.erase(std::remove(s.begin(),s.end(),c),s.end());\n\
    \    }\n    if(at!=log.size()||!s.empty())return std::nullopt;\n    return EliminationLog{std::move(initial),std::move(order)};\n\
    }\nstruct DequeEdits {\n    std::size_t drop_front,drop_back,prepend,append;\n\
    \    std::size_t moves()const{return drop_front+drop_back+prepend+append;}\n};\n\
    // Keep one longest common contiguous piece; insert the indicated prefix/suffix\
    \ of Q.\ninline DequeEdits deque_letter_edits(std::string_view p,std::string_view\
    \ q) {\n    const std::array<std::string_view,2> docs{p,q};\n    const auto h=longest_shared_substring(docs,2);\n\
    \    const auto n=static_cast<std::size_t>(h.length);\n    const auto i=static_cast<std::size_t>(h.start);\n\
    \    auto at=[&](std::string_view s,std::string_view part) {\n        const auto\
    \ hits=kmp_occurrences(s,part);\n        return hits.front();\n    };\n    if(!n)return\
    \ {p.size(),0,q.size(),0};\n    const auto part=docs[h.word].substr(i,n);\n  \
    \  const auto a=h.word==0 ? i : at(p,part), b=h.word==1 ? i : at(q,part);\n  \
    \  return {a,p.size()-a-n,b,q.size()-b-n};\n}\n} // namespace eez::daily\n#line\
    \ 3 \"tests/fixed_string_operations_02.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <map>\n#include <queue>\n#line 8 \"tests/fixed_string_operations_02.cpp\"\
    \nusing namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a=\"ab\"){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(auto\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nbool sub(S s,S p){Z j=0;for(char c:p)if(j<s.size()&&s[j]==c)j++;return\
    \ j==s.size();}\nS sorted(S s){std::sort(s.begin(),s.end());return s;}\nstd::map<S,Z>\
    \ raise_graph(S p) {\n    std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);\n\
    \    while(!todo.empty()){auto s=todo.front();todo.pop();for(char a='a';a<='b';++a)for(char\
    \ b=a+1;b<='c';++b)\n      for(unsigned mask=1;mask<(1u<<s.size());++mask){\n\
    \        auto t=s;for(Z i=0;i<s.size();++i)if((mask>>i&1)&&s[i]==a)t[i]=b;\n \
    \       if(d.emplace(t,d[s]+1).second)todo.push(t);\n      }}\n    return d;\n\
    }\nint main(){\n    Z checks=0;const auto binary=words(5),ternary=words(4,\"abc\"\
    );\n    for(auto& p:ternary){\n        auto ds=raise_graph(p);\n        for(auto&q:ternary)if(p.size()==q.size()){\n\
    \            auto w=subset_raises(p,q);assert(bool(w)==ds.count(q));if(w){S s=p;\n\
    \                for(auto x:*w)for(Z i=0;i<s.size();i++)if(static_cast<unsigned\
    \ char>(s[i])==x.from&&s[i]!=q[i])s[i]=static_cast<char>(x.to);\n            \
    \    assert(s==q && w->size()==ds[q]);\n            }++checks;\n        }\n  \
    \  }\n    for(auto&p:binary)for(auto&q:binary){\n        if(p.size()==q.size()){\n\
    \            auto w=scheduled_letter_shifts(p,q);assert(w);Z cost=0;std::set<Z>\
    \ slots;\n            unsigned need=0;\n            for(Z i=0;i<p.size();++i){auto\
    \ u=(*w)[i];if(p[i]!=q[i])need|=1u<<i;\n                if(u){assert(slots.insert(u).second);assert(char('a'+(p[i]-'a'+u)%26)==q[i]);cost=std::max(cost,u);}else\
    \ assert(p[i]==q[i]);}\n            std::vector<bool> alive(1u<<p.size());alive[0]=true;\n\
    \            Z tic=0;\n            while(!alive[need]){\n                ++tic;\n\
    \                auto nxt=alive;\n                for(unsigned mask=0; mask<alive.size();\
    \ ++mask) {\n                    if(!alive[mask]) continue;\n                \
    \    for(Z i=0; i<p.size(); ++i) {\n                        if(!(mask>>i&1) &&\
    \ char('a'+(p[i]-'a'+tic)%26)==q[i])\n                            nxt[mask|(1u<<i)]=true;\n\
    \                    }\n                }\n                alive.swap(nxt);\n\
    \                assert(tic<=130);\n            }\n            assert(tic==cost);++checks;\n\
    \            auto h=histogram_patch(p,q);assert(h);Z len=p.size();\n         \
    \   for(Z i=0;i<=p.size();++i)for(Z j=i;j<=p.size();++j){auto outside=sorted(p.substr(0,i)+p.substr(j));auto\
    \ want=sorted(q);if(sub(outside,want))len=std::min(len,j-i);}\n            S t=p;t.replace(h->left,h->replacement.size(),h->replacement);assert(sorted(t)==sorted(q)&&len==h->replacement.size());++checks;\n\
    \        }\n        auto e=deque_letter_edits(p,q);S rem=p.substr(e.drop_front,p.size()-e.drop_front-e.drop_back);\n\
    \        assert(q.substr(0,e.prepend)+rem+q.substr(q.size()-e.append)==q);\n \
    \       Z best=0;for(Z i=0;i<=p.size();++i)for(Z j=i;j<=p.size();++j)if(q.find(p.substr(i,j-i))!=S::npos)best=std::max(best,j-i);\n\
    \        assert(e.moves()==p.size()+q.size()-2*best);++checks;\n        auto f=break_literal_subsequence(p,q);if(q.empty())assert(!f);else\
    \ {\n            Z bestd=p.size();for(unsigned m=0;m<(1u<<p.size());m++){S t;for(Z\
    \ i=0;i<p.size();i++)if(m>>i&1)t+=p[i];if(!sub(q,t))bestd=std::min(bestd,p.size()-t.size());}assert(f==bestd);\n\
    \        }++checks;\n    }\n    for(auto&p:binary){\n        std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);\n\
    \        while(!todo.empty()){auto s=todo.front();todo.pop();for(S t:VS{s+\"a\"\
    ,s+\"b\",s+s})if(t.size()<=5&&d.emplace(t,d[s]+1).second)todo.push(t);}\n    \
    \    for(auto&q:binary){auto w=whole_echo_build(p,q);assert(bool(w)==d.count(q));if(w){S\
    \ t=p;for(auto m:*w){if(m.op=='*')t+=S(t);else t+=m.byte;}assert(t==q&&w->size()==d[q]);}++checks;}\n\
    \    }\n    std::set<S> good;\n    for(auto&p:words(6,\"abc\")){\n        S ord=sorted(p);ord.erase(std::unique(ord.begin(),ord.end()),ord.end());do{\n\
    \          S s=p,log;for(auto c:ord){log+=s;s.erase(std::remove(s.begin(),s.end(),c),s.end());}\n\
    \          good.insert(log);auto v=reconstruct_elimination_log(log);assert(v&&v->initial==p&&v->order==ord);++checks;\n\
    \        }while(std::next_permutation(ord.begin(),ord.end()));\n    }\n    for(auto&log:words(6,\"\
    abc\")){auto v=reconstruct_elimination_log(log);assert(bool(v)==good.count(log));++checks;}\n\
    \    for(auto&p:words(6,\"abc\")){\n        auto [l,r]=equal_end_peel(p);std::set<S>\
    \ seen{p};std::queue<S>todo;todo.push(p);Z len=p.size();\n        while(!todo.empty()){auto\
    \ s=todo.front();todo.pop();len=std::min(len,s.size());\n            for(Z a=1;a<s.size();a++)for(Z\
    \ b=1;a+b<=s.size();b++) if(s.substr(0,a)==S(a,s[0])&&s.substr(s.size()-b)==S(b,s[0])){\n\
    \                auto t=s.substr(a,s.size()-a-b);if(seen.insert(t).second)todo.push(t);}\n\
    \        }assert(seen.count(p.substr(l,r-l))&&r-l==len);++checks;\n        seen={p};todo.push(p);while(!todo.empty()){auto\
    \ s=todo.front();todo.pop();for(Z i=0;i<s.size();i++)for(Z j=i+1;j<s.size();j++)if(s[i]!=s[j]){\n\
    \            auto t=s;t.erase(j,1);t.erase(i,1);if(seen.insert(t).second)todo.push(t);\n\
    \        }}\n        for(auto&q:ternary){auto w=erase_unlike_pairs(p,q);assert(bool(w)==seen.count(q));if(w){\n\
    \            std::vector<bool> dead(p.size());for(auto [i,j]:*w){assert(i!=j&&p[i]!=p[j]&&!dead[i]&&!dead[j]);dead[i]=dead[j]=true;}\n\
    \            S t;for(Z i=0;i<p.size();i++)if(!dead[i])t+=p[i];assert(t==q);}++checks;}\n\
    \    }\n    for(auto&p:words(8,\"ab*\")){\n        std::set<S> finals;\n     \
    \   auto go=[&](auto&& self,S s)->void{\n            auto i=s.find('*');if(i==S::npos){finals.insert(s);return;}if(!i)return;\n\
    \            auto c=*std::min_element(s.begin(),s.begin()+i);for(Z j=0;j<i;j++)if(s[j]==c){auto\
    \ t=s;t.erase(i,1);t.erase(j,1);self(self,t);}\n        };go(go,p);auto w=star_erase_minimum(p);assert(bool(w)==!finals.empty());if(w){assert(w->word==*finals.begin());\n\
    \           std::vector<bool> dead(p.size());Z h=0;for(Z i=0;i<p.size();i++)if(p[i]=='*'){unsigned\
    \ char low=255;for(Z j=0;j<i;j++)if(!dead[j])low=std::min(low,static_cast<unsigned\
    \ char>(p[j]));auto pos=w->erased.at(h++);assert(pos<i&&!dead[pos]&&static_cast<unsigned\
    \ char>(p[pos])==low);dead[pos]=dead[i]=true;}}\n        ++checks;\n    }\n  \
    \  assert(!subset_raises(\"z\",\"a\")&&!scheduled_letter_shifts(\"A\",\"B\")&&!histogram_patch(\"\
    \",\"a\"));\n    assert(whole_echo_build(\"a\",S(1u<<17,'a'))->size()==17);\n\
    \    assert(reconstruct_elimination_log(S(200000,'a'))->initial.size()==200000);\n\
    \    std::cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/ConstrainedWordErases.hpp\"\n#include \"../daily/string/FixedWordBuildAndRewrite.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n\
    #include <set>\nusing namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using\
    \ VS=std::vector<S>;\nVS words(unsigned hi,S a=\"ab\"){VS v{\"\"},cur{\"\"};while(hi--){VS\
    \ next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nbool sub(S s,S p){Z j=0;for(char c:p)if(j<s.size()&&s[j]==c)j++;return\
    \ j==s.size();}\nS sorted(S s){std::sort(s.begin(),s.end());return s;}\nstd::map<S,Z>\
    \ raise_graph(S p) {\n    std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);\n\
    \    while(!todo.empty()){auto s=todo.front();todo.pop();for(char a='a';a<='b';++a)for(char\
    \ b=a+1;b<='c';++b)\n      for(unsigned mask=1;mask<(1u<<s.size());++mask){\n\
    \        auto t=s;for(Z i=0;i<s.size();++i)if((mask>>i&1)&&s[i]==a)t[i]=b;\n \
    \       if(d.emplace(t,d[s]+1).second)todo.push(t);\n      }}\n    return d;\n\
    }\nint main(){\n    Z checks=0;const auto binary=words(5),ternary=words(4,\"abc\"\
    );\n    for(auto& p:ternary){\n        auto ds=raise_graph(p);\n        for(auto&q:ternary)if(p.size()==q.size()){\n\
    \            auto w=subset_raises(p,q);assert(bool(w)==ds.count(q));if(w){S s=p;\n\
    \                for(auto x:*w)for(Z i=0;i<s.size();i++)if(static_cast<unsigned\
    \ char>(s[i])==x.from&&s[i]!=q[i])s[i]=static_cast<char>(x.to);\n            \
    \    assert(s==q && w->size()==ds[q]);\n            }++checks;\n        }\n  \
    \  }\n    for(auto&p:binary)for(auto&q:binary){\n        if(p.size()==q.size()){\n\
    \            auto w=scheduled_letter_shifts(p,q);assert(w);Z cost=0;std::set<Z>\
    \ slots;\n            unsigned need=0;\n            for(Z i=0;i<p.size();++i){auto\
    \ u=(*w)[i];if(p[i]!=q[i])need|=1u<<i;\n                if(u){assert(slots.insert(u).second);assert(char('a'+(p[i]-'a'+u)%26)==q[i]);cost=std::max(cost,u);}else\
    \ assert(p[i]==q[i]);}\n            std::vector<bool> alive(1u<<p.size());alive[0]=true;\n\
    \            Z tic=0;\n            while(!alive[need]){\n                ++tic;\n\
    \                auto nxt=alive;\n                for(unsigned mask=0; mask<alive.size();\
    \ ++mask) {\n                    if(!alive[mask]) continue;\n                \
    \    for(Z i=0; i<p.size(); ++i) {\n                        if(!(mask>>i&1) &&\
    \ char('a'+(p[i]-'a'+tic)%26)==q[i])\n                            nxt[mask|(1u<<i)]=true;\n\
    \                    }\n                }\n                alive.swap(nxt);\n\
    \                assert(tic<=130);\n            }\n            assert(tic==cost);++checks;\n\
    \            auto h=histogram_patch(p,q);assert(h);Z len=p.size();\n         \
    \   for(Z i=0;i<=p.size();++i)for(Z j=i;j<=p.size();++j){auto outside=sorted(p.substr(0,i)+p.substr(j));auto\
    \ want=sorted(q);if(sub(outside,want))len=std::min(len,j-i);}\n            S t=p;t.replace(h->left,h->replacement.size(),h->replacement);assert(sorted(t)==sorted(q)&&len==h->replacement.size());++checks;\n\
    \        }\n        auto e=deque_letter_edits(p,q);S rem=p.substr(e.drop_front,p.size()-e.drop_front-e.drop_back);\n\
    \        assert(q.substr(0,e.prepend)+rem+q.substr(q.size()-e.append)==q);\n \
    \       Z best=0;for(Z i=0;i<=p.size();++i)for(Z j=i;j<=p.size();++j)if(q.find(p.substr(i,j-i))!=S::npos)best=std::max(best,j-i);\n\
    \        assert(e.moves()==p.size()+q.size()-2*best);++checks;\n        auto f=break_literal_subsequence(p,q);if(q.empty())assert(!f);else\
    \ {\n            Z bestd=p.size();for(unsigned m=0;m<(1u<<p.size());m++){S t;for(Z\
    \ i=0;i<p.size();i++)if(m>>i&1)t+=p[i];if(!sub(q,t))bestd=std::min(bestd,p.size()-t.size());}assert(f==bestd);\n\
    \        }++checks;\n    }\n    for(auto&p:binary){\n        std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);\n\
    \        while(!todo.empty()){auto s=todo.front();todo.pop();for(S t:VS{s+\"a\"\
    ,s+\"b\",s+s})if(t.size()<=5&&d.emplace(t,d[s]+1).second)todo.push(t);}\n    \
    \    for(auto&q:binary){auto w=whole_echo_build(p,q);assert(bool(w)==d.count(q));if(w){S\
    \ t=p;for(auto m:*w){if(m.op=='*')t+=S(t);else t+=m.byte;}assert(t==q&&w->size()==d[q]);}++checks;}\n\
    \    }\n    std::set<S> good;\n    for(auto&p:words(6,\"abc\")){\n        S ord=sorted(p);ord.erase(std::unique(ord.begin(),ord.end()),ord.end());do{\n\
    \          S s=p,log;for(auto c:ord){log+=s;s.erase(std::remove(s.begin(),s.end(),c),s.end());}\n\
    \          good.insert(log);auto v=reconstruct_elimination_log(log);assert(v&&v->initial==p&&v->order==ord);++checks;\n\
    \        }while(std::next_permutation(ord.begin(),ord.end()));\n    }\n    for(auto&log:words(6,\"\
    abc\")){auto v=reconstruct_elimination_log(log);assert(bool(v)==good.count(log));++checks;}\n\
    \    for(auto&p:words(6,\"abc\")){\n        auto [l,r]=equal_end_peel(p);std::set<S>\
    \ seen{p};std::queue<S>todo;todo.push(p);Z len=p.size();\n        while(!todo.empty()){auto\
    \ s=todo.front();todo.pop();len=std::min(len,s.size());\n            for(Z a=1;a<s.size();a++)for(Z\
    \ b=1;a+b<=s.size();b++) if(s.substr(0,a)==S(a,s[0])&&s.substr(s.size()-b)==S(b,s[0])){\n\
    \                auto t=s.substr(a,s.size()-a-b);if(seen.insert(t).second)todo.push(t);}\n\
    \        }assert(seen.count(p.substr(l,r-l))&&r-l==len);++checks;\n        seen={p};todo.push(p);while(!todo.empty()){auto\
    \ s=todo.front();todo.pop();for(Z i=0;i<s.size();i++)for(Z j=i+1;j<s.size();j++)if(s[i]!=s[j]){\n\
    \            auto t=s;t.erase(j,1);t.erase(i,1);if(seen.insert(t).second)todo.push(t);\n\
    \        }}\n        for(auto&q:ternary){auto w=erase_unlike_pairs(p,q);assert(bool(w)==seen.count(q));if(w){\n\
    \            std::vector<bool> dead(p.size());for(auto [i,j]:*w){assert(i!=j&&p[i]!=p[j]&&!dead[i]&&!dead[j]);dead[i]=dead[j]=true;}\n\
    \            S t;for(Z i=0;i<p.size();i++)if(!dead[i])t+=p[i];assert(t==q);}++checks;}\n\
    \    }\n    for(auto&p:words(8,\"ab*\")){\n        std::set<S> finals;\n     \
    \   auto go=[&](auto&& self,S s)->void{\n            auto i=s.find('*');if(i==S::npos){finals.insert(s);return;}if(!i)return;\n\
    \            auto c=*std::min_element(s.begin(),s.begin()+i);for(Z j=0;j<i;j++)if(s[j]==c){auto\
    \ t=s;t.erase(i,1);t.erase(j,1);self(self,t);}\n        };go(go,p);auto w=star_erase_minimum(p);assert(bool(w)==!finals.empty());if(w){assert(w->word==*finals.begin());\n\
    \           std::vector<bool> dead(p.size());Z h=0;for(Z i=0;i<p.size();i++)if(p[i]=='*'){unsigned\
    \ char low=255;for(Z j=0;j<i;j++)if(!dead[j])low=std::min(low,static_cast<unsigned\
    \ char>(p[j]));auto pos=w->erased.at(h++);assert(pos<i&&!dead[pos]&&static_cast<unsigned\
    \ char>(p[pos])==low);dead[pos]=dead[i]=true;}}\n        ++checks;\n    }\n  \
    \  assert(!subset_raises(\"z\",\"a\")&&!scheduled_letter_shifts(\"A\",\"B\")&&!histogram_patch(\"\
    \",\"a\"));\n    assert(whole_echo_build(\"a\",S(1u<<17,'a'))->size()==17);\n\
    \    assert(reconstruct_elimination_log(S(200000,'a'))->initial.size()==200000);\n\
    \    std::cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/string/ConstrainedWordErases.hpp
  - daily/string/FixedWordBuildAndRewrite.hpp
  - daily/string/MultiStringCommonSubstring.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_02.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:52:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_02.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_02.cpp
- /library/tests/fixed_string_operations_02.cpp.html
title: tests/fixed_string_operations_02.cpp
---
