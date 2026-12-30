---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/string/PrefixLCS.hpp
    title: "\u63A5\u982D\u8F9E\u3068\u90E8\u5206\u6587\u5B57\u5217\u306E LCS\uFF08\
      \u672B\u5C3E\u8FFD\u52A0\u30FB\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/prefix_substring_lcs
    links:
    - https://judge.yosupo.jp/problem/prefix_substring_lcs
  bundledCode: "#line 1 \"verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/prefix_substring_lcs\"\n#line\
    \ 2 \"fast/string/PrefixLCS.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/PrefixLCS.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Prefix vs substring LCS for arbitrary match predicates. A chain is\n\
    // strictly increasing in both coordinates. The column universe is fixed.\nclass\
    \ PrefixLCS {\n    using Word = std::uint64_t;\n    struct Plane {\n        int\
    \ zero = 0;\n        std::vector<Word> bits;\n        std::vector<int> before;\n\
    \        int ones(int p) const {\n            return before[p/64]+std::popcount(bits[p/64]&((Word(1)<<(p%64))-1));\n\
    \        }\n    };\n    struct Row {\n        int tail = 0;\n        std::vector<Word>\
    \ swaps;\n        std::vector<Plane> index;\n\n        void build(std::vector<int>\
    \ a) {\n            const int n = int(a.size());\n            std::vector<int>\
    \ tmp(n);\n            int h = std::bit_width(unsigned(n));\n            index.resize(h);\n\
    \            for (auto& plane : index) {\n                const int mask = 1 <<\
    \ --h;\n                auto& bits = plane.bits;\n                bits.assign(n/64+1,0);\n\
    \                for (int i = 0; i < n; ++i) {\n                    if (a[i]&mask)\
    \ bits[i/64] |= Word(1)<<(i%64);\n                    else ++plane.zero;\n   \
    \             }\n                auto& before = plane.before;\n              \
    \  before.resize(bits.size());\n                for (std::size_t i = 1; i < bits.size();\
    \ ++i)\n                    before[i] = before[i-1]+std::popcount(bits[i-1]);\n\
    \                int lo = 0, hi = plane.zero;\n                for (int x : a)\
    \ tmp[(x&mask) ? hi++ : lo++] = x;\n                tmp.swap(a);\n           \
    \ }\n        }\n\n        int less(int a,int b,int upper) const {\n          \
    \  int h = int(index.size()), ans = 0;\n            for (const auto& plane : index)\
    \ {\n                const int x = plane.ones(a), y = plane.ones(b);\n       \
    \         if ((upper>>--h)&1) {\n                    ans += (b-y)-(a-x);\n   \
    \                 a = plane.zero+x;\n                    b = plane.zero+y;\n \
    \               } else {\n                    a -= x;\n                    b -=\
    \ y;\n                }\n            }\n            return ans;\n        }\n \
    \   };\n    std::vector<int> frontier_;\n    std::deque<Row> history_;\n\n   \
    \ void check(int i,int l,int r) const {\n        if (i < 0 || i > rows() || l\
    \ < 0 || l > r || r > columns())\n            throw std::out_of_range(\"prefix\
    \ or column interval\");\n    }\n    template<class Predicate>\n    static std::optional<int>\
    \ lower(int a,int b,Predicate reaches) {\n        if (!reaches(b)) return std::nullopt;\n\
    \        while (a < b) {\n            int mid = a+(b-a)/2;\n            if (reaches(mid))\
    \ b = mid;\n            else a = mid+1;\n        }\n        return a;\n    }\n\
    \npublic:\n    explicit PrefixLCS(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative column count\");\n        frontier_.resize(n);\n        for (int i =\
    \ 0; i < n; ++i) frontier_[i] = i+1;\n    }\n    int rows() const { return int(history_.size());\
    \ }\n    int columns() const { return int(frontier_.size()); }\n\n    // For an\
    \ interval starting at l, an incoming vertical label <= l\n    // means the column\
    \ gains one. A horizontal label <= l means the\n    // row gains zero. Matching\
    \ swaps; on mismatch use AND and OR.\n    template<class Match>\n    void append(Match&&\
    \ match) {\n        if (rows() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    too many rows\");\n        Row row;\n        row.swaps.assign(columns()/64+1,0);\n\
    \        auto next = frontier_;\n        for (int j = 0; j < columns(); ++j) {\n\
    \            if (bool(match(j)) || row.tail > next[j]) {\n                row.swaps[j/64]\
    \ |= Word(1)<<(j%64);\n                std::swap(row.tail,next[j]);\n        \
    \    }\n        }\n        row.build(next);\n        history_.push_back(std::move(row));\n\
    \        frontier_.swap(next);\n    }\n    void pop() {\n        if (!rows())\
    \ throw std::out_of_range(\"empty history\");\n        Row& row = history_.back();\n\
    \        for (int j = columns(); j-- > 0;)\n            if ((row.swaps[j/64]>>(j%64))&1)\
    \ std::swap(row.tail,frontier_[j]);\n        history_.pop_back();\n    }\n\n \
    \   // Rows [0,i), columns [l,r).\n    int query(int i,int l,int r) const {\n\
    \        check(i,l,r);\n        return !i || l == r ? 0 : history_[i-1].less(l,r,l+1);\n\
    \    }\n    std::optional<int> first_row(int l,int r,int length) const {\n   \
    \     check(0,l,r);\n        if (length < 0) throw std::invalid_argument(\"negative\
    \ length\");\n        return lower(0,rows(),[&](int i) { return query(i,l,r) >=\
    \ length; });\n    }\n    std::optional<int> first_end(int i,int l,int length)\
    \ const {\n        check(i,l,l);\n        if (length < 0) throw std::invalid_argument(\"\
    negative length\");\n        return lower(l,columns(),[&](int r) { return query(i,l,r)\
    \ >= length; });\n    }\n    std::vector<std::pair<int,int>> witness(int i,int\
    \ l,int r) const {\n        std::vector<std::pair<int,int>> out(query(i,l,r));\n\
    \        for (int k = int(out.size()); k > 0; --k) {\n            // Minimize\
    \ both upper endpoints while keeping length k.\n            // Every optimal chain\
    \ now ends at their common corner.\n            i = *lower(0,i,[&](int x) { return\
    \ query(x,l,r) >= k; });\n            r = *lower(l,r,[&](int y) { return query(i,l,y)\
    \ >= k; });\n            out[k-1] = {i-1,r-1};\n            --i;\n           \
    \ --r;\n        }\n        return out;\n    }\n};\n} // namespace eez::fast\n\
    #line 3 \"verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp\"\n\
    #include <iostream>\n#include <string>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n\
    \ int q;std::string s,t;if(!(std::cin>>q>>s>>t))return 0;\n eez::fast::PrefixLCS\
    \ f(int(t.size()));\n for(char x:s)f.append([&](int j){return x==t[j];});\n for(int\
    \ i=0,a,b,c;i<q;++i){std::cin>>a>>b>>c;std::cout<<f.query(a,b,c)<<'\\n';}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/prefix_substring_lcs\"\n\
    #include \"../../fast/string/PrefixLCS.hpp\"\n#include <iostream>\n#include <string>\n\
    int main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n int q;std::string\
    \ s,t;if(!(std::cin>>q>>s>>t))return 0;\n eez::fast::PrefixLCS f(int(t.size()));\n\
    \ for(char x:s)f.append([&](int j){return x==t[j];});\n for(int i=0,a,b,c;i<q;++i){std::cin>>a>>b>>c;std::cout<<f.query(a,b,c)<<'\\\
    n';}\n}\n"
  dependsOn:
  - fast/string/PrefixLCS.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
- /verify/verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp.html
title: verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
---
