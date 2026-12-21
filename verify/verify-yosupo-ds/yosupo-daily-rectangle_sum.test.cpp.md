---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletRangeSum.hpp
    title: "\u30AD\u30FC\u3068\u91CD\u307F\u3092\u5206\u96E2\u3057\u305F Wavelet Matrix\
      \ \u533A\u9593\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/rectangle_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/rectangle_sum\"\n#line 2 \"\
    daily/data-structure/WaveletRangeSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <functional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Key, class Weight, class Less = std::less<Key>>\nclass WaveletRangeSum\
    \ {\n    using S = std::size_t;\n    struct Layer { std::vector<S> zero; std::vector<Weight>\
    \ zero_weight; };\n    struct Item { S id; Weight weight; };\n    std::vector<Key>\
    \ keys_;\n    std::vector<Layer> levels_;\n    std::vector<Weight> prefix_, tail_;\n\
    \    [[no_unique_address]] Less less_;\n\n    S key_rank(const Key& key) const\
    \ {\n        return static_cast<S>(std::lower_bound(keys_.begin(), keys_.end(),\
    \ key, less_) - keys_.begin());\n    }\n    Weight less_than(S l, S r, S rank)\
    \ const {\n        if (!rank) return Weight{};\n        if (rank == keys_.size())\
    \ return prefix_[r] - prefix_[l];\n        Weight out{};\n        for (S b = levels_.size();\
    \ b-- > 0;) {\n            const auto& a = levels_[b];\n            if ((rank\
    \ >> b) & 1) {\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            } else { l = a.zero[l];\
    \ r = a.zero[r]; }\n        }\n        return out;\n    }\n    void check(S l,\
    \ S r) const {\n        if (l > r || r > size()) throw std::out_of_range(\"WaveletRangeSum\
    \ index range\");\n    }\n\npublic:\n    WaveletRangeSum(const std::vector<Key>&\
    \ keys, const std::vector<Weight>& weights, Less less = {})\n        : keys_(keys),\
    \ less_(std::move(less)) {\n        if (keys.size() != weights.size()) throw std::invalid_argument(\"\
    WaveletRangeSum lengths\");\n        if (weights.size() >= prefix_.max_size())\
    \ throw std::length_error(\"WaveletRangeSum length\");\n        std::sort(keys_.begin(),\
    \ keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\
    \ [&](const Key& a,const Key& b){\n            return !less_(a,b) && !less_(b,a);\n\
    \        }), keys_.end());\n        if (!keys_.empty()) levels_.resize(std::bit_width(keys_.size()-1));\n\
    \        std::vector<Item> a;\n        a.reserve(keys.size());\n        prefix_.resize(keys.size()+1);\n\
    \        for (S i = 0; i < keys.size(); ++i) {\n            a.push_back({key_rank(keys[i]),\
    \ weights[i]});\n            prefix_[i+1] = prefix_[i]; prefix_[i+1] += weights[i];\n\
    \        }\n        std::vector<Item> ordered;\n        ordered.reserve(a.size());\n\
    \        for (S b = levels_.size(); b-- > 0;) {\n            auto& level = levels_[b];\n\
    \            level.zero.resize(a.size()+1);\n            level.zero_weight.resize(a.size()+1);\n\
    \            auto is_zero = [b](const Item& i) { return ((i.id >> b) & 1) == 0;\
    \ };\n            for (S i = 0; i < a.size(); ++i) {\n                const bool\
    \ z = is_zero(a[i]);\n                level.zero[i+1] = level.zero[i] + z;\n \
    \               level.zero_weight[i+1] = level.zero_weight[i];\n             \
    \   if (z) level.zero_weight[i+1] += a[i].weight;\n            }\n           \
    \ for (auto& x : a) if (is_zero(x)) ordered.push_back(std::move(x));\n       \
    \     for (auto& x : a) if (!is_zero(x)) ordered.push_back(std::move(x));\n  \
    \          a.swap(ordered);\n            ordered.clear();\n        }\n       \
    \ tail_.resize(a.size()+1);\n        for (S i = 0; i < a.size(); ++i) { tail_[i+1]\
    \ = tail_[i]; tail_[i+1] += a[i].weight; }\n    }\n    S size() const { return\
    \ prefix_.size()-1; }\n    Weight less_sum(S l, S r, const Key& high) const {\n\
    \        check(l,r);\n        return less_than(l,r,key_rank(high));\n    }\n \
    \   Weight box_sum(S l, S r, const Key& low, const Key& high) const {\n      \
    \  check(l,r);\n        if (less_(high,low)) throw std::out_of_range(\"WaveletRangeSum\
    \ key range\");\n        return less_than(l,r,key_rank(high)) - less_than(l,r,key_rank(low));\n\
    \    }\n    Weight smallest_sum(S l, S r, S k) const {\n        check(l,r);\n\
    \        if (k > r-l) throw std::out_of_range(\"WaveletRangeSum rank\");\n   \
    \     Weight out{};\n        for (S b = levels_.size(); b-- > 0 && k;) {\n   \
    \         const auto& a = levels_[b];\n            const S cnt = a.zero[r] - a.zero[l];\n\
    \            if (k <= cnt) { l = a.zero[l]; r = a.zero[r]; }\n            else\
    \ {\n                k -= cnt;\n                out += a.zero_weight[r] - a.zero_weight[l];\n\
    \                const S zeros = a.zero.back();\n                l = zeros + (l\
    \ - a.zero[l]); r = zeros + (r - a.zero[r]);\n            }\n        }\n     \
    \   out += tail_[l+k] - tail_[l];\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp\"\
    \n#include <iostream>\n#include <tuple>\n#line 7 \"verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,q;\n    if(!(std::cin>>n>>q))return 0;\n    std::vector<std::tuple<int,int,long\
    \ long>> a(n);\n    for(auto& [x,y,w]:a)std::cin>>x>>y>>w;\n    std::sort(a.begin(),a.end());\n\
    \    std::vector<int> xs,ys;std::vector<long long> ws;\n    for(auto [x,y,w]:a){xs.push_back(x);ys.push_back(y);ws.push_back(w);}\n\
    \    const eez::daily::WaveletRangeSum table(ys,ws);\n    while(q--){\n      \
    \  int l,d,r,u;std::cin>>l>>d>>r>>u;\n        auto left=std::lower_bound(xs.begin(),xs.end(),l)-xs.begin();\n\
    \        auto right=std::lower_bound(xs.begin(),xs.end(),r)-xs.begin();\n    \
    \    std::cout<<table.box_sum(left,right,d,u)<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/rectangle_sum\"\n#include\
    \ \"../../daily/data-structure/WaveletRangeSum.hpp\"\n#include <algorithm>\n#include\
    \ <iostream>\n#include <tuple>\n#include <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,q;\n    if(!(std::cin>>n>>q))return\
    \ 0;\n    std::vector<std::tuple<int,int,long long>> a(n);\n    for(auto& [x,y,w]:a)std::cin>>x>>y>>w;\n\
    \    std::sort(a.begin(),a.end());\n    std::vector<int> xs,ys;std::vector<long\
    \ long> ws;\n    for(auto [x,y,w]:a){xs.push_back(x);ys.push_back(y);ws.push_back(w);}\n\
    \    const eez::daily::WaveletRangeSum table(ys,ws);\n    while(q--){\n      \
    \  int l,d,r,u;std::cin>>l>>d>>r>>u;\n        auto left=std::lower_bound(xs.begin(),xs.end(),l)-xs.begin();\n\
    \        auto right=std::lower_bound(xs.begin(),xs.end(),r)-xs.begin();\n    \
    \    std::cout<<table.box_sum(left,right,d,u)<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/WaveletRangeSum.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-rectangle_sum.test.cpp
---
