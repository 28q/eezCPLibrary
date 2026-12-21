---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/longest_increasing_subsequence
    links:
    - https://judge.yosupo.jp/problem/longest_increasing_subsequence
  bundledCode: "#line 1 \"verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/longest_increasing_subsequence\"\
    \n#line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LisOrder { strict, nondecreasing };\nstruct\
    \ LisResult {\n    std::vector<std::size_t> indices, ending_length;\n};\nnamespace\
    \ lis_detail {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t>\
    \ tails(const Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
    \ t;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        auto before = [&](auto\
    \ x, auto y) { return less(a[x],a[y]); };\n        auto it = order == LisOrder::strict\
    \ ? std::lower_bound(t.begin(),t.end(),i,before)\n                           \
    \                 : std::upper_bound(t.begin(),t.end(),i,before);\n        auto\
    \ k = static_cast<std::size_t>(it-t.begin());\n        visit(i,k,k ? t[k-1] :\
    \ a.size());\n        if (it == t.end()) t.push_back(i); else *it = i;\n    }\n\
    \    return t;\n}\n} // namespace lis_detail\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nstd::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict,\
    \ Less less = {}) {\n    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nLisResult longest_increasing_subsequence(const\
    \ Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {\n    LisResult\
    \ out;\n    out.ending_length.resize(a.size());\n    std::vector<std::size_t>\
    \ prev(a.size());\n    auto t = lis_detail::tails(a,order,less,[&](auto i, auto\
    \ k, auto p){\n        out.ending_length[i] = k+1;\n        prev[i] = p;\n   \
    \ });\n    if (!t.empty()) {\n        for (auto i=t.back(); i!=a.size(); i=prev[i])\
    \ out.indices.push_back(i);\n        std::reverse(out.indices.begin(),out.indices.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n\
    \    int n; std::cin >> n;\n    std::vector<int> a(n); for(int& x:a) std::cin\
    \ >> x;\n    const auto ids=eez::daily::longest_increasing_subsequence(a).indices;\n\
    \    std::cout << ids.size() << '\\n';\n    for(auto i:ids) std::cout << i <<\
    \ ' ';\n    std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/longest_increasing_subsequence\"\
    \n#include \"../../daily/algorithm/LongestIncreasingSubsequence.hpp\"\n#include\
    \ <iostream>\n#include <vector>\nint main(){\n    std::ios::sync_with_stdio(false);\
    \ std::cin.tie(nullptr);\n    int n; std::cin >> n;\n    std::vector<int> a(n);\
    \ for(int& x:a) std::cin >> x;\n    const auto ids=eez::daily::longest_increasing_subsequence(a).indices;\n\
    \    std::cout << ids.size() << '\\n';\n    for(auto i:ids) std::cout << i <<\
    \ ' ';\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
- /verify/verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp.html
title: verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
---
