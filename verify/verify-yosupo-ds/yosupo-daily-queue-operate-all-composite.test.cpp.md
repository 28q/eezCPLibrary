---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SlidingFoldQueue.hpp
    title: "\u30B9\u30E9\u30A4\u30C9\u533A\u9593\u306E\u9806\u5E8F\u4ED8\u304D\u96C6\
      \u7D04\uFF08SWAG\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/queue_operate_all_composite
    links:
    - https://judge.yosupo.jp/problem/queue_operate_all_composite
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/queue_operate_all_composite\"\
    \n#line 2 \"daily/data-structure/SlidingFoldQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SlidingFoldQueue.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Queue aggregation in front-to-back order, including\
    \ noncommutative operations.\ntemplate<class T, class Op>\nclass SlidingFoldQueue\
    \ {\n    T identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<std::pair<T,\
    \ T>> in_, out_;\n\n    void transfer() {\n        if (!out_.empty()) return;\n\
    \        while (!in_.empty()) {\n            T value = std::move(in_.back().first);\n\
    \            T suffix = out_.empty() ? value : op_(value, out_.back().second);\n\
    \            out_.emplace_back(std::move(value), std::move(suffix));\n       \
    \     in_.pop_back();\n        }\n    }\n\npublic:\n    SlidingFoldQueue(T identity,\
    \ Op op) : identity_(std::move(identity)), op_(std::move(op)) {}\n    bool empty()\
    \ const noexcept { return in_.empty() && out_.empty(); }\n    std::size_t size()\
    \ const noexcept { return in_.size() + out_.size(); }\n    void push(T value)\
    \ {\n        T prefix = in_.empty() ? value : op_(in_.back().second, value);\n\
    \        in_.emplace_back(std::move(value), std::move(prefix));\n    }\n    const\
    \ T& front() {\n        transfer();\n        if (out_.empty()) throw std::out_of_range(\"\
    empty fold queue\");\n        return out_.back().first;\n    }\n    void pop()\
    \ {\n        transfer();\n        if (out_.empty()) throw std::out_of_range(\"\
    empty fold queue\");\n        out_.pop_back();\n    }\n    T fold() const {\n\
    \        if (out_.empty()) return in_.empty() ? identity_ : in_.back().second;\n\
    \        if (in_.empty()) return out_.back().second;\n        return op_(out_.back().second,\
    \ in_.back().second);\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp\"\
    \n#include <iostream>\nconstexpr long long mod=998244353;\nstruct F{long long\
    \ a,b;};\nint main(){\n    std::cin.tie(nullptr)->sync_with_stdio(false);\n  \
    \  auto then=[](F l,F r){return F{r.a*l.a%mod,(r.a*l.b+r.b)%mod};};\n    int q;std::cin>>q;\n\
    \    eez::daily::SlidingFoldQueue queue(F{1,0},then);\n    for(;q--;){\n     \
    \   int t;std::cin>>t;\n        if(t==0){F f;std::cin>>f.a>>f.b;queue.push(f);}\n\
    \        else if(t==1)queue.pop();\n        else{long long x;std::cin>>x;auto\
    \ f=queue.fold();std::cout<<(f.a*x+f.b)%mod<<'\\n';}\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/queue_operate_all_composite\"\
    \n#include \"../../daily/data-structure/SlidingFoldQueue.hpp\"\n#include <iostream>\n\
    constexpr long long mod=998244353;\nstruct F{long long a,b;};\nint main(){\n \
    \   std::cin.tie(nullptr)->sync_with_stdio(false);\n    auto then=[](F l,F r){return\
    \ F{r.a*l.a%mod,(r.a*l.b+r.b)%mod};};\n    int q;std::cin>>q;\n    eez::daily::SlidingFoldQueue\
    \ queue(F{1,0},then);\n    for(;q--;){\n        int t;std::cin>>t;\n        if(t==0){F\
    \ f;std::cin>>f.a>>f.b;queue.push(f);}\n        else if(t==1)queue.pop();\n  \
    \      else{long long x;std::cin>>x;auto f=queue.fold();std::cout<<(f.a*x+f.b)%mod<<'\\\
    n';}\n    }\n}\n"
  dependsOn:
  - daily/data-structure/SlidingFoldQueue.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
---
