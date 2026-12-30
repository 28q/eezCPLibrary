---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/string/OnlineSubstrings.hpp
    title: "\u672B\u5C3E\u8FFD\u52A0\u4ED8\u304D\u7570\u306A\u308B\u90E8\u5206\u6587\
      \u5B57\u5217\u6570\u3068\u30D1\u30BF\u30FC\u30F3\u691C\u7D22\uFF08SAM\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/longest_common_substring
    links:
    - https://judge.yosupo.jp/problem/longest_common_substring
  bundledCode: "#line 1 \"verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/longest_common_substring\"\
    \n#line 2 \"fast/string/OnlineSubstrings.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/OnlineSubstrings.hpp.html\n\
    #include <climits>\n#include <deque>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::fast {\n// Append-only\
    \ byte string. End-position counts live on the suffix-link tree;\n// the auxiliary\
    \ trees store root-to-state paths with no orientation changes.\nclass OnlineSubstrings\
    \ {\n    struct State {\n        std::uint64_t mass = 0;\n        int child[2]{},\
    \ parent = 0, span = 0, count = 0, pending = 0;\n        int link = 0, length\
    \ = 0, end = 0, head = -1;\n    };\n    struct Arc { int to, next; unsigned char\
    \ ch; };\n    std::deque<State> s = std::deque<State>(2); // 0 null, 1 empty string\n\
    \    std::deque<Arc> arcs;\n    std::vector<int> path;\n    int last = 1;\n  \
    \  std::uint64_t kinds = 0;\n    __uint128_t pairs = 0;\n\n    int edge(int v,\
    \ unsigned char c) const {\n        for (int i = s[v].head; i >= 0; i = arcs[i].next)\n\
    \            if (arcs[i].ch == c) return i;\n        return -1;\n    }\n    void\
    \ add_edge(int v, unsigned char c, int to) {\n        arcs.push_back({to,s[v].head,c});\n\
    \        s[v].head = int(arcs.size())-1;\n    }\n    bool root(int v) const {\n\
    \        const auto& p = s[s[v].parent];\n        return p.child[0] != v && p.child[1]\
    \ != v;\n    }\n    void apply(int v, int delta) {\n        if (!v) return;\n\
    \        auto& x = s[v];\n        x.count += delta;\n        x.pending += delta;\n\
    \        x.mass += std::uint64_t(x.span)*delta;\n    }\n    void push(int v) {\n\
    \        auto& x = s[v];\n        if (!x.pending) return;\n        for (int w\
    \ : x.child) apply(w,x.pending);\n        x.pending = 0;\n    }\n    void pull(int\
    \ v) {\n        auto& x = s[v];\n        int own = x.length-s[x.link].length;\n\
    \        x.span = own;\n        x.mass = std::uint64_t(own)*x.count;\n       \
    \ for (int w : x.child) {\n            x.span += s[w].span;\n            x.mass\
    \ += s[w].mass;\n        }\n    }\n    void rotate(int v) {\n        int p = s[v].parent,\
    \ g = s[p].parent;\n        int d = s[p].child[1] == v;\n        int mid = s[v].child[1-d];\n\
    \        if (!root(p)) s[g].child[s[g].child[1] == p] = v;\n        s[v].parent\
    \ = g;\n        s[v].child[1-d] = p;\n        s[p].parent = v;\n        s[p].child[d]\
    \ = mid;\n        if (mid) s[mid].parent = p;\n        pull(p);\n        pull(v);\n\
    \    }\n    void splay(int v) {\n        path.clear();\n        for (int x = v;;\
    \ x = s[x].parent) {\n            path.push_back(x);\n            if (root(x))\
    \ break;\n        }\n        for (auto it = path.rbegin(); it != path.rend();\
    \ ++it) push(*it);\n        while (!root(v)) {\n            int p = s[v].parent,\
    \ g = s[p].parent;\n            if (!root(p)) {\n                bool zig = (s[g].child[1]\
    \ == p) == (s[p].child[1] == v);\n                rotate(zig ? p : v);\n     \
    \       }\n            rotate(v);\n        }\n    }\n    void expose(int v) {\n\
    \        int tail = 0;\n        for (int x = v; x; x = s[x].parent) {\n      \
    \      splay(x);\n            s[x].child[1] = tail;\n            pull(x);\n  \
    \          tail = x;\n        }\n        splay(v);\n    }\n    int split(int q,\
    \ int length) {\n        expose(q);\n        // All older end positions of q belong\
    \ to the clone too. Detach\n        // the ancestors before changing the span\
    \ carried by q.\n        int ancestors = s[q].child[0], p = s[q].link, v = int(s.size());\n\
    \        s[ancestors].parent = 0;\n        s[q].child[0] = 0;\n        s.emplace_back();\n\
    \        s[v].length = length;\n        s[v].end = s[q].end;\n        s[v].count\
    \ = s[q].count;\n        s[v].parent = s[v].link = p;\n        s[q].parent = s[q].link\
    \ = v;\n        pull(q);\n        pull(v);\n        for (int e = s[q].head; e\
    \ >= 0; e = arcs[e].next)\n            add_edge(v,arcs[e].ch,arcs[e].to);\n  \
    \      return v;\n    }\npublic:\n    struct Match { int count, first; };\n  \
    \  struct Common { int text, other, length; };\n\n    int size() const { return\
    \ s[last].length; }\n    std::uint64_t distinct() const { return kinds; }\n  \
    \  __uint128_t equal_pairs() const { return pairs; }\n\n    void append(unsigned\
    \ char ch) {\n        if (size() >= INT_MAX/4) throw std::length_error(\"text\
    \ length\");\n        int v = int(s.size()), p = last;\n        s.emplace_back();\n\
    \        s[v].end = s[v].length = size()+1;\n        int e = -1;\n        while\
    \ (p && (e = edge(p,ch)) < 0) {\n            add_edge(p,ch,v);\n            p\
    \ = s[p].link;\n        }\n        int parent = 1;\n        if (p) {\n       \
    \     int q = arcs[e].to;\n            parent = q;\n            if (s[p].length+1\
    \ < s[q].length) {\n                parent = split(q,s[p].length+1);\n       \
    \         while (p) {\n                    int i = edge(p,ch);\n             \
    \       if (i < 0 || arcs[i].to != q) break;\n                    arcs[i].to =\
    \ parent;\n                    p = s[p].link;\n                }\n           \
    \ }\n        }\n        s[v].parent = s[v].link = parent;\n        pull(v);\n\
    \        kinds += s[v].span;\n        expose(v);\n        // A new suffix with\
    \ t previous occurrences creates exactly t pairs.\n        pairs += s[v].mass;\n\
    \        apply(v,1);\n        last = v;\n    }\n\n    // The empty pattern occurs\
    \ at every boundary, but does not contribute\n    // to distinct() or equal_pairs().\n\
    \    Match find(std::string_view pattern) {\n        if (pattern.empty()) return\
    \ {size()+1,0};\n        if (pattern.size() > std::size_t(size())) return {0,-1};\n\
    \        int v = 1;\n        for (unsigned char c : pattern) {\n            int\
    \ e = edge(v,c);\n            if (e < 0) return {0,-1};\n            v = arcs[e].to;\n\
    \        }\n        expose(v);\n        return {s[v].count,s[v].end-int(pattern.size())};\n\
    \    }\n\n    // Longest common substring. Break ties by other start, then text\
    \ start.\n    Common longest_common(std::string_view other) const {\n        if\
    \ (other.size() > INT_MAX) throw std::length_error(\"other text length\");\n \
    \       Common best{0,0,0};\n        int v = 1, length = 0;\n        for (int\
    \ j = 0; j < int(other.size()); ++j) {\n            unsigned char c = other[j];\n\
    \            int e;\n            while ((e = edge(v,c)) < 0 && v != 1) {\n   \
    \             v = s[v].link;\n                length = s[v].length;\n        \
    \    }\n            if (e < 0) continue;\n            v = arcs[e].to;\n      \
    \      ++length;\n            if (length > best.length)\n                best\
    \ = {s[v].end-length,j+1-length,length};\n        }\n        return best;\n  \
    \  }\n};\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp\"\
    \n#include <iostream>\n#include <string>\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);std::string\
    \ s,t;std::cin>>s>>t;eez::fast::OnlineSubstrings x;for(unsigned char c:s)x.append(c);auto\
    \ a=x.longest_common(t);std::cout<<a.text<<' '<<a.text+a.length<<' '<<a.other<<'\
    \ '<<a.other+a.length<<'\\n';}\n"
  code: '#define PROBLEM "https://judge.yosupo.jp/problem/longest_common_substring"

    #include "../../fast/string/OnlineSubstrings.hpp"

    #include <iostream>

    #include <string>

    int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);std::string
    s,t;std::cin>>s>>t;eez::fast::OnlineSubstrings x;for(unsigned char c:s)x.append(c);auto
    a=x.longest_common(t);std::cout<<a.text<<'' ''<<a.text+a.length<<'' ''<<a.other<<''
    ''<<a.other+a.length<<''\n'';}

    '
  dependsOn:
  - fast/string/OnlineSubstrings.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
- /verify/verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp.html
title: verify/verify-yosupo-string/yosupo-online-longest-common-substring.test.cpp
---
