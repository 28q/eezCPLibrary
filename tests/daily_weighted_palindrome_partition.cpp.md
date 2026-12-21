---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Eertree.hpp
    title: "\u56DE\u6587\u6728\u3068\u56DE\u6587\u5206\u5272 (Eertree)"
  - icon: ':warning:'
    path: daily/string/WeightedPalindromePartition.hpp
    title: "\u958B\u59CB\u4F4D\u7F6E\u306B\u8CBB\u7528\u304C\u3042\u308B\u56DE\u6587\
      \u5206\u5272"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WeightedPalindromePartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedPalindromePartition.hpp.html\n\
    #line 2 \"daily/string/Eertree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass Eertree {\npublic:\n    static constexpr int odd_root=0, even_root=1;\n\
    \nprivate:\n    static constexpr int inf=std::numeric_limits<int>::max();\n  \
    \  using Parts=std::array<int,2>;\n    struct Node {\n        int len, suffix,\
    \ parent, diff=0, series=0, first=-1;\n        Parts best{inf,inf};\n    };\n\
    \    struct Edge { int to,next; char ch; };\n    std::vector<Node> nodes;\n  \
    \  std::vector<Edge> edges;\n    std::vector<char> text;\n    std::vector<Parts>\
    \ dp;\n    int last=even_root;\n\n    int next(int v,char c) const {\n       \
    \ for (int i=nodes[v].first;i!=-1;i=edges[i].next)\n            if (edges[i].ch==c)\
    \ return edges[i].to;\n        return -1;\n    }\n    int extendable(int v,int\
    \ i,char c) const {\n        for (;;) {\n            int j=i-1-nodes[v].len;\n\
    \            if (j>=0 && text[j]==c) return v;\n            v=nodes[v].suffix;\n\
    \        }\n    }\n\npublic:\n    explicit Eertree(std::size_t expected=0) {\n\
    \        if (expected>std::size_t(inf-2)) throw std::length_error(\"eertree length\"\
    );\n        nodes.reserve(expected+2);\n        edges.reserve(expected);\n   \
    \     text.reserve(expected);\n        dp.reserve(expected+1);\n        nodes.push_back(Node{-1,odd_root,odd_root});\n\
    \        nodes.push_back(Node{0,odd_root,even_root});\n        dp.push_back(Parts{0,inf});\n\
    \    }\n\n    // Append an English lowercase letter and return the longest suffix\
    \ ID.\n    int append(char c) {\n        if (c<'a' || c>'z') throw std::invalid_argument(\"\
    lowercase letter required\");\n        int i=int(text.size());\n        if (i>=inf-2)\
    \ throw std::length_error(\"eertree length\");\n        text.push_back(c);\n \
    \       int p=extendable(last,i,c);\n        int u=next(p,c);\n        if (u==-1)\
    \ {\n            int len=nodes[p].len+2;\n            int s=len==1 ? even_root\
    \ : next(extendable(nodes[p].suffix,i,c),c);\n            int diff=len-nodes[s].len;\n\
    \            int series=diff==nodes[s].diff?nodes[s].series:s;\n            u=int(nodes.size());\n\
    \            nodes.push_back(Node{len,s,p,diff,series});\n            const int\
    \ old=nodes[p].first;\n            nodes[p].first=int(edges.size());\n       \
    \     edges.push_back({u,old,c});\n        }\n        last=u;\n        Parts answer{inf,inf};\n\
    \        for (int v=last;nodes[v].len>0;v=nodes[v].series) {\n            auto&\
    \ node=nodes[v];\n            node.best=dp[i+1-(nodes[node.series].len+node.diff)];\n\
    \            const auto& suffix=nodes[node.suffix];\n            for (int parity=0;parity<2;++parity)\
    \ {\n                if (node.diff==suffix.diff)\n                    node.best[parity]=std::min(node.best[parity],suffix.best[parity]);\n\
    \                if (node.best[parity]!=inf)\n                    answer[parity^1]=std::min(answer[parity^1],node.best[parity]+1);\n\
    \            }\n        }\n        dp.push_back(answer);\n        return last;\n\
    \    }\n    int size() const { return int(text.size()); }\n    int distinct_count()\
    \ const { return int(nodes.size())-2; }\n    int longest_suffix() const { return\
    \ last; }\n    int length(int id) const { return nodes.at(id).len; }\n    int\
    \ parent(int id) const { return nodes.at(id).parent; }\n    int suffix_link(int\
    \ id) const { return nodes.at(id).suffix; }\n\n    std::optional<int> min_parts(int\
    \ prefix,int parity) const {\n        int x=dp.at(prefix).at(parity);\n      \
    \  if (x==inf) return std::nullopt;\n        return x;\n    }\n    bool factorable(int\
    \ prefix,int k) const {\n        const auto& p=dp.at(prefix);\n        return\
    \ 0<=k && k<=prefix && p[k%2]<=k;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 6 \"daily/string/WeightedPalindromePartition.hpp\"\n#include <cstdint>\n#line\
    \ 9 \"daily/string/WeightedPalindromePartition.hpp\"\n#include <span>\n#line 11\
    \ \"daily/string/WeightedPalindromePartition.hpp\"\n#include <string_view>\n#line\
    \ 13 \"daily/string/WeightedPalindromePartition.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct WeightedPalindromePartition {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ boundaries;\n};\n\ninline std::optional<WeightedPalindromePartition>\nweighted_palindrome_partition(std::string_view\
    \ text,\n                              std::span<const std::optional<std::int64_t>>\
    \ start_cost) {\n    if (text.size() != start_cost.size())\n        throw std::invalid_argument(\"\
    weighted palindrome partition cost length mismatch\");\n    if (text.size() >\
    \ 9000000)\n        throw std::length_error(\"weighted palindrome partition length\
    \ limit\");\n    constexpr auto limit = 1000000000000LL;\n    constexpr auto inf\
    \ = std::numeric_limits<std::int64_t>::max();\n    for (std::size_t i = 0; i <\
    \ text.size(); ++i) {\n        const auto c = start_cost[i];\n        if (text[i]\
    \ < 'a' || text[i] > 'z' || (c && (*c < -limit || *c > limit)))\n            throw\
    \ std::invalid_argument(\"weighted palindrome partition requires lowercase and\
    \ bounded costs\");\n    }\n    if (text.empty()) return WeightedPalindromePartition{0,\
    \ {0}};\n    if (!start_cost[0]) return std::nullopt;\n    const int n = static_cast<int>(text.size());\n\
    \    Eertree tree(text.size());\n    struct Choice { std::int64_t cost = inf;\
    \ int start = -1; };\n    struct Series { int diff = 0, next = 0; Choice best;\
    \ };\n    std::vector<Series> meta(2);\n    std::vector<std::int64_t> ready(n,inf);\n\
    \    std::vector<int> parents(n+1,-1);\n    ready[0] = *start_cost[0];\n    std::int64_t\
    \ cost = inf;\n    const auto improve = [](Choice& dst, Choice src) {\n      \
    \  if (src.cost < dst.cost || (src.cost == dst.cost && src.start < dst.start))\
    \ dst = src;\n    };\n\n    for (int r = 1; r <= n; ++r) {\n        const int\
    \ last = tree.append(text[r-1]);\n        if (std::size_t(last) == meta.size())\
    \ {\n            const int s = tree.suffix_link(last), d = tree.length(last) -\
    \ tree.length(s);\n            meta.push_back({d, d == meta[s].diff ? meta[s].next\
    \ : s, {}});\n        }\n        Choice answer;\n        for (int v = last; tree.length(v)\
    \ > 0; v = meta[v].next) {\n            auto& series = meta[v];\n            const\
    \ int start = r - tree.length(series.next) - series.diff;\n            series.best\
    \ = ready[start] == inf ? Choice{} : Choice{ready[start], start};\n          \
    \  const auto& suff = meta[tree.suffix_link(v)];\n            // This same-difference\
    \ cache represents shifted suffix lengths at the\n            // current endpoint;\
    \ their left endpoints (and costs) have not changed.\n            if (series.diff\
    \ == suff.diff) improve(series.best,suff.best);\n            improve(answer,series.best);\n\
    \        }\n        cost = answer.cost;\n        parents[r] = answer.start;\n\
    \        if (r < n && cost != inf && start_cost[r]) ready[r] = cost + *start_cost[r];\n\
    \    }\n    if (cost == inf) return std::nullopt;\n    WeightedPalindromePartition\
    \ out{cost,{text.size()}};\n    for (int r = n; r != 0;)\n        out.boundaries.push_back(static_cast<std::size_t>(r\
    \ = parents[r]));\n    std::reverse(out.boundaries.begin(),out.boundaries.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_weighted_palindrome_partition.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nusing I = std::int64_t;\nusing Costs = std::vector<std::optional<I>>;\n\
    \nstatic std::optional<I> oracle(std::string_view s,const Costs& costs) {\n  \
    \  const auto n = s.size();\n    std::vector<std::vector<bool>> pal(n,std::vector<bool>(n));\n\
    \    Costs dp(n+1);\n    dp[0]=0;\n    for (std::size_t r=0; r<n; ++r) {\n   \
    \     for (std::size_t l=0; l<=r; ++l) {\n            pal[l][r]=s[l]==s[r] &&\
    \ (r-l<2 || pal[l+1][r-1]);\n            if (!pal[l][r] || !dp[l] || !costs[l])\
    \ continue;\n            const I next=*dp[l]+*costs[l];\n            if (!dp[r+1]\
    \ || next<*dp[r+1]) dp[r+1]=next;\n        }\n    }\n    return dp.back();\n}\n\
    \nstatic void verify(std::string_view s,const Costs& costs,std::optional<I> want)\
    \ {\n    const auto got=weighted_palindrome_partition(s,costs);\n    assert(got.has_value()==want.has_value());\n\
    \    if (!got) return;\n    assert(got->cost==want);\n    const auto& b=got->boundaries;\n\
    \    assert(!b.empty() && b.front()==0 && b.back()==s.size());\n    I sum=0;\n\
    \    for (std::size_t i=1; i<b.size(); ++i) {\n        const auto l=b[i-1],r=b[i];\n\
    \        assert(l<r && r<=s.size() && costs[l]);\n        sum+=*costs[l];\n  \
    \      for (std::size_t k=0; k<(r-l)/2; ++k) assert(s[l+k]==s[r-1-k]);\n    }\n\
    \    assert(sum==got->cost);\n}\n\nint main() {\n    verify(\"\",{},0);\n    verify(\"\
    aab\",{0,1,1},1);\n    verify(\"a\",{0},0);\n    verify(\"ab\",{0,1},1);\n   \
    \ verify(\"aba\",{0,-100,-100},-200);\n    verify(\"ab\",{0,std::nullopt},std::nullopt);\n\
    \    verify(\"a\",{std::nullopt},std::nullopt);\n    for (unsigned n=0; n<=6;\
    \ ++n) {\n        unsigned profiles=1;\n        for (unsigned i=0; i<n; ++i) profiles*=3;\n\
    \        for (unsigned mask=0; mask<(1U<<n); ++mask) {\n            std::string\
    \ s(n,'a');\n            for (unsigned i=0; i<n; ++i) s[i]+= (mask>>i)&1;\n  \
    \          for (unsigned p=0; p<profiles; ++p) {\n                Costs c(n);\n\
    \                unsigned x=p;\n                for (unsigned i=0; i<n; ++i,x/=3)\
    \ {\n                    if (x%3==0) c[i]=I(1+i);\n                    if (x%3==1)\
    \ c[i]=-I(1+i);\n                }\n                verify(s,c,oracle(s,c));\n\
    \            }\n        }\n    }\n\n    std::mt19937 rng(53132);\n    for (int\
    \ t=0; t<9700; ++t) {\n        const auto n=rng()%77;\n        std::string s(n,'a');\n\
    \        Costs c(n);\n        const auto alpha=1+rng()%8;\n        for (std::size_t\
    \ i=0; i<n; ++i) {\n            if (t%5==0) s[i]+=(i%7)%alpha; else s[i]+=rng()%alpha;\n\
    \            if (rng()%5) c[i]=t%7 ? I(rng()%201)-100 : (I(rng()%3)-1)*1000000000000LL;\n\
    \        }\n        verify(s,c,oracle(s,c));\n    }\n    bool caught=false;\n\
    \    try { (void)weighted_palindrome_partition(\"a\",Costs{}); }\n    catch (const\
    \ std::invalid_argument&) { caught=true; }\n    assert(caught);\n    caught=false;\n\
    \    try { (void)weighted_palindrome_partition(\"A\",Costs{0}); }\n    catch (const\
    \ std::invalid_argument&) { caught=true; }\n    assert(caught);\n    caught=false;\n\
    \    try { (void)weighted_palindrome_partition(\"a\",Costs{1000000000001LL});\
    \ }\n    catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \n    const std::size_t n=300000;\n    std::string s(n,'a');\n    Costs c(n);\n\
    \    I answer=0;\n    for (std::size_t i=0; i<n; ++i)\n        if (i%4==0) { c[i]=-1000000000000LL;\
    \ answer+=*c[i]; }\n        else if (i%4==1) c[i]=1000000000000LL;\n    verify(s,c,answer);\n\
    \    for (std::size_t i=1;i<n;i+=2) s[i]='b';\n    verify(s,Costs(n,-1),-I(n));\n\
    }\n"
  code: "#include \"../daily/string/WeightedPalindromePartition.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n\nusing namespace eez::daily;\nusing I =\
    \ std::int64_t;\nusing Costs = std::vector<std::optional<I>>;\n\nstatic std::optional<I>\
    \ oracle(std::string_view s,const Costs& costs) {\n    const auto n = s.size();\n\
    \    std::vector<std::vector<bool>> pal(n,std::vector<bool>(n));\n    Costs dp(n+1);\n\
    \    dp[0]=0;\n    for (std::size_t r=0; r<n; ++r) {\n        for (std::size_t\
    \ l=0; l<=r; ++l) {\n            pal[l][r]=s[l]==s[r] && (r-l<2 || pal[l+1][r-1]);\n\
    \            if (!pal[l][r] || !dp[l] || !costs[l]) continue;\n            const\
    \ I next=*dp[l]+*costs[l];\n            if (!dp[r+1] || next<*dp[r+1]) dp[r+1]=next;\n\
    \        }\n    }\n    return dp.back();\n}\n\nstatic void verify(std::string_view\
    \ s,const Costs& costs,std::optional<I> want) {\n    const auto got=weighted_palindrome_partition(s,costs);\n\
    \    assert(got.has_value()==want.has_value());\n    if (!got) return;\n    assert(got->cost==want);\n\
    \    const auto& b=got->boundaries;\n    assert(!b.empty() && b.front()==0 &&\
    \ b.back()==s.size());\n    I sum=0;\n    for (std::size_t i=1; i<b.size(); ++i)\
    \ {\n        const auto l=b[i-1],r=b[i];\n        assert(l<r && r<=s.size() &&\
    \ costs[l]);\n        sum+=*costs[l];\n        for (std::size_t k=0; k<(r-l)/2;\
    \ ++k) assert(s[l+k]==s[r-1-k]);\n    }\n    assert(sum==got->cost);\n}\n\nint\
    \ main() {\n    verify(\"\",{},0);\n    verify(\"aab\",{0,1,1},1);\n    verify(\"\
    a\",{0},0);\n    verify(\"ab\",{0,1},1);\n    verify(\"aba\",{0,-100,-100},-200);\n\
    \    verify(\"ab\",{0,std::nullopt},std::nullopt);\n    verify(\"a\",{std::nullopt},std::nullopt);\n\
    \    for (unsigned n=0; n<=6; ++n) {\n        unsigned profiles=1;\n        for\
    \ (unsigned i=0; i<n; ++i) profiles*=3;\n        for (unsigned mask=0; mask<(1U<<n);\
    \ ++mask) {\n            std::string s(n,'a');\n            for (unsigned i=0;\
    \ i<n; ++i) s[i]+= (mask>>i)&1;\n            for (unsigned p=0; p<profiles; ++p)\
    \ {\n                Costs c(n);\n                unsigned x=p;\n            \
    \    for (unsigned i=0; i<n; ++i,x/=3) {\n                    if (x%3==0) c[i]=I(1+i);\n\
    \                    if (x%3==1) c[i]=-I(1+i);\n                }\n          \
    \      verify(s,c,oracle(s,c));\n            }\n        }\n    }\n\n    std::mt19937\
    \ rng(53132);\n    for (int t=0; t<9700; ++t) {\n        const auto n=rng()%77;\n\
    \        std::string s(n,'a');\n        Costs c(n);\n        const auto alpha=1+rng()%8;\n\
    \        for (std::size_t i=0; i<n; ++i) {\n            if (t%5==0) s[i]+=(i%7)%alpha;\
    \ else s[i]+=rng()%alpha;\n            if (rng()%5) c[i]=t%7 ? I(rng()%201)-100\
    \ : (I(rng()%3)-1)*1000000000000LL;\n        }\n        verify(s,c,oracle(s,c));\n\
    \    }\n    bool caught=false;\n    try { (void)weighted_palindrome_partition(\"\
    a\",Costs{}); }\n    catch (const std::invalid_argument&) { caught=true; }\n \
    \   assert(caught);\n    caught=false;\n    try { (void)weighted_palindrome_partition(\"\
    A\",Costs{0}); }\n    catch (const std::invalid_argument&) { caught=true; }\n\
    \    assert(caught);\n    caught=false;\n    try { (void)weighted_palindrome_partition(\"\
    a\",Costs{1000000000001LL}); }\n    catch (const std::invalid_argument&) { caught=true;\
    \ }\n    assert(caught);\n\n    const std::size_t n=300000;\n    std::string s(n,'a');\n\
    \    Costs c(n);\n    I answer=0;\n    for (std::size_t i=0; i<n; ++i)\n     \
    \   if (i%4==0) { c[i]=-1000000000000LL; answer+=*c[i]; }\n        else if (i%4==1)\
    \ c[i]=1000000000000LL;\n    verify(s,c,answer);\n    for (std::size_t i=1;i<n;i+=2)\
    \ s[i]='b';\n    verify(s,Costs(n,-1),-I(n));\n}\n"
  dependsOn:
  - daily/string/WeightedPalindromePartition.hpp
  - daily/string/Eertree.hpp
  isVerificationFile: false
  path: tests/daily_weighted_palindrome_partition.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_palindrome_partition.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_palindrome_partition.cpp
- /library/tests/daily_weighted_palindrome_partition.cpp.html
title: tests/daily_weighted_palindrome_partition.cpp
---
