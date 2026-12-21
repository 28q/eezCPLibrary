---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/data-structure/SmallAlphabetRangeLIS.hpp
    title: "\u5024\u57DF\u304C\u5C0F\u3055\u3044\u5217\u306E\u70B9\u66F4\u65B0\u4ED8\
      \u304D\u533A\u9593 LIS"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SmallAlphabetRangeLIS.hpp.html\n\
    #line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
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
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\
    \n#include <array>\n#include <bit>\n#line 8 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\
    \n#include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #line 13 \"daily/data-structure/SmallAlphabetRangeLIS.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Fixed sequence of ranks, point replacements, range LIS length.\n// Each\
    \ block stores an upper-triangular max-plus transition matrix.\nclass SmallAlphabetRangeLIS\
    \ {\n    static constexpr int max_symbols=32;\n    using State=std::array<int,max_symbols+1>;\n\
    \    int sigma_;\n    LisOrder order_;\n    std::size_t block_,base_,cells_;\n\
    \    std::vector<int> values_,matrix_;\n    std::array<std::size_t,max_symbols+1>\
    \ row_{};\n\n    static int alphabet_size(int sigma) {\n        if (sigma<0 ||\
    \ sigma>max_symbols) throw std::invalid_argument(\"range LIS alphabet limit\"\
    );\n        return sigma;\n    }\n    static std::size_t block_size(std::size_t\
    \ block) {\n        if (!block) throw std::invalid_argument(\"range LIS block\
    \ length\");\n        return block;\n    }\n    static std::size_t number_of_blocks(std::size_t\
    \ n,std::size_t block) {\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"range LIS length\");\n        return n/block+(n%block!=0);\n\
    \    }\n    int rank(int x) const {\n        if (x<0 || x>=sigma_) throw std::out_of_range(\"\
    range LIS symbol\");\n        return x+1; // state 0 means no preceding element\n\
    \    }\n    int preceding(std::optional<int> x) const { return x?rank(*x):0; }\n\
    \    int allowed(int x) const { return order_==LisOrder::strict?x-1:x; }\n   \
    \ int* matrix(std::size_t p) { return matrix_.data()+p*cells_; }\n    const int*\
    \ matrix(std::size_t p) const { return matrix_.data()+p*cells_; }\n    void unit(int*\
    \ m) const {\n        std::fill(m,m+cells_,-1);\n        for (int i=0;i<=sigma_;++i)\
    \ m[row_[i]]=0;\n    }\n    void leaf(std::size_t b) {\n        auto* m=matrix(base_+b);\n\
    \        unit(m);\n        const auto l=b*block_,r=l+std::min(block_,size()-l);\n\
    \        for (auto k=l;k<r;++k) {\n            const int x=values_[k],hi=allowed(x);\n\
    \            for (int i=0;i<=hi;++i) {\n                auto* row=m+row_[i];\n\
    \                const int best=*std::max_element(row,row+(hi-i+1));\n       \
    \         if (best>=0) row[x-i]=std::max(row[x-i],best+1);\n            }\n  \
    \      }\n    }\n    void pull(std::size_t p) {\n        auto* out=matrix(p);\n\
    \        const auto* a=matrix(2*p);\n        const auto* b=matrix(2*p+1);\n  \
    \      std::fill(out,out+cells_,-1);\n        for (int i=0;i<=sigma_;++i) {\n\
    \            auto* dst=out+row_[i];\n            for (int j=i;j<=sigma_;++j) {\n\
    \                const int x=a[row_[i]+j-i];\n                if (x<0) continue;\n\
    \                const auto* src=b+row_[j];\n                for (int k=j;k<=sigma_;++k)\
    \ {\n                    const int y=src[k-j];\n                    if (y>=0)\
    \ dst[k-i]=std::max(dst[k-i],x+y);\n                }\n            }\n       \
    \ }\n    }\n    void one(State& dp,int x) const {\n        const int best=*std::max_element(dp.begin(),dp.begin()+allowed(x)+1);\n\
    \        if (best>=0) dp[x]=std::max(dp[x],best+1);\n    }\n    void apply(State&\
    \ dp,std::size_t p) const {\n        State next;\n        next.fill(-1);\n   \
    \     const auto* m=matrix(p);\n        for (int i=0;i<=sigma_;++i) {\n      \
    \      if (dp[i]<0) continue;\n            const auto* row=m+row_[i];\n      \
    \      for (int j=i;j<=sigma_;++j)\n                if (row[j-i]>=0) next[j]=std::max(next[j],dp[i]+row[j-i]);\n\
    \        }\n        dp=next;\n    }\npublic:\n    SmallAlphabetRangeLIS(std::span<const\
    \ int> values,int alphabet,\n                          LisOrder order=LisOrder::strict,std::size_t\
    \ block=32)\n        :sigma_(alphabet_size(alphabet)),order_(order),block_(block_size(block)),\n\
    \         base_(std::bit_ceil(std::max<std::size_t>(1,number_of_blocks(values.size(),block_)))),\n\
    \         cells_(static_cast<std::size_t>((sigma_+1)*(sigma_+2)/2)),\n       \
    \  values_(values.begin(),values.end()) {\n        if (base_>matrix_.max_size()/cells_/2)\
    \ throw std::length_error(\"range LIS matrix storage\");\n        matrix_.resize(2*base_*cells_);\n\
    \        for (int i=1;i<=sigma_;++i) row_[i]=row_[i-1]+sigma_-i+2;\n        for\
    \ (auto& v:values_) v=rank(v);\n        const auto n=number_of_blocks(size(),block_);\n\
    \        for (std::size_t b=0;b<n;++b) leaf(b);\n        for (auto p=base_+n;p<2*base_;++p)\
    \ unit(matrix(p));\n        for (auto p=base_;--p;) pull(p);\n    }\n    std::size_t\
    \ size() const { return values_.size(); }\n    std::size_t matrix_entries() const\
    \ { return matrix_.size(); }\n    int get(std::size_t i) const { return values_.at(i)-1;\
    \ }\n    void set(std::size_t i,int x) {\n        auto& v=values_.at(i);\n   \
    \     const int y=rank(x);\n        if (v==y) return;\n        v=y;\n        const\
    \ auto b=i/block_;\n        leaf(b);\n        for (auto p=(base_+b)/2;p;p/=2)\
    \ pull(p);\n    }\n    int all(std::optional<int> previous=std::nullopt) const\
    \ {\n        const int i=preceding(previous);\n        const auto* begin=matrix(1)+row_[i];\n\
    \        return *std::max_element(begin,begin+(sigma_-i+1));\n    }\n    int query(std::size_t\
    \ l,std::size_t r,std::optional<int> previous=std::nullopt) const {\n        if\
    \ (l>r || r>size()) throw std::out_of_range(\"range LIS interval\");\n       \
    \ const int i=preceding(previous);\n        State dp;\n        dp.fill(-1);\n\
    \        dp[i]=0;\n        for (;l<r && l%block_;++l) one(dp,values_[l]);\n  \
    \      if (l==r) return *std::max_element(dp.begin(),dp.begin()+sigma_+1);\n \
    \       auto a=base_+l/block_,b=base_+r/block_;\n        std::array<std::size_t,std::numeric_limits<std::size_t>::digits>\
    \ right;\n        std::size_t n=0;\n        for (;a<b;a/=2,b/=2) {\n         \
    \   if (a%2) apply(dp,a++);\n            if (b%2) right[n++]=--b;\n        }\n\
    \        while (n) apply(dp,right[--n]);\n        for (auto p=(r/block_)*block_;p<r;++p)\
    \ one(dp,values_[p]);\n        return *std::max_element(dp.begin(),dp.begin()+sigma_+1);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 4 \"benchmarks/small_alphabet_range_lis.cpp\"\
    \n#include <chrono>\n#line 6 \"benchmarks/small_alphabet_range_lis.cpp\"\n#include\
    \ <cstdint>\n#include <iomanip>\n#include <iostream>\n#include <random>\n#line\
    \ 13 \"benchmarks/small_alphabet_range_lis.cpp\"\n\nint capped_strict(std::span<const\
    \ int> a,int sigma) {\n    std::array<int,32> tails;\n    int n=0;\n    for (auto\
    \ x:a) {\n        auto p=std::lower_bound(tails.begin(),tails.begin()+n,x);\n\
    \        *p=x;\n        if (p==tails.begin()+n && ++n==sigma) break;\n    }\n\
    \    return n;\n}\n\nint main() {\n    using eez::daily::LisOrder;\n    using\
    \ eez::daily::SmallAlphabetRangeLIS;\n    using Clock=std::chrono::steady_clock;\n\
    \    using Ms=std::chrono::duration<double,std::milli>;\n    constexpr int n=120000,operations=2400;\n\
    \    struct Step { int i,l,r,x; };\n    std::cout<<\"sigma,mode,width,matrix_mib,build_ms,index_ms,direct_ms,capped_strict_ms,checksum\\\
    n\";\n    for(int sigma:{4,8,16,32}) for(auto mode:{LisOrder::strict,LisOrder::nondecreasing})\
    \ {\n        for(bool wide:{false,true}) {\n            std::mt19937 rng(320117);\n\
    \            std::vector<int> values(n);\n            for(auto& x:values) x=static_cast<int>(rng()%sigma);\n\
    \            std::vector<Step> steps;\n            for(int t=0;t<operations;++t)\
    \ {\n                const int w=wide?7500+static_cast<int>(rng()%52501):1+static_cast<int>(rng()%48);\n\
    \                const int l=static_cast<int>(rng()%(n-w+1));\n              \
    \  steps.push_back({t%5==0?static_cast<int>(rng()%n):-1,l,l+w,static_cast<int>(rng()%sigma)});\n\
    \            }\n            auto start=Clock::now();\n            SmallAlphabetRangeLIS\
    \ ds(values,sigma,mode);\n            const double build=Ms(Clock::now()-start).count();\n\
    \            auto fast_direct_values=values;\n            std::uint64_t index=0,direct=0;\n\
    \            start=Clock::now();\n            for(const auto& [i,l,r,x]:steps)\
    \ {\n                if(i>=0) ds.set(i,x);\n                else index+=ds.query(l,r);\n\
    \            }\n            const double a=Ms(Clock::now()-start).count();\n \
    \           start=Clock::now();\n            for(const auto& [i,l,r,x]:steps)\
    \ {\n                if(i>=0) values[i]=x;\n                else direct+=eez::daily::lis_length(std::span<const\
    \ int>(values).subspan(l,r-l),mode);\n            }\n            const double\
    \ b=Ms(Clock::now()-start).count();\n            if(index!=direct) throw std::runtime_error(\"\
    timed checksums differ\");\n            double capped=-1;\n            if (mode==LisOrder::strict)\
    \ {\n                std::uint64_t checked=0;\n                start=Clock::now();\n\
    \                for(const auto& [i,l,r,x]:steps) {\n                    if(i>=0)\
    \ fast_direct_values[i]=x;\n                    else checked+=capped_strict(std::span<const\
    \ int>(fast_direct_values).subspan(l,r-l),sigma);\n                }\n       \
    \         capped=Ms(Clock::now()-start).count();\n                if(index!=checked)\
    \ throw std::runtime_error(\"early-stop checksum differs\");\n            }\n\
    \            std::cout<<sigma<<','<<(mode==LisOrder::strict?\"strict\":\"weak\"\
    )<<','<<(wide?\"wide\":\"short\")\n                <<','<<std::fixed<<std::setprecision(3)\n\
    \                <<ds.matrix_entries()*sizeof(int)/1048576.0<<','<<build<<','<<a<<','<<b<<','<<capped<<','<<index<<'\\\
    n';\n        }\n    }\n}\n"
  code: "#include \"../daily/data-structure/SmallAlphabetRangeLIS.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <chrono>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <iomanip>\n#include <iostream>\n#include <random>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nint capped_strict(std::span<const\
    \ int> a,int sigma) {\n    std::array<int,32> tails;\n    int n=0;\n    for (auto\
    \ x:a) {\n        auto p=std::lower_bound(tails.begin(),tails.begin()+n,x);\n\
    \        *p=x;\n        if (p==tails.begin()+n && ++n==sigma) break;\n    }\n\
    \    return n;\n}\n\nint main() {\n    using eez::daily::LisOrder;\n    using\
    \ eez::daily::SmallAlphabetRangeLIS;\n    using Clock=std::chrono::steady_clock;\n\
    \    using Ms=std::chrono::duration<double,std::milli>;\n    constexpr int n=120000,operations=2400;\n\
    \    struct Step { int i,l,r,x; };\n    std::cout<<\"sigma,mode,width,matrix_mib,build_ms,index_ms,direct_ms,capped_strict_ms,checksum\\\
    n\";\n    for(int sigma:{4,8,16,32}) for(auto mode:{LisOrder::strict,LisOrder::nondecreasing})\
    \ {\n        for(bool wide:{false,true}) {\n            std::mt19937 rng(320117);\n\
    \            std::vector<int> values(n);\n            for(auto& x:values) x=static_cast<int>(rng()%sigma);\n\
    \            std::vector<Step> steps;\n            for(int t=0;t<operations;++t)\
    \ {\n                const int w=wide?7500+static_cast<int>(rng()%52501):1+static_cast<int>(rng()%48);\n\
    \                const int l=static_cast<int>(rng()%(n-w+1));\n              \
    \  steps.push_back({t%5==0?static_cast<int>(rng()%n):-1,l,l+w,static_cast<int>(rng()%sigma)});\n\
    \            }\n            auto start=Clock::now();\n            SmallAlphabetRangeLIS\
    \ ds(values,sigma,mode);\n            const double build=Ms(Clock::now()-start).count();\n\
    \            auto fast_direct_values=values;\n            std::uint64_t index=0,direct=0;\n\
    \            start=Clock::now();\n            for(const auto& [i,l,r,x]:steps)\
    \ {\n                if(i>=0) ds.set(i,x);\n                else index+=ds.query(l,r);\n\
    \            }\n            const double a=Ms(Clock::now()-start).count();\n \
    \           start=Clock::now();\n            for(const auto& [i,l,r,x]:steps)\
    \ {\n                if(i>=0) values[i]=x;\n                else direct+=eez::daily::lis_length(std::span<const\
    \ int>(values).subspan(l,r-l),mode);\n            }\n            const double\
    \ b=Ms(Clock::now()-start).count();\n            if(index!=direct) throw std::runtime_error(\"\
    timed checksums differ\");\n            double capped=-1;\n            if (mode==LisOrder::strict)\
    \ {\n                std::uint64_t checked=0;\n                start=Clock::now();\n\
    \                for(const auto& [i,l,r,x]:steps) {\n                    if(i>=0)\
    \ fast_direct_values[i]=x;\n                    else checked+=capped_strict(std::span<const\
    \ int>(fast_direct_values).subspan(l,r-l),sigma);\n                }\n       \
    \         capped=Ms(Clock::now()-start).count();\n                if(index!=checked)\
    \ throw std::runtime_error(\"early-stop checksum differs\");\n            }\n\
    \            std::cout<<sigma<<','<<(mode==LisOrder::strict?\"strict\":\"weak\"\
    )<<','<<(wide?\"wide\":\"short\")\n                <<','<<std::fixed<<std::setprecision(3)\n\
    \                <<ds.matrix_entries()*sizeof(int)/1048576.0<<','<<build<<','<<a<<','<<b<<','<<capped<<','<<index<<'\\\
    n';\n        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/SmallAlphabetRangeLIS.hpp
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  isVerificationFile: false
  path: benchmarks/small_alphabet_range_lis.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/small_alphabet_range_lis.cpp
layout: document
redirect_from:
- /library/benchmarks/small_alphabet_range_lis.cpp
- /library/benchmarks/small_alphabet_range_lis.cpp.html
title: benchmarks/small_alphabet_range_lis.cpp
---
