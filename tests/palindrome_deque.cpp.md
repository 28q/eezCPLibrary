---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/string/PalindromeDeque.hpp
    title: "\u4E21\u7AEF\u8FFD\u52A0\u30FB\u524A\u9664\u4ED8\u304D\u6700\u9577\u56DE\
      \u6587\u90E8\u5206\u6587\u5B57\u5217\uFF08\u56DE\u6587\u6728\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/string/PalindromeDeque.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/PalindromeDeque.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <climits>\n#include <deque>\n\
    #include <stdexcept>\n\nnamespace eez::fast {\n\n// Double-ended palindromic tree.\
    \ End 0 reads from the back, 1 from the front.\n// A surface is not a proper prefix\
    \ or suffix of any longer palindrome occurrence.\ntemplate<int Sigma = 26>\nclass\
    \ PalindromeDeque {\n    static_assert(1 <= Sigma && Sigma <= 256);\n\n    struct\
    \ Node {\n        std::array<int, Sigma> child{}, quick{};\n        int length\
    \ = 0, link = 0, inner = 0, depth = 0;\n        int heads = 0, incoming = 0;\n\
    \    };\n    struct Cell {\n        int c;\n        int surface[2]{};\n    };\n\
    \n    // 0 = empty, 1 = imaginary root, also the fallback for quick links.\n \
    \   std::deque<Node> tree_;\n    std::deque<Cell> text_;\n    std::deque<int>\
    \ freq_{0};\n    long long occurrences_ = 0;\n    int free_ = 0, distinct_ = 0,\
    \ longest_ = 0;\n\n    Cell& at(int i, int end) { return text_[end ? i : size()-1-i];\
    \ }\n    int outer(int end) const {\n        if (text_.empty()) return 0;\n  \
    \      return (end ? text_.front() : text_.back()).surface[end];\n    }\n    int\
    \ allocate() {\n        if (!free_) {\n            tree_.emplace_back();\n   \
    \         return int(tree_.size())-1;\n        }\n        int x = free_;\n   \
    \     free_ = tree_[x].inner;\n        tree_[x] = Node{};\n        return x;\n\
    \    }\n\n    void push(int c, int end) {\n        if (c < 0 || c >= Sigma) throw\
    \ std::out_of_range(\"PalindromeDeque character\");\n        if (size() >= INT_MAX-2)\
    \ throw std::length_error(\"PalindromeDeque size\");\n        int t = outer(end);\n\
    \        int k = tree_[t].length;\n        if (k == size() || at(k,end).c != c)\
    \ t = tree_[t].quick[c];\n        if (size()+1 == int(freq_.size())) freq_.push_back(0);\n\
    \        if (end) text_.push_front(Cell{c});\n        else text_.push_back(Cell{c});\n\
    \        int x = tree_[t].child[c];\n        if (!x) {\n            try {\n  \
    \              x = allocate();\n            } catch (...) {\n                if\
    \ (end) text_.pop_front();\n                else text_.pop_back();\n         \
    \       throw;\n            }\n            Node& q = tree_[x];\n            tree_[t].child[c]\
    \ = x;\n            q.inner = t;\n            q.length = tree_[t].length + 2;\n\
    \            int p = q.length == 1 ? 0 : tree_[tree_[t].quick[c]].child[c];\n\
    \            q.link = p;\n            q.depth = tree_[p].depth + 1;\n        \
    \    // Longest proper palindromic suffix with predecessor c, for each c.\n  \
    \          q.quick = tree_[p].quick;\n            q.quick[at(tree_[p].length,end).c]\
    \ = p;\n            ++tree_[p].incoming;\n            ++distinct_;\n         \
    \   ++freq_[q.length];\n            longest_ = std::max(longest_, q.length);\n\
    \        }\n        Node& q = tree_[x];\n        ++q.heads;\n        occurrences_\
    \ += q.depth;\n        int p = q.link, l = tree_[p].length;\n        // Only the\
    \ longest proper border at the far end can lose surface status.\n        if (l\
    \ && at(q.length-l,end).surface[end] == p)\n            at(q.length-l,end).surface[end]\
    \ = 0;\n        at(q.length-1,end).surface[1-end] = x;\n        at(0,end).surface[end]\
    \ = x;\n    }\n    void pop(int end) {\n        if (text_.empty()) throw std::out_of_range(\"\
    PalindromeDeque empty\");\n        int x = outer(end), c = at(0,end).c;\n    \
    \    Node& q = tree_[x];\n        int p = q.link, l = tree_[p].length;\n     \
    \   int& far = at(q.length-1,end).surface[1-end];\n        if (l && !at(q.length-l,end).surface[end])\
    \ {\n            far = p;\n            at(q.length-l,end).surface[end] = p;\n\
    \        } else far = 0;\n        if (end) text_.pop_front();\n        else text_.pop_back();\n\
    \        occurrences_ -= q.depth;\n        // Occurrences = sum of heads in the\
    \ suffix-link subtree, in either direction.\n        if (--q.heads == 0 && !q.incoming)\
    \ {\n            --tree_[p].incoming;\n            tree_[q.inner].child[c] = 0;\n\
    \            --distinct_;\n            --freq_[q.length];\n            while (longest_\
    \ && !freq_[longest_]) --longest_; // interior survives\n            q.inner =\
    \ free_;\n            free_ = x;\n        }\n    }\n\npublic:\n    PalindromeDeque()\
    \ : tree_(2) {\n        tree_[1].length = -1;\n        tree_[0].quick.fill(1);\n\
    \        tree_[1].quick.fill(1);\n    }\n    void push_back(int c) { push(c,0);\
    \ }\n    void push_front(int c) { push(c,1); }\n    void pop_back() { pop(0);\
    \ }\n    void pop_front() { pop(1); }\n    int size() const { return int(text_.size());\
    \ }\n    int distinct() const { return distinct_; }\n    int longest() const {\
    \ return longest_; }\n    int prefix() const { return tree_[outer(1)].length;\
    \ }\n    int suffix() const { return tree_[outer(0)].length; }\n    int prefix_count()\
    \ const { return tree_[outer(1)].depth; }\n    int suffix_count() const { return\
    \ tree_[outer(0)].depth; }\n    long long occurrences() const { return occurrences_;\
    \ }\n};\n\n} // namespace eez::fast\n#line 2 \"tests/palindrome_deque.cpp\"\n\n\
    #line 4 \"tests/palindrome_deque.cpp\"\n#include <cassert>\n#line 6 \"tests/palindrome_deque.cpp\"\
    \n#include <random>\n#include <set>\n#line 9 \"tests/palindrome_deque.cpp\"\n\
    #include <vector>\n\ntemplate<int S>\nvoid check(const eez::fast::PalindromeDeque<S>&\
    \ q, const std::deque<int>& a) {\n    int n = int(a.size()), p = 0, s = 0, best\
    \ = 0, pc = 0, sc = 0;\n    long long occ = 0;\n    std::set<std::vector<int>>\
    \ seen;\n    for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) {\n     \
    \   bool ok = true;\n        for (int i = l, j = r; i < j; ++i, --j) if (a[i]\
    \ != a[j]) {\n            ok = false;\n            break;\n        }\n       \
    \ if (!ok) continue;\n        ++occ;\n        seen.emplace(a.begin()+l, a.begin()+r+1);\n\
    \        int len = r-l+1;\n        best = std::max(best,len);\n        if (l ==\
    \ 0) { p = std::max(p,len); ++pc; }\n        if (r+1 == n) { s = std::max(s,len);\
    \ ++sc; }\n    }\n    assert(q.size() == n && q.distinct() == int(seen.size()));\n\
    \    assert(q.prefix() == p && q.suffix() == s && q.longest() == best);\n    assert(q.occurrences()\
    \ == occ && q.prefix_count() == pc && q.suffix_count() == sc);\n}\n\ntemplate<int\
    \ S>\nvoid fuzz(unsigned seed) {\n    std::mt19937 rng(seed);\n    eez::fast::PalindromeDeque<S>\
    \ q;\n    std::deque<int> a;\n    for (int step = 0; step < 12000; ++step) {\n\
    \        int op = int(rng()%4), c = int(rng()%S);\n        if (a.empty()) op %=\
    \ 2;\n        if (a.size() == 20) op = 2+op%2;\n        if (op == 0) { q.push_front(c);\
    \ a.push_front(c); }\n        if (op == 1) { q.push_back(c); a.push_back(c); }\n\
    \        if (op == 2) { q.pop_front(); a.pop_front(); }\n        if (op == 3)\
    \ { q.pop_back(); a.pop_back(); }\n        check(q,a);\n    }\n}\n\nint main()\
    \ {\n    fuzz<1>(3701);\n    fuzz<2>(3713);\n    fuzz<7>(3719);\n    fuzz<256>(3727);\n\
    \    eez::fast::PalindromeDeque<2> q;\n    int rejected = 0;\n    try { q.pop_front();\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    try { q.pop_back();\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    try { q.push_front(-1);\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    try { q.push_back(2);\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    assert(rejected == 4);\n\
    \    check(q,{});\n    for (int round = 0; round < 3; ++round) {\n        int\
    \ n = 100001;\n        for (int i = 0; i < n; ++i) {\n            if (round%2)\
    \ q.push_front(1); else q.push_back(0);\n        }\n        for (int k = n; k;\
    \ --k) {\n            assert(q.size() == k && q.distinct() == k && q.longest()\
    \ == k);\n            assert(q.prefix() == k && q.suffix() == k);\n          \
    \  assert(q.prefix_count() == k && q.suffix_count() == k);\n            assert(q.occurrences()\
    \ == 1LL*k*(k+1)/2);\n            if (round%2) q.pop_back(); else q.pop_front();\n\
    \        }\n        check(q,{});\n    }\n}\n"
  code: "#include \"../fast/string/PalindromeDeque.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <deque>\n#include <random>\n#include <set>\n#include\
    \ <stdexcept>\n#include <vector>\n\ntemplate<int S>\nvoid check(const eez::fast::PalindromeDeque<S>&\
    \ q, const std::deque<int>& a) {\n    int n = int(a.size()), p = 0, s = 0, best\
    \ = 0, pc = 0, sc = 0;\n    long long occ = 0;\n    std::set<std::vector<int>>\
    \ seen;\n    for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) {\n     \
    \   bool ok = true;\n        for (int i = l, j = r; i < j; ++i, --j) if (a[i]\
    \ != a[j]) {\n            ok = false;\n            break;\n        }\n       \
    \ if (!ok) continue;\n        ++occ;\n        seen.emplace(a.begin()+l, a.begin()+r+1);\n\
    \        int len = r-l+1;\n        best = std::max(best,len);\n        if (l ==\
    \ 0) { p = std::max(p,len); ++pc; }\n        if (r+1 == n) { s = std::max(s,len);\
    \ ++sc; }\n    }\n    assert(q.size() == n && q.distinct() == int(seen.size()));\n\
    \    assert(q.prefix() == p && q.suffix() == s && q.longest() == best);\n    assert(q.occurrences()\
    \ == occ && q.prefix_count() == pc && q.suffix_count() == sc);\n}\n\ntemplate<int\
    \ S>\nvoid fuzz(unsigned seed) {\n    std::mt19937 rng(seed);\n    eez::fast::PalindromeDeque<S>\
    \ q;\n    std::deque<int> a;\n    for (int step = 0; step < 12000; ++step) {\n\
    \        int op = int(rng()%4), c = int(rng()%S);\n        if (a.empty()) op %=\
    \ 2;\n        if (a.size() == 20) op = 2+op%2;\n        if (op == 0) { q.push_front(c);\
    \ a.push_front(c); }\n        if (op == 1) { q.push_back(c); a.push_back(c); }\n\
    \        if (op == 2) { q.pop_front(); a.pop_front(); }\n        if (op == 3)\
    \ { q.pop_back(); a.pop_back(); }\n        check(q,a);\n    }\n}\n\nint main()\
    \ {\n    fuzz<1>(3701);\n    fuzz<2>(3713);\n    fuzz<7>(3719);\n    fuzz<256>(3727);\n\
    \    eez::fast::PalindromeDeque<2> q;\n    int rejected = 0;\n    try { q.pop_front();\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    try { q.pop_back();\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    try { q.push_front(-1);\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    try { q.push_back(2);\
    \ } catch (const std::out_of_range&) { ++rejected; }\n    assert(rejected == 4);\n\
    \    check(q,{});\n    for (int round = 0; round < 3; ++round) {\n        int\
    \ n = 100001;\n        for (int i = 0; i < n; ++i) {\n            if (round%2)\
    \ q.push_front(1); else q.push_back(0);\n        }\n        for (int k = n; k;\
    \ --k) {\n            assert(q.size() == k && q.distinct() == k && q.longest()\
    \ == k);\n            assert(q.prefix() == k && q.suffix() == k);\n          \
    \  assert(q.prefix_count() == k && q.suffix_count() == k);\n            assert(q.occurrences()\
    \ == 1LL*k*(k+1)/2);\n            if (round%2) q.pop_back(); else q.pop_front();\n\
    \        }\n        check(q,{});\n    }\n}\n"
  dependsOn:
  - fast/string/PalindromeDeque.hpp
  isVerificationFile: false
  path: tests/palindrome_deque.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/palindrome_deque.cpp
layout: document
redirect_from:
- /library/tests/palindrome_deque.cpp
- /library/tests/palindrome_deque.cpp.html
title: tests/palindrome_deque.cpp
---
