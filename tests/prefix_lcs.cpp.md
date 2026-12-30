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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/string/PrefixLCS.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/PrefixLCS.hpp.html\n\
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
    #line 2 \"tests/prefix_lcs.cpp\"\n#include <cassert>\n#include <random>\n\nusing\
    \ F = eez::fast::PrefixLCS;\nusing Board = std::vector<std::vector<bool>>;\n\n\
    static int exact(const Board& a,int i,int l,int r) {\n    std::vector<int> d(r-l+1);\n\
    \    for (int v = 0; v < i; ++v) {\n        int diag = 0;\n        for (int c\
    \ = l; c < r; ++c) {\n            const int old = d[c-l+1];\n            d[c-l+1]\
    \ = a[v][c] ? diag+1 : std::max(d[c-l],old);\n            diag = old;\n      \
    \  }\n    }\n    return d.back();\n}\nstatic void test(F& f,const Board& a,int\
    \ i,int l,int r) {\n    int k = exact(a,i,l,r);\n    assert(f.query(i,l,r) ==\
    \ k);\n    auto w = f.witness(i,l,r);\n    assert(int(w.size()) == k);\n    int\
    \ prev = -1, col = l-1;\n    for (auto [u,v] : w) {\n        assert(u > prev &&\
    \ u < i && v > col && v < r && a[u][v]);\n        prev = u;col = v;\n    }\n \
    \   for (int target : {0,k,k+1}) {\n        auto r0 = f.first_row(l,r,target),\
    \ c0 = f.first_end(i,l,target);\n        int j = 0,c = l;\n        while (j <=\
    \ f.rows() && exact(a,j,l,r) < target) ++j;\n        while (c <= f.columns() &&\
    \ exact(a,i,l,c) < target) ++c;\n        assert(r0 == (j > f.rows()?std::nullopt:std::optional(j)));\n\
    \        assert(c0 == (c > f.columns()?std::nullopt:std::optional(c)));\n    }\n\
    }\ntemplate<class E,class Check> static void rejects(Check f) {\n    try { f();\
    \ } catch (const E&) { return; }\n    assert(false);\n}\nint main() {\n    std::mt19937\
    \ r(535914);\n    for (int t = 0; t < 240; ++t) {\n        int n = t%8==0?63+(t/8)%4:int(r()%12);\n\
    \        F f(n);\n        Board g;\n        for (int step = 0; step < 100; ++step)\
    \ {\n            if (!g.empty() && (r()%3 == 0 || g.size() == 23)) { f.pop();g.pop_back();\
    \ }\n            else {\n                g.emplace_back(n);\n                for\
    \ (int j = 0; j < n; ++j) g.back()[j] = r()%5 < unsigned(t%6);\n             \
    \   int calls = 0;\n                f.append([&](int j){assert(j == calls++);return\
    \ g.back()[j];});\n                assert(calls == n);\n            }\n      \
    \      assert(f.rows() == int(g.size()) && f.columns() == n);\n            for\
    \ (int q = 0; q < 4; ++q) {\n                int i = int(r()%(g.size()+1)),l =\
    \ int(r()%(n+1)),rr = int(r()%(n+1));\n                if (l > rr) std::swap(l,rr);\n\
    \                test(f,g,i,l,rr);\n            }\n        }\n    }\n    F f(2049);\n\
    \    const auto diag = [](int j){return j%2==0;};\n    for (int i = 0; i < 512;\
    \ ++i) f.append(diag);\n    for (int i = 0; i <= 512; ++i) assert(f.query(i,1,2049)\
    \ == i);\n    for (int i = 0; i < 512; ++i) f.pop();\n    assert(f.rows() == 0\
    \ && f.query(0,0,2049) == 0);\n    f.append([](int j){return j==2048;});\n   \
    \ assert(f.witness(1,0,2049) == (std::vector<std::pair<int,int>>{{0,2048}}));\n\
    \    const auto probe = f.query(1,0,2049);\n    rejects<int>([&]{f.append([](int\
    \ j){if(j==15)throw 1;return true;});});\n    assert(f.rows() == 1 && f.query(1,0,2049)\
    \ == probe);\n    rejects<std::invalid_argument>([]{F bad(-1);});\n    rejects<std::out_of_range>([&]{f.query(2,0,1);});\n\
    \    rejects<std::out_of_range>([&]{f.query(0,1,0);});\n    rejects<std::invalid_argument>([&]{f.first_row(0,0,-1);});\n\
    \    f.pop();\n    rejects<std::out_of_range>([&]{f.pop();});\n}\n"
  code: "#include \"../fast/string/PrefixLCS.hpp\"\n#include <cassert>\n#include <random>\n\
    \nusing F = eez::fast::PrefixLCS;\nusing Board = std::vector<std::vector<bool>>;\n\
    \nstatic int exact(const Board& a,int i,int l,int r) {\n    std::vector<int> d(r-l+1);\n\
    \    for (int v = 0; v < i; ++v) {\n        int diag = 0;\n        for (int c\
    \ = l; c < r; ++c) {\n            const int old = d[c-l+1];\n            d[c-l+1]\
    \ = a[v][c] ? diag+1 : std::max(d[c-l],old);\n            diag = old;\n      \
    \  }\n    }\n    return d.back();\n}\nstatic void test(F& f,const Board& a,int\
    \ i,int l,int r) {\n    int k = exact(a,i,l,r);\n    assert(f.query(i,l,r) ==\
    \ k);\n    auto w = f.witness(i,l,r);\n    assert(int(w.size()) == k);\n    int\
    \ prev = -1, col = l-1;\n    for (auto [u,v] : w) {\n        assert(u > prev &&\
    \ u < i && v > col && v < r && a[u][v]);\n        prev = u;col = v;\n    }\n \
    \   for (int target : {0,k,k+1}) {\n        auto r0 = f.first_row(l,r,target),\
    \ c0 = f.first_end(i,l,target);\n        int j = 0,c = l;\n        while (j <=\
    \ f.rows() && exact(a,j,l,r) < target) ++j;\n        while (c <= f.columns() &&\
    \ exact(a,i,l,c) < target) ++c;\n        assert(r0 == (j > f.rows()?std::nullopt:std::optional(j)));\n\
    \        assert(c0 == (c > f.columns()?std::nullopt:std::optional(c)));\n    }\n\
    }\ntemplate<class E,class Check> static void rejects(Check f) {\n    try { f();\
    \ } catch (const E&) { return; }\n    assert(false);\n}\nint main() {\n    std::mt19937\
    \ r(535914);\n    for (int t = 0; t < 240; ++t) {\n        int n = t%8==0?63+(t/8)%4:int(r()%12);\n\
    \        F f(n);\n        Board g;\n        for (int step = 0; step < 100; ++step)\
    \ {\n            if (!g.empty() && (r()%3 == 0 || g.size() == 23)) { f.pop();g.pop_back();\
    \ }\n            else {\n                g.emplace_back(n);\n                for\
    \ (int j = 0; j < n; ++j) g.back()[j] = r()%5 < unsigned(t%6);\n             \
    \   int calls = 0;\n                f.append([&](int j){assert(j == calls++);return\
    \ g.back()[j];});\n                assert(calls == n);\n            }\n      \
    \      assert(f.rows() == int(g.size()) && f.columns() == n);\n            for\
    \ (int q = 0; q < 4; ++q) {\n                int i = int(r()%(g.size()+1)),l =\
    \ int(r()%(n+1)),rr = int(r()%(n+1));\n                if (l > rr) std::swap(l,rr);\n\
    \                test(f,g,i,l,rr);\n            }\n        }\n    }\n    F f(2049);\n\
    \    const auto diag = [](int j){return j%2==0;};\n    for (int i = 0; i < 512;\
    \ ++i) f.append(diag);\n    for (int i = 0; i <= 512; ++i) assert(f.query(i,1,2049)\
    \ == i);\n    for (int i = 0; i < 512; ++i) f.pop();\n    assert(f.rows() == 0\
    \ && f.query(0,0,2049) == 0);\n    f.append([](int j){return j==2048;});\n   \
    \ assert(f.witness(1,0,2049) == (std::vector<std::pair<int,int>>{{0,2048}}));\n\
    \    const auto probe = f.query(1,0,2049);\n    rejects<int>([&]{f.append([](int\
    \ j){if(j==15)throw 1;return true;});});\n    assert(f.rows() == 1 && f.query(1,0,2049)\
    \ == probe);\n    rejects<std::invalid_argument>([]{F bad(-1);});\n    rejects<std::out_of_range>([&]{f.query(2,0,1);});\n\
    \    rejects<std::out_of_range>([&]{f.query(0,1,0);});\n    rejects<std::invalid_argument>([&]{f.first_row(0,0,-1);});\n\
    \    f.pop();\n    rejects<std::out_of_range>([&]{f.pop();});\n}\n"
  dependsOn:
  - fast/string/PrefixLCS.hpp
  isVerificationFile: false
  path: tests/prefix_lcs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/prefix_lcs.cpp
layout: document
redirect_from:
- /library/tests/prefix_lcs.cpp
- /library/tests/prefix_lcs.cpp.html
title: tests/prefix_lcs.cpp
---
