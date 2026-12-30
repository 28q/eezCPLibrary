---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/WidePrefixSum.hpp
    title: "\u7B26\u53F7\u306A\u3057\u6574\u6570\u5217\u306E\u70B9\u52A0\u7B97\u30FB\
      \u533A\u9593\u548C\uFF08\u9AD8\u5206\u5C90\u6728\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://github.com/atcoder/ac-library.git
  bundledCode: "#line 1 \"benchmarks/wide_prefix_sum.cpp\"\n// Reproduce benchmarks/results/wide_prefix_sum_epyc.csv\
    \ (external ACL at the revision below).\n// git clone https://github.com/atcoder/ac-library.git\
    \ /tmp/acl; git -C /tmp/acl checkout 864245a00b00dd008d1abfdc239618fdb7d139da\n\
    // g++ -std=c++20 -O3 -DNDEBUG -march=native -I. -I/tmp/acl benchmarks/wide_prefix_sum.cpp\
    \ -o /tmp/bench64\n// g++ -std=c++20 -O3 -DNDEBUG -march=native -DWIDE_PREFIX_BENCH_U32\
    \ -I. -I/tmp/acl benchmarks/wide_prefix_sum.cpp -o /tmp/bench32\n// taskset -c\
    \ 2 /tmp/bench64 250000 5; taskset -c 2 /tmp/bench32 250000 5\n// Both implementations\
    \ use identical traces. Alternating order; warm-up excluded.\n// Select an available\
    \ core on your own machine. The CSV reports buffer sizes, not RSS.\n#line 2 \"\
    fast/data-structure/WidePrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/WidePrefixSum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n#if defined(__AVX2__)\n#include <immintrin.h>\n#endif\n\nnamespace\
    \ eez::fast {\n\n// Point addition and half-open range sums modulo 2^32/2^64.\n\
    // Store each node's *exclusive* child prefixes in one aligned cache line.\ntemplate<class\
    \ U = std::uint64_t>\nclass WidePrefixSum {\n    static_assert(std::is_same_v<U,\
    \ std::uint32_t> || std::is_same_v<U, std::uint64_t>);\n    static constexpr unsigned\
    \ B = 64 / sizeof(U);\n    static constexpr unsigned LOG = B == 8 ? 3 : 4;\n \
    \   static constexpr int MAX_LEVELS = (31 + LOG - 1) / LOG;\n    struct alignas(64)\
    \ Block { U value[B]{}; };\n    std::vector<Block> data_;\n    std::array<unsigned,\
    \ MAX_LEVELS> offset_{};\n    int n_ = 0, levels_ = 0;\n    void init(int n) {\n\
    \        if (n < 0) throw std::length_error(\"WidePrefixSum: negative size\");\n\
    \        n_ = n;\n        // Materialise a sentinel slot for prefix_sum(n), even\
    \ on a block boundary.\n        unsigned slots = static_cast<unsigned>(n) + 1,\
    \ total = 0;\n        do {\n            unsigned blocks = (slots - 1) / B + 1;\n\
    \            offset_[levels_++] = total;\n            total += blocks;\n     \
    \       slots = blocks;\n        } while (slots > 1);\n        data_.resize(total);\n\
    \    }\n    static constexpr auto masks() {\n        std::array<Block, B> a{};\n\
    \        for (unsigned j = 0; j < B; ++j)\n            for (unsigned k = j + 1;\
    \ k < B; ++k) a[j].value[k] = ~U(0);\n        return a;\n    }\n    static inline\
    \ void add_block(Block& b, unsigned j, U delta) noexcept {\n#if defined(__AVX2__)\n\
    \        alignas(64) static constexpr auto mask = masks();\n        __m256i val;\n\
    \        if constexpr (sizeof(U) == 8) val = _mm256_set1_epi64x(std::bit_cast<std::int64_t>(delta));\n\
    \        else val = _mm256_set1_epi32(std::bit_cast<std::int32_t>(delta));\n \
    \       auto* dst = reinterpret_cast<__m256i*>(b.value);\n        auto* bits =\
    \ reinterpret_cast<const __m256i*>(mask[j].value);\n        for (unsigned k =\
    \ 0; k < 2; ++k) {\n            __m256i a = _mm256_load_si256(dst+k);\n      \
    \      __m256i d = _mm256_and_si256(val, _mm256_load_si256(bits+k));\n       \
    \     if constexpr (sizeof(U) == 8) a = _mm256_add_epi64(a,d);\n            else\
    \ a = _mm256_add_epi32(a,d);\n            _mm256_store_si256(dst+k,a);\n     \
    \   }\n#else\n        for (unsigned k=j+1; k<B; ++k) b.value[k] += delta;\n#endif\n\
    \    }\n    template<unsigned L>\n    U get_level(unsigned x) const noexcept {\n\
    \        if constexpr (L >= MAX_LEVELS) return 0;\n        else {\n          \
    \  unsigned p = x >> (L*LOG);\n            return data_[offset_[L] + p/B].value[p\
    \ % B];\n        }\n    }\n    template<unsigned L>\n    void add_level(unsigned\
    \ x, U delta) noexcept {\n        if constexpr (L < MAX_LEVELS) {\n          \
    \  unsigned p = x >> (L*LOG);\n            add_block(data_[offset_[L] + p/B],\
    \ p % B, delta);\n        }\n    }\n    template<class F> static void visit(int\
    \ levels, F f) noexcept {\n        // A fixed shift per level exposes independent\
    \ loads to the processor.\n        switch (levels) {\n        case 11: f.template\
    \ operator()<10>(); [[fallthrough]];\n        case 10: f.template operator()<9>();\
    \ [[fallthrough]];\n        case 9: f.template operator()<8>(); [[fallthrough]];\n\
    \        case 8: f.template operator()<7>(); [[fallthrough]];\n        case 7:\
    \ f.template operator()<6>(); [[fallthrough]];\n        case 6: f.template operator()<5>();\
    \ [[fallthrough]];\n        case 5: f.template operator()<4>(); [[fallthrough]];\n\
    \        case 4: f.template operator()<3>(); [[fallthrough]];\n        case 3:\
    \ f.template operator()<2>(); [[fallthrough]];\n        case 2: f.template operator()<1>();\
    \ [[fallthrough]];\n        case 1: f.template operator()<0>(); break;\n     \
    \   }\n    }\npublic:\n    explicit WidePrefixSum(int n = 0) { init(n); }\n  \
    \  explicit WidePrefixSum(const std::vector<U>& a) {\n        if (a.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"WidePrefixSum: size exceeds int\");\n \
    \       init(static_cast<int>(a.size()));\n        for (std::size_t i=0; i<a.size();\
    \ ++i) data_[i/B].value[i%B] = a[i];\n        for (int l=0; l<levels_; ++l) {\n\
    \            unsigned start=offset_[l], end=l+1<levels_ ? offset_[l+1] : static_cast<unsigned>(data_.size());\n\
    \            for (unsigned b=0;b<end-start;++b) {\n                U sum=0;\n\
    \                for (U& v : data_[start+b].value) { U t=v; v=sum; sum+=t; }\n\
    \                if (l+1<levels_) data_[end+b/B].value[b%B]=sum;\n           \
    \ }\n        }\n    }\n    int size() const noexcept { return n_; }\n    std::size_t\
    \ storage_bytes() const noexcept { return sizeof(Block)*data_.capacity(); }\n\
    \    void add(int i, U delta) noexcept {\n        assert(0<=i && i<n_);\n    \
    \    visit(levels_, [&]<unsigned L>() { add_level<L>(static_cast<unsigned>(i),delta);\
    \ });\n    }\n    U prefix_sum(int r) const noexcept {\n        assert(0<=r &&\
    \ r<=n_);\n        U sum=0;\n        visit(levels_, [&]<unsigned L>() { sum+=get_level<L>(static_cast<unsigned>(r));\
    \ });\n        return sum;\n    }\n    U sum(int l, int r) const noexcept {\n\
    \        assert(0<=l && l<=r && r<=n_);\n        // Ancestor prefix terms above\
    \ the highest differing digit cancel.\n        unsigned diff = static_cast<unsigned>(l\
    \ ^ r);\n        if (diff < B) {\n            const U* v = data_[static_cast<unsigned>(l)/B].value;\n\
    \            return v[static_cast<unsigned>(r)%B] - v[static_cast<unsigned>(l)%B];\n\
    \        }\n        const int levels = (std::bit_width(diff) + LOG - 1) / LOG;\n\
    \        U left=0,right=0;\n        visit(levels, [&]<unsigned L>() {\n      \
    \      left+=get_level<L>(static_cast<unsigned>(l));\n            right+=get_level<L>(static_cast<unsigned>(r));\n\
    \        });\n        return right-left;\n    }\n};\n\n} // namespace eez::fast\n\
    #line 9 \"benchmarks/wide_prefix_sum.cpp\"\n#include <atcoder/fenwicktree>\n#include\
    \ <algorithm>\n#include <chrono>\n#include <cstdlib>\n#include <iomanip>\n#include\
    \ <iostream>\n#include <random>\n#include <string>\n#line 18 \"benchmarks/wide_prefix_sum.cpp\"\
    \n#ifdef WIDE_PREFIX_BENCH_U32\nusing U=std::uint32_t;\n#else\nusing U=std::uint64_t;\n\
    #endif\nstruct Op {int l,r; U v;};\nstruct ACL {\n    atcoder::fenwick_tree<U>\
    \ tree;\n    explicit ACL(const std::vector<U>& a):tree(int(a.size())) {\n   \
    \     for (int i=0;i<int(a.size());++i) tree.add(i,a[i]);\n    }\n    void add(int\
    \ i,U d){tree.add(i,d);}\n    U sum(int l,int r){return tree.sum(l,r);}\n    U\
    \ prefix_sum(int r){return tree.sum(0,r);}\n};\ntemplate<class T> std::pair<double,U>\
    \ run(const std::vector<U>& a,const std::vector<Op>& ops) {\n    T tree(a); //\
    \ Construction excluded for both implementations.\n    U checksum=0;\n    using\
    \ Clock=std::chrono::steady_clock;\n    auto t0=Clock::now();\n    for (const\
    \ auto& q:ops) {\n        if(q.r<0) tree.add(q.l,q.v);\n        else if(q.l<0)\
    \ checksum+=tree.prefix_sum(q.r);\n        else checksum+=tree.sum(q.l,q.r);\n\
    \    }\n    // Keep point updates live even in the update-only test.\n    auto\
    \ t1=Clock::now();\n    checksum+=tree.prefix_sum(int(a.size()));\n    return\
    \ {std::chrono::duration<double,std::nano>(t1-t0).count()/ops.size(),checksum};\n\
    }\nint main(int argc,char**argv) {\n    int Q=argc>1?std::atoi(argv[1]):200000,\
    \ reps=argc>2?std::atoi(argv[2]):5;\n    if(Q<=0||reps<=0) return 1;\n    std::cout<<\"\
    N,pattern,updates_pct,wide_ns,ACL_ns,ratio_ACL_over_wide,wide_bytes,ACL_payload_bytes,checksum\\\
    n\";\n    using Wide=eez::fast::WidePrefixSum<U>;\n    for(int n:{4096,200000,1000000})\
    \ {\n        std::mt19937_64 gen(8749383+n); std::vector<U>a(n); for(auto&v:a)\
    \ v=gen();\n        for(auto pattern:{\"uniform\",\"prefix\",\"short\",\"hot\"\
    }) for(int pct:{0,10,50,90,100}) {\n            std::mt19937_64 rng(112039+n+pct);\n\
    \            std::vector<Op> ops; ops.reserve(Q);\n            for(int k=0;k<Q;++k)\
    \ {\n                bool write=rng()%100<(unsigned)pct;\n                int\
    \ l=rng()%n,r=rng()%n; U v=static_cast<U>(rng());\n                switch(pattern[0]){\n\
    \                case 'h': l=n/3+l%256; r=n/3+r%256; break;\n                case\
    \ 's': r=std::min(n-1,l+int(rng()%16)); break;\n                }\n          \
    \      if(write) {ops.push_back({l,-1,v}); continue;}\n                if(pattern[0]=='p')\
    \ { ops.push_back({-1,r+1,0}); continue;}\n                if(l>r) std::swap(l,r);\n\
    \                ops.push_back({l,r+1,0});\n            }\n            std::vector<double>w,f;\
    \ U check=0;\n            for(int i=-1;i<reps;++i){\n                std::pair<double,U>\
    \ wt,ft;\n                if(i&1){ft=run<ACL>(a,ops);wt=run<Wide>(a,ops);}\n \
    \               else {wt=run<Wide>(a,ops);ft=run<ACL>(a,ops);}\n             \
    \   if(wt.second!=ft.second){std::cerr<<\"checksum mismatch\\n\";return 2;}\n\
    \                if(i>=0){w.push_back(wt.first);f.push_back(ft.first);} check=wt.second;\n\
    \            }\n            std::sort(w.begin(),w.end()); std::sort(f.begin(),f.end());\n\
    \            std::cout<<n<<','<<pattern<<','<<pct<<','<<std::fixed<<std::setprecision(2)<<w[reps/2]<<','<<f[reps/2]<<','<<f[reps/2]/w[reps/2]<<','<<Wide(n).storage_bytes()<<','<<std::size_t(n)*sizeof(U)<<','<<check<<std::endl;\n\
    \        }\n    }\n}\n"
  code: "// Reproduce benchmarks/results/wide_prefix_sum_epyc.csv (external ACL at\
    \ the revision below).\n// git clone https://github.com/atcoder/ac-library.git\
    \ /tmp/acl; git -C /tmp/acl checkout 864245a00b00dd008d1abfdc239618fdb7d139da\n\
    // g++ -std=c++20 -O3 -DNDEBUG -march=native -I. -I/tmp/acl benchmarks/wide_prefix_sum.cpp\
    \ -o /tmp/bench64\n// g++ -std=c++20 -O3 -DNDEBUG -march=native -DWIDE_PREFIX_BENCH_U32\
    \ -I. -I/tmp/acl benchmarks/wide_prefix_sum.cpp -o /tmp/bench32\n// taskset -c\
    \ 2 /tmp/bench64 250000 5; taskset -c 2 /tmp/bench32 250000 5\n// Both implementations\
    \ use identical traces. Alternating order; warm-up excluded.\n// Select an available\
    \ core on your own machine. The CSV reports buffer sizes, not RSS.\n#include \"\
    fast/data-structure/WidePrefixSum.hpp\"\n#include <atcoder/fenwicktree>\n#include\
    \ <algorithm>\n#include <chrono>\n#include <cstdlib>\n#include <iomanip>\n#include\
    \ <iostream>\n#include <random>\n#include <string>\n#include <vector>\n#ifdef\
    \ WIDE_PREFIX_BENCH_U32\nusing U=std::uint32_t;\n#else\nusing U=std::uint64_t;\n\
    #endif\nstruct Op {int l,r; U v;};\nstruct ACL {\n    atcoder::fenwick_tree<U>\
    \ tree;\n    explicit ACL(const std::vector<U>& a):tree(int(a.size())) {\n   \
    \     for (int i=0;i<int(a.size());++i) tree.add(i,a[i]);\n    }\n    void add(int\
    \ i,U d){tree.add(i,d);}\n    U sum(int l,int r){return tree.sum(l,r);}\n    U\
    \ prefix_sum(int r){return tree.sum(0,r);}\n};\ntemplate<class T> std::pair<double,U>\
    \ run(const std::vector<U>& a,const std::vector<Op>& ops) {\n    T tree(a); //\
    \ Construction excluded for both implementations.\n    U checksum=0;\n    using\
    \ Clock=std::chrono::steady_clock;\n    auto t0=Clock::now();\n    for (const\
    \ auto& q:ops) {\n        if(q.r<0) tree.add(q.l,q.v);\n        else if(q.l<0)\
    \ checksum+=tree.prefix_sum(q.r);\n        else checksum+=tree.sum(q.l,q.r);\n\
    \    }\n    // Keep point updates live even in the update-only test.\n    auto\
    \ t1=Clock::now();\n    checksum+=tree.prefix_sum(int(a.size()));\n    return\
    \ {std::chrono::duration<double,std::nano>(t1-t0).count()/ops.size(),checksum};\n\
    }\nint main(int argc,char**argv) {\n    int Q=argc>1?std::atoi(argv[1]):200000,\
    \ reps=argc>2?std::atoi(argv[2]):5;\n    if(Q<=0||reps<=0) return 1;\n    std::cout<<\"\
    N,pattern,updates_pct,wide_ns,ACL_ns,ratio_ACL_over_wide,wide_bytes,ACL_payload_bytes,checksum\\\
    n\";\n    using Wide=eez::fast::WidePrefixSum<U>;\n    for(int n:{4096,200000,1000000})\
    \ {\n        std::mt19937_64 gen(8749383+n); std::vector<U>a(n); for(auto&v:a)\
    \ v=gen();\n        for(auto pattern:{\"uniform\",\"prefix\",\"short\",\"hot\"\
    }) for(int pct:{0,10,50,90,100}) {\n            std::mt19937_64 rng(112039+n+pct);\n\
    \            std::vector<Op> ops; ops.reserve(Q);\n            for(int k=0;k<Q;++k)\
    \ {\n                bool write=rng()%100<(unsigned)pct;\n                int\
    \ l=rng()%n,r=rng()%n; U v=static_cast<U>(rng());\n                switch(pattern[0]){\n\
    \                case 'h': l=n/3+l%256; r=n/3+r%256; break;\n                case\
    \ 's': r=std::min(n-1,l+int(rng()%16)); break;\n                }\n          \
    \      if(write) {ops.push_back({l,-1,v}); continue;}\n                if(pattern[0]=='p')\
    \ { ops.push_back({-1,r+1,0}); continue;}\n                if(l>r) std::swap(l,r);\n\
    \                ops.push_back({l,r+1,0});\n            }\n            std::vector<double>w,f;\
    \ U check=0;\n            for(int i=-1;i<reps;++i){\n                std::pair<double,U>\
    \ wt,ft;\n                if(i&1){ft=run<ACL>(a,ops);wt=run<Wide>(a,ops);}\n \
    \               else {wt=run<Wide>(a,ops);ft=run<ACL>(a,ops);}\n             \
    \   if(wt.second!=ft.second){std::cerr<<\"checksum mismatch\\n\";return 2;}\n\
    \                if(i>=0){w.push_back(wt.first);f.push_back(ft.first);} check=wt.second;\n\
    \            }\n            std::sort(w.begin(),w.end()); std::sort(f.begin(),f.end());\n\
    \            std::cout<<n<<','<<pattern<<','<<pct<<','<<std::fixed<<std::setprecision(2)<<w[reps/2]<<','<<f[reps/2]<<','<<f[reps/2]/w[reps/2]<<','<<Wide(n).storage_bytes()<<','<<std::size_t(n)*sizeof(U)<<','<<check<<std::endl;\n\
    \        }\n    }\n}\n"
  dependsOn:
  - fast/data-structure/WidePrefixSum.hpp
  isVerificationFile: false
  path: benchmarks/wide_prefix_sum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/wide_prefix_sum.cpp
layout: document
redirect_from:
- /library/benchmarks/wide_prefix_sum.cpp
- /library/benchmarks/wide_prefix_sum.cpp.html
title: benchmarks/wide_prefix_sum.cpp
---
