---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/MinMaxHeap.hpp
    title: "\u6700\u5C0F\u30FB\u6700\u5927\u3092\u53D6\u308A\u51FA\u305B\u308B\u4E21\
      \u7AEF\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/double_ended_priority_queue
    links:
    - https://judge.yosupo.jp/problem/double_ended_priority_queue
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/double_ended_priority_queue\"\
    \n#line 2 \"daily/data-structure/MinMaxHeap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MinMaxHeap.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Less = std::less<T>>\nclass MinMaxHeap {\n    using\
    \ S = std::size_t;\n    std::vector<T> a_;\n    [[no_unique_address]] Less less_;\n\
    \n    static S parent(S i) { return (i-1)/2; }\n    static bool min_level(S i)\
    \ { return (std::bit_width(i+1)%2) != 0; }\n    bool better(S i,S j,bool min)\
    \ const { return min ? less_(a_[i],a_[j]) : less_(a_[j],a_[i]); }\n    void exchange(S\
    \ i,S j) {\n        // vector<bool>'s proxy references are not necessarily lvalues.\n\
    \        using std::swap;\n        if constexpr (std::is_same_v<T,bool>) {\n \
    \           T v = a_[i]; a_[i] = a_[j]; a_[j] = v;\n        } else swap(a_[i],a_[j]);\n\
    \    }\n    void rise(S i,bool min) {\n        while (i >= 3) {\n            S\
    \ p = parent(parent(i));\n            if (!better(i,p,min)) break;\n         \
    \   exchange(i,p); i = p;\n        }\n    }\n    void sink(S i,bool min) {\n \
    \       const S n = a_.size();\n        while (i < n/2) {\n            S j = i*2+1;\n\
    \            auto visit = [&](S v){ if (v<n && better(v,j,min)) j=v; };\n    \
    \        for (S c=i*2+1; c<n && c<=i*2+2; ++c) {\n                visit(c);\n\
    \                if (c < n/2) { visit(c*2+1); visit(c*2+2); }\n            }\n\
    \            if (!better(j,i,min)) return;\n            bool grand = parent(j)\
    \ != i;\n            exchange(j,i);\n            if (!grand) return;\n       \
    \     S p = parent(j);\n            if (better(j,p,!min)) exchange(j,p);\n   \
    \         i = j;\n        }\n    }\n    S max_index() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        if (a_.size() == 1)\
    \ return 0;\n        return a_.size() < 3 || !less_(a_[1],a_[2]) ? 1 : 2;\n  \
    \  }\n    T pop(S i) {\n        T out = std::move(a_[i]);\n        if (i == a_.size()-1)\
    \ { a_.pop_back(); return out; }\n        a_[i] = std::move(a_.back()); a_.pop_back();\
    \ sink(i,min_level(i));\n        return out;\n    }\n\npublic:\n    explicit MinMaxHeap(Less\
    \ less = {}) : less_(std::move(less)) {}\n    explicit MinMaxHeap(std::vector<T>\
    \ values, Less less = {})\n        : a_(std::move(values)), less_(std::move(less))\
    \ {\n        for (S i=a_.size()/2; i-- > 0;) sink(i,min_level(i));\n    }\n  \
    \  S size() const { return a_.size(); }\n    bool empty() const { return a_.empty();\
    \ }\n    typename std::vector<T>::const_reference min() const {\n        if (a_.empty())\
    \ throw std::out_of_range(\"MinMaxHeap empty\");\n        return a_.front();\n\
    \    }\n    typename std::vector<T>::const_reference max() const { return a_[max_index()];\
    \ }\n    void push(T value) {\n        S i = a_.size();\n        a_.push_back(std::move(value));\n\
    \        if (!i) return;\n        bool min = min_level(i);\n        S p = parent(i);\n\
    \        if (better(i,p,!min)) { exchange(i,p); i=p; min=!min; }\n        rise(i,min);\n\
    \    }\n    T pop_min() {\n        if (a_.empty()) throw std::out_of_range(\"\
    MinMaxHeap empty\");\n        return pop(0);\n    }\n    T pop_max() { return\
    \ pop(max_index()); }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,q;\n    if(!(std::cin>>n>>q))return 0;\n    std::vector<int>\
    \ a(n);\n    for(auto& x:a)std::cin>>x;\n    eez::daily::MinMaxHeap<int> h(std::move(a));\n\
    \    while(q--){\n        int t;std::cin>>t;\n        if(t==0){int x;std::cin>>x;h.push(x);}\n\
    \        else if(t==1)std::cout<<h.pop_min()<<'\\n';\n        else std::cout<<h.pop_max()<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/double_ended_priority_queue\"\
    \n#include \"../../daily/data-structure/MinMaxHeap.hpp\"\n#include <iostream>\n\
    #include <utility>\n#include <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,q;\n    if(!(std::cin>>n>>q))return\
    \ 0;\n    std::vector<int> a(n);\n    for(auto& x:a)std::cin>>x;\n    eez::daily::MinMaxHeap<int>\
    \ h(std::move(a));\n    while(q--){\n        int t;std::cin>>t;\n        if(t==0){int\
    \ x;std::cin>>x;h.push(x);}\n        else if(t==1)std::cout<<h.pop_min()<<'\\\
    n';\n        else std::cout<<h.pop_max()<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/MinMaxHeap.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-double_ended_priority_queue.test.cpp
---
