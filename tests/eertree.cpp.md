---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Eertree.hpp
    title: "\u56DE\u6587\u6728\u3068\u56DE\u6587\u5206\u5272 (Eertree)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/Eertree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html\n\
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
    \ 2 \"tests/eertree.cpp\"\n\n#include <cassert>\n#include <map>\n#include <random>\n\
    #include <string>\n\nusing eez::daily::Eertree;\nstatic bool palindrome(std::string\
    \ x) {\n    auto y=x;\n    std::reverse(y.begin(),y.end());\n    return x==y;\n\
    }\nstatic void check(const std::string& s) {\n    Eertree tree(s.size());\n  \
    \  std::map<std::string,int> ids;\n    std::vector<std::vector<bool>> dp(s.size()+1,std::vector<bool>(s.size()+1,false));\n\
    \    dp[0][0]=true;\n    assert(tree.longest_suffix()==Eertree::even_root);\n\
    \    assert(tree.min_parts(0,0)==0 && !tree.min_parts(0,1));\n    assert(tree.factorable(0,0)\
    \ && !tree.factorable(0,1));\n    for (int r=1;r<=int(s.size());++r) {\n     \
    \   int id=tree.append(s[r-1]);\n        std::vector<std::string> chain;\n   \
    \     for (int l=0;l<r;++l) {\n            auto x=s.substr(l,r-l);\n         \
    \   if (!palindrome(x)) continue;\n            chain.push_back(x);\n         \
    \   for (int k=0;k<=l;++k) if(dp[l][k]) dp[r][k+1]=true;\n        }\n        for\
    \ (int i=0;i<int(chain.size());++i) {\n            auto x=chain[i];\n        \
    \    auto [it,fresh]=ids.emplace(x,int(ids.size())+2);\n            int v=it->second,\
    \ l=int(x.size());\n            if (i==0) assert(id==v);\n            assert(tree.length(v)==l);\n\
    \            if (fresh) assert(i==0);\n        }\n        for (int i=0;i<int(chain.size());++i)\
    \ {\n            auto x=chain[i];\n            int v=ids.at(x), len=int(x.size());\n\
    \            int p=len==1?Eertree::odd_root:len==2?Eertree::even_root:ids.at(x.substr(1,len-2));\n\
    \            assert(tree.parent(v)==p);\n            assert(tree.suffix_link(v)==(i+1<int(chain.size())?ids.at(chain[i+1]):Eertree::even_root));\n\
    \        }\n        assert(tree.distinct_count()==int(ids.size()));\n        for(int\
    \ k=0;k<=r;++k) assert(tree.factorable(r,k)==dp[r][k]);\n        for(int p=0;p<2;++p)\
    \ {\n            std::optional<int> want;\n            for(int k=p;k<=r;k+=2)\
    \ if(dp[r][k]) {want=k;break;}\n            assert(tree.min_parts(r,p)==want);\n\
    \        }\n    }\n}\nint main() {\n    for(int n=0;n<=11;++n) for(int m=0;m<(1<<n);++m)\
    \ {\n        std::string s(n,'a');\n        for(int i=0;i<n;++i) if((m>>i)&1)\
    \ s[i]='b';\n        check(s);\n    }\n    std::mt19937 rng(860713);\n    for(int\
    \ t=0;t<750;++t) {\n        auto n=rng()%40;\n        std::string s(n,'a');\n\
    \        for(auto& c:s)c=char(c+rng()%5);\n        check(s);\n    }\n    Eertree\
    \ tree(1000000);\n    for(int i=0;i<1000000;++i) tree.append('x');\n    assert(tree.distinct_count()==1000000\
    \ && tree.min_parts(1000000,1)==1);\n    assert(tree.min_parts(1000000,0)==2 &&\
    \ tree.factorable(999999,999999));\n    Eertree periodic(250000);\n    for(int\
    \ i=0;i<250000;++i) periodic.append(i%2?'a':'b');\n    assert(periodic.min_parts(249999,1)==1\
    \ && !periodic.min_parts(249999,0));\n    assert(periodic.min_parts(250000,0)==2\
    \ && !periodic.min_parts(250000,1));\n    bool rejected=false;\n    try { periodic.append('A');\
    \ } catch(const std::invalid_argument&) { rejected=true; }\n    assert(rejected\
    \ && periodic.size()==250000);\n}\n"
  code: "#include \"../daily/string/Eertree.hpp\"\n\n#include <cassert>\n#include\
    \ <map>\n#include <random>\n#include <string>\n\nusing eez::daily::Eertree;\n\
    static bool palindrome(std::string x) {\n    auto y=x;\n    std::reverse(y.begin(),y.end());\n\
    \    return x==y;\n}\nstatic void check(const std::string& s) {\n    Eertree tree(s.size());\n\
    \    std::map<std::string,int> ids;\n    std::vector<std::vector<bool>> dp(s.size()+1,std::vector<bool>(s.size()+1,false));\n\
    \    dp[0][0]=true;\n    assert(tree.longest_suffix()==Eertree::even_root);\n\
    \    assert(tree.min_parts(0,0)==0 && !tree.min_parts(0,1));\n    assert(tree.factorable(0,0)\
    \ && !tree.factorable(0,1));\n    for (int r=1;r<=int(s.size());++r) {\n     \
    \   int id=tree.append(s[r-1]);\n        std::vector<std::string> chain;\n   \
    \     for (int l=0;l<r;++l) {\n            auto x=s.substr(l,r-l);\n         \
    \   if (!palindrome(x)) continue;\n            chain.push_back(x);\n         \
    \   for (int k=0;k<=l;++k) if(dp[l][k]) dp[r][k+1]=true;\n        }\n        for\
    \ (int i=0;i<int(chain.size());++i) {\n            auto x=chain[i];\n        \
    \    auto [it,fresh]=ids.emplace(x,int(ids.size())+2);\n            int v=it->second,\
    \ l=int(x.size());\n            if (i==0) assert(id==v);\n            assert(tree.length(v)==l);\n\
    \            if (fresh) assert(i==0);\n        }\n        for (int i=0;i<int(chain.size());++i)\
    \ {\n            auto x=chain[i];\n            int v=ids.at(x), len=int(x.size());\n\
    \            int p=len==1?Eertree::odd_root:len==2?Eertree::even_root:ids.at(x.substr(1,len-2));\n\
    \            assert(tree.parent(v)==p);\n            assert(tree.suffix_link(v)==(i+1<int(chain.size())?ids.at(chain[i+1]):Eertree::even_root));\n\
    \        }\n        assert(tree.distinct_count()==int(ids.size()));\n        for(int\
    \ k=0;k<=r;++k) assert(tree.factorable(r,k)==dp[r][k]);\n        for(int p=0;p<2;++p)\
    \ {\n            std::optional<int> want;\n            for(int k=p;k<=r;k+=2)\
    \ if(dp[r][k]) {want=k;break;}\n            assert(tree.min_parts(r,p)==want);\n\
    \        }\n    }\n}\nint main() {\n    for(int n=0;n<=11;++n) for(int m=0;m<(1<<n);++m)\
    \ {\n        std::string s(n,'a');\n        for(int i=0;i<n;++i) if((m>>i)&1)\
    \ s[i]='b';\n        check(s);\n    }\n    std::mt19937 rng(860713);\n    for(int\
    \ t=0;t<750;++t) {\n        auto n=rng()%40;\n        std::string s(n,'a');\n\
    \        for(auto& c:s)c=char(c+rng()%5);\n        check(s);\n    }\n    Eertree\
    \ tree(1000000);\n    for(int i=0;i<1000000;++i) tree.append('x');\n    assert(tree.distinct_count()==1000000\
    \ && tree.min_parts(1000000,1)==1);\n    assert(tree.min_parts(1000000,0)==2 &&\
    \ tree.factorable(999999,999999));\n    Eertree periodic(250000);\n    for(int\
    \ i=0;i<250000;++i) periodic.append(i%2?'a':'b');\n    assert(periodic.min_parts(249999,1)==1\
    \ && !periodic.min_parts(249999,0));\n    assert(periodic.min_parts(250000,0)==2\
    \ && !periodic.min_parts(250000,1));\n    bool rejected=false;\n    try { periodic.append('A');\
    \ } catch(const std::invalid_argument&) { rejected=true; }\n    assert(rejected\
    \ && periodic.size()==250000);\n}\n"
  dependsOn:
  - daily/string/Eertree.hpp
  isVerificationFile: false
  path: tests/eertree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/eertree.cpp
layout: document
redirect_from:
- /library/tests/eertree.cpp
- /library/tests/eertree.cpp.html
title: tests/eertree.cpp
---
