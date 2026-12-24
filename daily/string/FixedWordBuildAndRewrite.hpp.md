---
data:
  _extendedDependsOn:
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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_02.cpp
    title: tests/fixed_string_operations_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/FixedWordBuildAndRewrite.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/FixedWordBuildAndRewrite.hpp
  bundledCode: "#line 2 \"daily/string/FixedWordBuildAndRewrite.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/FixedWordBuildAndRewrite.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bitset>\n#include <cstddef>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n#line 2 \"daily/string/MultiStringCommonSubstring.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html\n\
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
    \  return {a,p.size()-a-n,b,q.size()-b-n};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FixedWordBuildAndRewrite.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/FixedWordBuildAndRewrite.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bitset>\n#include <cstddef>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n#include \"MultiStringCommonSubstring.hpp\"\
    \n#include \"PrefixFunction.hpp\"\n#include \"ZAlgorithm.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct AlphabetRaise { unsigned char from,to; };\n// Each listed move raises\
    \ precisely the eligible positions that still need a greater byte.\ninline std::optional<std::vector<AlphabetRaise>>\
    \ subset_raises(std::string_view p,std::string_view q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    std::array<std::bitset<256>,256> wants{};\n    for(std::size_t\
    \ i=0;i<p.size();i++){\n        unsigned char a=p[i],b=q[i];\n        if(a>b)\
    \ return std::nullopt;\n        if(a<b) wants[a].set(b);\n    }\n    std::vector<AlphabetRaise>\
    \ out;\n    for(unsigned a=0;a<255;++a) {\n        if(wants[a].none()) continue;\n\
    \        unsigned b=a+1;while(!wants[a].test(b))++b;\n        out.push_back({static_cast<unsigned\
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
    \  return {a,p.size()-a-n,b,q.size()-b-n};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/MultiStringCommonSubstring.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/string/FixedWordBuildAndRewrite.hpp
  requiredBy:
  - tests/fixed_string_operations_02.cpp
  timestamp: '2026-12-25 01:49:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/FixedWordBuildAndRewrite.hpp
layout: document
title: "\u5168\u6587\u8907\u88FD\u30FB\u4E00\u62EC\u6607\u683C\u30FB\u30ED\u30B0\u5FA9\
  \u5143\u306A\u3069\u306E\u6587\u5B57\u5217\u69CB\u7BC9"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="alphabet-subset-raise"></a>

## 同じ記号の一部をまとめて昇格する

バイト列 $P,Q$ に対して、値が $a$ の位置を任意個選び、一斉に $b>a$ にする操作の最少回数と手順を求める。

- **API:** `subset_raises(P,Q)`。長さ不一致や降格が必要なら `nullopt`。各 `AlphabetRaise{from,to}` で、現在値が `from` で目標と違う全位置を `to` にする。バイトの比較は符号なし。
- **根拠:** 必要な対応を無向辺とみなす。手数は各連結成分に対する頂点数引く 1 の和以上。実際、小さい値から処理し、その値の行き先の最小値へ移す。残りの行き先を移動先に引き継ぐと、孤立していない最小頂点を縮めて連結性を保つ操作になる。必要回数はこの下界に一致する。
- **計算量:** 時間 $O(N+A^2)$、領域 $O(A^2)$。$A=256$。

<a id="scheduled-one-shot-letter-shift"></a>

## 時刻に応じて未使用の 1 文字だけ進める

英小文字列 $P,Q$ に対して、時刻 $t=1,2,\ldots$ に未使用の 1 位置を $t$ 文字だけ巡回昇格できる。操作を飛ばしてもよい。$Q$ への最早完了時刻を達成する割当を求める。

- **API:** `scheduled_letter_shifts(P,Q)`。`optional<vector<size_t>>`。変更不要は時刻 0。空なら完了時刻も 0。不正な文字・長さは `nullopt`、必要時刻が型の上限を超えれば `overflow_error`。
- **根拠:** 差が $d$ の位置には $d,d+26,\ldots$ の時刻しか使えない。同じ差には早い時刻から異なるものを割り当て、異なる差同士は干渉しない。
- **計算量:** 時間・領域 $O(N)$。

<a id="append-or-whole-word-echo"></a>

## 1 文字追記と全文複製で目標列を作る

文字列 $P$ から始め、1 手で 1 文字を末尾に足すか、現在の文字列全体を末尾に複製する。$Q$ を作る最短手順を求める。

- **API:** `whole_echo_build(P,Q)`。`optional<vector<EchoBuild>>`。`op` が `+` なら `byte` を追記し、`*` なら現在の全文を追記する。$P$ が $Q$ の接頭辞でないなら `nullopt`。
- **根拠:** 途中の列は常に目標の接頭辞。長さ $i$ から $i+1$ は常に移動可能で、$2i$ へは目標の Z 値 $Z[i]\ge i$ のときだけ移動できる。長さ順の DP を復元する。
- **計算量:** 時間・領域 $O(M)$（$M=\lvert Q\rvert$）。

<a id="letter-elimination-output-log"></a>

## 文字種を順に全消去した出力ログを復元する

現在の列を出力し、次に指定した文字の出現をすべて消す。各文字種を 1 回ずつ指定して列が空になる。この連結出力 $L$ から元の列と消去順を求める。

- **API:** `reconstruct_elimination_log(L)`。`optional<EliminationLog{initial,order}>`。空ログには二つの空文字列を返す。
- **根拠:** ログの末尾から見た初出の逆順が消去順。$i$ 番目（1 始まり）に消える文字は元の出現が $i$ 回ずつ出力される。出現数から初期列長が決まるので、候補を実際に消してログ全体との一致を調べる。検証中の各有効ラウンドの長さの和はログ長以内。
- **計算量:** 時間・領域 $O(\lvert L\rvert)$。

<a id="deque-unit-letter-edits"></a>

## 両端の 1 文字追加・削除だけで変換する

$P$ の先頭・末尾に 1 文字を追加または削除できる。$Q$ にする最小の操作回数と、両端で何文字を変更するかを求める。

- **API:** `deque_letter_edits(P,Q)`。`DequeEdits{drop_front,drop_back,prepend,append}`。削除後、$Q$ の先頭 `prepend` 文字と末尾 `append` 文字を付ける。`moves()` は合計。接尾辞インデックスが扱う合計長は `int` の範囲に制限される。
- **根拠:** 元から残る文字は両方の同じ連続部分に限られる。長さ $L$ の最長共通部分文字列を保存すると、下界 $N+M-2L$ を達成する。複数文字列の接尾辞インデックスで共通部分を選び、KMP で対応位置を特定する。
- **計算量:** 合計長 $S=N+M$ に対し時間 $O(S\log S)$（$S\ge2$）、領域 $O(S+B\log(B+2))$。$B$ は 64 文字ずつ区切ったブロック数。

## 使用例

~~~cpp
#include "daily/string/FixedWordBuildAndRewrite.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::subset_raises("aab","bcc"); assert(x && x->size()==2); }
    { auto x=eez::daily::scheduled_letter_shifts("aa","bb"); assert(x && (*x)[1]==27); }
    { auto x=eez::daily::whole_echo_build("xy","xyxyxyxy"); assert(x && x->size()==2 && (*x)[0].op=='*'); }
    { auto x=eez::daily::reconstruct_elimination_log("abab"); assert(x && x->initial=="aba" && x->order=="ab"); }
    { auto w=eez::daily::deque_letter_edits("abcx","yc"); assert(w.moves()==4); }
}
~~~
