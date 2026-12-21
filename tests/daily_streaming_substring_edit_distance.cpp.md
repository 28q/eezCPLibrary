---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/StreamingSubstringEditDistance.hpp
    title: "\u30B9\u30C8\u30EA\u30FC\u30E0\u672B\u5C3E\u306B\u4E00\u81F4\u3059\u308B\
      \u90E8\u5206\u6587\u5B57\u5217\u306E\u7DE8\u96C6\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/StreamingSubstringEditDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StreamingSubstringEditDistance.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class StreamingEditMode { any_suffix, entire_prefix\
    \ };\n\nclass StreamingSubstringEditDistance {\n    using Word=std::uint64_t;\n\
    \    std::size_t size_,words_,distance_,fed_=0;\n    StreamingEditMode mode_;\n\
    \    Word last_=0;\n    std::array<std::size_t,256> mask_index_{};\n    std::vector<Word>\
    \ masks_,pv_,mv_;\n\npublic:\n    explicit StreamingSubstringEditDistance(std::string_view\
    \ pattern,\n        StreamingEditMode mode=StreamingEditMode::any_suffix)\n  \
    \      : size_(pattern.size()),words_(size_/64+(size_%64!=0)),distance_(size_),mode_(mode)\
    \ {\n        if (!words_) return;\n        last_=Word{1}<<((size_-1)%64);\n  \
    \      std::size_t rows=1;\n        for (unsigned char c:pattern) if (!mask_index_[c])\
    \ mask_index_[c]=rows++;\n        if (words_>masks_.max_size()/rows) throw std::length_error(\"\
    edit distance masks too large\");\n        masks_.resize(rows*words_);\n     \
    \   for (std::size_t i=0;i<size_;++i)\n            masks_[mask_index_[static_cast<unsigned\
    \ char>(pattern[i])]*words_+i/64]|=Word{1}<<(i%64);\n        pv_.assign(words_,~Word{0});\n\
    \        mv_.assign(words_,0);\n    }\n    std::size_t distance() const { return\
    \ distance_; }\n    void reset() {\n        fed_=0;\n        distance_=size_;\n\
    \        std::fill(pv_.begin(),pv_.end(),~Word{0});\n        std::fill(mv_.begin(),mv_.end(),0);\n\
    \    }\n\n    std::size_t push(unsigned char c) {\n        const bool global=mode_==StreamingEditMode::entire_prefix;\n\
    \        if (global) {\n            if (fed_==std::numeric_limits<std::size_t>::max())\n\
    \                throw std::length_error(\"streamed prefix too long\");\n    \
    \        ++fed_;\n        }\n        if (!words_) return distance_=fed_;\n   \
    \     const auto mask=mask_index_[c]*words_;\n        Word carry=0,pos_carry=Word(global),neg_carry=0;\n\
    \        for (std::size_t i=0;i<words_;++i) {\n            const Word p=pv_[i],m=mv_[i],e=masks_[mask+i];\n\
    \            const Word xv=e|m;\n            const Word a=e&p,b=a+p,s=b+carry;\n\
    \            carry=Word(b<a || s<b);\n            const Word xh=(s^p)|e;\n   \
    \         Word ph=m|~(xh|p),mh=p&xh;\n            if (i+1==words_) {\n       \
    \         if (ph&last_) ++distance_;\n                if (mh&last_) --distance_;\n\
    \            }\n            const Word next_pos=ph>>63,next_neg=mh>>63;\n    \
    \        ph=(ph<<1)|pos_carry;\n            mh=(mh<<1)|neg_carry;\n          \
    \  pos_carry=next_pos; neg_carry=next_neg;\n            pv_[i]=mh|~(xv|ph);\n\
    \            mv_[i]=ph&xv;\n        }\n        return distance_;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"tests/daily_streaming_substring_edit_distance.cpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n#include <string>\n\
    #line 7 \"tests/daily_streaming_substring_edit_distance.cpp\"\n\nusing namespace\
    \ eez::daily;\nvoid check(std::string_view p,std::string_view t,StreamingEditMode\
    \ mode) {\n    const bool global=mode==StreamingEditMode::entire_prefix;\n   \
    \ StreamingSubstringEditDistance bit(p,mode);\n    std::vector<std::size_t> a(p.size()+1),b(p.size()+1);\n\
    \    for (int iter=0;iter<2;++iter) {\n        bit.reset();\n        assert(bit.distance()==p.size());\n\
    \        std::iota(a.begin(),a.end(),std::size_t{0});\n        for (std::size_t\
    \ j=0;j<t.size();++j) {\n            b[0]=global?j+1:0;\n            for (std::size_t\
    \ i=0;i<p.size();++i)\n                b[i+1]=std::min({a[i+1]+1,b[i]+1,a[i]+(p[i]!=t[j])});\n\
    \            const auto r=bit.push(static_cast<unsigned char>(t[j]));\n      \
    \      assert(r==b.back() && bit.distance()==r);\n            a.swap(b);\n   \
    \     }\n    }\n}\nint main() {\n    const int boundaries[]={0,1,2,31,32,63,64,65,66,95,127,128,129,255,256,257,385};\n\
    \    std::mt19937 rng(5244);\n    for (int i=0;i<2900;++i) {\n        const auto\
    \ n=i%2?rng()%170:boundaries[rng()%17];\n        const auto m=rng()%306;\n   \
    \     std::string p(n,'a'),t(m,'a');\n        const unsigned alphabet=i%3==0?1:(i%3==1?3:256);\n\
    \        for (auto& z:p) z=static_cast<char>(rng()%alphabet);\n        for (auto&\
    \ z:t) z=static_cast<char>(rng()%alphabet);\n        if (i%5==0 && m>=n) {\n \
    \           auto offset=rng()%(m-n+1);\n            t.replace(offset,n,p);\n \
    \       }\n        check(p,t,StreamingEditMode::entire_prefix);\n        check(p,t,StreamingEditMode::any_suffix);\n\
    \    }\n    check(\"kitten\",\"sitting\",StreamingEditMode::entire_prefix);\n\
    \    check(\"abc\",\"zzabxczz\",StreamingEditMode::any_suffix);\n    StreamingSubstringEditDistance\
    \ long_run(std::string(4097,'x'));\n    for (int i=0;i<170000;++i) assert(long_run.push('z')==4097);\n\
    \    for (int i=1;i<=4097;++i) assert(long_run.push('x')==std::size_t(4097-i));\n\
    \    assert(long_run.push('x')==0);\n    long_run.reset();\n    assert(long_run.distance()==4097);\n\
    }\n"
  code: "#include \"../daily/string/StreamingSubstringEditDistance.hpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <string>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\nvoid check(std::string_view p,std::string_view\
    \ t,StreamingEditMode mode) {\n    const bool global=mode==StreamingEditMode::entire_prefix;\n\
    \    StreamingSubstringEditDistance bit(p,mode);\n    std::vector<std::size_t>\
    \ a(p.size()+1),b(p.size()+1);\n    for (int iter=0;iter<2;++iter) {\n       \
    \ bit.reset();\n        assert(bit.distance()==p.size());\n        std::iota(a.begin(),a.end(),std::size_t{0});\n\
    \        for (std::size_t j=0;j<t.size();++j) {\n            b[0]=global?j+1:0;\n\
    \            for (std::size_t i=0;i<p.size();++i)\n                b[i+1]=std::min({a[i+1]+1,b[i]+1,a[i]+(p[i]!=t[j])});\n\
    \            const auto r=bit.push(static_cast<unsigned char>(t[j]));\n      \
    \      assert(r==b.back() && bit.distance()==r);\n            a.swap(b);\n   \
    \     }\n    }\n}\nint main() {\n    const int boundaries[]={0,1,2,31,32,63,64,65,66,95,127,128,129,255,256,257,385};\n\
    \    std::mt19937 rng(5244);\n    for (int i=0;i<2900;++i) {\n        const auto\
    \ n=i%2?rng()%170:boundaries[rng()%17];\n        const auto m=rng()%306;\n   \
    \     std::string p(n,'a'),t(m,'a');\n        const unsigned alphabet=i%3==0?1:(i%3==1?3:256);\n\
    \        for (auto& z:p) z=static_cast<char>(rng()%alphabet);\n        for (auto&\
    \ z:t) z=static_cast<char>(rng()%alphabet);\n        if (i%5==0 && m>=n) {\n \
    \           auto offset=rng()%(m-n+1);\n            t.replace(offset,n,p);\n \
    \       }\n        check(p,t,StreamingEditMode::entire_prefix);\n        check(p,t,StreamingEditMode::any_suffix);\n\
    \    }\n    check(\"kitten\",\"sitting\",StreamingEditMode::entire_prefix);\n\
    \    check(\"abc\",\"zzabxczz\",StreamingEditMode::any_suffix);\n    StreamingSubstringEditDistance\
    \ long_run(std::string(4097,'x'));\n    for (int i=0;i<170000;++i) assert(long_run.push('z')==4097);\n\
    \    for (int i=1;i<=4097;++i) assert(long_run.push('x')==std::size_t(4097-i));\n\
    \    assert(long_run.push('x')==0);\n    long_run.reset();\n    assert(long_run.distance()==4097);\n\
    }\n"
  dependsOn:
  - daily/string/StreamingSubstringEditDistance.hpp
  isVerificationFile: false
  path: tests/daily_streaming_substring_edit_distance.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_streaming_substring_edit_distance.cpp
layout: document
redirect_from:
- /library/tests/daily_streaming_substring_edit_distance.cpp
- /library/tests/daily_streaming_substring_edit_distance.cpp.html
title: tests/daily_streaming_substring_edit_distance.cpp
---
