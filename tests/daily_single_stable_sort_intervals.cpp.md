---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SingleStableSortIntervals.hpp
    title: "1 \u56DE\u306E\u533A\u9593\u5B89\u5B9A\u30BD\u30FC\u30C8\u3067 2 \u5217\
      \u3092\u4E00\u81F4\u3055\u305B\u308B\u5168\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SingleStableSortIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStableSortIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Valid half-open intervals [l,r) satisfy these inclusive\
    \ endpoint bounds AND l <= r.\nstruct StableSortIntervalRegion {\n    std::size_t\
    \ l_first, l_last, r_first, r_last;\n    bool contains(std::size_t l, std::size_t\
    \ r) const {\n        return l_first <= l && l <= l_last && r_first <= r && r\
    \ <= r_last && l <= r;\n    }\n};\n\n// Find every interval whose single stable\
    \ sort under comp changes p into q.\n// comp compares keys; operator== compares\
    \ the full records, including any payload.\ntemplate<class P, class Q, class Compare\
    \ = std::less<>>\nstd::vector<StableSortIntervalRegion> single_stable_sort_intervals(\n\
    \        const P& p, const Q& q, Compare comp = {}) {\n    const std::size_t n\
    \ = p.size();\n    if (n != q.size()) return {};\n    std::size_t a = 0;\n   \
    \ while (a < n && p[a] == q[a]) ++a;\n    if (a == n) {\n        // Partition\
    \ by *left* endpoint so each empty boundary interval occurs only once.\n     \
    \   std::vector<StableSortIntervalRegion> regions;\n        std::size_t s = 0;\n\
    \        for (std::size_t i = 1; i < n; ++i) if (comp(q[i], q[i - 1])) {\n   \
    \         regions.push_back({s, i - 1, s, i});\n            s = i;\n        }\n\
    \        regions.push_back({s, n, s, n}); // includes [n,n), also for empty p\n\
    \        return regions;\n    }\n    std::size_t b = n;\n    while (p[b - 1] ==\
    \ q[b - 1]) --b;\n\n    // Build each equal-key run of the proposed sorted core\
    \ [a,b).\n    struct Run { std::size_t first, next, end; };\n    std::vector<Run>\
    \ runs{{a, a, b}};\n    for (std::size_t t = a + 1; t < b; ++t) {\n        if\
    \ (comp(q[t], q[t - 1])) return {};\n        if (comp(q[t - 1], q[t])) {\n   \
    \         runs.back().end = t;\n            runs.push_back({t, t, b});\n     \
    \   }\n    }\n    // Stable sort preserves the exact arrival order within each\
    \ key class.\n    // Binary search on the runs, not on all M records, and never\
    \ copy an element.\n    for (std::size_t t = a; t < b; ++t) {\n        auto it\
    \ = std::lower_bound(runs.begin(), runs.end(), p[t],\n            [&](const Run&\
    \ run, const auto& value) { return comp(q[run.first], value); });\n        if\
    \ (it == runs.end() || it->next == it->end || !(p[t] == q[it->next])) return {};\n\
    \        ++it->next;\n    }\n    std::size_t l = a, r = b;\n    while (l && !comp(q[l],\
    \ q[l - 1])) --l;\n    while (r < n && !comp(q[r], q[r - 1])) ++r;\n    return\
    \ {{l, a, b, r}};\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_single_stable_sort_intervals.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_single_stable_sort_intervals.cpp\"\
    \n#include <iostream>\n#include <string>\n#include <utility>\n#line 10 \"tests/daily_single_stable_sort_intervals.cpp\"\
    \n\nusing eez::daily::single_stable_sort_intervals;\nusing Region = eez::daily::StableSortIntervalRegion;\n\
    static std::size_t pairs = 0, intervals = 0;\ntemplate<class Comp>\nstatic void\
    \ check(const std::string& p, const std::string& q, Comp comp) {\n    const auto\
    \ n = p.size();\n    auto v = single_stable_sort_intervals(p,q,comp);\n    if\
    \ (p != q) assert(v.size() <= 1);\n    for (auto box : v) {\n        assert(box.l_first\
    \ <= box.l_last && box.l_last <= n);\n        assert(box.r_first <= box.r_last\
    \ && box.r_last <= n);\n        assert(!box.contains(n+1,0) && !box.contains(0,n+1));\n\
    \    }\n    for (std::size_t l = 0; l <= n; ++l) for (std::size_t r = l; r <=\
    \ n; ++r) {\n        auto t = p;\n        std::stable_sort(t.begin()+l,t.begin()+r,comp);\n\
    \        const int got = std::count_if(v.begin(),v.end(),[=](Region box){return\
    \ box.contains(l,r);});\n        assert(got == (t == q)); // Includes exact coverage\
    \ and absence of duplicates.\n        ++intervals;\n    }\n    ++pairs;\n}\nstatic\
    \ std::string word(int n, int i, int base) {\n    std::string s(n,'a');\n    for\
    \ (auto& c:s) { c = static_cast<char>('a' + i%base); i/=base; }\n    return s;\n\
    }\nstruct Record {\n    int key, label;\n    Record(int k, int v): key(k), label(v)\
    \ {}\n    Record(Record&&) = default;\n    Record(const Record&) = delete;\n \
    \   bool operator==(const Record&) const = default;\n};\nint main() {\n    for\
    \ (int n=0,num=1; n<=5; ++n,num*=3)\n        for (int i=0; i<num; ++i) for (int\
    \ j=0; j<num; ++j) {\n            auto p=word(n,i,3), q=word(n,j,3);\n       \
    \     check(p,q,std::less<>{}); check(p,q,std::greater<>{});\n        }\n    //\
    \ a/b are distinct payloads of one key; c/d are another key.\n    for (int n=0,num=1;\
    \ n<=4; ++n,num*=4)\n        for (int i=0; i<num; ++i) for (int j=0; j<num; ++j)\
    \ {\n            auto p=word(n,i,4), q=word(n,j,4);\n            check(p,q,[](int\
    \ x,int y){return (x-'a')/2 < (y-'a')/2;});\n            check(p,q,[](int x,int\
    \ y){return (x-'a')/2 > (y-'a')/2;});\n        }\n    assert(single_stable_sort_intervals(std::string(\"\
    a\"),std::string(\"aa\")).empty());\n    // No equality/lexicographic order on\
    \ payloads is synthesized from the comparator.\n    // The records are not copyable\
    \ and do not implement operator<.\n    std::vector<Record> p,q;\n    const int\
    \ n = 200000;\n    p.reserve(n); q.reserve(n);\n    for (int i=0; i<n; ++i) p.emplace_back(i%2,i);\n\
    \    for (int k=0; k<2; ++k) for (int i=k; i<n; i+=2) q.emplace_back(k,i);\n \
    \   std::size_t comparisons=0;\n    auto comp=[&](const Record& x,const Record&\
    \ y){++comparisons;return x.key<y.key;};\n    auto v=single_stable_sort_intervals(p,q,comp);\n\
    \    assert(v.size()==1 && v.front().contains(0,n));\n    assert(comparisons <\
    \ 8u * static_cast<std::size_t>(n)); // two keys, not log N.\n    assert(single_stable_sort_intervals(q,q,comp).size()==1);\n\
    \    std::swap(q[0].label,q[1].label);\n    assert(single_stable_sort_intervals(p,q,comp).empty());\n\
    \    std::cout<<pairs<<\" source/target/comparator cases; \"<<intervals<<\" intervals\\\
    n\";\n}\n"
  code: "#include \"../daily/algorithm/SingleStableSortIntervals.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <functional>\n#include <iostream>\n\
    #include <string>\n#include <utility>\n#include <vector>\n\nusing eez::daily::single_stable_sort_intervals;\n\
    using Region = eez::daily::StableSortIntervalRegion;\nstatic std::size_t pairs\
    \ = 0, intervals = 0;\ntemplate<class Comp>\nstatic void check(const std::string&\
    \ p, const std::string& q, Comp comp) {\n    const auto n = p.size();\n    auto\
    \ v = single_stable_sort_intervals(p,q,comp);\n    if (p != q) assert(v.size()\
    \ <= 1);\n    for (auto box : v) {\n        assert(box.l_first <= box.l_last &&\
    \ box.l_last <= n);\n        assert(box.r_first <= box.r_last && box.r_last <=\
    \ n);\n        assert(!box.contains(n+1,0) && !box.contains(0,n+1));\n    }\n\
    \    for (std::size_t l = 0; l <= n; ++l) for (std::size_t r = l; r <= n; ++r)\
    \ {\n        auto t = p;\n        std::stable_sort(t.begin()+l,t.begin()+r,comp);\n\
    \        const int got = std::count_if(v.begin(),v.end(),[=](Region box){return\
    \ box.contains(l,r);});\n        assert(got == (t == q)); // Includes exact coverage\
    \ and absence of duplicates.\n        ++intervals;\n    }\n    ++pairs;\n}\nstatic\
    \ std::string word(int n, int i, int base) {\n    std::string s(n,'a');\n    for\
    \ (auto& c:s) { c = static_cast<char>('a' + i%base); i/=base; }\n    return s;\n\
    }\nstruct Record {\n    int key, label;\n    Record(int k, int v): key(k), label(v)\
    \ {}\n    Record(Record&&) = default;\n    Record(const Record&) = delete;\n \
    \   bool operator==(const Record&) const = default;\n};\nint main() {\n    for\
    \ (int n=0,num=1; n<=5; ++n,num*=3)\n        for (int i=0; i<num; ++i) for (int\
    \ j=0; j<num; ++j) {\n            auto p=word(n,i,3), q=word(n,j,3);\n       \
    \     check(p,q,std::less<>{}); check(p,q,std::greater<>{});\n        }\n    //\
    \ a/b are distinct payloads of one key; c/d are another key.\n    for (int n=0,num=1;\
    \ n<=4; ++n,num*=4)\n        for (int i=0; i<num; ++i) for (int j=0; j<num; ++j)\
    \ {\n            auto p=word(n,i,4), q=word(n,j,4);\n            check(p,q,[](int\
    \ x,int y){return (x-'a')/2 < (y-'a')/2;});\n            check(p,q,[](int x,int\
    \ y){return (x-'a')/2 > (y-'a')/2;});\n        }\n    assert(single_stable_sort_intervals(std::string(\"\
    a\"),std::string(\"aa\")).empty());\n    // No equality/lexicographic order on\
    \ payloads is synthesized from the comparator.\n    // The records are not copyable\
    \ and do not implement operator<.\n    std::vector<Record> p,q;\n    const int\
    \ n = 200000;\n    p.reserve(n); q.reserve(n);\n    for (int i=0; i<n; ++i) p.emplace_back(i%2,i);\n\
    \    for (int k=0; k<2; ++k) for (int i=k; i<n; i+=2) q.emplace_back(k,i);\n \
    \   std::size_t comparisons=0;\n    auto comp=[&](const Record& x,const Record&\
    \ y){++comparisons;return x.key<y.key;};\n    auto v=single_stable_sort_intervals(p,q,comp);\n\
    \    assert(v.size()==1 && v.front().contains(0,n));\n    assert(comparisons <\
    \ 8u * static_cast<std::size_t>(n)); // two keys, not log N.\n    assert(single_stable_sort_intervals(q,q,comp).size()==1);\n\
    \    std::swap(q[0].label,q[1].label);\n    assert(single_stable_sort_intervals(p,q,comp).empty());\n\
    \    std::cout<<pairs<<\" source/target/comparator cases; \"<<intervals<<\" intervals\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/SingleStableSortIntervals.hpp
  isVerificationFile: false
  path: tests/daily_single_stable_sort_intervals.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_single_stable_sort_intervals.cpp
layout: document
redirect_from:
- /library/tests/daily_single_stable_sort_intervals.cpp
- /library/tests/daily_single_stable_sort_intervals.cpp.html
title: tests/daily_single_stable_sort_intervals.cpp
---
