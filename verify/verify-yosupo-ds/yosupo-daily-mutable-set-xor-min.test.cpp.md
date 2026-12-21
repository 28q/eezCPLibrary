---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/BinaryXorMultiset.hpp
    title: "\u52D5\u7684 XOR \u6700\u5C0F\u30FB\u6700\u5927\uFF08\u591A\u91CD\u96C6\
      \u5408\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/set_xor_min
    links:
    - https://judge.yosupo.jp/problem/set_xor_min
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n#line 2 \"\
    daily/data-structure/BinaryXorMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BinaryXorMultiset.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<unsigned\
    \ Width = 64>\nclass BinaryXorMultiset {\n    static_assert(1 <= Width && Width\
    \ <= 64);\n    using Key = std::uint64_t;\n    using Count = std::uint64_t;\n\
    \    struct Node { std::size_t child[2]{}; Count count=0; };\n    std::vector<Node>\
    \ nodes_{2}; // zero is missing, one is the root\n    std::size_t free_ = 0;\n\
    \    static constexpr Key max_key = std::numeric_limits<Key>::max() >> (64-Width);\n\
    \n    static unsigned bit(Key x,int i) { return (x>>i)&1; }\n    static void check(Key\
    \ x) {\n        if (x>max_key) throw std::out_of_range(\"key exceeds binary trie\
    \ width\");\n    }\n\n    std::size_t allocate() {\n        if (free_) {\n   \
    \         auto i=free_;\n            free_=nodes_[i].child[0];\n            nodes_[i]=Node{};\n\
    \            return i;\n        }\n        nodes_.emplace_back();\n        return\
    \ nodes_.size()-1;\n    }\n\n    bool remove(std::size_t i,Key x,int b) { // known\
    \ to exist\n        if (b>=0) {\n            auto k=bit(x,b);\n            if\
    \ (remove(nodes_[i].child[k],x,b-1)) nodes_[i].child[k]=0;\n        }\n      \
    \  if (--nodes_[i].count || i==1) return false;\n        nodes_[i].child[0]=free_;\n\
    \        free_=i;\n        return true;\n    }\n\n    std::optional<Key> best(Key\
    \ x,bool maximize) const {\n        check(x);\n        if (!size()) return std::nullopt;\n\
    \        Key answer=0;\n        std::size_t i=1;\n        for (int b=Width-1;b>=0;--b)\
    \ {\n            auto k=bit(x,b)^unsigned(maximize);\n            if (!nodes_[nodes_[i].child[k]].count)\
    \ k^=1;\n            answer|=Key(k)<<b;\n            i=nodes_[i].child[k];\n \
    \       }\n        return answer;\n    }\n\npublic:\n    Count size() const {\
    \ return nodes_[1].count; }\n    std::size_t storage_nodes() const { return nodes_.size()-1;\
    \ }\n    Count count(Key x) const {\n        check(x);\n        std::size_t i=1;\n\
    \        for (int b=Width-1;b>=0 && i;--b) i=nodes_[i].child[bit(x,b)];\n    \
    \    return nodes_[i].count;\n    }\n\n    void insert(Key x) {\n        check(x);\n\
    \        if (size()==std::numeric_limits<Count>::max()) throw std::overflow_error(\"\
    too many trie keys\");\n        // Build the path before adjusting counts. Ordinary\
    \ growth remains amortized.\n        std::size_t path[Width+1]{1};\n        std::size_t\
    \ i=1;\n        for (int b=Width-1;b>=0;--b) {\n            auto k=bit(x,b);\n\
    \            if (!nodes_[i].child[k]) nodes_[i].child[k]=allocate();\n       \
    \     i=nodes_[i].child[k];\n            path[Width-b]=i;\n        }\n       \
    \ for (auto v:path) ++nodes_[v].count;\n    }\n\n    bool erase_one(Key x) {\n\
    \        if (!count(x)) return false;\n        remove(1,x,Width-1);\n        return\
    \ true;\n    }\n\n    std::optional<Key> min_xor_key(Key x) const { return best(x,false);\
    \ }\n    std::optional<Key> max_xor_key(Key x) const { return best(x,true); }\n\
    };\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp\"\
    \n#include <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n \
    \   std::cin.tie(nullptr);\n    int q;\n    if (!(std::cin >> q)) return 0;\n\
    \    eez::daily::BinaryXorMultiset<30> s;\n    while (q--) {\n        int type;\n\
    \        std::uint64_t x;\n        std::cin >> type >> x;\n        if (type==0)\
    \ { if (!s.count(x)) s.insert(x); }\n        else if (type==1) s.erase_one(x);\n\
    \        else std::cout << (x^*s.min_xor_key(x)) << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/set_xor_min\"\n#include\
    \ \"../../daily/data-structure/BinaryXorMultiset.hpp\"\n#include <cstdint>\n#include\
    \ <iostream>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int q;\n    if (!(std::cin >> q)) return 0;\n    eez::daily::BinaryXorMultiset<30>\
    \ s;\n    while (q--) {\n        int type;\n        std::uint64_t x;\n       \
    \ std::cin >> type >> x;\n        if (type==0) { if (!s.count(x)) s.insert(x);\
    \ }\n        else if (type==1) s.erase_one(x);\n        else std::cout << (x^*s.min_xor_key(x))\
    \ << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/BinaryXorMultiset.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
---
