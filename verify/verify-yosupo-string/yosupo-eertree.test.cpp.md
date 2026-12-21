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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/eertree
    links:
    - https://judge.yosupo.jp/problem/eertree
  bundledCode: "#line 1 \"verify/verify-yosupo-string/yosupo-eertree.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/eertree\"\n#line 2 \"daily/string/Eertree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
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
    \ 3 \"verify/verify-yosupo-string/yosupo-eertree.test.cpp\"\n\n#include <iostream>\n\
    #include <string>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    std::string s;\n    if (!(std::cin>>s)) return 0;\n\
    \    eez::daily::Eertree tree(s.size());\n    std::vector<int> suffix;\n    suffix.reserve(s.size());\n\
    \    for(char c:s) suffix.push_back(tree.append(c)-1);\n    std::cout<<tree.distinct_count()<<'\\\
    n';\n    for(int id=2;id<tree.distinct_count()+2;++id)\n        std::cout<<tree.parent(id)-1<<'\
    \ '<<tree.suffix_link(id)-1<<'\\n';\n    for(std::size_t i=0;i<suffix.size();++i)\n\
    \        std::cout<<suffix[i]<<(i+1==suffix.size()?'\\n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/eertree\"\n#include \"\
    ../../daily/string/Eertree.hpp\"\n\n#include <iostream>\n#include <string>\n\n\
    int main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::string s;\n    if (!(std::cin>>s)) return 0;\n    eez::daily::Eertree\
    \ tree(s.size());\n    std::vector<int> suffix;\n    suffix.reserve(s.size());\n\
    \    for(char c:s) suffix.push_back(tree.append(c)-1);\n    std::cout<<tree.distinct_count()<<'\\\
    n';\n    for(int id=2;id<tree.distinct_count()+2;++id)\n        std::cout<<tree.parent(id)-1<<'\
    \ '<<tree.suffix_link(id)-1<<'\\n';\n    for(std::size_t i=0;i<suffix.size();++i)\n\
    \        std::cout<<suffix[i]<<(i+1==suffix.size()?'\\n':' ');\n}\n"
  dependsOn:
  - daily/string/Eertree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-string/yosupo-eertree.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-string/yosupo-eertree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-string/yosupo-eertree.test.cpp
- /verify/verify/verify-yosupo-string/yosupo-eertree.test.cpp.html
title: verify/verify-yosupo-string/yosupo-eertree.test.cpp
---
