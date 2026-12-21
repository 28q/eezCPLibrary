---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DynamicSubsequenceCount.hpp
    title: "\u6587\u5B57\u7F6E\u63DB\u3092\u4F34\u3046\u90E8\u5206\u5217\u57CB\u3081\
      \u8FBC\u307F\u306E\u533A\u9593\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DynamicSubsequenceCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DynamicSubsequenceCount.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass DynamicSubsequenceCount {\n\
    public:\n    static constexpr std::size_t max_pattern_size = 64;\n\n    DynamicSubsequenceCount(std::string_view\
    \ text,std::string_view pattern,std::uint32_t mod)\n        : n_(text.size()),\
    \ mod_(mod) {\n        if (!mod_) throw std::invalid_argument(\"dynamic subsequence\
    \ count modulus is zero\");\n        if (pattern.size()>max_pattern_size) throw\
    \ std::length_error(\"dynamic subsequence pattern too long\");\n        pattern_=pattern;\n\
    \        if (!n_ || pattern_.empty() || mod_==1) return;\n        for (Id i=0;i<pattern_.size();++i)\
    \ {\n            offset_[i]=cells_;\n            cells_+=pattern_.size()-i;\n\
    \        }\n        while (base_<n_) {\n            if (base_>std::numeric_limits<Id>::max()/2)\n\
    \                throw std::length_error(\"dynamic subsequence count text too\
    \ long\");\n            base_*=2;\n        }\n        if (cells_>tree_.max_size()/2/base_)\n\
    \            throw std::length_error(\"dynamic subsequence count matrix storage\
    \ too large\");\n        tree_.resize(2*base_*cells_);\n        for (Id i=0;i<n_;++i)\
    \ set_leaf(i,text[i]);\n        for (Id v=base_; v-- > 1;) rebuild(v);\n    }\n\
    \n    std::size_t size() const { return n_; }\n    std::size_t pattern_size()\
    \ const { return pattern_.size(); }\n\n    void set(std::size_t pos,char symbol)\
    \ {\n        if (pos>=n_) throw std::out_of_range(\"dynamic subsequence text update\"\
    );\n        if (tree_.empty()) return;\n        set_leaf(pos,symbol);\n      \
    \  for (Id v=(base_+pos)/2;v;v/=2) rebuild(v);\n    }\n\n    std::uint32_t count(std::size_t\
    \ l,std::size_t r) const { return count(l,r,0,pattern_size()); }\n    std::uint32_t\
    \ count(std::size_t l,std::size_t r,std::size_t pl,std::size_t pr) const {\n \
    \       if (l>r || r>n_ || pl>pr || pr>pattern_size())\n            throw std::out_of_range(\"\
    dynamic subsequence count range\");\n        if (pl==pr) return 1U%mod_;\n   \
    \     if (l==r || tree_.empty() || r-l<pr-pl) return 0;\n        if (!l && r==n_)\
    \ return value(1,pl,pr);\n        // Apply only one row to each segment, in left-to-right\
    \ order.\n        std::array<V,max_pattern_size+1> dp{};\n        dp[0]=1;\n \
    \       const auto apply=[&](Id v) {\n            for (Id j=pr;j>pl;--j) {\n \
    \               V sum=dp[j-pl];\n                for (Id i=pl;i<j;++i) sum=add_product(sum,dp[i-pl],value(v,i,j));\n\
    \                dp[j-pl]=sum;\n            }\n        };\n        std::array<Id,std::numeric_limits<Id>::digits>\
    \ right;\n        Id used=0;\n        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n\
    \            if (l&1) apply(l++);\n            if (r&1) right[used++]=--r;\n \
    \       }\n        while (used) apply(right[--used]);\n        return dp[pr-pl];\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using V=std::uint32_t;\n  \
    \  Id n_,base_=1,cells_=0;\n    V mod_;\n    std::string pattern_;\n    std::array<Id,max_pattern_size>\
    \ offset_{};\n    std::vector<V> tree_;\n\n    Id index(Id v,Id i,Id j) const\
    \ { return v*cells_+offset_[i]+(j-i-1); }\n    V value(Id v,Id i,Id j) const {\
    \ return tree_[index(v,i,j)]; }\n    V add_product(V x,V a,V b) const { return\
    \ (std::uint64_t(a)*b+x)%mod_; }\n\n    void set_leaf(Id pos,char symbol) {\n\
    \        const Id v=base_+pos;\n        std::fill_n(tree_.data()+v*cells_,cells_,V(0));\n\
    \        for (Id i=0;i<pattern_.size();++i)\n            if (pattern_[i]==symbol)\
    \ tree_[index(v,i,i+1)]=1;\n    }\n    void rebuild(Id v) {\n        for (Id i=0;i<pattern_.size();++i)\n\
    \            for (Id j=i+1;j<=pattern_.size();++j) {\n                V sum=(std::uint64_t(value(2*v,i,j))+value(2*v+1,i,j))%mod_;\n\
    \                for (Id k=i+1;k<j;++k) sum=add_product(sum,value(2*v,i,k),value(2*v+1,k,j));\n\
    \                tree_[index(v,i,j)]=sum;\n            }\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_dynamic_subsequence_count.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing V=std::uint32_t;\n\
    using U=std::uint64_t;\n\nstatic V oracle(std::string_view text,std::string_view\
    \ pattern,V mod) {\n    std::vector<V> dp(pattern.size()+1);\n    dp[0]=1U%mod;\n\
    \    for (const auto c:text)\n        for (auto j=pattern.size();j;--j)\n    \
    \        if (pattern[j-1]==c) dp[j]=(U(dp[j])+dp[j-1])%mod;\n    return dp.back();\n\
    }\n\nint main() {\n    const std::string_view samples[]{ \"chchokudai\", \"atcoderrr\"\
    , \"chokudaichokudaichokudai\" };\n    const V expected[]{3,0,45};\n    for (int\
    \ i=0;i<3;++i) {\n        const DynamicSubsequenceCount x(samples[i],\"chokudai\"\
    ,1000000007);\n        assert(x.count(0,x.size())==expected[i]);\n    }\n    const\
    \ DynamicSubsequenceCount empty(\"\",\"\",17), no_text(\"\",\"a\",17), no_pattern(\"\
    br\", \"\",17);\n    assert(empty.count(0,0)==1 && no_text.count(0,0)==0 && no_pattern.count(1,2)==1);\n\
    \    const auto largest=std::numeric_limits<V>::max();\n    std::mt19937 rng(57211);\n\
    \    for (int t=0;t<4100;++t) {\n        const auto rnd_byte=[&]() {return static_cast<char>(t%2==0\
    \ ? rng()%6 : rng()%256);};\n        std::string text(rng()%90,'\\0'), pattern(rng()%13,'\\\
    0');\n        for (auto& c:text) c=rnd_byte();\n        for (auto& c:pattern)\
    \ c=rnd_byte();\n        const V mod=t%4==0 ? largest : V(1+rng()%20000);\n  \
    \      DynamicSubsequenceCount index(text,pattern,mod);\n        assert(index.size()==text.size()\
    \ && index.pattern_size()==pattern.size());\n        for (int step=0;step<56;++step)\
    \ {\n            if (!text.empty() && step%3==0) {\n                const auto\
    \ pos=rng()%text.size();\n                text[pos]=rnd_byte();\n            \
    \    index.set(pos,text[pos]);\n            }\n            auto l=rng()%(text.size()+1),r=rng()%(text.size()+1);\n\
    \            auto pl=rng()%(pattern.size()+1),pr=rng()%(pattern.size()+1);\n \
    \           if (l>r) std::swap(l,r);\n            if (pl>pr) std::swap(pl,pr);\n\
    \            if (step%8==0) {l=0;r=text.size();}\n            assert(index.count(l,r,pl,pr)==oracle(std::string_view(text).substr(l,r-l),\n\
    \                   std::string_view(pattern).substr(pl,pr-pl),mod));\n      \
    \      assert(index.count(l,r)==oracle(std::string_view(text).substr(l,r-l),pattern,mod));\n\
    \        }\n    }\n    bool caught=false;\n    try { (void) DynamicSubsequenceCount(\"\
    \",\"\",0); } catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    caught=false;\n    try { (void) DynamicSubsequenceCount(\"\",std::string(65,'x'),20);\
    \ } catch (const std::length_error&) { caught=true; }\n    assert(caught);\n \
    \   caught=false;\n    try { (void) no_pattern.count(0,2,0,1); } catch (const\
    \ std::out_of_range&) { caught=true; }\n    assert(caught);\n    std::string xt(90,'x'),\
    \ xp(64,'x');\n    DynamicSubsequenceCount x(xt,xp,largest);\n    for (int i=0;i<5;++i)\
    \ {xt[25+i]='y'; x.set(25+i,'y');}\n    assert(x.count(0,90)==oracle(xt,xp,largest));\n\
    \    assert(x.count(3,89,8,63)==oracle(std::string_view(xt).substr(3,86),\n  \
    \      std::string_view(xp).substr(8,55),largest));\n\n    const std::string pat=\"\
    aaaaaaaa\";\n    std::string stress(100000,'a');\n    DynamicSubsequenceCount\
    \ big(stress,pat,largest);\n    assert(big.count(0,stress.size())==oracle(stress,pat,largest));\n\
    \    for (std::size_t i=0;i<4096;i+=4) {stress[i]='b';big.set(i,'b');}\n    assert(big.count(7,99997)==oracle(std::string_view(stress).substr(7,99990),pat,largest));\n\
    }\n"
  code: "#include \"../daily/string/DynamicSubsequenceCount.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing V=std::uint32_t;\nusing\
    \ U=std::uint64_t;\n\nstatic V oracle(std::string_view text,std::string_view pattern,V\
    \ mod) {\n    std::vector<V> dp(pattern.size()+1);\n    dp[0]=1U%mod;\n    for\
    \ (const auto c:text)\n        for (auto j=pattern.size();j;--j)\n           \
    \ if (pattern[j-1]==c) dp[j]=(U(dp[j])+dp[j-1])%mod;\n    return dp.back();\n\
    }\n\nint main() {\n    const std::string_view samples[]{ \"chchokudai\", \"atcoderrr\"\
    , \"chokudaichokudaichokudai\" };\n    const V expected[]{3,0,45};\n    for (int\
    \ i=0;i<3;++i) {\n        const DynamicSubsequenceCount x(samples[i],\"chokudai\"\
    ,1000000007);\n        assert(x.count(0,x.size())==expected[i]);\n    }\n    const\
    \ DynamicSubsequenceCount empty(\"\",\"\",17), no_text(\"\",\"a\",17), no_pattern(\"\
    br\", \"\",17);\n    assert(empty.count(0,0)==1 && no_text.count(0,0)==0 && no_pattern.count(1,2)==1);\n\
    \    const auto largest=std::numeric_limits<V>::max();\n    std::mt19937 rng(57211);\n\
    \    for (int t=0;t<4100;++t) {\n        const auto rnd_byte=[&]() {return static_cast<char>(t%2==0\
    \ ? rng()%6 : rng()%256);};\n        std::string text(rng()%90,'\\0'), pattern(rng()%13,'\\\
    0');\n        for (auto& c:text) c=rnd_byte();\n        for (auto& c:pattern)\
    \ c=rnd_byte();\n        const V mod=t%4==0 ? largest : V(1+rng()%20000);\n  \
    \      DynamicSubsequenceCount index(text,pattern,mod);\n        assert(index.size()==text.size()\
    \ && index.pattern_size()==pattern.size());\n        for (int step=0;step<56;++step)\
    \ {\n            if (!text.empty() && step%3==0) {\n                const auto\
    \ pos=rng()%text.size();\n                text[pos]=rnd_byte();\n            \
    \    index.set(pos,text[pos]);\n            }\n            auto l=rng()%(text.size()+1),r=rng()%(text.size()+1);\n\
    \            auto pl=rng()%(pattern.size()+1),pr=rng()%(pattern.size()+1);\n \
    \           if (l>r) std::swap(l,r);\n            if (pl>pr) std::swap(pl,pr);\n\
    \            if (step%8==0) {l=0;r=text.size();}\n            assert(index.count(l,r,pl,pr)==oracle(std::string_view(text).substr(l,r-l),\n\
    \                   std::string_view(pattern).substr(pl,pr-pl),mod));\n      \
    \      assert(index.count(l,r)==oracle(std::string_view(text).substr(l,r-l),pattern,mod));\n\
    \        }\n    }\n    bool caught=false;\n    try { (void) DynamicSubsequenceCount(\"\
    \",\"\",0); } catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    caught=false;\n    try { (void) DynamicSubsequenceCount(\"\",std::string(65,'x'),20);\
    \ } catch (const std::length_error&) { caught=true; }\n    assert(caught);\n \
    \   caught=false;\n    try { (void) no_pattern.count(0,2,0,1); } catch (const\
    \ std::out_of_range&) { caught=true; }\n    assert(caught);\n    std::string xt(90,'x'),\
    \ xp(64,'x');\n    DynamicSubsequenceCount x(xt,xp,largest);\n    for (int i=0;i<5;++i)\
    \ {xt[25+i]='y'; x.set(25+i,'y');}\n    assert(x.count(0,90)==oracle(xt,xp,largest));\n\
    \    assert(x.count(3,89,8,63)==oracle(std::string_view(xt).substr(3,86),\n  \
    \      std::string_view(xp).substr(8,55),largest));\n\n    const std::string pat=\"\
    aaaaaaaa\";\n    std::string stress(100000,'a');\n    DynamicSubsequenceCount\
    \ big(stress,pat,largest);\n    assert(big.count(0,stress.size())==oracle(stress,pat,largest));\n\
    \    for (std::size_t i=0;i<4096;i+=4) {stress[i]='b';big.set(i,'b');}\n    assert(big.count(7,99997)==oracle(std::string_view(stress).substr(7,99990),pat,largest));\n\
    }\n"
  dependsOn:
  - daily/string/DynamicSubsequenceCount.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_subsequence_count.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_subsequence_count.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_subsequence_count.cpp
- /library/tests/daily_dynamic_subsequence_count.cpp.html
title: tests/daily_dynamic_subsequence_count.cpp
---
