---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/RepeatedSubsequenceCounter.hpp
    title: "\u53CD\u5FA9\u6587\u5B57\u5217\u306B\u542B\u3081\u3089\u308C\u308B\u53CD\
      \u5FA9\u90E8\u5206\u5217\u306E\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/RepeatedSubsequenceCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubsequenceCounter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RepeatedSubsequenceCounter {\npublic:\n    using\
    \ U=std::uint64_t;\n    struct Count { U value; bool overflow; };\nprivate:\n\
    \    std::vector<U> prefix_{0};\n    std::size_t entry_=0;\n    static constexpr\
    \ U max_=std::numeric_limits<U>::max();\n\n    U cycle_length() const { return\
    \ prefix_.size()-1-entry_; }\n    U cycle_gain() const { return prefix_.back()-prefix_[entry_];\
    \ }\n\npublic:\n    RepeatedSubsequenceCounter(std::string_view base,std::string_view\
    \ pattern) {\n        static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \        if (pattern.empty()) throw std::invalid_argument(\"empty repeated subsequence\
    \ pattern\");\n        constexpr auto unvisited=std::numeric_limits<std::size_t>::max();\n\
    \        std::vector<std::size_t> seen(pattern.size(),unvisited);\n        std::size_t\
    \ phase=0;\n        while (seen[phase]==unvisited) {\n            seen[phase]=prefix_.size()-1;\n\
    \            U made=0;\n            for (char c:base) if (c==pattern[phase]) {\n\
    \                if (++phase==pattern.size()) { phase=0; ++made; }\n         \
    \   }\n            // At most |pattern| blocks have been scanned, and each full\n\
    \            // copy consumes |pattern| bytes, so this sum is at most |base|.\n\
    \            prefix_.push_back(prefix_.back()+made);\n        }\n        entry_=seen[phase];\n\
    \    }\n\n    Count count(U base_copies) const {\n        if (base_copies<prefix_.size())\
    \ return {prefix_[std::size_t(base_copies)],false};\n        const U length=cycle_length(),gain=cycle_gain(),m=base_copies-U(entry_);\n\
    \        const auto rounds=m/length;\n        const auto initial=prefix_[entry_+std::size_t(m%length)];\n\
    \        if (gain && rounds>(max_-initial)/gain) return {max_,true};\n       \
    \ return {initial+rounds*gain,false};\n    }\n    std::optional<U> minimum_base_copies(U\
    \ target_copies) const {\n        const auto gain=cycle_gain();\n        const\
    \ U initial=prefix_[entry_];\n        if (target_copies<=initial)\n          \
    \  return U(std::lower_bound(prefix_.begin(),prefix_.begin()+entry_+1,target_copies)-prefix_.begin());\n\
    \        if (!gain) return std::nullopt;\n        const auto extra=target_copies-initial,rounds=(extra-1)/gain;\n\
    \        const auto inside=initial+(extra-rounds*gain);\n        const U last=std::lower_bound(prefix_.begin()+entry_+1,prefix_.end(),inside)-prefix_.begin();\n\
    \        const auto length=cycle_length();\n        if (rounds>(max_-last)/length)\
    \ return std::nullopt;\n        return rounds*length+last;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_repeated_subsequence_counter.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\nusing R=eez::daily::RepeatedSubsequenceCounter;\n\
    using U=R::U;\n\nU expanded(std::string_view a,std::string_view b,unsigned blocks)\
    \ {\n    std::string full;\n    for (unsigned i=0;i<blocks;++i) full+=a;\n   \
    \ // Match each next copy by a direct subsequence position search in the materialized\
    \ input.\n    U copies=0;\n    std::size_t i=0;\n    for (;;) {\n        for (auto\
    \ c:b) {\n            auto p=full.find(c,i);\n            if (p==std::string::npos)\
    \ return copies;\n            i=p+1;\n        }\n        ++copies;\n    }\n}\n\
    int main() {\n    assert(R(\"acb\",\"ab\").count(4).value/2==2);\n    assert(R(\"\
    acb\",\"acb\").count(1).value==1);\n    std::mt19937 rng(90347);\n    const unsigned\
    \ char chars[]={0,'a','b',150,255};\n    for (int t=0;t<4900;++t) {\n        std::string\
    \ a(rng()%14,'a'),b(1+rng()%10,'a');\n        for (auto& c:a) c=static_cast<char>(chars[rng()%5]);\n\
    \        for (auto& c:b) c=static_cast<char>(chars[rng()%5]);\n        const R\
    \ r(a,b);\n        std::vector<U> expected;\n        for (unsigned k=0;k<=120;++k)\
    \ {\n            expected.push_back(expanded(a,b,k));\n            const auto\
    \ p=r.count(k);\n            assert(!p.overflow && p.value==expected.back());\n\
    \        }\n        for (unsigned k=0;k<=12;++k) {\n            const auto it=std::lower_bound(expected.begin(),expected.end(),k);\n\
    \            const auto p=r.minimum_base_copies(k);\n            if (it==expected.end())\
    \ assert(!p);\n            else assert(p==U(it-expected.begin()));\n        }\n\
    \    }\n    constexpr auto m=std::numeric_limits<U>::max();\n    const R twice(\"\
    xx\",\"x\"),half(\"x\",\"xx\"),absent(\"x\",\"xy\");\n    assert(twice.count(m/2).value==m-1\
    \ && !twice.count(m/2).overflow);\n    assert(twice.count(m/2+1).value==m && twice.count(m/2+1).overflow);\n\
    \    assert(twice.minimum_base_copies(m)==m/2+1);\n    assert(half.count(m).value==m/2\
    \ && !half.minimum_base_copies(m/2+1));\n    assert(absent.count(m).value==0 &&\
    \ !absent.minimum_base_copies(1));\n    assert(R(\"x\",\"x\").count(m).value==m\
    \ && !R(\"x\",\"x\").count(m).overflow);\n    const R long_cycle(\"x\",std::string(240001,'x'));\n\
    \    assert(long_cycle.count(m).value==m/240001);\n    assert(long_cycle.minimum_base_copies(m/240001)==(m/240001)*240001);\n\
    \    assert(!long_cycle.minimum_base_copies(m/240001+1));\n    try { R bad(\"\
    x\",\"\"); assert(false); } catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/string/RepeatedSubsequenceCounter.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\nusing R=eez::daily::RepeatedSubsequenceCounter;\n\
    using U=R::U;\n\nU expanded(std::string_view a,std::string_view b,unsigned blocks)\
    \ {\n    std::string full;\n    for (unsigned i=0;i<blocks;++i) full+=a;\n   \
    \ // Match each next copy by a direct subsequence position search in the materialized\
    \ input.\n    U copies=0;\n    std::size_t i=0;\n    for (;;) {\n        for (auto\
    \ c:b) {\n            auto p=full.find(c,i);\n            if (p==std::string::npos)\
    \ return copies;\n            i=p+1;\n        }\n        ++copies;\n    }\n}\n\
    int main() {\n    assert(R(\"acb\",\"ab\").count(4).value/2==2);\n    assert(R(\"\
    acb\",\"acb\").count(1).value==1);\n    std::mt19937 rng(90347);\n    const unsigned\
    \ char chars[]={0,'a','b',150,255};\n    for (int t=0;t<4900;++t) {\n        std::string\
    \ a(rng()%14,'a'),b(1+rng()%10,'a');\n        for (auto& c:a) c=static_cast<char>(chars[rng()%5]);\n\
    \        for (auto& c:b) c=static_cast<char>(chars[rng()%5]);\n        const R\
    \ r(a,b);\n        std::vector<U> expected;\n        for (unsigned k=0;k<=120;++k)\
    \ {\n            expected.push_back(expanded(a,b,k));\n            const auto\
    \ p=r.count(k);\n            assert(!p.overflow && p.value==expected.back());\n\
    \        }\n        for (unsigned k=0;k<=12;++k) {\n            const auto it=std::lower_bound(expected.begin(),expected.end(),k);\n\
    \            const auto p=r.minimum_base_copies(k);\n            if (it==expected.end())\
    \ assert(!p);\n            else assert(p==U(it-expected.begin()));\n        }\n\
    \    }\n    constexpr auto m=std::numeric_limits<U>::max();\n    const R twice(\"\
    xx\",\"x\"),half(\"x\",\"xx\"),absent(\"x\",\"xy\");\n    assert(twice.count(m/2).value==m-1\
    \ && !twice.count(m/2).overflow);\n    assert(twice.count(m/2+1).value==m && twice.count(m/2+1).overflow);\n\
    \    assert(twice.minimum_base_copies(m)==m/2+1);\n    assert(half.count(m).value==m/2\
    \ && !half.minimum_base_copies(m/2+1));\n    assert(absent.count(m).value==0 &&\
    \ !absent.minimum_base_copies(1));\n    assert(R(\"x\",\"x\").count(m).value==m\
    \ && !R(\"x\",\"x\").count(m).overflow);\n    const R long_cycle(\"x\",std::string(240001,'x'));\n\
    \    assert(long_cycle.count(m).value==m/240001);\n    assert(long_cycle.minimum_base_copies(m/240001)==(m/240001)*240001);\n\
    \    assert(!long_cycle.minimum_base_copies(m/240001+1));\n    try { R bad(\"\
    x\",\"\"); assert(false); } catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/string/RepeatedSubsequenceCounter.hpp
  isVerificationFile: false
  path: tests/daily_repeated_subsequence_counter.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_repeated_subsequence_counter.cpp
layout: document
redirect_from:
- /library/tests/daily_repeated_subsequence_counter.cpp
- /library/tests/daily_repeated_subsequence_counter.cpp.html
title: tests/daily_repeated_subsequence_counter.cpp
---
