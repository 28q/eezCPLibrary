---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/SubarrayIntegerGapHistogram.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E min\uFF5Emax \u306B\u73FE\u308C\u306A\u3044\
      \u6574\u6570\u306E\u500B\u6570\u5206\u5E03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/SubarrayIntegerGapHistogram.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/SubarrayIntegerGapHistogram.hpp\"\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include\
    \ <string_view>\nusing S=eez::fast::SubarrayIntegerGapHistogram;\nusing I=S::I64;using\
    \ W=S::Wide;using V=std::vector<I>;\nstruct Labels{\n    V keys;\n    std::vector<int>\
    \ id;\n    explicit Labels(const V& a) : id(a.size()){\n        if(a.empty())return;\n\
    \        auto [lo,hi]=std::minmax_element(a.begin(),a.end());\n        W span=W(*hi)-*lo;\n\
    \        if(span<=W(a.size())*3){\n            std::vector<int> rank(std::size_t(span)+1,-1);\n\
    \            for(std::size_t i=0;i<a.size();++i){\n                int& c=rank[std::size_t(W(a[i])-*lo)];\n\
    \                if(c<0){c=int(keys.size());keys.push_back(a[i]);}\n         \
    \       id[i]=c;\n            }\n        }else{\n            keys=a;\n       \
    \     std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \            for(std::size_t i=0;i<a.size();++i)id[i]=int(std::lower_bound(keys.begin(),keys.end(),a[i])-keys.begin());\n\
    \        }\n    }\n};\nstatic V enumerate(const V& a,int k,S::Options o){\n  \
    \  Labels z(a);\n    V result(std::size_t(k)+1);\n    int n=int(a.size());\n \
    \   std::vector<int> last(z.keys.size(),-1);\n    // Independent left-to-right\
    \ exact enumeration with stamped distinctness.\n    for(int l=0;l<n;++l){\n  \
    \      I mi=a[l],ma=a[l];int d=0;\n        for(int r=l;r<n && r-l<o.max_length;++r){\n\
    \            int key=z.id[r];\n            if(last[key]!=l){last[key]=l;++d;}\n\
    \            if(r-l+1-d>o.max_duplicate_surplus)break;\n            mi=std::min(mi,a[r]);ma=std::max(ma,a[r]);\n\
    \            W g=W(ma)-mi+1-d;\n            if(r-l+1>=o.min_length && g<=k)++result[int(g)];\n\
    \        }\n    }\n    return result;\n}\nstatic V groups(const V& a,int k,S::Options\
    \ o){\n    Labels z(a);\n    int n=int(a.size()),m=int(z.keys.size()),head=-1;\n\
    \    V result(std::size_t(k)+1);\n    std::vector<int> prev(m,-1),next(m,-1),last(m,-1);\n\
    \    for(int r=0;r<n;++r){\n        int id=z.id[r];\n        if(id!=head){\n \
    \           if(prev[id]>=0)next[prev[id]]=next[id];\n            if(next[id]>=0)prev[next[id]]=prev[id];\n\
    \            prev[id]=-1; next[id]=head;\n            if(head>=0)prev[head]=id;\n\
    \            head=id;\n        }\n        last[id]=r;\n        I low=a[r],high=low;\n\
    \        int l_min=std::max(0,r-std::min(o.max_length,n)+1),l_max=r-o.min_length+1;\n\
    \        int d=0;\n        for(int i=head;i>=0 && last[i]>=l_min;i=next[i]){\n\
    \            ++d;\n            int l=std::max(l_min,r-std::min(o.max_duplicate_surplus,n)+1-d);\n\
    \            int u=std::min(l_max,last[i]);\n            if(next[i]>=0)l=std::max(l,last[next[i]]+1);\n\
    \            low=std::min(low,z.keys[i]);high=std::max(high,z.keys[i]);\n    \
    \        W gap=W(high)-low+1-d;\n            if(l<=u && gap<=k)result[int(gap)]+=u-l+1;\n\
    \        }\n    }\n    return result;\n}\nstatic void bench(std::string_view name,const\
    \ V& a,int k,S::Options opts){\n    V control=S::solve(a,k,opts);\n    std::vector<double>\
    \ time[3];\n    for(int t=0;t<5;++t)for(int j=0;j<3;++j){\n        int method=(t+j)%3;\n\
    \        auto start=std::chrono::steady_clock::now();\n        V v=method==0?enumerate(a,k,opts):method==1?groups(a,k,opts):S::solve(a,k,opts);\n\
    \        time[method].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());\n\
    \        if(v!=control)std::abort();\n    }\n    for(auto& v:time)std::sort(v.begin(),v.end());\n\
    \    std::cout<<name<<\" N=\"<<a.size()<<\" K=\"<<k<<\" enumeration=\"<<time[0][2]<<\"\
    \ ms groups=\"<<time[1][2]\n        <<\" ms auto=\"<<time[2][2]<<\" ms best_ref_ratio=\"\
    <<std::min(time[0][2],time[1][2])/time[2][2]<<std::endl;\n}\nint main(){\n   \
    \ std::mt19937 rng(671021);\n    auto sample=[&](int n,int m){V a(n);for(auto&\
    \ x:a)x=int(rng()%m)-m/2;return a;};\n    bench(\"broad500-k0\",sample(16000,500),0,{});\n\
    \    bench(\"broad2300-k5\",sample(16000,2300),5,{});\n    bench(\"four-labels\"\
    ,sample(12000,4),2,{});\n    bench(\"short\",sample(16000,1600),6,{3,12,17});\n\
    \    bench(\"length-duplicate-limits\",sample(16000,1200),6,{11,1800,200});\n\
    \    bench(\"broad-k32\",sample(14000,1250),32,{});\n    bench(\"medium-labels\"\
    ,sample(25000,24),64,{});\n    bench(\"unique-window-limit\",sample(15000,1024),32,{1,INT32_MAX,0});\n\
    \    bench(\"very-wide-k\",sample(6000,3000),1200,{});\n}\n"
  dependsOn:
  - fast/data-structure/SubarrayIntegerGapHistogram.hpp
  isVerificationFile: false
  path: benchmarks/subarray_integer_gap_histogram.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:56:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/subarray_integer_gap_histogram.cpp
layout: document
redirect_from:
- /library/benchmarks/subarray_integer_gap_histogram.cpp
- /library/benchmarks/subarray_integer_gap_histogram.cpp.html
title: benchmarks/subarray_integer_gap_histogram.cpp
---
