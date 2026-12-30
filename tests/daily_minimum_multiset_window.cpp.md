---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/MinimumMultisetWindow.hpp
    title: "\u91CD\u8907\u500B\u6570\u3092\u6307\u5B9A\u3057\u305F\u591A\u91CD\u96C6\
      \u5408\u3092\u542B\u3080\u6700\u77ED\u9023\u7D9A\u533A\u9593\uFF08\u7A93\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/MinimumMultisetWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumMultisetWindow.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <ranges>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Token,class Less=std::less<Token>>\nclass MinimumMultisetWindow {\npublic:\n\
    \    using Window=std::pair<std::size_t,std::size_t>;\nprivate:\n    using Z=std::size_t;\n\
    \    struct Bucket {\n        Z need=0,filled=0,head=0;\n        std::vector<Z>\
    \ recent;\n    };\n    std::map<Token,Bucket,Less> buckets_;\n    std::set<Z>\
    \ frontiers_;\n    Z processed_=0;\n    std::optional<Window> best_;\n\npublic:\n\
    \    template<class Seq>\n    explicit MinimumMultisetWindow(const Seq& requirements,Less\
    \ less={}) : buckets_(std::move(less)) {\n        for (const auto& value:requirements)\
    \ {\n            auto& need=buckets_[value].need;\n            if (need==std::numeric_limits<Z>::max())\
    \ throw std::length_error(\"window quota too large\");\n            ++need;\n\
    \        }\n        for (auto& [key,b]:buckets_) b.recent.resize(b.need);\n  \
    \      if (buckets_.empty()) best_=Window{0,0};\n    }\n    void reset() {\n \
    \       processed_=0;\n        frontiers_.clear();\n        for (auto& [key,b]:buckets_)\
    \ b.head=b.filled=0;\n        best_.reset();\n        if (buckets_.empty()) best_=Window{0,0};\n\
    \    }\n    Z processed() const { return processed_; }\n    std::optional<Window>\
    \ best() const { return best_; }\n\n    std::optional<Window> push(const Token&\
    \ value) {\n        if (processed_==std::numeric_limits<Z>::max())\n         \
    \   throw std::length_error(\"window input stream too long\");\n        const\
    \ auto i=processed_++;\n        if (buckets_.empty()) return Window{processed_,processed_};\n\
    \        auto it=buckets_.find(value);\n        if (it!=buckets_.end()) {\n  \
    \          auto& b=it->second;\n            if (b.filled<b.need) {\n         \
    \       b.recent[b.filled++]=i;\n                if (b.filled==b.need) frontiers_.insert(b.recent.front());\n\
    \            } else {\n                frontiers_.erase(b.recent[b.head]);\n \
    \               b.recent[b.head++]=i;\n                if (b.head==b.need) b.head=0;\n\
    \                frontiers_.insert(b.recent[b.head]);\n            }\n       \
    \ }\n        if (frontiers_.size()!=buckets_.size()) return std::nullopt;\n  \
    \      const Window out{*frontiers_.begin(),processed_};\n        if (!best_ ||\
    \ out.second-out.first<best_->second-best_->first) best_=out;\n        return\
    \ out;\n    }\n};\n\ntemplate<class Seq,class Less=std::less<std::ranges::range_value_t<const\
    \ Seq>>>\nMinimumMultisetWindow(const Seq&,Less={}) -> MinimumMultisetWindow<std::ranges::range_value_t<const\
    \ Seq>,Less>;\n\n} // namespace eez::daily\n#line 2 \"tests/daily_minimum_multiset_window.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n#include <string_view>\n\
    #line 7 \"tests/daily_minimum_multiset_window.cpp\"\nusing namespace eez::daily;\n\
    using Z=std::size_t;\nusing Win=std::pair<Z,Z>;\n\ntemplate<class Seq,class Less>\n\
    void check(const Seq& need,const Seq& text,Less less) {\n    MinimumMultisetWindow\
    \ picker(need,less);\n    using Token=std::ranges::range_value_t<Seq>;\n    std::map<Token,Z,Less>\
    \ target(less);\n    for (auto x:need) ++target[x];\n    for (int reset=0;reset<2;++reset)\
    \ {\n        picker.reset();\n        std::optional<Win> best;\n        if (need.empty())\
    \ best=Win{0,0};\n        assert(picker.best()==best);\n        for (Z r=1;r<=text.size();++r)\
    \ {\n            std::optional<Win> end;\n            for (Z l=0;l<=r;++l) {\n\
    \                std::map<Token,Z,Less> counts(less);\n                for (Z\
    \ i=l;i<r;++i) ++counts[text[i]];\n                bool ok=true;\n           \
    \     for (auto [x,c]:target) if (counts[x]<c) ok=false;\n                if (ok)\
    \ end=Win{l,r};\n            }\n            if (end && (!best || r-end->first<best->second-best->first))\
    \ best=end;\n            assert(picker.push(text[r-1])==end);\n            assert(picker.best()==best\
    \ && picker.processed()==r);\n        }\n    }\n}\nint main() {\n    auto sample=[](std::string_view\
    \ text,std::string_view target) {\n        MinimumMultisetWindow w(target);\n\
    \        for (char c:text) w.push(c);\n        auto r=w.best();\n        return\
    \ r?text.substr(r->first,r->second-r->first):std::string_view{};\n    };\n   \
    \ assert(sample(\"ADOBECODEBANC\",\"ABC\")==\"BANC\");\n    assert(sample(\"a\"\
    ,\"a\")==\"a\");\n    assert(sample(\"a\",\"aa\").empty());\n    std::mt19937\
    \ rng(7109);\n    const unsigned char alphabet[]={0,8,66,129,255};\n    for (int\
    \ t=0;t<2900;++t) {\n        std::string s(rng()%42,'\\0'),need(rng()%12,'\\0');\n\
    \        for (auto& c:s) c=static_cast<char>(alphabet[rng()%5]);\n        for\
    \ (auto& c:need) c=static_cast<char>(alphabet[rng()%5]);\n        check(need,s,std::less<char>{});\n\
    \    }\n    const auto abs_less=[](int a,int b){return std::abs(a)<std::abs(b);};\n\
    \    check(std::vector<int>{1,-1,2},std::vector<int>{-1,3,1,-2,2,1,-1},abs_less);\n\
    \    check(std::vector<int>{std::numeric_limits<int>::min(),std::numeric_limits<int>::max()},\n\
    \        std::vector<int>{std::numeric_limits<int>::min(),-1,0,std::numeric_limits<int>::max()},std::greater<int>{});\n\
    \n    MinimumMultisetWindow deep(std::string(100000,'a')+\"b\");\n    for (int\
    \ i=0;i<150000;++i) assert(!deep.push('x'));\n    for (int i=0;i<130000;++i) assert(!deep.push('a'));\n\
    \    for (int i=0;i<130000;++i) assert(!deep.push('x'));\n    assert(deep.push('b')==Win(180000,410001));\n\
    \    assert(deep.best()==Win(180000,410001));\n}\n"
  code: "#include \"../daily/string/MinimumMultisetWindow.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    using namespace eez::daily;\nusing Z=std::size_t;\nusing Win=std::pair<Z,Z>;\n\
    \ntemplate<class Seq,class Less>\nvoid check(const Seq& need,const Seq& text,Less\
    \ less) {\n    MinimumMultisetWindow picker(need,less);\n    using Token=std::ranges::range_value_t<Seq>;\n\
    \    std::map<Token,Z,Less> target(less);\n    for (auto x:need) ++target[x];\n\
    \    for (int reset=0;reset<2;++reset) {\n        picker.reset();\n        std::optional<Win>\
    \ best;\n        if (need.empty()) best=Win{0,0};\n        assert(picker.best()==best);\n\
    \        for (Z r=1;r<=text.size();++r) {\n            std::optional<Win> end;\n\
    \            for (Z l=0;l<=r;++l) {\n                std::map<Token,Z,Less> counts(less);\n\
    \                for (Z i=l;i<r;++i) ++counts[text[i]];\n                bool\
    \ ok=true;\n                for (auto [x,c]:target) if (counts[x]<c) ok=false;\n\
    \                if (ok) end=Win{l,r};\n            }\n            if (end &&\
    \ (!best || r-end->first<best->second-best->first)) best=end;\n            assert(picker.push(text[r-1])==end);\n\
    \            assert(picker.best()==best && picker.processed()==r);\n        }\n\
    \    }\n}\nint main() {\n    auto sample=[](std::string_view text,std::string_view\
    \ target) {\n        MinimumMultisetWindow w(target);\n        for (char c:text)\
    \ w.push(c);\n        auto r=w.best();\n        return r?text.substr(r->first,r->second-r->first):std::string_view{};\n\
    \    };\n    assert(sample(\"ADOBECODEBANC\",\"ABC\")==\"BANC\");\n    assert(sample(\"\
    a\",\"a\")==\"a\");\n    assert(sample(\"a\",\"aa\").empty());\n    std::mt19937\
    \ rng(7109);\n    const unsigned char alphabet[]={0,8,66,129,255};\n    for (int\
    \ t=0;t<2900;++t) {\n        std::string s(rng()%42,'\\0'),need(rng()%12,'\\0');\n\
    \        for (auto& c:s) c=static_cast<char>(alphabet[rng()%5]);\n        for\
    \ (auto& c:need) c=static_cast<char>(alphabet[rng()%5]);\n        check(need,s,std::less<char>{});\n\
    \    }\n    const auto abs_less=[](int a,int b){return std::abs(a)<std::abs(b);};\n\
    \    check(std::vector<int>{1,-1,2},std::vector<int>{-1,3,1,-2,2,1,-1},abs_less);\n\
    \    check(std::vector<int>{std::numeric_limits<int>::min(),std::numeric_limits<int>::max()},\n\
    \        std::vector<int>{std::numeric_limits<int>::min(),-1,0,std::numeric_limits<int>::max()},std::greater<int>{});\n\
    \n    MinimumMultisetWindow deep(std::string(100000,'a')+\"b\");\n    for (int\
    \ i=0;i<150000;++i) assert(!deep.push('x'));\n    for (int i=0;i<130000;++i) assert(!deep.push('a'));\n\
    \    for (int i=0;i<130000;++i) assert(!deep.push('x'));\n    assert(deep.push('b')==Win(180000,410001));\n\
    \    assert(deep.best()==Win(180000,410001));\n}\n"
  dependsOn:
  - daily/string/MinimumMultisetWindow.hpp
  isVerificationFile: false
  path: tests/daily_minimum_multiset_window.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_multiset_window.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_multiset_window.cpp
- /library/tests/daily_minimum_multiset_window.cpp.html
title: tests/daily_minimum_multiset_window.cpp
---
