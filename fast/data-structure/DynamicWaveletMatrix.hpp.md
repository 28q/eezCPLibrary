---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_equal_positions.cpp
    title: benchmarks/dynamic_wavelet_equal_positions.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_export.cpp
    title: benchmarks/dynamic_wavelet_export.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_iota.cpp
    title: benchmarks/dynamic_wavelet_iota.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_less_positions.cpp
    title: benchmarks/dynamic_wavelet_less_positions.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_matrix.cpp
    title: benchmarks/dynamic_wavelet_matrix.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_range_freq.cpp
    title: benchmarks/dynamic_wavelet_range_freq.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_select.cpp
    title: benchmarks/dynamic_wavelet_select.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_select_prepared.cpp
    title: benchmarks/dynamic_wavelet_select_prepared.cpp
  - icon: ':warning:'
    path: benchmarks/dynamic_wavelet_small_alphabet.cpp
    title: benchmarks/dynamic_wavelet_small_alphabet.cpp
  - icon: ':warning:'
    path: benchmarks/experimental_hot_pivot_retune.cpp
    title: benchmarks/experimental_hot_pivot_retune.cpp
  - icon: ':warning:'
    path: benchmarks/experimental_hot_pivot_wavelet_matrix.cpp
    title: benchmarks/experimental_hot_pivot_wavelet_matrix.cpp
  - icon: ':warning:'
    path: data-structure/DynamicWaveletMatrix.hpp
    title: data-structure/DynamicWaveletMatrix.hpp
  - icon: ':warning:'
    path: fast/data-structure/HotPivotWaveletMatrix.hpp
    title: "\u983B\u51FA\u5024\u3092\u5206\u96E2\u3057\u305F\u52D5\u7684 Wavelet Matrix\uFF08\
      \u533A\u9593\u9806\u4F4D\u30FB\u5024\u57DF\u983B\u5EA6\uFF09"
  - icon: ':warning:'
    path: tests/experimental_hot_pivot_wavelet_matrix.cpp
    title: tests/experimental_hot_pivot_wavelet_matrix.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_wavelet_equal_positions.cpp
    title: tests/fast_dynamic_wavelet_equal_positions.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_wavelet_export.cpp
    title: tests/fast_dynamic_wavelet_export.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_wavelet_iota.cpp
    title: tests/fast_dynamic_wavelet_iota.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_wavelet_less_positions.cpp
    title: tests/fast_dynamic_wavelet_less_positions.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_wavelet_matrix.cpp
    title: tests/fast_dynamic_wavelet_matrix.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_wavelet_select.cpp
    title: tests/fast_dynamic_wavelet_select.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/DynamicWaveletMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/DynamicWaveletMatrix.hpp
  bundledCode: "#line 2 \"fast/data-structure/DynamicWaveletMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/DynamicWaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cassert>\n#include <climits>\n\
    #include <cstdint>\n#include <cstring>\n#include <new>\n#include <limits>\n#include\
    \ <memory>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n#if (defined(__AVX2__) || defined(__BMI2__) || defined(__SSE2__))\
    \ && !defined(EEZ_NO_SIMD)\n#include <immintrin.h>\n#endif\n\n#ifndef EEZ_WM_QUAD_INDEX\n\
    #define EEZ_WM_QUAD_INDEX 1\n#endif\n#ifndef EEZ_BV_RANGE_UPDATE\n#define EEZ_BV_RANGE_UPDATE\
    \ 0\n#endif\n#ifndef EEZ_BV_MOVE_PAIR\n#define EEZ_BV_MOVE_PAIR 0\n#endif\n#ifndef\
    \ EEZ_BV_LEAF_SIMD\n#define EEZ_BV_LEAF_SIMD 0\n#endif\n#ifndef EEZ_QUAD_RETAIN\n\
    #define EEZ_QUAD_RETAIN 1\n#endif\nnamespace eez {\n\n#ifndef EEZ_BV_WORDS\n#define\
    \ EEZ_BV_WORDS 64\n#endif\n#ifndef EEZ_BV_FANOUT\n#define EEZ_BV_FANOUT 16\n#endif\n\
    #ifndef EEZ_BV_GROUP\n#define EEZ_BV_GROUP 4\n#endif\n#ifndef EEZ_BV_SIMD_SHIFT\n\
    #define EEZ_BV_SIMD_SHIFT 1\n#endif\n#ifndef EEZ_BV_PREFETCH\n#define EEZ_BV_PREFETCH\
    \ 0\n#endif\n#ifndef EEZ_BV_SEARCH\n#define EEZ_BV_SEARCH 0\n#endif\n#ifndef EEZ_BV_STATIC_INDEX\n\
    #define EEZ_BV_STATIC_INDEX 1\n#endif\n#ifndef EEZ_BV_BUFFER\n#define EEZ_BV_BUFFER\
    \ 0\n#endif\n#ifndef EEZ_BV_FILL\n#define EEZ_BV_FILL 80\n#endif\nnamespace detail\
    \ {\n// A contiguous arena for trivial nodes. Unused capacity is never zero-filled.\n\
    // Allocation creates all object lifetimes with new T[], retaining C++17 support.\n\
    template<class T> class NodeArena {\n    static_assert(std::is_trivial_v<T> &&\
    \ std::is_trivially_copyable_v<T>);\n    std::unique_ptr<T[]> data_;\n    std::uint32_t\
    \ used_ = 0, capacity_ = 0;\npublic:\n    NodeArena() = default;\n    NodeArena(const\
    \ NodeArena& other) {\n        reserve(other.used_); used_ = other.used_;\n  \
    \      if (used_) std::memcpy(data_.get(),other.data_.get(),std::size_t(used_)*sizeof(T));\n\
    \    }\n    NodeArena& operator=(const NodeArena& other) { if (this != &other)\
    \ { NodeArena tmp(other); swap(tmp); } return *this; }\n    NodeArena(NodeArena&&\
    \ other) noexcept { swap(other); }\n    NodeArena& operator=(NodeArena&& other)\
    \ noexcept { if (this != &other) { NodeArena tmp(std::move(other)); swap(tmp);\
    \ } return *this; }\n    void swap(NodeArena& other) noexcept {\n        data_.swap(other.data_);\
    \ std::swap(used_,other.used_); std::swap(capacity_,other.capacity_);\n    }\n\
    \    T& operator[](std::size_t i) noexcept { return data_[i]; }\n    const T&\
    \ operator[](std::size_t i) const noexcept { return data_[i]; }\n    std::size_t\
    \ size() const noexcept { return used_; }\n    std::size_t capacity() const noexcept\
    \ { return capacity_; }\n    void clear() noexcept { used_ = 0; }\n    void reserve(std::size_t\
    \ n) {\n        if (n <= capacity_) return;\n        if (n > std::size_t(INT_MAX))\
    \ throw std::bad_alloc();\n        std::unique_ptr<T[]> next(new T[n]);\n    \
    \    if (used_) std::memcpy(next.get(),data_.get(),std::size_t(used_)*sizeof(T));\n\
    \        data_.swap(next); capacity_ = std::uint32_t(n);\n    }\n    void emplace_back()\
    \ {\n        if (used_ == capacity_) reserve(capacity_ ? std::min(std::size_t(INT_MAX),std::size_t(capacity_)*2)\
    \ : 16);\n        if (used_ == std::uint32_t(INT_MAX)) throw std::bad_alloc();\n\
    \        ++used_; // The caller initializes the live fields, not padding/capacity.\n\
    \    }\n};\n}\n\ntemplate<class T,int LOG> class QuadIndex;\ntemplate<class T,int\
    \ LOG> class DynamicWaveletMatrix;\n\n// B+ tree with independently tuned leaf\
    \ blocks and SIMD-searchable inner nodes.\n// A negative handle encodes a leaf\
    \ index (~index); other handles are inner nodes.\nclass DynamicBitVector {\n \
    \   template<class,int> friend class DynamicWaveletMatrix;\n    template<class,int>\
    \ friend class QuadIndex;\n    using u64 = std::uint64_t;\n    static constexpr\
    \ int WORDS = EEZ_BV_WORDS, FANOUT = EEZ_BV_FANOUT, GROUP = EEZ_BV_GROUP;\n  \
    \  static constexpr int CAP = WORDS*64, HALF = WORDS/2, GROUPS = (WORDS+GROUP-1)/GROUP;\n\
    \    static constexpr int BUILD_WORDS = WORDS*EEZ_BV_FILL/100 > 0 ? WORDS*EEZ_BV_FILL/100\
    \ : 1;\n    static constexpr int BUILD_BITS = BUILD_WORDS*64;\n    static_assert(WORDS\
    \ >= 2 && WORDS <= 128);\n    static_assert(FANOUT >= 8 && FANOUT <= 64 && (FANOUT&(FANOUT-1))\
    \ == 0);\n    static_assert(GROUP == 1 || GROUP == 2 || GROUP == 4 || GROUP ==\
    \ 8);\n    static_assert(EEZ_BV_FILL >= 50 && EEZ_BV_FILL <= 100);\n    struct\
    \ alignas(64) Leaf {\n        u64 words[WORDS];\n        std::uint16_t ones[GROUPS];\n\
    \        int count;\n#if EEZ_BV_BUFFER > 0\n        std::uint32_t edits[EEZ_BV_BUFFER];\n\
    \        int edit_count;\n        static_assert(EEZ_BV_BUFFER <= 16);\n#endif\n\
    \    };\n    struct alignas(64) Node {\n        int sizes[FANOUT], ones[FANOUT],\
    \ child[FANOUT];\n        int count;\n    };\n#ifdef EEZ_BV_STD_VECTOR\n    std::vector<Leaf>\
    \ leaves;\n    std::vector<Node> pool;\n#else\n    detail::NodeArena<Leaf> leaves;\n\
    \    detail::NodeArena<Node> pool;\n#endif\n    int root = -1, free_leaf = -1,\
    \ free_node = -1;\n    int length = 0, total_ones = 0;\n#if EEZ_BV_STATIC_INDEX\n\
    \    struct StaticWord { u64 bits; int prefix; };\n    std::unique_ptr<StaticWord[]>\
    \ read_index;\n    std::pair<bool,int> indexed_access_rank(int k) const noexcept\
    \ {\n        const auto& w = read_index[k >> 6];\n        return {bool((w.bits\
    \ >> (k & 63)) & 1),w.prefix+pc(w.bits & mask(k & 63))};\n    }\n    int indexed_rank(int\
    \ k) const noexcept {\n        if (k == length) return total_ones;\n        const\
    \ auto& w = read_index[k >> 6]; return w.prefix+pc(w.bits & mask(k & 63));\n \
    \   }\n    void collect_words(int p,StaticWord* output,int& offset) {\n      \
    \  if (p >= 0) { const auto& a = pool[p]; for (int i = 0; i < a.count; ++i) collect_words(a.child[i],output,offset);\
    \ return; }\n        auto& a = leaves[~p];\n#if EEZ_BV_BUFFER > 0\n        flush_leaf(a);\n\
    #endif\n        for (int j = 0; j*64 < a.count; ++j) {\n            int count\
    \ = std::min(64,a.count-j*64), shift = offset & 63;\n            u64 w = a.words[j]\
    \ & mask(count); int dst = offset >> 6;\n            output[dst].bits |= w <<\
    \ shift;\n            if (shift && count > 64-shift) output[dst+1].bits |= w >>\
    \ (64-shift);\n            offset += count;\n        }\n    }\n    void index_packed(const\
    \ u64* words) {\n        if (!total_ones || total_ones == length) return;\n  \
    \      std::size_t count = (std::size_t(length)+63)/64;\n        std::unique_ptr<StaticWord[]>\
    \ next(new StaticWord[count]); int rank = 0;\n        for (std::size_t i = 0;\
    \ i < count; ++i) {\n            u64 w = words[i]; if (i+1 == count && (length\
    \ & 63)) w &= mask(length & 63);\n            next[i].bits = w; next[i].prefix\
    \ = rank; rank += pc(w);\n        }\n        read_index = std::move(next);\n \
    \   }\n#endif\n    static void append_packed_leaf(const Leaf& a,u64* out,int&\
    \ offset){\n        for(int j=0;j*64<a.count;++j){\n            int count=std::min(64,a.count-j*64),shift=offset&63;u64\
    \ word=a.words[j]&mask(count);\n            out[offset>>6]|=word<<shift;\n   \
    \         if(shift&&count>64-shift)out[(offset>>6)+1]|=word>>(64-shift);\n   \
    \         offset+=count;\n        }\n    }\n    template<class Self>static void\
    \ collect_packed(Self& self,int p,u64* out,int& offset){\n        if(p>=0){\n\
    \            const auto& a=self.pool[p];\n            for(int i=0;i<a.count;++i)collect_packed(self,a.child[i],out,offset);\n\
    \            return;\n        }\n        auto& a=self.leaves[~p];\n#if EEZ_BV_BUFFER\
    \ > 0\n        if(a.edit_count){\n            if constexpr(std::is_const_v<Self>){\n\
    \                auto copy=a;flush_leaf(copy);append_packed_leaf(copy,out,offset);return;\n\
    \            }else flush_leaf(a);\n        }\n#endif\n        append_packed_leaf(a,out,offset);\n\
    \    }\n    template<class Self>static std::vector<u64> packed_copy(Self& self){\n\
    \        const int n=self.length;\n        std::vector<u64> out((std::size_t(n)+63)/64,self.total_ones==n?~u64(0):0);\n\
    \        if(self.total_ones&&self.total_ones!=n){\n#if EEZ_BV_STATIC_INDEX\n \
    \           if constexpr(std::is_const_v<Self>){\n                if(self.read_index){\n\
    \                    for(std::size_t i=0;i<out.size();++i)out[i]=self.read_index[i].bits;\n\
    \                    return out;\n                }\n            }\n#endif\n \
    \           int offset=0;collect_packed(self,self.root,out.data(),offset);assert(offset==n);\n\
    \        }\n        if((n&63)&&!out.empty())out.back()&=mask(n&63);\n        return\
    \ out;\n    }\n    std::vector<u64> packed_snapshot()const{return packed_copy(*this);}\n\
    \n    // Scan only [l,r), with at most word-sized chunks in physical order.\n\
    \    template<class Emit>\n    static void visit_packed_leaf(const Leaf& leaf,int\
    \ l,int r,Emit& emit){\n        for(int p=l;p<r;){\n            const int width=std::min(64-(p&63),r-p);\n\
    \            emit(leaf.words[p>>6]>>(p&63),width);\n            p+=width;\n  \
    \      }\n    }\n    template<class Emit>\n    void visit_packed_subtree(int node,int\
    \ l,int r,Emit& emit)const{\n        if(node<0){\n            const auto& leaf=leaves[~node];\n\
    #if EEZ_BV_BUFFER > 0\n            if(leaf.edit_count){\n                auto\
    \ flushed=leaf;\n                flush_leaf(flushed);\n                visit_packed_leaf(flushed,l,r,emit);\n\
    \                return;\n            }\n#endif\n            visit_packed_leaf(leaf,l,r,emit);\n\
    \            return;\n        }\n        const auto& row=pool[node];\n       \
    \ int from=0;\n        for(int i=0;i<row.count&&from<r;++i){\n            const\
    \ int to=row.sizes[i];\n            if(to>l)visit_packed_subtree(row.child[i],std::max(l,from)-from,std::min(r,to)-from,emit);\n\
    \            from=to;\n        }\n    }\n    template<class Emit>\n    void visit_packed_slice(int\
    \ l,int r,Emit&& emit)const{\n        assert(0<=l&&l<=r&&r<=length);\n       \
    \ if(l==r)return;\n#if EEZ_BV_STATIC_INDEX\n        if(read_index){\n        \
    \    for(int p=l;p<r;){\n                const int width=std::min(64-(p&63),r-p);\n\
    \                emit(read_index[p>>6].bits>>(p&63),width);\n                p+=width;\n\
    \            }\n            return;\n        }\n#endif\n        visit_packed_subtree(root,l,r,emit);\n\
    \    }\n    static u64 mask(int k) { return k == 64 ? ~u64(0) : (u64(1) << k)\
    \ - 1; }\n    static int pc(u64 x) {\n#if (defined(__GNUC__) || defined(__clang__))\
    \ && \\\n    !(defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__)\
    \ && !defined(__POPCNT__))\n        return __builtin_popcountll(x);\n#else\n \
    \       // Generic GCC x86 otherwise calls __popcountdi2 for each leaf word.\n\
    \        x -= (x >> 1) & 0x5555555555555555ull;\n        x = (x & 0x3333333333333333ull)\
    \ + ((x >> 2) & 0x3333333333333333ull);\n        x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;\n\
    \        return int((x * 0x0101010101010101ull) >> 56);\n#endif\n    }\n    void\
    \ prefetch(int p) const noexcept {\n#if EEZ_BV_PREFETCH && (defined(__GNUC__)\
    \ || defined(__clang__))\n        if (p < 0) { __builtin_prefetch(&leaves[~p],0,3);\
    \ __builtin_prefetch(leaves[~p].ones,0,3); }\n        else __builtin_prefetch(pool[p].sizes,0,3);\n\
    #else\n        (void)p;\n#endif\n    }\n    int size_of(int p) const { return\
    \ p < 0 ? leaves[~p].count : pool[p].sizes[pool[p].count-1]; }\n    int ones_of(int\
    \ p) const { return p < 0 ? leaf_total(leaves[~p]) : pool[p].ones[pool[p].count-1];\
    \ }\n    int alloc_leaf() {\n        int i;\n        if (free_leaf >= 0) { i =\
    \ free_leaf; free_leaf = leaves[i].count; leaves[i] = Leaf{}; }\n        else\
    \ { i = int(leaves.size()); leaves.emplace_back(); leaves[i] = Leaf{}; }\n   \
    \     return ~i;\n    }\n    int alloc_node() {\n        int p;\n        if (free_node\
    \ >= 0) { p = free_node; free_node = pool[p].child[0]; }\n        else { p = int(pool.size());\
    \ pool.emplace_back(); }\n        return p;\n    }\n    void release(int p) {\n\
    \        if (p < 0) { leaves[~p].count = free_leaf; free_leaf = ~p; }\n      \
    \  else { pool[p].child[0] = free_node; free_node = p; }\n    }\n    static void\
    \ leaf_counts(Leaf& a) {\n        int sum = 0;\n        for (int j = 0; j < WORDS;\
    \ ++j) { sum += pc(a.words[j]); if ((j+1)%GROUP == 0 || j+1 == WORDS) a.ones[j/GROUP]\
    \ = std::uint16_t(sum); }\n    }\n    void inner_counts(int p) {\n        auto&\
    \ a = pool[p]; int s = 0, o = 0;\n        for (int i = 0; i < a.count; ++i) {\n\
    \            s += size_of(a.child[i]); o += ones_of(a.child[i]);\n           \
    \ a.sizes[i] = s; a.ones[i] = o;\n        }\n        for (int i = a.count; i <\
    \ FANOUT; ++i) { a.sizes[i] = INT_MAX; a.ones[i] = o; }\n    }\n    static int\
    \ locate(const Node& a, int k) {\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\
    \ && EEZ_BV_SEARCH == 0\n        const auto key = _mm256_set1_epi32(k);\n    \
    \    u64 bits = 0;\n        for (int j = 0; j < FANOUT; j += 8) {\n          \
    \  auto v = _mm256_cmpgt_epi32(_mm256_load_si256(reinterpret_cast<const __m256i*>(a.sizes+j)),key);\n\
    \            bits |= u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(v))))\
    \ << j;\n        }\n        int i;\n#if defined(__GNUC__) || defined(__clang__)\n\
    \        i = bits ? __builtin_ctzll(bits) : FANOUT;\n#else\n        i = 0; while\
    \ (i < FANOUT && !(bits & (u64(1) << i))) ++i;\n#endif\n        return i < a.count\
    \ ? i : a.count-1;\n#elif defined(__SSE2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SEARCH\
    \ == 0\n        const auto key = _mm_set1_epi32(k);\n        // The last comparison\
    \ is optional: if k is at the subtree end,\n        // the public clamp chooses\
    \ the last live child anyway.\n        u64 bits = u64(1) << (FANOUT-1);\n    \
    \    for (int j = 0; j < FANOUT; j += 4) {\n            const auto v = _mm_cmpgt_epi32(_mm_load_si128(reinterpret_cast<const\
    \ __m128i*>(a.sizes+j)),key);\n            bits |= u64(unsigned(_mm_movemask_ps(_mm_castsi128_ps(v))))\
    \ << j;\n        }\n#if defined(__GNUC__) || defined(__clang__)\n        const\
    \ int i = __builtin_ctzll(bits);\n#else\n        const int i = pc((bits&-bits)-1);\n\
    #endif\n        return std::min(i,a.count-1);\n#else\n        int i = 0;\n   \
    \     for (int step = FANOUT/2; step; step >>= 1) i += step*int(a.sizes[i+step-1]\
    \ <= k);\n        i += int(a.sizes[i] <= k); return i < a.count ? i : a.count-1;\n\
    #endif\n    }\n    static std::pair<int,int> locate_two(const Node& a,int l,int\
    \ r){\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n        auto kl=_mm256_set1_epi32(l),kr=_mm256_set1_epi32(r);u64\
    \ bl=0,br=0;\n        for(int j=0;j<FANOUT;j+=8){auto v=_mm256_load_si256(reinterpret_cast<const\
    \ __m256i*>(a.sizes+j));bl|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,kl)))))<<j;br|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,kr)))))<<j;}\n\
    #if defined(__GNUC__) || defined(__clang__)\n        int i=bl?__builtin_ctzll(bl):FANOUT,j=br?__builtin_ctzll(br):FANOUT;\n\
    #else\n        int i=bl?pc((bl&-bl)-1):FANOUT,j=br?pc((br&-br)-1):FANOUT;\n#endif\n\
    \        return {std::min(i,a.count-1),std::min(j,a.count-1)};\n#else\n      \
    \  return {locate(a,l),locate(a,r)};\n#endif\n    }\n    template<bool One>\n\
    \    static int select_count(int size,int ones) {\n        return One ? ones :\
    \ size-ones;\n    }\n    static int trailing_one(u64 word) {\n        assert(word);\n\
    #if defined(__GNUC__) || defined(__clang__)\n        return __builtin_ctzll(word);\n\
    #else\n        return pc((word & (u64(0)-word))-1);\n#endif\n    }\n    static\
    \ int select_word(u64 word,int k) {\n        // At least k+1 bits are set. Therefore\
    \ k<64 and the selected mask is nonzero.\n#if defined(__BMI2__) && defined(__x86_64__)\
    \ && !defined(EEZ_NO_SIMD)\n        return trailing_one(_pdep_u64(u64(1)<<k,word));\n\
    #else\n        // Count each byte, then form bytewise inclusive prefix sums.\n\
    \        u64 counts = word-((word>>1)&0x5555555555555555ull);\n        counts\
    \ = (counts&0x3333333333333333ull)+((counts>>2)&0x3333333333333333ull);\n    \
    \    counts = (counts+(counts>>4))&0x0f0f0f0f0f0f0f0full;\n        const u64 prefix\
    \ = counts*0x0101010101010101ull;\n        const u64 target = u64(k+1)*0x0101010101010101ull;\n\
    \        // 128+prefix-target stays in [64,192] per byte: no inter-byte borrow.\n\
    \        const int shift = trailing_one(((prefix|0x8080808080808080ull)-target)&0x8080808080808080ull)&~7;\n\
    \        k -= int(((prefix<<8)>>shift)&255);\n        word >>= shift;\n      \
    \  while(k-- > 0)word &= word-1;\n        return shift+trailing_one(word);\n#endif\n\
    \    }\n    template<bool One>\n    static int select_child(const Node& a,int\
    \ k){\n        int l=0,r=a.count-1;\n        // Use only live counts: inactive\
    \ one prefixes can be stale after an edit.\n        while(l<r){\n            const\
    \ int m=l+(r-l)/2;\n            if(select_count<One>(a.sizes[m],a.ones[m])<=k)l=m+1;\n\
    \            else r=m;\n        }\n        return l;\n    }\n    static void add_leaf_ones(Leaf&\
    \ a,int first,int delta){\n        int i=first;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\
    \ && EEZ_BV_LEAF_SIMD\n        i=first&~15;\n        for(;i+16<=GROUPS;i+=16){\n\
    \            auto ix=_mm256_setr_epi16(i,i+1,i+2,i+3,i+4,i+5,i+6,i+7,i+8,i+9,i+10,i+11,i+12,i+13,i+14,i+15);\n\
    \            auto m=_mm256_cmpgt_epi16(ix,_mm256_set1_epi16(first-1));\n     \
    \       auto q=reinterpret_cast<__m256i*>(a.ones+i);_mm256_storeu_si256(q,_mm256_add_epi16(_mm256_loadu_si256(q),_mm256_and_si256(m,_mm256_set1_epi16(delta))));\n\
    \        }\n        i=std::max(i,first);\n#endif\n        for(;i<GROUPS;++i)a.ones[i]=std::uint16_t(a.ones[i]+delta);\n\
    \    }\n    static int leaf_rank_flat(const Leaf& a, int k) {\n        int j =\
    \ k >> 6, bits = k & 63, group = j/GROUP;\n        int sum = group ? a.ones[group-1]\
    \ : 0;\n        for (int w = group*GROUP; w < j; ++w) sum += pc(a.words[w]);\n\
    \        return sum + (bits ? pc(a.words[j] & mask(bits)) : 0);\n    }\n    static\
    \ bool leaf_access(const Leaf& a,int k) {\n#if EEZ_BV_BUFFER > 0\n        for\
    \ (int i = a.edit_count-1; i >= 0; --i) {\n            unsigned e = a.edits[i];\
    \ int pos = e & 65535, op = (e >> 18) & 3;\n            if (op == 0) { if (k ==\
    \ pos) return (e >> 16) & 1; k -= k > pos; }\n            else if (op == 1) k\
    \ += k >= pos;\n            else if (k == pos) return (e >> 16) & 1;\n       \
    \ }\n#endif\n        return (a.words[k >> 6] >> (k & 63)) & 1;\n    }\n    static\
    \ int leaf_rank(const Leaf& a,int k) {\n        int delta = 0;\n#if EEZ_BV_BUFFER\
    \ > 0\n        for (int i = a.edit_count-1; i >= 0; --i) {\n            unsigned\
    \ e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;\n            if (pos\
    \ < k) {\n                if (op == 0) { --k; delta += (e >> 16) & 1; }\n    \
    \            else if (op == 1) { ++k; delta -= (e >> 17) & 1; }\n            \
    \    else delta += int((e >> 16) & 1)-int((e >> 17) & 1);\n            }\n   \
    \     }\n#endif\n        return delta+leaf_rank_flat(a,k);\n    }\n    static\
    \ int leaf_total(const Leaf& a) {\n        int total = a.ones[GROUPS-1];\n#if\
    \ EEZ_BV_BUFFER > 0\n        for (int i = 0; i < a.edit_count; ++i) {\n      \
    \      unsigned e = a.edits[i]; total += int((e >> 16) & 1)-int((e >> 17) & 1);\n\
    \        }\n#endif\n        return total;\n    }\n    static std::pair<int,int>\
    \ leaf_pair(const Leaf& a,int l,int r) {\n        int dl = 0, dr = 0;\n#if EEZ_BV_BUFFER\
    \ > 0\n        for (int i = a.edit_count-1; i >= 0; --i) {\n            unsigned\
    \ e = a.edits[i]; int p = e & 65535, op = (e >> 18) & 3;\n            int left\
    \ = p < l, right = p < r;\n            int old = (e >> 17) & 1, bit = (e >> 16)\
    \ & 1;\n            if (op == 0) { dl += left*bit; dr += right*bit; l -= left;\
    \ r -= right; }\n            else if (op == 1) { dl -= left*old; dr -= right*old;\
    \ l += left; r += right; }\n            else { dl += left*(bit-old); dr += right*(bit-old);\
    \ }\n        }\n#endif\n        int first = leaf_rank_flat(a,l), last;\n     \
    \   if (l == r) last = first;\n        else if ((l >> 6) == ((r-1) >> 6)) last\
    \ = first+pc((a.words[l >> 6] >> (l & 63)) & mask(r-l));\n        else last =\
    \ leaf_rank_flat(a,r);\n        return {first+dl,last+dr};\n    }\n    template<bool\
    \ One>\n    static int leaf_select(const Leaf& a,int k) {\n#if EEZ_BV_BUFFER >\
    \ 0\n        if(a.edit_count){\n            // Search logical ranks without materializing\
    \ the edit journal.\n            int l=0,r=a.count-1;\n            while(l<r){\n\
    \                const int m=l+(r-l)/2, end=m+1;\n                if(select_count<One>(end,leaf_rank(a,end))<=k)l=m+1;\n\
    \                else r=m;\n            }\n            return l;\n        }\n\
    #endif\n        const int words=(a.count+63)/64;\n        int l=0,r=(words-1)/GROUP;\n\
    \        // A tested midpoint is never the final group, so its bits are all live.\n\
    \        while(l<r){\n            const int m=l+(r-l)/2;\n            if(select_count<One>((m+1)*GROUP*64,a.ones[m])<=k)l=m+1;\n\
    \            else r=m;\n        }\n        int j=l*GROUP;\n        if(l)k-=select_count<One>(j*64,a.ones[l-1]);\n\
    \        const int end=std::min(words,j+GROUP);\n        for(;j<end;++j){\n  \
    \          u64 word=One?a.words[j]:~a.words[j];\n            if(j+1==words&&(a.count&63))word&=mask(a.count&63);\n\
    \            const int count=pc(word);\n            if(k<count)return j*64+select_word(word,k);\n\
    \            k-=count;\n        }\n        assert(false); // The chosen group\
    \ contains the requested occurrence.\n        return -1;\n    }\n    template<bool\
    \ One>\n    int select_impl(int k) const {\n        const int count=select_count<One>(length,total_ones);\n\
    \        if(k<0||k>=count)return -1;\n        if(count==length)return k;\n   \
    \     int p=root,offset=0;\n        while(p>=0){\n            const auto& a=pool[p];\n\
    \            const int i=select_child<One>(a,k);\n            if(i){\n       \
    \         const int preceding=a.sizes[i-1];\n                offset+=preceding;k-=select_count<One>(preceding,a.ones[i-1]);\n\
    \            }\n            p=a.child[i];prefetch(p);\n        }\n        const\
    \ int local=leaf_select<One>(leaves[~p],k);\n        assert(local>=0);\n     \
    \   return offset+local;\n    }\n    static std::pair<bool,int> leaf_access_rank(const\
    \ Leaf& a,int k) {\n#if EEZ_BV_BUFFER > 0\n        auto q = leaf_pair(a,k,k+1);\
    \ return {q.first != q.second,q.first};\n#else\n        return {leaf_access(a,k),leaf_rank_flat(a,k)};\n\
    #endif\n    }\n#if EEZ_BV_BUFFER > 0\n    // Materialize the journal by copying\
    \ unchanged bit ranges once, rather\n    // than shifting the whole leaf separately\
    \ for every buffered operation.\n    static void flush_leaf(Leaf& a) {\n     \
    \   if (!a.edit_count) return;\n        struct Run { int start, length; } runs[2*EEZ_BV_BUFFER+3];\n\
    \        int base_count = a.count;\n        for (int i = 0; i < a.edit_count;\
    \ ++i) { int op = (a.edits[i] >> 18) & 3; base_count += int(op == 1)-int(op ==\
    \ 0); }\n        int nr = 1; runs[0] = {0,base_count};\n        auto erase_at\
    \ = [&](int position) {\n            int r = 0, offset = position;\n         \
    \   while (r < nr && offset >= runs[r].length) { offset -= runs[r].length; ++r;\
    \ }\n            assert(r < nr);\n            Run old = runs[r];\n           \
    \ if (old.length == 1) { std::memmove(runs+r,runs+r+1,std::size_t(nr-r-1)*sizeof(Run));\
    \ --nr; }\n            else if (!offset) { if (old.start >= 0) ++runs[r].start;\
    \ --runs[r].length; }\n            else if (offset+1 == old.length) --runs[r].length;\n\
    \            else {\n                std::memmove(runs+r+2,runs+r+1,std::size_t(nr-r-1)*sizeof(Run));\
    \ ++nr;\n                runs[r] = {old.start,offset};\n                runs[r+1]\
    \ = {old.start+offset+1,old.length-offset-1};\n            }\n        };\n   \
    \     auto insert_at = [&](int position,bool bit) {\n            int r = 0, offset\
    \ = position;\n            while (r < nr && offset >= runs[r].length) { offset\
    \ -= runs[r].length; ++r; }\n            if (r == nr || !offset) {\n         \
    \       std::memmove(runs+r+1,runs+r,std::size_t(nr-r)*sizeof(Run));\n       \
    \         runs[r] = {bit ? -2 : -1,1}; ++nr;\n            } else {\n         \
    \       Run old = runs[r];\n                std::memmove(runs+r+3,runs+r+1,std::size_t(nr-r-1)*sizeof(Run));\
    \ nr += 2;\n                runs[r] = {old.start,offset}; runs[r+1] = {bit ? -2\
    \ : -1,1};\n                runs[r+2] = {old.start+offset,old.length-offset};\n\
    \            }\n        };\n        for (int i = 0; i < a.edit_count; ++i) {\n\
    \            unsigned e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;\n\
    \            if (op != 0) erase_at(pos);\n            if (op != 1) insert_at(pos,(e\
    \ >> 16) & 1);\n        }\n        u64 out[WORDS]{}; int dst = 0;\n        for\
    \ (int i = 0; i < nr; ++i) {\n            auto run = runs[i];\n            if\
    \ (run.start < 0) { if (run.start == -2) out[dst >> 6] |= u64(1) << (dst & 63);\
    \ dst += run.length; continue; }\n            int src = run.start, remaining =\
    \ run.length;\n            while (remaining) {\n                int count = std::min(64-(dst\
    \ & 63),remaining), word = src >> 6, shift = src & 63;\n                u64 bits\
    \ = a.words[word] >> shift;\n                if (shift && word+1 < WORDS) bits\
    \ |= a.words[word+1] << (64-shift);\n                out[dst >> 6] |= (bits &\
    \ mask(count)) << (dst & 63);\n                dst += count; src += count; remaining\
    \ -= count;\n            }\n        }\n        assert(dst == a.count);\n     \
    \   std::memcpy(a.words,out,sizeof(out)); a.edit_count = 0; leaf_counts(a);\n\
    \    }\n    static void record_edit(Leaf& a,int pos,int op,bool old,bool bit)\
    \ {\n        a.edits[a.edit_count++] = unsigned(pos) | (unsigned(bit) << 16) |\
    \ (unsigned(old) << 17) | (unsigned(op) << 18);\n        if (a.edit_count == EEZ_BV_BUFFER)\
    \ flush_leaf(a);\n    }\n#endif\n#if EEZ_BV_RANGE_UPDATE\n    static void adjust_range(Node&\
    \ a,int first,int last,int ds,int d1) {\n        if(first==last || (!ds&&!d1))return;\n\
    #if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n        alignas(32) static constexpr\
    \ auto masks=[](){\n            std::array<std::array<int,8>,9> out{};\n     \
    \       for(int i=0;i<=8;++i)for(int j=i;j<8;++j)out[i][j]=-1;\n            return\
    \ out;\n        }();\n        for(int j=first&~7;j<last;j+=8){\n            int\
    \ lo=std::max(0,first-j),hi=std::min(8,last-j);\n            auto m=_mm256_xor_si256(_mm256_load_si256(reinterpret_cast<const\
    \ __m256i*>(masks[lo].data())),_mm256_load_si256(reinterpret_cast<const __m256i*>(masks[hi].data())));\n\
    \            if(ds){auto q=reinterpret_cast<__m256i*>(a.sizes+j);_mm256_store_si256(q,_mm256_add_epi32(_mm256_load_si256(q),_mm256_and_si256(m,_mm256_set1_epi32(ds))));}\n\
    \            if(d1){auto q=reinterpret_cast<__m256i*>(a.ones+j);_mm256_store_si256(q,_mm256_add_epi32(_mm256_load_si256(q),_mm256_and_si256(m,_mm256_set1_epi32(d1))));}\n\
    \        }\n#else\n        for(int j=first;j<last;++j){a.sizes[j]+=ds;a.ones[j]+=d1;}\n\
    #endif\n    }\n    static void adjust(Node& a,int first,int ds,int d1){adjust_range(a,first,a.count,ds,d1);}\n\
    #else\n    static void adjust(Node& a, int first, int ds, int d1) {\n#if defined(__AVX2__)\
    \ && !defined(EEZ_NO_SIMD)\n        const auto begin = _mm256_set1_epi32(first-1),\
    \ end = _mm256_set1_epi32(a.count);\n        for (int j = first & ~7; j < a.count;\
    \ j += 8) {\n            auto ix = _mm256_setr_epi32(j,j+1,j+2,j+3,j+4,j+5,j+6,j+7);\n\
    \            auto m = _mm256_and_si256(_mm256_cmpgt_epi32(ix,begin), _mm256_cmpgt_epi32(end,ix));\n\
    \            auto s = reinterpret_cast<__m256i*>(a.sizes+j);\n            auto\
    \ o = reinterpret_cast<__m256i*>(a.ones+j);\n            if (ds) _mm256_store_si256(s,_mm256_add_epi32(_mm256_load_si256(s),_mm256_and_si256(m,_mm256_set1_epi32(ds))));\n\
    \            if (d1) _mm256_store_si256(o,_mm256_add_epi32(_mm256_load_si256(o),_mm256_and_si256(m,_mm256_set1_epi32(d1))));\n\
    \        }\n#else\n        for (int i = first; i < a.count; ++i) { a.sizes[i]\
    \ += ds; a.ones[i] += d1; }\n#endif\n    }\n#endif\n    static void insert_plain(Leaf&\
    \ a,int k,bool bit) {\n        int j = k >> 6, b = k & 63, limit = (a.count+64)/64;\n\
    \        int total = a.ones[GROUPS-1]+int(bit);\n        u64 w = a.words[j];\n\
    \        a.words[j] = (w & mask(b)) | ((w & ~mask(b)) << 1) | (u64(bit) << b);\n\
    \        u64 carry = w >> 63;\n        if ((j+1)%GROUP == 0) a.ones[j/GROUP] =\
    \ std::uint16_t(a.ones[j/GROUP]+int(bit)-int(carry));\n        int i = j+1;\n\
    #if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SIMD_SHIFT\n        if\
    \ constexpr(GROUP == 4) {\n            for (; i < limit && (i & 3); ++i) {\n \
    \               u64 old = a.words[i]; a.words[i] = (old << 1) | carry; carry =\
    \ old >> 63;\n                if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));\n\
    \            }\n            for (; i+4 <= limit; i += 4) {\n                auto\
    \ p = reinterpret_cast<__m256i*>(a.words+i);\n                auto old = _mm256_load_si256(p);\n\
    \                auto incoming = _mm256_srli_epi64(_mm256_permute4x64_epi64(old,0x90),63);\n\
    \                incoming = _mm256_blend_epi32(incoming,_mm256_set_epi64x(0,0,0,carry),0x03);\n\
    \                u64 next = a.words[i+3] >> 63;\n                _mm256_store_si256(p,_mm256_or_si256(_mm256_slli_epi64(old,1),incoming));\n\
    \                carry = next; a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));\n\
    \            }\n        }\n#endif\n        for (; i < limit; ++i) {\n        \
    \    u64 old = a.words[i]; a.words[i] = (old << 1) | carry; carry = old >> 63;\n\
    \            if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));\n\
    \        }\n        for (int g = limit/GROUP; g < GROUPS; ++g) a.ones[g] = std::uint16_t(total);\n\
    \        ++a.count;\n    }\n    static void erase_plain(Leaf& a,int k,bool bit)\
    \ {\n        int j = k >> 6, b = k & 63, limit = (a.count+63)/64;\n        int\
    \ total = a.ones[GROUPS-1]-int(bit);\n        u64 w = a.words[j], incoming = j+1\
    \ < limit ? a.words[j+1]&1 : 0;\n        a.words[j] = (w & mask(b)) | (b == 63\
    \ ? 0 : (w >> (b+1)) << b) | (incoming << 63);\n        if ((j+1)%GROUP == 0)\
    \ a.ones[j/GROUP] = std::uint16_t(a.ones[j/GROUP]+int(incoming)-int(bit));\n \
    \       int i = j+1;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SIMD_SHIFT\n\
    \        if constexpr(GROUP == 4) {\n            for (; i < limit && (i & 3);\
    \ ++i) {\n                u64 next = i+1 < limit ? a.words[i+1]&1 : 0;\n     \
    \           a.words[i] = (a.words[i] >> 1) | (next << 63);\n                if\
    \ ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));\n\
    \            }\n            for (; i+4 <= limit; i += 4) {\n                auto\
    \ p = reinterpret_cast<__m256i*>(a.words+i);\n                auto old = _mm256_load_si256(p);\
    \ u64 next = i+4 < limit ? a.words[i+4]&1 : 0;\n                auto carries =\
    \ _mm256_slli_epi64(_mm256_permute4x64_epi64(old,0xf9),63);\n                carries\
    \ = _mm256_blend_epi32(carries,_mm256_set_epi64x(next << 63,0,0,0),0xc0);\n  \
    \              _mm256_store_si256(p,_mm256_or_si256(_mm256_srli_epi64(old,1),carries));\n\
    \                a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));\n\
    \            }\n        }\n#endif\n        for (; i < limit; ++i) {\n        \
    \    u64 next = i+1 < limit ? a.words[i+1]&1 : 0;\n            a.words[i] = (a.words[i]\
    \ >> 1) | (next << 63);\n            if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));\n\
    \        }\n        for (int g = limit/GROUP; g < GROUPS; ++g) a.ones[g] = std::uint16_t(total);\n\
    \        --a.count;\n    }\n    std::pair<bool,int> replace(int p,int k,bool bit)\
    \ {\n        if (p < 0) {\n            auto& a = leaves[~p];\n#if EEZ_BV_BUFFER\
    \ > 0\n            auto q = leaf_access_rank(a,k); bool old = q.first; int rank\
    \ = q.second;\n            if (old != bit) record_edit(a,k,2,old,bit);\n     \
    \       return {old,rank};\n#else\n            int j = k >> 6;\n            bool\
    \ old = (a.words[j] >> (k&63)) & 1; int rank = leaf_rank(a,k);\n            if\
    \ (old != bit) {\n                a.words[j] ^= u64(1) << (k&63);\n          \
    \      add_leaf_ones(a,j/GROUP,int(bit)-int(old));\n            }\n          \
    \  return {old,rank};\n#endif\n        }\n        auto& a = pool[p]; int i = locate(a,k),\
    \ o = i ? a.ones[i-1] : 0;\n        auto result = replace(a.child[i],k-(i ? a.sizes[i-1]\
    \ : 0),bit);\n        if (result.first != bit) adjust(a,i,0,int(bit)-int(result.first));\n\
    \        result.second += o; return result;\n    }\n    // Returns whether a split\
    \ occurred; sibling handles may be negative.\n    bool ins(int p,int k,bool bit,int&\
    \ rank,int& sibling) {\n        if (p < 0) {\n            auto& a = leaves[~p];\n\
    #if EEZ_BV_BUFFER > 0\n            if (a.count == CAP) flush_leaf(a);\n      \
    \      else if (a.edit_count || !((!bit && !a.ones[GROUPS-1]) || (bit && a.ones[GROUPS-1]\
    \ == a.count))) {\n                rank += leaf_rank(a,k); ++a.count; record_edit(a,k,0,false,bit);\
    \ return false;\n            }\n#endif\n            if (a.count < CAP) {\n   \
    \             if (!bit && !a.ones[GROUPS-1]) { ++a.count; return false; }\n  \
    \              if (bit && a.ones[GROUPS-1] == a.count) {\n                   \
    \ rank += k; int j = a.count >> 6;\n                    a.words[j] |= u64(1) <<\
    \ (a.count & 63);\n                    add_leaf_ones(a,j/GROUP,1);\n         \
    \           ++a.count; return false;\n                }\n            }\n     \
    \       rank += leaf_rank(a,k);\n            int len = a.count, j = k >> 6, b\
    \ = k & 63; u64 carry = u64(bit);\n            if (len < CAP) { insert_plain(a,k,bit);\
    \ return false; }\n            u64 w[WORDS+1]{};\n            for (int i = 0;\
    \ i < WORDS; ++i) w[i] = a.words[i];\n            for (int i = j; i < WORDS+1;\
    \ ++i) {\n                u64 old = w[i];\n                if (i == j) w[i] =\
    \ (old & mask(b)) | ((old & ~mask(b)) << 1) | (carry << b);\n                else\
    \ w[i] = (old << 1) | carry;\n                carry = old >> 63;\n           \
    \ }\n            int q = alloc_leaf(); // May move the leaf arena: reacquire both\
    \ leaves.\n            auto& left = leaves[~p]; auto& right = leaves[~q];\n  \
    \          for (int i = 0; i < WORDS; ++i) { left.words[i] = i < HALF ? w[i] :\
    \ 0; right.words[i] = i < WORDS-HALF+1 ? w[i+HALF] : 0; }\n            left.count\
    \ = HALF*64; right.count = CAP+1-HALF*64;\n#if EEZ_BV_BUFFER > 0\n           \
    \ left.edit_count = right.edit_count = 0;\n#endif\n            leaf_counts(left);\
    \ leaf_counts(right);\n            sibling = q; return true;\n        }\n    \
    \    int i = locate(pool[p],k), offset = i ? pool[p].sizes[i-1] : 0;\n       \
    \ rank += i ? pool[p].ones[i-1] : 0;\n        int q;\n        if (!ins(pool[p].child[i],k-offset,bit,rank,q))\
    \ { adjust(pool[p],i,1,int(bit)); return false; }\n        int children[FANOUT+1],\
    \ count = pool[p].count;\n        for (int j = 0; j <= i; ++j) children[j] = pool[p].child[j];\n\
    \        children[i+1] = q;\n        for (int j = i+1; j < count; ++j) children[j+1]\
    \ = pool[p].child[j];\n        if (count < FANOUT) {\n            pool[p].count\
    \ = count+1;\n            for (int j = 0; j <= count; ++j) pool[p].child[j] =\
    \ children[j];\n            inner_counts(p); return false;\n        }\n      \
    \  sibling = alloc_node(); pool[p].count = FANOUT/2; pool[sibling].count = FANOUT/2+1;\n\
    \        for (int j = 0; j < FANOUT/2; ++j) pool[p].child[j] = children[j];\n\
    \        for (int j = 0; j < FANOUT/2+1; ++j) pool[sibling].child[j] = children[j+FANOUT/2];\n\
    \        inner_counts(p); inner_counts(sibling); return true;\n    }\n    // Empty\
    \ nodes are removed by their parent, keeping live leaves at equal depth.\n   \
    \ bool del(int p,int k,int& rank,bool& bit) {\n        if (p < 0) {\n        \
    \    auto& a = leaves[~p];\n#if EEZ_BV_BUFFER > 0\n            if (a.edit_count\
    \ || (a.ones[GROUPS-1] && a.ones[GROUPS-1] != a.count)) {\n                auto\
    \ q = leaf_access_rank(a,k); rank += q.second; bit = q.first; --a.count; record_edit(a,k,1,bit,false);\
    \ return a.count == 0;\n            }\n#endif\n            if (!a.ones[GROUPS-1])\
    \ { bit = false; return --a.count == 0; }\n            if (a.ones[GROUPS-1] ==\
    \ a.count) {\n                bit = true; rank += k; --a.count; int j = a.count\
    \ >> 6;\n                a.words[j] &= ~(u64(1) << (a.count & 63));\n        \
    \        add_leaf_ones(a,j/GROUP,-1);\n                return a.count == 0;\n\
    \            }\n            rank += leaf_rank(a,k); bit = (a.words[k >> 6] >>\
    \ (k & 63)) & 1;\n            erase_plain(a,k,bit); return a.count == 0;\n   \
    \     }\n        auto& a = pool[p]; int i = locate(a,k); rank += i ? a.ones[i-1]\
    \ : 0;\n        if (!del(a.child[i],k-(i ? a.sizes[i-1] : 0),rank,bit)) { adjust(a,i,-1,-int(bit));\
    \ return false; }\n        release(a.child[i]);\n        for (int j = i+1; j <\
    \ a.count; ++j) a.child[j-1] = a.child[j];\n        if (--a.count == 0) return\
    \ true;\n        inner_counts(p); return false;\n    }\n    struct PathStep {\
    \ int node, child; };\n    // Insert an already-split right sibling into an inner\
    \ node.\n    bool attach(int p,int i,int& sibling) {\n        int count = pool[p].count;\n\
    \        if (count < FANOUT) {\n            auto& a = pool[p];\n            std::memmove(a.child+i+2,a.child+i+1,std::size_t(count-i-1)*sizeof(int));\n\
    \            a.child[i+1] = sibling; ++a.count; inner_counts(p); return false;\n\
    \        }\n        int children[FANOUT+1];\n        std::memcpy(children,pool[p].child,std::size_t(i+1)*sizeof(int));\n\
    \        children[i+1] = sibling;\n        std::memcpy(children+i+2,pool[p].child+i+1,std::size_t(count-i-1)*sizeof(int));\n\
    \        sibling = alloc_node(); pool[p].count = FANOUT/2; pool[sibling].count\
    \ = FANOUT/2+1;\n        std::memcpy(pool[p].child,children,std::size_t(FANOUT/2)*sizeof(int));\n\
    \        std::memcpy(pool[sibling].child,children+FANOUT/2,std::size_t(FANOUT/2+1)*sizeof(int));\n\
    \        inner_counts(p); inner_counts(sibling); return true;\n    }\n#if EEZ_BV_RANGE_UPDATE\n\
    \    static void adjust_move(Node& a,int from,int to,bool old,bool bit){\n   \
    \     if(from<to){adjust_range(a,from,to,-1,-int(old));adjust_range(a,to,a.count,0,int(bit)-int(old));}\n\
    \        else if(to<from){adjust_range(a,to,from,1,int(bit));adjust_range(a,from,a.count,0,int(bit)-int(old));}\n\
    \        else adjust_range(a,from,a.count,0,int(bit)-int(old));\n    }\n#else\n\
    \    static void adjust_move(Node& a,int from,int to,bool old,bool bit) {\n#if\
    \ defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n        const auto f = _mm256_set1_epi32(from-1),\
    \ t = _mm256_set1_epi32(to-1);\n        const auto end = _mm256_set1_epi32(a.count);\n\
    \        for (int j = std::min(from,to) & ~7; j < a.count; j += 8) {\n       \
    \     auto ix = _mm256_setr_epi32(j,j+1,j+2,j+3,j+4,j+5,j+6,j+7);\n          \
    \  auto live = _mm256_cmpgt_epi32(end,ix);\n            auto fm = _mm256_and_si256(live,_mm256_cmpgt_epi32(ix,f));\n\
    \            auto tm = _mm256_and_si256(live,_mm256_cmpgt_epi32(ix,t));\n    \
    \        if (from != to) {\n                auto p = reinterpret_cast<__m256i*>(a.sizes+j);\n\
    \                _mm256_store_si256(p,_mm256_add_epi32(_mm256_load_si256(p),_mm256_sub_epi32(fm,tm)));\n\
    \            }\n            if (old || bit) {\n                auto p = reinterpret_cast<__m256i*>(a.ones+j);\n\
    \                auto d = _mm256_sub_epi32(_mm256_and_si256(fm,_mm256_set1_epi32(-int(old))),_mm256_and_si256(tm,_mm256_set1_epi32(-int(bit))));\n\
    \                _mm256_store_si256(p,_mm256_add_epi32(_mm256_load_si256(p),d));\n\
    \            }\n        }\n#else\n        for (int j = std::min(from,to); j <\
    \ a.count; ++j) {\n            a.sizes[j] += int(j >= to)-int(j >= from);\n  \
    \          a.ones[j] += int(bit && j >= to)-int(old && j >= from);\n        }\n\
    #endif\n    }\n#endif\npublic:\n    DynamicBitVector() = default;\n    DynamicBitVector(const\
    \ DynamicBitVector& other)\n        : leaves(other.leaves),pool(other.pool),root(other.root),free_leaf(other.free_leaf),free_node(other.free_node),length(other.length),total_ones(other.total_ones)\
    \ {\n#if EEZ_BV_STATIC_INDEX\n        if (other.read_index) {\n            std::size_t\
    \ count = (std::size_t(length)+63)/64;\n            read_index.reset(new StaticWord[count]);\
    \ std::memcpy(read_index.get(),other.read_index.get(),count*sizeof(StaticWord));\n\
    \        }\n#endif\n    }\n    DynamicBitVector& operator=(const DynamicBitVector&\
    \ b) { if (this != &b) { DynamicBitVector tmp(b); swap(tmp); } return *this; }\n\
    \    DynamicBitVector(DynamicBitVector&& b) noexcept { swap(b); }\n    DynamicBitVector&\
    \ operator=(DynamicBitVector&& b) noexcept { if (this != &b) { DynamicBitVector\
    \ tmp(std::move(b)); swap(tmp); } return *this; }\n    void swap(DynamicBitVector&\
    \ b) noexcept {\n#if EEZ_BV_STATIC_INDEX\n        read_index.swap(b.read_index);\n\
    #endif\n        using std::swap; swap(leaves,b.leaves); swap(pool,b.pool); swap(root,b.root);\n\
    \        swap(free_leaf,b.free_leaf); swap(free_node,b.free_node); swap(length,b.length);\
    \ swap(total_ones,b.total_ones);\n    }\n    int size() const { return length;\
    \ }\n    bool empty() const { return length == 0; }\n    void clear() {\n#if EEZ_BV_STATIC_INDEX\n\
    \        read_index.reset();\n#endif\n        leaves.clear(); pool.clear(); root\
    \ = -1; free_leaf = free_node = -1; length = total_ones = 0; }\n    void reserve(int\
    \ n) { assert(n >= 0); leaves.reserve(std::size_t(n)/(HALF*64)+2); pool.reserve(std::size_t(n)/(HALF*64)/(FANOUT/2)+16);\
    \ }\n    std::vector<u64> export_packed(){return packed_copy(*this);}\n    void\
    \ discard_query_index(){\n#if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n\
    #endif\n    }\n    // Packed input is little-endian within each word; padding\
    \ bits are ignored.\n    void build_packed(const std::vector<u64>& words,int n){build_packed(words,n,true);}\n\
    \    void build_packed(const std::vector<u64>& words,int n,bool use_index) {\n\
    \        assert(n >= 0 && words.size() >= (std::size_t(n)+63)/64);\n        clear();\
    \ reserve(n); if (!n) return;\n        std::vector<int> layer; layer.reserve((std::size_t(n)+BUILD_BITS-1)/BUILD_BITS);\n\
    \        for (int pos = 0; pos < n;) {\n            int p = alloc_leaf(), len\
    \ = std::min(BUILD_BITS,n-pos); auto& leaf = leaves[~p];\n            leaf.count\
    \ = len; int count = (len+63)/64;\n            for (int j = 0; j < count; ++j)\
    \ leaf.words[j] = words[std::size_t(pos)/64+j];\n            if (len & 63) leaf.words[count-1]\
    \ &= mask(len & 63);\n            leaf_counts(leaf); layer.push_back(p); pos +=\
    \ len;\n        }\n        while (layer.size() > 1) {\n            std::vector<int>\
    \ next; next.reserve((layer.size()+FANOUT-1)/FANOUT);\n            for (std::size_t\
    \ i = 0; i < layer.size();) {\n                int p = alloc_node(), count = int(std::min<std::size_t>(FANOUT,layer.size()-i));\
    \ pool[p].count = count;\n                for (int j = 0; j < count; ++j) pool[p].child[j]\
    \ = layer[i+j];\n                inner_counts(p); next.push_back(p); i += count;\n\
    \            }\n            layer.swap(next);\n        }\n        root = layer[0];\
    \ length = n; total_ones = ones_of(root);\n#if EEZ_BV_STATIC_INDEX\n        if(use_index)index_packed(words.data());\n\
    #endif\n    }\n    void build(const std::vector<std::uint8_t>& a){build(a,true);}\n\
    \    void build(const std::vector<std::uint8_t>& a,bool use_index) {\n       \
    \ assert(a.size() <= std::size_t(INT_MAX));\n        clear(); reserve(int(a.size()));\
    \ if (a.empty()) return;\n        std::vector<int> layer; layer.reserve((a.size()+BUILD_BITS-1)/BUILD_BITS);\n\
    \        for (std::size_t pos = 0; pos < a.size();) {\n            int p = alloc_leaf(),\
    \ len = int(std::min<std::size_t>(BUILD_BITS,a.size()-pos)); auto& leaf = leaves[~p];\n\
    \            leaf.count = len; int j = 0;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n\
    \            for (; j+64 <= len; j += 64) {\n                const auto zero =\
    \ _mm256_setzero_si256();\n                auto lo = _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(a.data()+pos+j));\n                auto hi = _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(a.data()+pos+j+32));\n                auto l = std::uint32_t(~_mm256_movemask_epi8(_mm256_cmpeq_epi8(lo,zero)));\n\
    \                auto h = std::uint32_t(~_mm256_movemask_epi8(_mm256_cmpeq_epi8(hi,zero)));\n\
    \                leaf.words[j>>6] = u64(l) | (u64(h)<<32);\n            }\n  \
    \          for (; j < len; ++j) leaf.words[j>>6] |= u64(a[pos+j] != 0) << (j&63);\n\
    #else\n#if defined(__SSE2__) && !defined(EEZ_NO_SIMD)\n            const auto\
    \ zero = _mm_setzero_si128();\n            for (; j+64 <= len; j += 64) {\n  \
    \              u64 word = 0;\n                for (int i = 0; i < 64; i += 16)\
    \ {\n                    const auto bytes = _mm_loadu_si128(reinterpret_cast<const\
    \ __m128i*>(a.data()+pos+j+i));\n                    const auto eq = _mm_movemask_epi8(_mm_cmpeq_epi8(bytes,zero));\n\
    \                    word |= u64(unsigned(eq) ^ 0xffffu) << i;\n             \
    \   }\n                leaf.words[j>>6] = word;\n            }\n#else\n      \
    \      // Pack complete words in registers without read-modify-write\n       \
    \     // dependencies between individual bits.\n            for (; j+64 <= len;\
    \ j += 64) {\n                u64 word = 0;\n                for (int i = 0; i\
    \ < 64; ++i) word |= u64(a[pos+j+i] != 0) << i;\n                leaf.words[j>>6]\
    \ = word;\n            }\n#endif\n            if (j < len) {\n               \
    \ u64 word = 0;\n                for (int i = 0; j+i < len; ++i) word |= u64(a[pos+j+i]\
    \ != 0) << i;\n                leaf.words[j>>6] = word;\n            }\n#endif\n\
    \            leaf_counts(leaf); layer.push_back(p); pos += len;\n        }\n \
    \       while (layer.size() > 1) {\n            std::vector<int> next; next.reserve((layer.size()+FANOUT-1)/FANOUT);\n\
    \            for (std::size_t i = 0; i < layer.size();) {\n                int\
    \ p = alloc_node(), count = int(std::min<std::size_t>(FANOUT,layer.size()-i));\
    \ pool[p].count = count;\n                for (int j = 0; j < count; ++j) pool[p].child[j]\
    \ = layer[i+j];\n                inner_counts(p); next.push_back(p); i += count;\n\
    \            }\n            layer.swap(next);\n        }\n        root = layer[0];\
    \ length = int(a.size()); total_ones = ones_of(root);\n#if EEZ_BV_STATIC_INDEX\n\
    \        if(use_index)prepare_queries();\n#endif\n    }\n#if defined(__GNUC__)\
    \ || defined(__clang__)\n    __attribute__((always_inline)) inline\n#elif defined(_MSC_VER)\n\
    \    __forceinline\n#endif\n    std::pair<bool,int> access_rank(int k) const {\n\
    \        assert(0 <= k && k < size());\n        if (!total_ones) return {false,0};\n\
    \        if (total_ones == length) return {true,k};\n#if EEZ_BV_STATIC_INDEX\n\
    \        if (read_index) return indexed_access_rank(k);\n#endif\n        int p\
    \ = root, rank = 0;\n        while (p >= 0) {\n            const auto& a = pool[p];\
    \ int i = locate(a,k);\n            if (i) { k -= a.sizes[i-1]; rank += a.ones[i-1];\
    \ } p = a.child[i]; prefetch(p);\n        }\n        auto q = leaf_access_rank(leaves[~p],k);\
    \ q.second += rank; return q;\n    }\n    bool access(int k) const {\n       \
    \ assert(0 <= k && k < size());\n        if (!total_ones) return false;\n    \
    \    if (total_ones == length) return true;\n#if EEZ_BV_STATIC_INDEX\n       \
    \ if (read_index) return (read_index[k >> 6].bits >> (k & 63)) & 1;\n#endif\n\
    \        int p = root;\n        while (p >= 0) { const auto& a = pool[p]; int\
    \ i = locate(a,k); if (i) k -= a.sizes[i-1]; p = a.child[i]; prefetch(p); }\n\
    \        return leaf_access(leaves[~p],k);\n    }\n    int rank1(int k) const\
    \ {\n        assert(0 <= k && k <= size()); if (!k || !total_ones) return 0;\n\
    \        if (total_ones == length) return k;\n        if (k == length) return\
    \ total_ones;\n#if EEZ_BV_STATIC_INDEX\n        if (read_index) return indexed_rank(k);\n\
    #endif\n        int p = root, rank = 0;\n        while (p >= 0) { const auto&\
    \ a = pool[p]; int i = locate(a,k); if (i) { k -= a.sizes[i-1]; rank += a.ones[i-1];\
    \ } p = a.child[i]; prefetch(p); }\n        return rank+leaf_rank(leaves[~p],k);\n\
    \    }\n    int rank0(int k) const { return k-rank1(k); }\n#if defined(__GNUC__)\
    \ || defined(__clang__)\n    __attribute__((always_inline)) inline\n#elif defined(_MSC_VER)\n\
    \    __forceinline\n#endif\n    std::pair<int,int> rank1_pair(int l,int r) const\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        if (!total_ones)\
    \ return {0,0};\n        if (total_ones == length) return {l,r};\n#if EEZ_BV_STATIC_INDEX\n\
    \        if (read_index) return {indexed_rank(l),indexed_rank(r)};\n#endif\n \
    \       if (l == r) { int o = rank1(l); return {o,o}; }\n        if (r-l == 1)\
    \ { auto q = access_rank(l); return {q.second,q.second+int(q.first)}; }\n    \
    \    if (!l) return {0,rank1(r)};\n        if (r == length) return {rank1(l),total_ones};\n\
    \        int p = root, base = 0;\n        while (p >= 0) {\n            const\
    \ auto& a = pool[p]; int i = locate(a,l), j = r <= a.sizes[i] ? i : locate(a,r);\n\
    \            if (i != j) {\n                int ol = i ? a.ones[i-1] : 0, orr\
    \ = j ? a.ones[j-1] : 0;\n                l -= i ? a.sizes[i-1] : 0; r -= j ?\
    \ a.sizes[j-1] : 0;\n                int left = a.child[i], right = a.child[j];\n\
    \                while (left >= 0) {\n                    const auto& al = pool[left];\
    \ const auto& ar = pool[right];\n                    int il = locate(al,l), ir\
    \ = locate(ar,r);\n                    if (il) { l -= al.sizes[il-1]; ol += al.ones[il-1];\
    \ }\n                    if (ir) { r -= ar.sizes[ir-1]; orr += ar.ones[ir-1];\
    \ }\n                    left = al.child[il]; right = ar.child[ir]; prefetch(left);\
    \ prefetch(right);\n                }\n                return {base+ol+leaf_rank(leaves[~left],l),base+orr+leaf_rank(leaves[~right],r)};\n\
    \            }\n            if (i) { l -= a.sizes[i-1]; r -= a.sizes[i-1]; base\
    \ += a.ones[i-1]; }\n            p = a.child[i]; prefetch(p);\n        }\n   \
    \     auto q = leaf_pair(leaves[~p],l,r); q.first += base; q.second += base; return\
    \ q;\n    }\n    // Original position of the zero-based kth occurrence, or -1\
    \ if absent.\n    int select0(int k) const { return select_impl<false>(k); }\n\
    \    int select1(int k) const { return select_impl<true>(k); }\n    int count1(int\
    \ l,int r) const { auto q = rank1_pair(l,r); return q.second-q.first; }\n    std::pair<bool,int>\
    \ set_rank(int k,bool bit) {\n        assert(0 <= k && k < size());\n        if\
    \ (!total_ones && !bit) return {false,0};\n        if (total_ones == length &&\
    \ bit) return {true,k};\n#if EEZ_BV_STATIC_INDEX\n        if (read_index) { auto\
    \ q = indexed_access_rank(k); if (q.first == bit) return q; read_index.reset();\
    \ }\n#endif\n        PathStep path[16]; int depth = 0, p = root, local = k, rank\
    \ = 0;\n        while (p >= 0 && depth < 16) {\n            const auto& a = pool[p];\
    \ int i = locate(a,local);\n            path[depth++] = {p,i};\n            if\
    \ (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }\n            p = a.child[i];\
    \ prefetch(p);\n        }\n        std::pair<bool,int> result;\n        if (p\
    \ >= 0) result = replace(root,k,bit);\n        else {\n            result = replace(p,local,bit);\
    \ result.second += rank;\n            if (result.first != bit) for (int d = depth-1;\
    \ d >= 0; --d) adjust(pool[path[d].node],path[d].child,0,int(bit)-int(result.first));\n\
    \        }\n        total_ones += int(bit)-int(result.first); return result;\n\
    \    }\n    bool set(int k,bool bit) { return set_rank(k,bit).first; }\n    struct\
    \ MoveRanks { bool previous; int old_rank, new_rank; };\n    // Equivalent to\
    \ erase_rank(from), then insert_rank(to,bit). 'to' is\n    // an insertion position\
    \ after erasure. Fuse searches when no split/removal\n    // is needed; fall back\
    \ to the general operations for structural changes.\n    MoveRanks move_rank(int\
    \ from,int to,bool bit) {\n        assert(0 <= from && from < length && 0 <= to\
    \ && to < length);\n        if (!total_ones && !bit) return {false,0,0};\n   \
    \     if (total_ones == length && bit) return {true,from,to};\n        if (from\
    \ == to) { auto q = set_rank(from,bit); return {q.first,q.second,q.second}; }\n\
    #if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n#endif\n        struct Step\
    \ { int node, child; } left_path[16], right_path[16];\n        int left = root,\
    \ right = root, l = from, r = to, ol = 0, orr = 0, depth = 0;\n        while (left\
    \ >= 0) {\n            if (depth == 16) { auto q = erase_rank(from); int o = insert_rank(to,bit);\
    \ return {q.first,q.second,o}; }\n            const auto& a = pool[left]; const\
    \ auto& b = pool[right];\n            int i,j;\n#if EEZ_BV_MOVE_PAIR\n       \
    \     if(left==right){auto q=locate_two(a,l,r);i=q.first;j=q.second;}\n      \
    \      else\n#endif\n            {i=locate(a,l);j=locate(b,r);}\n            left_path[depth]\
    \ = {left,i}; right_path[depth] = {right,j}; ++depth;\n            if (i) { l\
    \ -= a.sizes[i-1]; ol += a.ones[i-1]; }\n            if (j) { r -= b.sizes[j-1];\
    \ orr += b.ones[j-1]; }\n            left = a.child[i]; right = b.child[j];\n\
    \        }\n        if (left != right && (leaves[~left].count == 1 || leaves[~right].count\
    \ == CAP)) {\n            auto q = erase_rank(from); int o = insert_rank(to,bit);\
    \ return {q.first,q.second,o};\n        }\n        bool old; del(left,l,ol,old);\n\
    \        if (left != right && from < to) { ++r; orr -= int(old); }\n        int\
    \ unused; [[maybe_unused]] bool split = ins(right,r,bit,orr,unused); assert(!split);\n\
    \        for (int d = 0; d < depth; ++d) {\n            auto a = left_path[d],\
    \ b = right_path[d];\n            if (a.node == b.node) {\n                if\
    \ (a.child != b.child || old != bit) adjust_move(pool[a.node],a.child,b.child,old,bit);\n\
    \            } else {\n                adjust(pool[a.node],a.child,-1,-int(old));\n\
    \                adjust(pool[b.node],b.child,1,int(bit));\n            }\n   \
    \     }\n        total_ones += int(bit)-int(old); return {old,ol,orr};\n    }\n\
    \    template<int WIDTH> void access_rank_batch(const int* indices,bool* bits,int*\
    \ ranks) const {\n        static_assert(WIDTH > 0); int nodes[WIDTH], offsets[WIDTH];\n\
    #if EEZ_BV_STATIC_INDEX\n        if (read_index) {\n            for (int j = 0;\
    \ j < WIDTH; ++j) { assert(0 <= indices[j] && indices[j] < size()); auto q = indexed_access_rank(indices[j]);\
    \ bits[j] = q.first; ranks[j] = q.second; }\n            return;\n        }\n\
    #endif\n        if (!total_ones || total_ones == length) {\n            bool bit\
    \ = total_ones != 0;\n            for (int j = 0; j < WIDTH; ++j) { assert(0 <=\
    \ indices[j] && indices[j] < size()); bits[j] = bit; ranks[j] = bit ? indices[j]\
    \ : 0; }\n            return;\n        }\n        for (int j = 0; j < WIDTH; ++j)\
    \ { assert(0 <= indices[j] && indices[j] < size()); nodes[j] = root; offsets[j]\
    \ = indices[j]; ranks[j] = 0; }\n        while (nodes[0] >= 0) {\n           \
    \ for (int j = 0; j < WIDTH; ++j) {\n                const auto& a = pool[nodes[j]];\
    \ int i = locate(a,offsets[j]);\n                if (i) { offsets[j] -= a.sizes[i-1];\
    \ ranks[j] += a.ones[i-1]; } nodes[j] = a.child[i]; prefetch(nodes[j]);\n    \
    \        }\n        }\n        for (int j = 0; j < WIDTH; ++j) { const auto& a\
    \ = leaves[~nodes[j]]; int k = offsets[j]; auto q = leaf_access_rank(a,k); bits[j]\
    \ = q.first; ranks[j] += q.second; }\n    }\n    // Optional after an update batch.\
    \ Const queries never allocate or mutate.\n    void prepare_queries() {\n#if EEZ_BV_STATIC_INDEX\n\
    \        if (read_index || !total_ones || total_ones == length) return;\n    \
    \    std::size_t count = (std::size_t(length)+63)/64;\n        std::unique_ptr<StaticWord[]>\
    \ next(new StaticWord[count]);\n        for (std::size_t i = 0; i < count; ++i)\
    \ next[i].bits = 0;\n        int offset = 0; collect_words(root,next.get(),offset);\
    \ assert(offset == length);\n        int rank = 0;\n        for (std::size_t i\
    \ = 0; i < count; ++i) { next[i].prefix = rank; rank += pc(next[i].bits); }\n\
    \        read_index = std::move(next);\n#endif\n    }\n    int insert_rank(int\
    \ k,bool bit) {\n        assert(0 <= k && k <= size()); assert(length < INT_MAX);\n\
    #if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n#endif\n        if (!length)\
    \ root = alloc_leaf();\n        PathStep path[16]; int depth = 0, p = root, local\
    \ = k, rank = 0, sibling;\n        while (p >= 0 && depth < 16) {\n          \
    \  const auto& a = pool[p]; int i = locate(a,local);\n            path[depth++]\
    \ = {p,i};\n            if (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }\n\
    \            p = a.child[i]; prefetch(p);\n        }\n        bool split;\n  \
    \      if (p >= 0) { rank = 0; split = ins(root,k,bit,rank,sibling); }\n     \
    \   else {\n            split = ins(p,local,bit,rank,sibling);\n            for\
    \ (int d = depth-1; d >= 0; --d) {\n                if (split) split = attach(path[d].node,path[d].child,sibling);\n\
    \                else adjust(pool[path[d].node],path[d].child,1,int(bit));\n \
    \           }\n        }\n        if (split) {\n            p = alloc_node();\
    \ pool[p].count = 2;\n            pool[p].child[0] = root; pool[p].child[1] =\
    \ sibling; inner_counts(p); root = p;\n        }\n        ++length; total_ones\
    \ += int(bit); return rank;\n    }\n    void insert(int k,bool bit) { (void)insert_rank(k,bit);\
    \ }\n    std::pair<bool,int> erase_rank(int k) {\n        assert(0 <= k && k <\
    \ size());\n#if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n#endif\n   \
    \     PathStep path[16]; int depth = 0, p = root, local = k, rank = 0; bool bit;\n\
    \        while (p >= 0 && depth < 16) {\n            const auto& a = pool[p];\
    \ int i = locate(a,local);\n            path[depth++] = {p,i};\n            if\
    \ (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }\n            p = a.child[i];\
    \ prefetch(p);\n        }\n        bool empty;\n        if (p >= 0) { rank = 0;\
    \ empty = del(root,k,rank,bit); }\n        else {\n            empty = del(p,local,rank,bit);\n\
    \            for (int d = depth-1; d >= 0; --d) {\n                auto& a = pool[path[d].node];\
    \ int i = path[d].child;\n                if (!empty) adjust(a,i,-1,-int(bit));\n\
    \                else {\n                    release(a.child[i]);\n          \
    \          std::memmove(a.child+i,a.child+i+1,std::size_t(a.count-i-1)*sizeof(int));\n\
    \                    empty = --a.count == 0;\n                    if (!empty)\
    \ inner_counts(path[d].node);\n                }\n            }\n        }\n \
    \       if (empty) { release(root); root = -1; }\n        else while (root >=\
    \ 0 && pool[root].count == 1) { int old = root; root = pool[old].child[0]; release(old);\
    \ }\n        --length; total_ones -= int(bit); return {bit,rank};\n    }\n   \
    \ bool erase(int k) { return erase_rank(k).first; }\n};\n\n\n// Read-only 4-ary\
    \ wavelet matrix, invalidated before any edit.\n#if !defined(__BMI2__) || !defined(__x86_64__)\
    \ || defined(EEZ_NO_SIMD)\nnamespace detail {\n// For a byte mask with k selected\
    \ positions there are just 2^k possible\n// outputs. Store those outputs contiguously;\
    \ the 256 rows total 3^8 bytes.\nstruct QuadByteDeposit {\n    struct Row {std::uint16_t\
    \ offset;std::uint8_t count,keep;};\n    std::array<Row,256> row{};\n    std::array<std::uint8_t,6561>\
    \ bytes{};\n    constexpr QuadByteDeposit(){\n        int offset=0;\n        for(unsigned\
    \ m=0;m<256;++m){\n            int count=0;for(unsigned r=m;r;r&=r-1)++count;\n\
    \            unsigned limit=1u<<count;\n            row[m]={std::uint16_t(offset),std::uint8_t(count),std::uint8_t(limit-1)};\n\
    \            for(unsigned x=0;x<limit;++x){\n                unsigned y=x,out=0;\n\
    \                for(unsigned r=m;r;r&=r-1,y>>=1)out|=(r&-r)*(y&1);\n        \
    \        bytes[offset++]=std::uint8_t(out);\n            }\n        }\n    }\n\
    \    constexpr std::uint64_t deposit(std::uint64_t value,std::uint64_t mask)const\
    \ noexcept{\n        if(mask==0||mask==~std::uint64_t(0))return value&mask;\n\
    \        std::uint64_t out=0;\n        for(int i=0;i<64;i+=8){\n            const\
    \ auto& r=row[std::uint8_t(mask)];\n            out|=std::uint64_t(bytes[r.offset+(std::uint8_t(value)&r.keep)])<<i;\n\
    \            value>>=r.count;mask>>=8;\n        }\n        return out;\n    }\n\
    };\ninline constexpr QuadByteDeposit quad_byte_deposit;\n}\n#endif\n\nnamespace\
    \ detail {\nusing EqualityWord=std::uint64_t;\ninline constexpr EqualityWord equality_mask(int\
    \ n){\n    return n==64?~EqualityWord(0):(EqualityWord(1)<<n)-1;\n}\ninline EqualityWord\
    \ equality_deposit(EqualityWord x,EqualityWord m){\n#if defined(__BMI2__) && defined(__x86_64__)\
    \ && !defined(EEZ_NO_SIMD)\n    return _pdep_u64(x,m);\n#else\n    return quad_byte_deposit.deposit(x,m);\n\
    #endif\n}\ninline EqualityWord equality_read(const std::vector<EqualityWord>&\
    \ words,int p,int width){\n    assert(width>0);\n    const int shift=p&63;\n \
    \   EqualityWord x=words[p>>6]>>shift;\n    if(shift&&width>64-shift)x|=words[(p>>6)+1]<<(64-shift);\n\
    \    return x&equality_mask(width);\n}\ntemplate<int Levels,class Project,class\
    \ Visit,class Inverse,class Popcount>\nstd::vector<EqualityWord> equal_mask_reverse(int\
    \ first,int last,Project&& project,Visit&& visit,\n                          \
    \                   Inverse&& inverse,Popcount&& pc){\n    const int n=last-first;\n\
    \    const auto words=[](int len){return (std::size_t(len)+63)/64;};\n    std::array<int,Levels+1>\
    \ left{},right{};\n    left[0]=first;right[0]=last;\n    for(int l=0;l<Levels;++l){\n\
    \        if(left[l]==right[l])return std::vector<EqualityWord>(words(n));\n  \
    \      const auto range=project(l,left[l],right[l]);\n        left[l+1]=range.first;right[l+1]=range.second;\n\
    \    }\n    int len=right.back()-left.back();\n    if(!len)return std::vector<EqualityWord>(words(n));\n\
    \    if(len==n){\n        std::vector<EqualityWord> out(words(n),~EqualityWord(0));\n\
    \        if(n&63)out.back()&=equality_mask(n&63);\n        return out;\n    }\n\
    \    // A few isolated matches are faster to invert individually in a\n    //\
    \ long interval. Reuse the forward path; do not repeat any ranks.\n    if(len<=16&&len<=n/512){\n\
    \        std::vector<EqualityWord> out(words(n));\n        for(int k=0;k<len;++k){\n\
    \            int pos=left.back()+k;\n            for(int level=Levels;level-->0;){\n\
    \                if(right[level]-left[level]==right[level+1]-left[level+1])\n\
    \                    pos+=left[level]-left[level+1];\n                else pos=inverse(level,left[level],right[level],pos);\n\
    \            }\n            pos-=first;\n            assert(0<=pos&&pos<n);\n\
    \            out[pos>>6]|=EqualityWord(1)<<(pos&63);\n        }\n        return\
    \ out;\n    }\n    std::vector<EqualityWord> current(words(len),~EqualityWord(0)),previous;\n\
    \    if(len&63)current.back()&=equality_mask(len&63);\n    for(int level=Levels;level-->0;){\n\
    \        const int width=right[level]-left[level];\n        if(width==len)continue;\
    \ // All candidates survive; local order is unchanged.\n        previous.assign(words(width),0);\n\
    \        int source=0,dest=0;\n        visit(level,left[level],right[level],[&](EqualityWord\
    \ selected,int chunk){\n            const EqualityWord active=equality_mask(chunk);\n\
    \            selected&=active;\n            if(selected){\n                const\
    \ int count=selected==active?chunk:pc(selected);\n                const EqualityWord\
    \ pick=equality_read(current,source,count);\n                source+=count;\n\
    \                if(pick){\n                    const EqualityWord spread=selected==active?pick:\n\
    \                        (pick==equality_mask(count)?selected:equality_deposit(pick,selected));\n\
    \                    const int shift=dest&63;\n                    previous[dest>>6]|=spread<<shift;\n\
    \                    if(shift&&chunk>64-shift)previous[(dest>>6)+1]|=spread>>(64-shift);\n\
    \                }\n            }\n            dest+=chunk;\n        });\n   \
    \     assert(source==len&&dest==width);\n        len=width;current.swap(previous);\n\
    \    }\n    return current;\n}\n\nstruct PackedThresholdStep{int left,right,less;};\n\
    inline std::vector<EqualityWord> constant_position_mask(int len,bool value){\n\
    \    std::vector<EqualityWord> result((std::size_t(len)+63)/64,value?~EqualityWord(0):0);\n\
    \    if(value&&(len&63))result.back()&=equality_mask(len&63);\n    return result;\n\
    }\ntemplate<int Levels,class Project,class Visit,class Popcount>\nstd::vector<EqualityWord>\
    \ less_mask_reverse(int first,int last,Project&& project,Visit&& visit,\n    \
    \                                        Popcount&& pc){\n    const auto words=[](int\
    \ len){return (std::size_t(len)+63)/64;};\n    std::array<int,Levels+1> left{},right{};\n\
    \    std::array<int,Levels> lower{};\n    left[0]=first;right[0]=last;\n    int\
    \ depth=0,total=0;\n    for(;depth<Levels&&left[depth]<right[depth];++depth){\n\
    \        const auto step=project(depth,left[depth],right[depth]);\n        left[depth+1]=step.left;right[depth+1]=step.right;\n\
    \        lower[depth]=step.less;total+=step.less;\n    }\n    const int size=last-first;\n\
    \    if(total==0||total==size)return constant_position_mask(size,total!=0);\n\
    \    int len=right[depth]-left[depth],ones=0;\n    std::vector<EqualityWord> current,previous;\n\
    \    // Exact equality at the terminal depth is not a strict predecessor.\n  \
    \  // An empty equal cohort still needs its prior layers lifted.\n    while(depth-->0){\n\
    \        const int width=right[depth]-left[depth];\n        if(width==len)continue;\
    \ // Every digit matches this step of the bound.\n        const int next_ones=ones+lower[depth];\n\
    \        if(next_ones==0||next_ones==width){\n            current.clear();len=width;ones=next_ones;\n\
    \            continue; // Keep a uniform child mask implicit until it mixes.\n\
    \        }\n        previous.assign(words(width),0);\n        int source=0,dest=0;\n\
    \        const bool read=0<ones&&ones<len;\n        visit(depth,left[depth],right[depth],[&](EqualityWord\
    \ eq,EqualityWord small,int chunk){\n            const EqualityWord active=equality_mask(chunk);\n\
    \            eq&=active;\n            EqualityWord spread=small&active;\n    \
    \        if(read&&eq){\n                const int count=eq==active?chunk:pc(eq);\n\
    \                const EqualityWord pick=equality_read(current,source,count);\n\
    \                source+=count;\n                if(pick)spread|=eq==active?pick:\n\
    \                    (pick==equality_mask(count)?eq:equality_deposit(pick,eq));\n\
    \            }else if(ones)spread|=eq;\n            const int shift=dest&63;\n\
    \            previous[dest>>6]|=spread<<shift;\n            if(shift&&chunk>64-shift)previous[(dest>>6)+1]|=spread>>(64-shift);\n\
    \            dest+=chunk;\n        });\n        assert((!read||source==len)&&dest==width);\n\
    \        len=width;ones=next_ones;current.swap(previous);\n    }\n    assert(ones==total&&len==size);\n\
    \    return current;\n}\n\n// Undo a stable partition in original-position order.\
    \ Each bucket is a\n// consecutive segment of the next layer; consume that segment\
    \ front-to-back.\ntemplate<class T>class WaveletInverse {\n    using U=std::uint64_t;\n\
    \    int n;\n    U constant=0;\n    std::vector<T> current,previous;\npublic:\n\
    \    explicit WaveletInverse(int size):n(size){}\n    void fixed(unsigned digit,int\
    \ shift){constant|=U(digit)<<shift;}\n    template<std::size_t R,class Visit>\n\
    \    void scatter(std::array<int,R> start,int shift,const Visit& visit){\n   \
    \     previous.resize(n);int at=0;\n        if(current.empty())visit([&](unsigned\
    \ d){previous[at++]=T(U(d)<<shift);});\n        else visit([&](unsigned d){previous[at++]=T(U(current[start[d]++])|(U(d)<<shift));});\n\
    \        assert(at==n);current.swap(previous);\n    }\n    std::vector<T> finish(){\n\
    \        if(current.empty())return std::vector<T>(std::size_t(n),T(constant));\n\
    \        if(constant)for(T& x:current)x=T(U(x)|constant);\n        return std::move(current);\n\
    \    }\n};\n} // namespace detail\n\ntemplate<class T,int LOG> class QuadIndex\
    \ {\n    template<class,int> friend class DynamicWaveletMatrix;\n    using U=std::uint64_t;\n\
    \    static constexpr int LEVELS=(LOG+1)/2;\n    struct Block { U low,high; int\
    \ prefix[4]; };\n    std::array<std::vector<Block>,LEVELS> data;\n    std::array<std::array<int,4>,LEVELS>\
    \ start,total;\n    int n=0;\n    std::array<int,LEVELS> uniform;\n    static\
    \ U mask(int k){return k==64?~U(0):(U(1)<<k)-1;}\n    static int pc(U x){\n#if\
    \ defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) && !defined(__POPCNT__)\n\
    \        // Stay inline on generic GCC x86-64, as in the mutable bitvector.\n\
    \        x -= (x >> 1) & 0x5555555555555555ull;\n        x = (x & 0x3333333333333333ull)\
    \ + ((x >> 2) & 0x3333333333333333ull);\n        x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;\n\
    \        return int((x * 0x0101010101010101ull) >> 56);\n#elif defined(__GNUC__)\
    \ || defined(__clang__)\n        return __builtin_popcountll(x);\n#else\n    \
    \    int n=0;while(x){x&=x-1;++n;}return n;\n#endif\n    }\n    static U matches(const\
    \ Block& b,int c){return (c&1?b.low:~b.low)&(c&2?b.high:~b.high);}\n    int rank(int\
    \ level,int c,int k)const{\n        if(uniform[level]>=0)return uniform[level]==c?k:0;\n\
    \        if(k==n)return total[level][c];\n        const auto& b=data[level][k>>6];return\
    \ b.prefix[c]+pc(matches(b,c)&mask(k&63));\n    }\n    static void accumulate(std::array<int,4>&\
    \ count,U low,U high,int valid){\n        int lo=pc(low),hi=pc(high),both=pc(low&high);\n\
    \        count[0]+=valid-lo-hi+both;count[1]+=lo-both;\n        count[2]+=hi-both;count[3]+=both;\n\
    \    }\n    void finish(int level,bool single,const std::array<int,4>& count){\n\
    \        total[level]=count;uniform[level]=-1;\n        for(int c=0;c<4;++c)if(count[c]==n){\n\
    \            uniform[level]=c;std::vector<Block>().swap(data[level]);break;\n\
    \        }\n        int sum=0;\n        for(int j=0;j<4;++j){\n            int\
    \ c=single?j:((j&1)<<1)|(j>>1);\n            start[level][c]=sum;sum+=count[c];\n\
    \        }\n    }\n    int select_digit_in_blocks(int level,int c,int lo,int hi,int\
    \ p)const{\n        const int z=p-start[level][c];\n        const auto& blocks=data[level];\n\
    \        while(lo<hi){\n            const int mid=lo+(hi-lo+1)/2;\n          \
    \  if(blocks[mid].prefix[c]<=z)lo=mid;else hi=mid-1;\n        }\n        const\
    \ auto& w=blocks[lo];\n        U bits=matches(w,c);\n        if(std::size_t(lo)+1==blocks.size()&&(n&63))bits&=mask(n&63);\n\
    \        return (lo<<6)+DynamicBitVector::select_word(bits,z-w.prefix[c]);\n \
    \   }\n    std::vector<U> equal_positions_packed(int first,int last,U value)const{\n\
    \        const auto digit=[&](int level){return int((value>>(2*(LEVELS-1-level)))&3);};\n\
    \        return detail::equal_mask_reverse<LEVELS>(first,last,\n            [&](int\
    \ level,int l,int r){\n                const int c=digit(level),base=start[level][c];\n\
    \                return std::pair<int,int>{base+rank(level,c,l),base+rank(level,c,r)};\n\
    \            },\n            [&](int level,int l,int r,const auto& emit){\n  \
    \              assert(uniform[level]<0); // Entirely uniform levels are skipped.\n\
    \                const int c=digit(level);\n                for(int i=l;i<r;){\n\
    \                    const int len=std::min(64-(i&63),r-i);\n                \
    \    emit(matches(data[level][i>>6],c)>>(i&63),len);\n                    i+=len;\n\
    \                }\n            },\n            [&](int level,int l,int r,int\
    \ p){\n                return select_digit_in_blocks(level,digit(level),l>>6,(r-1)>>6,p);\n\
    \            },[](U x){return pc(x);});\n    }\n    std::vector<U> less_positions_packed(int\
    \ first,int last,U bound)const{\n        const auto digit=[&](int level){return\
    \ int((bound>>(2*(LEVELS-1-level)))&3);};\n        return detail::less_mask_reverse<LEVELS>(first,last,\n\
    \            [&](int level,int l,int r){\n                const int c=digit(level),base=start[level][c];\n\
    \                const auto [a,al]=rank_less(level,c,l);\n                const\
    \ auto [b,bl]=rank_less(level,c,r);\n                return detail::PackedThresholdStep{base+a,base+b,bl-al};\n\
    \            },\n            [&](int level,int l,int r,const auto& emit){\n  \
    \              assert(uniform[level]<0);\n                const int c=digit(level);\n\
    \                for(int i=l;i<r;){\n                    const int shift=i&63,len=std::min(64-shift,r-i);\n\
    \                    const auto& block=data[level][i>>6];\n                  \
    \  const U smaller=c==0?0:c==1?~(block.low|block.high):\n                    \
    \    c==2?~block.high:~(block.low&block.high);\n                    emit(matches(block,c)>>shift,smaller>>shift,len);\n\
    \                    i+=len;\n                }\n            },[](U x){return\
    \ pc(x);});\n    }\n    // Only the original prepared partition order may be used\
    \ for inverse\n    // selection. Each nonuniform step either shifts an entire\
    \ slice or\n    // searches the digit's prefix counts within that slice's source\
    \ blocks.\n    // Keep the tracing buffer and its register pressure off other\
    \ paths.\n#if defined(__GNUC__) || defined(__clang__)\n    __attribute__((noinline))\n\
    #elif defined(_MSC_VER)\n    __declspec(noinline)\n#endif\n    int select_value(T\
    \ value,int l,int r,int k)const{\n        struct Step {int level,lo,hi;};\n  \
    \      std::array<Step,LEVELS> path;\n        const int original=l, initial=r-l;\n\
    \        int depth=0,level=0;\n        const auto digit=[&](int j){return int((U(value)>>(2*(LEVELS-j-1)))&3);};\n\
    \        for(;level<LEVELS&&r-l>1;++level){\n            const int c=digit(level),fixed=uniform[level];\n\
    \            if(fixed>=0){if(fixed!=c)return -1;continue;}\n            const\
    \ int start_c=start[level][c],block=l>>6;\n            int a,b;\n            if(r<n&&block==(r>>6)){\n\
    \                const auto& w=data[level][block];\n                const U bits=matches(w,c);\n\
    \                const int base=start_c+w.prefix[c];\n                a=base+pc(bits&mask(l&63));\
    \ b=base+pc(bits&mask(r&63));\n            }else{\n                a=start_c+rank(level,c,l);\
    \ b=start_c+rank(level,c,r);\n            }\n            if(k>=b-a)return -1;\n\
    \            if(b-a==r-l)path[depth++]={level,l-a,-1};\n            else path[depth++]={level,block,(r-1)>>6};\n\
    \            l=a;r=b;\n        }\n        if(level<LEVELS){\n            // When\
    \ one candidate remains, confirm its suffix without then\n            // unwinding\
    \ any of the partitions visited for that check.\n            int p=l;\n      \
    \      for(int j=level;j<LEVELS;++j){\n                const int c=digit(j),fixed=uniform[j];\n\
    \                if(fixed>=0){if(fixed!=c)return -1;continue;}\n             \
    \   const auto& w=data[j][p>>6];const int shift=p&63;\n                const U\
    \ bits=matches(w,c);\n                if(((bits>>shift)&1)==0)return -1;\n   \
    \             if(j+1<LEVELS)p=start[j][c]+w.prefix[c]+pc(bits&mask(shift));\n\
    \            }\n        }\n        if(r-l==initial)return original+k;\n      \
    \  int p=l+k;\n        while(depth){\n            const auto t=path[--depth];\n\
    \            if(t.hi<0){p+=t.lo;continue;}\n            const int c=digit(t.level),\
    \ z=p-start[t.level][c];\n            const auto& blocks=data[t.level];\n    \
    \        int lo=t.lo,hi=t.hi;\n            while(lo<hi){\n                const\
    \ int mid=lo+(hi-lo+1)/2;\n                if(blocks[mid].prefix[c]<=z)lo=mid;else\
    \ hi=mid-1;\n            }\n            const auto& w=blocks[lo];\n          \
    \  U bits=matches(w,c);\n            if(std::size_t(lo)+1==blocks.size()&&(n&63))bits&=mask(n&63);\n\
    \            p=(lo<<6)+DynamicBitVector::select_word(bits,z-w.prefix[c]);\n  \
    \      }\n        return p;\n    }\npublic:\n    QuadIndex(){uniform.fill(-1);}\n\
    \    void append_uniform(int length,int binary_level,int digit){\n        n=length;std::array<int,4>\
    \ count{};\n        count[digit]=n;finish((binary_level+1)/2,(LOG&1)&&binary_level==0,count);\n\
    \    }\n    // If one plane is constant, no inverse stable partition is needed\
    \ to\n    // combine the two levels. The nonconstant plane remains in original\
    \ order.\n    template<bool HIGH>void append_one_plane(const std::vector<U>& words,int\
    \ length,int binary_level,int fixed){\n        n=length;\n        const bool single=(LOG&1)&&binary_level==0;\n\
    \        const int level=(binary_level+1)/2;\n        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n\
    \        std::array<int,4> count{};\n        for(int i=0;i<n;){\n            const\
    \ int valid=std::min(64,n-i);\n            auto& b=blocks[i>>6];\n           \
    \ for(int c=0;c<4;++c)b.prefix[c]=count[c];\n            const U w=words[i>>6]&mask(valid),other=fixed?mask(valid):0;\n\
    \            if constexpr(HIGH){b.high=w;b.low=other;}\n            else{b.high=other;b.low=w;}\n\
    \            const int ones=pc(w),base=HIGH?fixed:2*fixed;\n            count[base]+=valid-ones;count[base+(HIGH?2:1)]+=ones;\n\
    \            i+=valid;\n        }\n        finish(level,single,count);\n    }\n\
    \    template<class Membership>\n    void append_two_symbols(int length,int binary_level,int\
    \ first,int second,Membership member){\n        assert(first!=second);\n     \
    \   n=length;\n        const bool single=(LOG&1)&&binary_level==0;\n        const\
    \ int level=(binary_level+1)/2;\n        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n\
    \        std::array<int,4> count{};\n        for(int pos=0;pos<n;){\n        \
    \    const int valid=std::min(64,n-pos);\n            auto& b=blocks[pos>>6];\n\
    \            for(int c=0;c<4;++c)b.prefix[c]=count[c];\n            const U y=member(pos,valid),x=mask(valid)^y;\n\
    \            b.low=(first&1?x:0)|(second&1?y:0);\n            b.high=(first&2?x:0)|(second&2?y:0);\n\
    \            int ones=pc(y);count[first]+=valid-ones;count[second]+=ones;\n  \
    \          pos+=valid;\n        }\n        finish(level,single,count);\n    }\n\
    \    // The binary builder orders each pair's buckets 0,2,1,3.\n    void append(const\
    \ std::vector<T>& cur,int binary_level){\n        bool single=(LOG&1)&&binary_level==0;\n\
    \        if(!single && ((LOG-binary_level)&1))return;\n        n=int(cur.size());int\
    \ level=(binary_level+1)/2;uniform[level]=-1;\n        int shift=2*(LEVELS-level-1);\n\
    \        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n   \
    \     std::array<int,4> count{};\n        for(int i=0;i<n;){\n            auto&\
    \ b=blocks[i>>6];b.low=b.high=0;\n            for(int c=0;c<4;++c)b.prefix[c]=count[c];\n\
    \            int end=i+std::min(64,n-i),j=i;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n\
    \            if constexpr(sizeof(T)==4){\n                auto sh=_mm256_set1_epi32(shift),one=_mm256_set1_epi32(1);\n\
    \                for(;end-j>=8;j+=8){\n                    auto v=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+j));v=_mm256_srlv_epi32(v,sh);\n                    auto\
    \ lo=_mm256_cmpeq_epi32(_mm256_and_si256(v,one),one);\n                    auto\
    \ hi=_mm256_cmpeq_epi32(_mm256_and_si256(_mm256_srli_epi32(v,1),one),one);\n \
    \                   b.low|=U(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(lo))))<<(j-i);\n\
    \                    b.high|=U(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(hi))))<<(j-i);\n\
    \                }\n            }\n#endif\n            for(;j<end;++j){int c=int((U(cur[j])>>shift)&3);b.low|=U(c&1)<<(j-i);b.high|=U(c>>1)<<(j-i);}\n\
    \            accumulate(count,b.low,b.high,end-i);\n            i=end;\n     \
    \   }\n        finish(level,single,count);\n    }\n    std::array<int,4> append_planes(const\
    \ std::vector<U>& high,const std::vector<U>& low,\n                          \
    \          int length,int binary_level){\n        n=length;int level=(binary_level+1)/2;\n\
    \        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n   \
    \     std::array<int,4> count{};\n        for(int pos=0;pos<n;){\n           \
    \ const int valid=std::min(64,n-pos);\n            auto& b=blocks[pos>>6];\n \
    \           for(int c=0;c<4;++c)b.prefix[c]=count[c];\n            b.high=high[pos>>6]&mask(valid);\n\
    \            b.low=low[pos>>6]&mask(valid);\n            accumulate(count,b.low,b.high,valid);\n\
    \            pos+=valid;\n        }\n        finish(level,false,count);\n    \
    \    return count;\n    }\n    static U take(const std::vector<U>& words,int pos,int\
    \ count){\n        if(!count)return 0;\n        int shift=pos&63;U value=words[std::size_t(pos)/64]>>shift;\n\
    \        if(shift&&count>64-shift)value|=words[std::size_t(pos)/64+1]<<(64-shift);\n\
    \        return value&mask(count);\n    }\n    static U deposit(U value,U positions){\n\
    #if defined(__BMI2__) && defined(__x86_64__) && !defined(EEZ_NO_SIMD)\n      \
    \  return _pdep_u64(value,positions);\n#else\n        return detail::quad_byte_deposit.deposit(value,positions);\n\
    #endif\n    }\n    void append_binary(const std::vector<U>& high,const std::vector<U>&\
    \ low,int length,int binary_level,int zeros){\n        if((LOG&1)&&binary_level==0){\n\
    \            append_one_plane<false>(high,length,binary_level,0);\n          \
    \  return;\n        }\n        n=length;int level=(binary_level+1)/2;uniform[level]=-1;\n\
    \        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n   \
    \     std::array<int,4> count{};int zp=0,op=zeros;\n        for(int i=0;i<n;){\n\
    \            int valid=std::min(64,n-i);auto& b=blocks[i>>6];\n            for(int\
    \ c=0;c<4;++c)b.prefix[c]=count[c];\n            b.high=high[i>>6]&mask(valid);int\
    \ ones=pc(b.high),zero=valid-ones;\n            b.low=deposit(take(low,zp,zero),~b.high&mask(valid))|deposit(take(low,op,ones),b.high);\n\
    \            zp+=zero;op+=ones;\n            accumulate(count,b.low,b.high,valid);\n\
    \            i+=valid;\n        }\n        finish(level,false,count);\n    }\n\
    \    int less_rank(int level,int c,int k)const{\n        if(uniform[level]>=0)return\
    \ uniform[level]<c?k:0;\n        if(!c)return 0;\n        if(c==1)return rank(level,0,k);\n\
    \        if(c==3)return k-rank(level,3,k);\n        if(k==n)return total[level][0]+total[level][1];\n\
    \        const auto& b=data[level][k>>6];return b.prefix[0]+b.prefix[1]+pc(~b.high&mask(k&63));\n\
    \    }\n    T access(int k)const{\n        U value=0;\n        for(int level=0;level<LEVELS;++level){\n\
    \            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}\n\
    \            const auto& b=data[level][k>>6];int shift=k&63;\n            int\
    \ c=int((b.low>>shift)&1)|int(((b.high>>shift)&1)<<1);\n            value=(value<<2)|U(c);k=start[level][c]+b.prefix[c]+pc(matches(b,c)&mask(shift));\n\
    \        }\n        return T(value);\n    }\n    void access_many(const int* ix,std::size_t\
    \ count,T* output)const{\n        for(std::size_t base=0;base<count;base+=8){\n\
    \            int size=int(std::min<std::size_t>(8,count-base));int pos[8];U values[8]{};\n\
    \            for(int j=0;j<size;++j){assert(ix[base+j]>=0&&ix[base+j]<n);pos[j]=ix[base+j];}\n\
    \            for(int level=0;level<LEVELS;++level)for(int j=0;j<size;++j){\n \
    \               if(uniform[level]>=0){values[j]=(values[j]<<2)|U(uniform[level]);continue;}\n\
    \                int k=pos[j],shift=k&63;const auto& b=data[level][k>>6];\n  \
    \              int c=int((b.low>>shift)&1)|int(((b.high>>shift)&1)<<1);\n    \
    \            values[j]=(values[j]<<2)|U(c);pos[j]=start[level][c]+b.prefix[c]+pc(matches(b,c)&mask(shift));\n\
    \            }\n            for(int j=0;j<size;++j)output[base+j]=T(values[j]);\n\
    \        }\n    }\n    int equal(T value,int l,int r)const{\n        for(int level=0;level<LEVELS&&l<r;++level){int\
    \ c=int((U(value)>>(2*(LEVELS-level-1)))&3);l=start[level][c]+rank(level,c,l);r=start[level][c]+rank(level,c,r);}\n\
    \        return r-l;\n    }\n    std::pair<int,int> rank_less(int level,int c,int\
    \ k)const{\n        if(uniform[level]>=0)return {uniform[level]==c?k:0,uniform[level]<c?k:0};\n\
    \        if(k==n){int less=0;for(int j=0;j<c;++j)less+=total[level][j];return\
    \ {total[level][c],less};}\n        const auto& b=data[level][k>>6];U m=mask(k&63);\n\
    \        int equal=b.prefix[c]+pc(matches(b,c)&m);\n        if(c==0)return {equal,0};\n\
    \        if(c==3)return {equal,k-equal};\n        int less=c==1?b.prefix[0]+pc(~(b.high|b.low)&m):b.prefix[0]+b.prefix[1]+pc(~b.high&m);\n\
    \        return {equal,less};\n    }\n    T extreme(int level,int l,int r,U value,bool\
    \ maximum)const{\n        for(;level<LEVELS;++level){\n            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}\n\
    \            int c=maximum?3:0,nl=0,nr=0;\n            for(;;){nl=rank(level,c,l);nr=rank(level,c,r);if(nl<nr)break;c+=maximum?-1:1;}\n\
    \            value=(value<<2)|U(c);l=start[level][c]+nl;r=start[level][c]+nr;\n\
    \        }\n        return T(value);\n    }\n    template<bool PREV,bool NEXT>std::pair<std::optional<T>,std::optional<T>>\
    \ neighbors(T x,int l,int r)const{\n        struct Candidate{int level=-1,l=0,r=0;U\
    \ prefix=0;};Candidate prev,next;U value=0;\n        std::pair<std::optional<T>,std::optional<T>>\
    \ result;\n        for(int level=0;level<LEVELS&&l<r;++level){\n            int\
    \ c=int((U(x)>>(2*(LEVELS-level-1)))&3);\n            if constexpr(PREV)for(int\
    \ d=c-1;d>=0;--d){int a=rank(level,d,l),b=rank(level,d,r);if(a<b){prev={level+1,start[level][d]+a,start[level][d]+b,(value<<2)|U(d)};break;}}\n\
    \            if constexpr(NEXT)for(int d=c+1;d<4;++d){int a=rank(level,d,l),b=rank(level,d,r);if(a<b){next={level+1,start[level][d]+a,start[level][d]+b,(value<<2)|U(d)};break;}}\n\
    \            value=(value<<2)|U(c);l=start[level][c]+rank(level,c,l);r=start[level][c]+rank(level,c,r);\n\
    \        }\n        if constexpr(PREV)if(prev.level>=0)result.first=extreme(prev.level,prev.l,prev.r,prev.prefix,true);\n\
    \        if constexpr(NEXT){if(l<r)result.second=x;else if(next.level>=0)result.second=extreme(next.level,next.l,next.r,next.prefix,false);}\n\
    \        return result;\n    }\n    int less_from(U value,int l,int r,int level,int\
    \ answer)const{\n        for(;level<LEVELS&&l<r;++level){\n            int c=int((value>>(2*(LEVELS-level-1)))&3);\n\
    \            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;\n\
    \            l=start[level][c]+a.first;r=start[level][c]+b.first;\n        }\n\
    \        return answer;\n    }\n    int less(T value,int l,int r)const{\n    \
    \    int answer=0;\n        for(int level=0;level<LEVELS&&l<r;++level){\n    \
    \        int c=int((U(value)>>(2*(LEVELS-level-1)))&3);\n            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;\n\
    \            l=start[level][c]+a.first;r=start[level][c]+b.first;\n        }\n\
    \        return answer;\n    }\n    // Continue together while both bounds choose\
    \ the same radix-4 bucket.\n    // At divergence the two suffixes each see only\
    \ their own bucket.\n    std::pair<int,int> less_pair(T lower,T upper,int l,int\
    \ r)const{\n        U lo=U(lower),hi=U(upper);int common=0;\n        for(int level=0;level<LEVELS&&l<r;++level){\n\
    \            int shift=2*(LEVELS-level-1);\n            int a=int((lo>>shift)&3),b=int((hi>>shift)&3);\n\
    \            if(int d=uniform[level];d>=0){\n                if(a==b){\n     \
    \               if(d!=a){int ans=common+(d<a?r-l:0);return {ans,ans};}\n     \
    \               continue;\n                }\n                int width=r-l;\n\
    \                if(d<a)return {common+width,common+width};\n                if(d==a)return\
    \ {less_from(lo,l,r,level+1,common),common+width};\n                if(d<b)return\
    \ {common,common+width};\n                if(d==b)return {common,less_from(hi,l,r,level+1,common)};\n\
    \                return {common,common};\n            }\n            auto al=rank_less(level,a,l),ar=rank_less(level,a,r);\n\
    \            int before_a=common+(ar.second-al.second);\n            int a_start=start[level][a];\n\
    \            if(a==b){\n                common=before_a;l=a_start+al.first;r=a_start+ar.first;\n\
    \                continue;\n            }\n            auto bl=rank_less(level,b,l),br=rank_less(level,b,r);\n\
    \            int before_b=common+(br.second-bl.second);\n            int b_start=start[level][b];\n\
    \            return {less_from(lo,a_start+al.first,a_start+ar.first,level+1,before_a),\n\
    \                    less_from(hi,b_start+bl.first,b_start+br.first,level+1,before_b)};\n\
    \        }\n        return {common,common};\n    }\n    // Shared-prefix contributions\
    \ cancel in a two-bound frequency. At\n    // divergence take the upper piece\
    \ of digit a, all intervening digits,\n    // and the lower piece of digit b (numeric,\
    \ not packed, digit order).\n    int between(T lower,T upper,int l,int r)const{\n\
    \        U lo=U(lower),hi=U(upper);\n        for(int level=0;level<LEVELS&&l<r;++level){\n\
    \            int shift=2*(LEVELS-level-1);\n            int a=int((lo>>shift)&3),b=int((hi>>shift)&3);\n\
    \            if(int d=uniform[level];d>=0){\n                if(d<a||d>b)return\
    \ 0;\n                if(a==b)continue;\n                if(d==a)return (r-l)-less_from(lo,l,r,level+1,0);\n\
    \                if(d==b)return less_from(hi,l,r,level+1,0);\n               \
    \ return r-l;\n            }\n            int al=rank(level,a,l),ar=rank(level,a,r),sa=start[level][a];\n\
    \            if(a==b){l=sa+al;r=sa+ar;continue;}\n            int bl=rank(level,b,l),br=rank(level,b,r),sb=start[level][b];\n\
    \            int inside=ar-al;\n            if(b-a==2)inside+=rank(level,a+1,r)-rank(level,a+1,l);\n\
    \            if(b-a==3)inside=(r-l)-(br-bl);\n            return inside-less_from(lo,sa+al,sa+ar,level+1,0)\n\
    \                         +less_from(hi,sb+bl,sb+br,level+1,0);\n        }\n \
    \       return 0;\n    }\n    std::pair<int,int> less_equal(T value,int l,int\
    \ r)const{\n        int answer=0;\n        for(int level=0;level<LEVELS&&l<r;++level){\n\
    \            int c=int((U(value)>>(2*(LEVELS-level-1)))&3);\n            auto\
    \ a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;\n \
    \           l=start[level][c]+a.first;r=start[level][c]+b.first;\n        }\n\
    \        return {answer,r-l};\n    }\n    std::vector<T> to_vector()const{\n \
    \       if(!n)return {};\n        detail::WaveletInverse<T> result(n);\n     \
    \   for(int level=LEVELS-1;level>=0;--level){\n            const int shift=2*(LEVELS-1-level);\n\
    \            if(uniform[level]>=0){result.fixed(unsigned(uniform[level]),shift);continue;}\n\
    \            result.scatter(start[level],shift,[&](const auto& put){\n       \
    \         for(int pos=0;pos<n;){\n                    const auto& block=data[level][pos>>6];\n\
    \                    U lo=block.low,hi=block.high;\n                    const\
    \ int width=std::min(64,n-pos);\n                    for(int j=0;j<width;++j){put(unsigned((lo&1)|((hi&1)<<1)));lo>>=1;hi>>=1;}\n\
    \                    pos+=width;\n                }\n            });\n       \
    \ }\n        return result.finish();\n    }\n    struct Result {T value;int less,equal;};\n\
    \    Result kth(int l,int r,int k)const{\n        U value=0;int less=0;\n    \
    \    for(int level=0;level<LEVELS;++level){\n            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}\n\
    \            int hl=less_rank(level,2,l),hr=less_rank(level,2,r),zeros=hr-hl,c;\n\
    \            int nl,nr;\n            if(k<zeros){\n                int zl=rank(level,0,l),zr=rank(level,0,r),z=zr-zl;\n\
    \                if(k<z){c=0;nl=zl;nr=zr;}else{c=1;k-=z;less+=z;nl=hl-zl;nr=hr-zr;}\n\
    \            }else{\n                k-=zeros;less+=zeros;int zl=rank(level,2,l),zr=rank(level,2,r),z=zr-zl;\n\
    \                if(k<z){c=2;nl=zl;nr=zr;}else{c=3;k-=z;less+=z;nl=l-hl-zl;nr=r-hr-zr;}\n\
    \            }\n            value=(value<<2)|U(c);l=start[level][c]+nl;r=start[level][c]+nr;\n\
    \        }\n        return {T(value),less,r-l};\n    }\n};\n\nnamespace detail\
    \ {\n// The order at a binary stage is full prefix groups in bit-reversed\n//\
    \ prefix order, with at most one shorter prefix group. Cut out its missing\n//\
    \ suffix by delaying the periodic stream after its last real position.\nstruct\
    \ WaveletIotaPlane {\n    using Word=std::uint64_t;\n    int boundary, removed;\n\
    \n    static WaveletIotaPlane make(int n,int shift,Word preceding){\n        if(shift>=31)return\
    \ {n,0}; // Higher prefixes are all zero with int-sized n.\n        const Word\
    \ group=Word(1)<<(shift+1), tail=Word(n)&(group-1);\n        return tail?WaveletIotaPlane{int(preceding*group+tail),int(tail)}\n\
    \                   :WaveletIotaPlane{n,0};\n    }\n\n    static int zeros(int\
    \ n,int shift){\n        if(shift>=31)return n;\n        const Word half=Word(1)<<shift;\n\
    \        return int((Word(n)>>(shift+1))*half+std::min(Word(n)&(2*half-1),half));\n\
    \    }\n\n    static constexpr Word mask(int len){\n        return len==64?~Word(0):(Word(1)<<len)-1;\n\
    \    }\n    static Word bits(Word start,int len,int shift){\n        if(shift<6){\n\
    \            constexpr Word pattern[]={\n                0xaaaaaaaaaaaaaaaaULL,0xccccccccccccccccULL,0xf0f0f0f0f0f0f0f0ULL,\n\
    \                0xff00ff00ff00ff00ULL,0xffff0000ffff0000ULL,0xffffffff00000000ULL\n\
    \            };\n            const int offset=int(start&63);\n            const\
    \ Word p=pattern[shift];\n            return (offset?((p>>offset)|(p<<(64-offset))):p)&mask(len);\n\
    \        }\n        const Word half=Word(1)<<shift;\n        const Word before=mask(int(std::min(Word(len),half-(start&(half-1)))));\n\
    \        return start&half?before:mask(len)^before;\n    }\n    void emit(std::vector<Word>&\
    \ out,int n,int shift)const{\n        const int prefix_words=boundary>>6;\n  \
    \      for(int i=0;i<prefix_words;++i)out[i]=bits(Word(i)*64,64,shift);\n    \
    \    int p=prefix_words*64;\n        if(p<boundary){\n            const int a=boundary-p,len=std::min(64,n-p);\n\
    \            Word w=bits(Word(p),a,shift);\n            if(a<len)w|=bits(Word(boundary-removed),len-a,shift)<<a;\n\
    \            out[p>>6]=w;\n            p+=len;\n        }\n        for(;p<n;){\n\
    \            const int len=std::min(64,n-p);\n            out[p>>6]=bits(Word(p-removed),len,shift);\n\
    \            p+=len;\n        }\n    }\n};\n}\n\ntemplate<class T=int,int LOG=std::numeric_limits<T>::digits>\n\
    class DynamicWaveletMatrix{\n    std::optional<QuadIndex<T,LOG>> quad;\n    bool\
    \ quad_valid=false;\n    void invalidate_quad(){quad_valid=false;if constexpr(!EEZ_QUAD_RETAIN)quad.reset();}\n\
    public:\n    struct Counts { int less,equal,greater; };\n    struct Quantile {\
    \ T value; int less,equal; };\n    struct Neighbors { std::optional<T> previous,next;\
    \ };\nprivate:\n    static_assert(std::is_integral_v<T>);\n    static_assert(!std::is_same_v<T,bool>);\n\
    \    static_assert(1<=LOG&&LOG<=64);\n\n    using U=std::make_unsigned_t<T>;\n\
    \    using u64=std::uint64_t;\n\n    std::array<DynamicBitVector,LOG> bv;\n  \
    \  std::array<int,LOG> mid{};\n    int n=0;\n\n    static bool negative(T x){\n\
    \        if constexpr(std::is_signed_v<T>)return x<0;\n        else return false;\n\
    \    }\n    static u64 as_u64(T x){\n        return (u64)(U)x;\n    }\n    static\
    \ bool valid_value(T x){\n        if(negative(x))return false;\n        if constexpr(LOG==64)return\
    \ true;\n        else return as_u64(x)<(u64(1)<<LOG);\n    }\n    static bool\
    \ bit(u64 x,int level){\n        return (x>>(LOG-1-level))&1;\n    }\n    void\
    \ range_check([[maybe_unused]] int l,[[maybe_unused]] int r)const{\n        assert(0<=l&&l<=r&&r<=n);\n\
    \    }\n    int less_suffix(int level,int l,int r,u64 v,int ans)const{\n     \
    \   for(;level<LOG&&l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            if(bit(v,level)){ans+=(r-l)-(orr-ol);l=mid[level]+ol;r=mid[level]+orr;}\n\
    \            else{l-=ol;r-=orr;}\n        }\n        return ans;\n    }\n    T\
    \ extreme_suffix(int level,int l,int r,u64 value,bool maximum)const{\n       \
    \ for(;level<LOG;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            int zeros=(r-l)-(orr-ol);\n            bool b=maximum?(orr>ol):(zeros==0);\n\
    \            if(b){value|=u64(1)<<(LOG-1-level);l=mid[level]+ol;r=mid[level]+orr;}\n\
    \            else{l-=ol;r-=orr;}\n        }\n        return T(value);\n    }\n\
    \    template<bool PREV,bool NEXT>\n    Neighbors neighbors_impl(int l,int r,T\
    \ x)const{\n        range_check(l,r);Neighbors result{};if(l==r)return result;\n\
    \        if(quad_valid){\n            if(negative(x)){if constexpr(NEXT)result.next=quad->extreme(0,l,r,0,false);return\
    \ result;}\n            if(!valid_value(x)){if constexpr(PREV)result.previous=quad->extreme(0,l,r,0,true);return\
    \ result;}\n            auto q=quad->template neighbors<PREV,NEXT>(x,l,r);return\
    \ {q.first,q.second};\n        }\n\n        if(negative(x)){if constexpr(NEXT)result.next=extreme_suffix(0,l,r,0,false);return\
    \ result;}\n        if(!valid_value(x)){if constexpr(PREV)result.previous=extreme_suffix(0,l,r,0,true);return\
    \ result;}\n        struct Candidate{int level=-1,l=0,r=0;u64 value=0;};\n   \
    \     Candidate prev,next;u64 prefix=0,v=as_u64(x);\n        for(int level=0;level<LOG&&l<r;++level){\n\
    \            auto [ol,orr]=bv[level].rank1_pair(l,r);\n            int zl=l-ol,zr=r-orr;u64\
    \ m=u64(1)<<(LOG-1-level);\n            if(bit(v,level)){\n                if\
    \ constexpr(PREV)if(zl<zr)prev={level+1,zl,zr,prefix};\n                prefix|=m;l=mid[level]+ol;r=mid[level]+orr;\n\
    \            }else{\n                if constexpr(NEXT)if(ol<orr)next={level+1,mid[level]+ol,mid[level]+orr,prefix|m};\n\
    \                l=zl;r=zr;\n            }\n        }\n        if constexpr(PREV)if(prev.level>=0)result.previous=extreme_suffix(prev.level,prev.l,prev.r,prev.value,true);\n\
    \        if constexpr(NEXT){\n            if(l<r)result.next=x;\n            else\
    \ if(next.level>=0)result.next=extreme_suffix(next.level,next.l,next.r,next.value,false);\n\
    \        }\n        return result;\n    }\n\npublic:\n    using value_type=T;\n\
    \n    DynamicWaveletMatrix()=default;\n    explicit DynamicWaveletMatrix(const\
    \ std::vector<T>& a){build(a);}\n\n    int size()const{return n;}\n    bool empty()const{return\
    \ n==0;}\n\n    void clear(){\n        quad.reset();quad_valid=false; n=0;\n \
    \       mid.fill(0);\n        for(auto& b:bv)b.clear();\n    }\n    // Rebuild\
    \ read-only rank indexes after a batch of edits. Any later edit\n    // invalidates\
    \ its affected layers automatically; all existing APIs remain usable.\n    void\
    \ prepare_queries(){ if(quad_valid)return;for(auto& b:bv)b.prepare_queries();\
    \ }\n    // Rebuild directly from binary levels; no value-array reconstruction.\n\
    \    void prepare_quad_queries(){\n        if constexpr(!EEZ_WM_QUAD_INDEX)return;\n\
    \        if(quad_valid)return;\n        if(!quad)quad.emplace();\n        auto&\
    \ index=*quad;\n        for(int level=0;level<LOG;){\n            const bool single=(LOG&1)&&level==0;\n\
    \            int hi=mid[level]==0?1:mid[level]==n?0:-1;\n            if(single){\n\
    \                if(hi>=0)index.append_uniform(n,level,hi);\n                else\
    \ index.template append_one_plane<false>(bv[level].export_packed(),n,level,0);\n\
    \            }else if constexpr(LOG>1){\n                int lo=mid[level+1]==0?1:mid[level+1]==n?0:-1;\n\
    \                if(hi>=0&&lo>=0)index.append_uniform(n,level,(hi<<1)|lo);\n \
    \               else if(hi>=0)index.template append_one_plane<false>(bv[level+1].export_packed(),n,level,hi);\n\
    \                else if(lo>=0)index.template append_one_plane<true>(bv[level].export_packed(),n,level,lo);\n\
    \                else index.append_binary(bv[level].export_packed(),bv[level+1].export_packed(),n,level,mid[level]);\n\
    \            }\n            level+=single?1:2;\n        }\n        quad_valid=true;\n\
    \        for(auto& b:bv)b.discard_query_index();\n    }\n    void reserve(int\
    \ m){\n        for(auto& b:bv)b.reserve(m);\n    }\nprivate:\n    void build_two_values(const\
    \ std::vector<T>& a,u64 first,u64 second,int second_count){\n        const auto\
    \ words_count=(std::size_t(n)+63)/64;\n        std::vector<u64> input_second(words_count),packed(words_count);\n\
    \        const int first_count=n-second_count;\n        auto mask=[](int bits){return\
    \ bits==64?~u64(0):(u64(1)<<bits)-1;};\n        for(int pos=0;pos<n;){\n     \
    \       int len=std::min(64,n-pos);u64 word=0;\n            for(int j=0;j<len;++j)word|=u64(as_u64(a[pos+j])==second)<<j;\n\
    \            input_second[pos>>6]=word;pos+=len;\n        }\n        bool grouped=false,second_first=false;\n\
    \        auto member=[&](int pos,int len)->u64{\n            if(!grouped)return\
    \ input_second[pos>>6];\n            if(second_first)return mask(std::clamp(second_count-pos,0,len));\n\
    \            return mask(len)^mask(std::clamp(first_count-pos,0,len));\n     \
    \   };\n        // After the first distinguishing bit, the sequence consists of\
    \ two\n        // contiguous runs. Every later partition keeps or swaps those\
    \ runs.\n        for(int level=0;level<LOG;++level){\n            const bool b0=bit(first,level),b1=bit(second,level);\n\
    \            if(quad){\n                const bool single=(LOG&1)&&level==0;\n\
    \                if(single||((LOG-level)&1)==0){\n                    const int\
    \ shift=LOG-level-(single?1:2),digit_mask=single?1:3;\n                    const\
    \ int x=int((first>>shift)&digit_mask),y=int((second>>shift)&digit_mask);\n  \
    \                  if(x==y)quad->append_uniform(n,level,x);\n                \
    \    else quad->append_two_symbols(n,level,x,y,member);\n                }\n \
    \           }\n            for(int pos=0;pos<n;){\n                int len=std::min(64,n-pos);const\
    \ u64 valid=mask(len);\n                if(b0==b1)packed[pos>>6]=b0?valid:0;\n\
    \                else{\n                    u64 y=member(pos,len);\n         \
    \           packed[pos>>6]=b1?y:valid^y;\n                }\n                pos+=len;\n\
    \            }\n            bv[level].build_packed(packed,n,!quad);\n        \
    \    mid[level]=(b0?0:first_count)+(b1?0:second_count);\n            if(b0!=b1){grouped=true;second_first=!b1;}\n\
    \        }\n        quad_valid=bool(quad);\n    }\n\n    bool try_build_few_values(const\
    \ std::vector<T>& a){\n        if(n<4096)return false;\n        constexpr int\
    \ D=8;\n        int groups=0;\n        std::array<u64,D> symbol{};\n        std::array<int,D>\
    \ freq{};\n        auto observe=[&](u64 x){\n            for(int d=0;d<groups;++d){\n\
    \                const u64 diff=symbol[d]^x;\n                if(!diff)return\
    \ d;\n                // Coinciding after removing eight low bits leaves fewer\n\
    \                // than eight eligible tail levels even if no more symbols occur.\n\
    \                if(diff<256)return -1;\n            }\n            if(groups==D)return\
    \ -1;\n            symbol[groups]=x;return groups++;\n        };\n        // Reject\
    \ a large alphabet without examining or allocating the full input.\n        for(std::size_t\
    \ j=0;j<24;++j)\n            if(observe(as_u64(a[std::uint64_t(j)*(a.size()-1)/23]))<0)return\
    \ false;\n        if(groups<3)return false;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n\
    \        if constexpr(sizeof(T)==4||sizeof(T)==8){\n            // Validate long\
    \ nearly-small alphabets before allocating a code\n            // array. Handle\
    \ previously unseen symbols only in unmatched blocks.\n            if(n>=16384){\n\
    \                constexpr int lanes=32/sizeof(T);\n                __m256i broadcast[D];\n\
    \                auto refresh=[&]{\n                    for(int d=0;d<groups;++d){\n\
    \                        if constexpr(sizeof(T)==8){\n                       \
    \     std::int64_t x;std::memcpy(&x,&symbol[d],sizeof(x));\n                 \
    \           broadcast[d]=_mm256_set1_epi64x(x);\n                        }else{\n\
    \                            const std::uint32_t value=std::uint32_t(symbol[d]);\n\
    \                            std::int32_t x;std::memcpy(&x,&value,sizeof(x));\n\
    \                            broadcast[d]=_mm256_set1_epi32(x);\n            \
    \            }\n                    }\n                };\n                refresh();\n\
    \                int i=0;\n                for(;n-i>=lanes;i+=lanes){\n      \
    \              const auto x=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a.data()+i));\n\
    \                    __m256i matching=_mm256_setzero_si256();\n              \
    \      for(int d=0;d<groups;++d){\n                        if constexpr(sizeof(T)==8)matching=_mm256_or_si256(matching,_mm256_cmpeq_epi64(x,broadcast[d]));\n\
    \                        else matching=_mm256_or_si256(matching,_mm256_cmpeq_epi32(x,broadcast[d]));\n\
    \                    }\n                    if(_mm256_movemask_epi8(matching)!=-1){\n\
    \                        for(int j=0;j<lanes;++j)if(observe(as_u64(a[i+j]))<0)return\
    \ false;\n                        refresh();\n                    }\n        \
    \        }\n                for(;i<n;++i)if(observe(as_u64(a[i]))<0)return false;\n\
    \            }\n        }\n#endif\n        std::vector<std::uint8_t> codes(a.size());\n\
    \        for(int i=0;i<n;++i){\n            int d=observe(as_u64(a[i]));\n   \
    \         if(d<0)return false;\n            codes[i]=std::uint8_t(d);++freq[d];\n\
    \        }\n        if(groups<3)return false;\n        int tail=LOG;\n       \
    \ u64 varying=0;\n        for(int d=0;d<groups;++d){\n            varying|=symbol[0]^symbol[d];\n\
    \            for(int e=0;e<d;++e){\n                u64 diff=symbol[d]^symbol[e];\n\
    \                int shift=0;\n                for(;diff>>1;diff>>=1)++shift;\n\
    \                tail=std::min(tail,shift);\n            }\n        }\n      \
    \  auto mask=[](int bits){return bits==64?~u64(0):(u64(1)<<bits)-1;};\n      \
    \  u64 suffix=varying&mask(tail);\n        int varying_tail=0;\n        for(;suffix;suffix&=suffix-1)++varying_tail;\n\
    \        if(varying_tail<8)return false;\n        const int split_level=LOG-tail;\n\
    \        const auto blocks=(std::size_t(n)+63)/64;\n        std::vector<std::uint8_t>\
    \ next(a.size());\n        std::vector<u64> words(blocks),low(quad?blocks:0);\n\
    \        std::array<std::array<int,2>,LOG> counts{};\n        for(int level=0;level<LOG;++level)\n\
    \            for(int d=0;d<groups;++d)counts[level][bit(symbol[d],level)]+=freq[d];\n\
    \n        std::array<std::uint8_t,D> order{};\n        auto emit=[&](int level,std::vector<u64>&\
    \ dst,bool runs){\n            if(!counts[level][0]||!counts[level][1]){\n   \
    \             std::fill(dst.begin(),dst.end(),counts[level][0]?0:~u64(0));return;\n\
    \            }\n            if(!runs){\n                for(int i=0;i<n;){\n \
    \                   int length=std::min(64,n-i);u64 word=0;\n                \
    \    for(int j=0;j<length;++j)word|=u64(bit(symbol[codes[i+j]],level))<<j;\n \
    \                   dst[i>>6]=word;i+=length;\n                }\n           \
    \ }else{\n                std::fill(dst.begin(),dst.end(),0);\n              \
    \  int l=0;\n                for(int j=0;j<groups;++j){\n                    int\
    \ d=order[j],r=l+freq[d];\n                    if(bit(symbol[d],level)){\n   \
    \                     int first=l>>6,last=(r-1)>>6;\n                        u64\
    \ lo=~mask(l&63),hi=mask(((r-1)&63)+1);\n                        if(first==last)dst[first]|=lo&hi;\n\
    \                        else{\n                            dst[first]|=lo;\n\
    \                            std::fill(dst.begin()+first+1,dst.begin()+last,~u64(0));\n\
    \                            dst[last]|=hi;\n                        }\n     \
    \               }\n                    l=r;\n                }\n            }\n\
    \        };\n\n        for(int level=0;level<LOG;++level){\n            const\
    \ bool runs=level>=split_level;\n            emit(level,words,runs);\n       \
    \     if(quad){\n                const bool single=(LOG&1)&&level==0;\n      \
    \          if(single){\n                    if(!counts[level][0]||!counts[level][1])quad->append_uniform(n,level,!counts[level][0]);\n\
    \                    else quad->template append_one_plane<false>(words,n,level,0);\n\
    \                }else if constexpr(LOG>1){\n                    if(((LOG-level)&1)==0&&level+1<LOG){\n\
    \                        const bool hi_fixed=!counts[level][0]||!counts[level][1];\n\
    \                        const bool lo_fixed=!counts[level+1][0]||!counts[level+1][1];\n\
    \                        const int hi=!counts[level][0],lo=!counts[level+1][0];\n\
    \                        if(hi_fixed&&lo_fixed)quad->append_uniform(n,level,hi*2+lo);\n\
    \                        else if(lo_fixed)quad->template append_one_plane<true>(words,n,level,lo);\n\
    \                        else{\n                            emit(level+1,low,runs);\n\
    \                            if(hi_fixed)quad->template append_one_plane<false>(low,n,level,hi);\n\
    \                            else quad->append_planes(words,low,n,level);\n  \
    \                      }\n                    }\n                }\n         \
    \   }\n            bv[level].build_packed(words,n,!quad);\n            int zero=mid[level]=counts[level][0];\n\
    \            if(zero&&zero!=n){\n                if(runs){\n                 \
    \   auto old=order;int k=0;\n                    for(int bit_value=0;bit_value<2;++bit_value)\n\
    \                        for(int j=0;j<groups;++j)\n                         \
    \   if(bit(symbol[old[j]],level)==bool(bit_value))order[k++]=old[j];\n       \
    \         }else{\n                    int l=0,r=zero;\n                    for(auto\
    \ d:codes)if(bit(symbol[d],level))next[r++]=d;else next[l++]=d;\n            \
    \        codes.swap(next);\n                }\n            }\n            if(level+1==split_level){\n\
    \                int i=0;\n                for(int j=0;j<groups;++j){\n      \
    \              const auto d=codes[i];order[j]=d;i+=freq[d];\n                }\n\
    \                assert(i==n);\n            }\n        }\n        quad_valid=bool(quad);\n\
    \        return true;\n    }\n\n    template<bool HAS_CONSTANT>void build_levels(const\
    \ std::vector<T>& a,u64 first,u64 varying){\n        // For all-varying data,\
    \ compile out the constant-layer checks in the\n        // original packing and\
    \ stable partition loops.\n        std::array<std::vector<u64>,HAS_CONSTANT?2:0>\
    \ constant_words;\n        auto build_uniform=[&](int level){\n            if(bit(varying,level))return\
    \ false;\n            bool b=bit(first,level);\n            auto& words=constant_words[b];\n\
    \            if(words.empty()&&n)words.assign((std::size_t(n)+63)/64,b?~u64(0):u64(0));\n\
    \            bv[level].build_packed(words,n,!quad);\n            mid[level]=b?0:n;\n\
    \            return true;\n        };\n        auto build_quad_level=[&](const\
    \ std::vector<T>& cur,int level){\n            if(!quad)return;\n            const\
    \ bool single=(LOG&1)&&level==0;\n            if(!single&&((LOG-level)&1))return;\n\
    \            int shift=LOG-level-(single?1:2);\n            u64 mask=single?1:3;\n\
    \            if(((varying>>shift)&mask)==0)quad->append_uniform(n,level,int((u64(first)>>shift)&mask));\n\
    \            else quad->append(cur,level);\n        };\n        int last_varying=LOG-1;\n\
    \        if constexpr(HAS_CONSTANT){\n            if(!varying){\n            \
    \    for(int level=0;level<LOG;++level){build_quad_level(a,level);build_uniform(level);}\n\
    \                quad_valid=bool(quad);return;\n            }\n            for(u64\
    \ tail=varying;!(tail&1);tail>>=1)--last_varying;\n        }\n\n#if defined(__AVX2__)\
    \ && !defined(EEZ_NO_SIMD)\n        // Extract 8 x 32-bit or 4 x 64-bit values\
    \ per vector directly into\n        // packed leaves, avoiding the intermediate\
    \ byte-per-bit array.\n        if constexpr(sizeof(T)==4 || sizeof(T)==8) {\n\
    \            std::vector<T> cur=a,nxt(n);\n            std::vector<u64> packed((std::size_t(n)+63)/64);\n\
    #if defined(__BMI2__) && defined(__x86_64__)\n            std::vector<u64> low_original,low_binary;\n\
    \            auto append_bits=[](std::vector<u64>& out,int pos,u64 word,int count){\n\
    \                if(!count)return;\n                int offset=pos&63;\n     \
    \           out[std::size_t(pos)/64]|=word<<offset;\n                if(offset&&count>64-offset)out[std::size_t(pos)/64+1]|=word>>(64-offset);\n\
    \            };\n#endif\n            for(int level=0;level<LOG;++level){\n#if\
    \ defined(__BMI2__) && defined(__x86_64__)\n                // Build both binary\
    \ slices and their four-way read index from\n                // the same two original-order\
    \ planes. The second binary slice\n                // is stable by the high bit;\
    \ PEXT packs either high-bit cohort.\n                if constexpr(LOG>=2)\n \
    \               if(quad&&n>=1024&&level+1<LOG&&((LOG-level)&1)==0\n          \
    \         &&(!HAS_CONSTANT||(bit(varying,level)&&bit(varying,level+1)))){\n  \
    \                  low_original.resize(packed.size());\n                    low_binary.assign(packed.size(),0);\n\
    \                    const int digit_shift=LOG-level-2;\n                    const\
    \ auto shift=_mm_cvtsi32_si128(digit_shift);\n                    for(int pos=0;pos<n;){\n\
    \                        int len=std::min(64,n-pos),j=0;u64 high=0,low=0;\n  \
    \                      if constexpr(sizeof(T)==4){\n                         \
    \   for(;j+8<=len;j+=8){\n                                auto v=_mm256_srl_epi32(_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j)),shift);\n                                auto lo=_mm256_slli_epi32(v,31),hi=_mm256_slli_epi32(v,30);\n\
    \                                low|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(lo))))<<j;\n\
    \                                high|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(hi))))<<j;\n\
    \                            }\n                        }else{\n             \
    \               for(;j+4<=len;j+=4){\n                                auto v=_mm256_srl_epi64(_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j)),shift);\n                                auto lo=_mm256_slli_epi64(v,63),hi=_mm256_slli_epi64(v,62);\n\
    \                                low|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(lo))))<<j;\n\
    \                                high|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(hi))))<<j;\n\
    \                            }\n                        }\n                  \
    \      for(;j<len;++j){\n                            u64 c=(as_u64(cur[pos+j])>>digit_shift)&3;\n\
    \                            low|=(c&1)<<j;high|=(c>>1)<<j;\n                \
    \        }\n                        packed[pos>>6]=high;low_original[pos>>6]=low;pos+=len;\n\
    \                    }\n                    auto buckets=quad->append_planes(packed,low_original,n,level);\n\
    \                    int p0=0,p1=buckets[0]+buckets[1];\n                    const\
    \ int low_zero=buckets[0]+buckets[2];\n                    mid[level]=p1;mid[level+1]=low_zero;\n\
    \                    for(int pos=0;pos<n;){\n                        const int\
    \ len=std::min(64,n-pos);\n                        const u64 high=packed[pos>>6],low=low_original[pos>>6];\n\
    \                        const u64 selected0=~high&(len==64?~u64(0):(u64(1)<<len)-1);\n\
    \                        const int ones=__builtin_popcountll(high);\n        \
    \                append_bits(low_binary,p0,_pext_u64(low,selected0),len-ones);\n\
    \                        append_bits(low_binary,p1,_pext_u64(low,high),ones);\n\
    \                        p0+=len-ones;p1+=ones;pos+=len;\n                   \
    \ }\n                    bv[level].build_packed(packed,n,false);\n           \
    \         bv[level+1].build_packed(low_binary,n,false);\n                    if\
    \ constexpr(LOG>=4){\n                        if(level+1<last_varying){\n    \
    \                        // Low partitions the high-stable order, yielding 0,2,1,3.\n\
    \                            std::array<int,4> out{0,low_zero,buckets[0],low_zero+buckets[1]};\n\
    \                            for(int i=0;i<n;++i){\n                         \
    \       T x=cur[i];auto c=(as_u64(x)>>digit_shift)&3;\n                      \
    \          nxt[out[c]++]=x;\n                            }\n                 \
    \           cur.swap(nxt);\n                        }\n                    }\n\
    \                    ++level;\n                    continue;\n               \
    \ }\n#endif\n                if constexpr(HAS_CONSTANT){\n                   \
    \ build_quad_level(cur,level);\n                    if(build_uniform(level))continue;\n\
    \                }else if(quad)quad->append(cur,level);\n                const\
    \ auto shift=_mm_cvtsi32_si128(LOG-1-level);\n                for(int pos=0;pos<n;)\
    \ {\n                    int len=std::min(64,n-pos),j=0;u64 word=0;\n        \
    \            if constexpr(sizeof(T)==4) {\n                        for(;j+8<=len;j+=8)\
    \ {\n                            auto v=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j));\n                            v=_mm256_slli_epi32(_mm256_srl_epi32(v,shift),31);\n\
    \                            word|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(v))))<<j;\n\
    \                        }\n                    } else {\n                   \
    \     for(;j+4<=len;j+=4) {\n                            auto v=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j));\n                            v=_mm256_slli_epi64(_mm256_srl_epi64(v,shift),63);\n\
    \                            word|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(v))))<<j;\n\
    \                        }\n                    }\n                    for(;j<len;++j)word|=u64(bit(as_u64(cur[pos+j]),level))<<j;\n\
    \                    packed[std::size_t(pos)/64]=word;pos+=len;\n            \
    \    }\n                bv[level].build_packed(packed,n,!quad);\n            \
    \    int z=n-bv[level].rank1(n);mid[level]=z;\n                if constexpr(HAS_CONSTANT){\n\
    \                    if(level==last_varying)continue;\n                }else if(level+1==LOG)break;\n\
    \                int p0=0,p1=z;\n                for(int i=0;i<n;++i) {\n    \
    \                int b=bit(as_u64(cur[i]),level);nxt[b?p1:p0]=cur[i];p1+=b;p0+=1-b;\n\
    \                }\n                cur.swap(nxt);\n            }\n          \
    \  quad_valid=bool(quad);return;\n        }\n#endif\n\n        std::vector<T>\
    \ cur=a,nxt(n);\n        std::vector<std::uint8_t> bits(n);\n\n        for(int\
    \ level=0;level<LOG;++level){\n            if constexpr(HAS_CONSTANT){\n     \
    \           build_quad_level(cur,level);\n                if(build_uniform(level))continue;\n\
    \            }else if(quad)quad->append(cur,level);\n            int z=0;\n  \
    \          for(int i=0;i<n;++i){\n                bool b=bit(as_u64(cur[i]),level);\n\
    \                bits[i]=(std::uint8_t)b;\n                z+=!b;\n          \
    \  }\n            mid[level]=z;\n            bv[level].build(bits,!quad);\n\n\
    \            if constexpr(HAS_CONSTANT){\n                if(level==last_varying)continue;\n\
    \            }else if(level+1==LOG)break;\n\n            int p0=0,p1=z;\n    \
    \        for(int i=0;i<n;++i){\n                int b=bits[i];nxt[b?p1:p0]=cur[i];p1+=b;p0+=1-b;\n\
    \            }\n            cur.swap(nxt);\n        }\n\n        quad_valid=bool(quad);\n\
    \    }\npublic:\n    void build(const std::vector<T>& a){\n        assert(a.size()<=std::size_t(INT_MAX));\n\
    \        invalidate_quad(); n=(int)a.size();\n        if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();\n\
    \        for([[maybe_unused]] T x:a)assert(valid_value(x));\n\n        // Saturating\
    \ OR: once all representable bits have varied, later\n        // samples cannot\
    \ change the result. Use a short first block for wide\n        // data, then fully\
    \ vectorizable chunks for narrow data.\n        constexpr int effective_bits=std::min(LOG,std::numeric_limits<T>::digits);\n\
    \        constexpr u64 full_mask=~u64(0)>>(64-effective_bits);\n        const\
    \ U first=a.empty()?U(0):U(a.front());\n        U changed=0;std::size_t i=0;\n\
    \        if(n>=1024){\n            for(;i<a.size()&&U(a[i])==first;++i){}\n  \
    \          if(i==a.size()){build_levels<true>(a,first,0);return;}\n          \
    \  const U second=U(a[i]);changed=first^second;\n            int second_count=0;\n\
    \            bool two_values=true;\n            for(;i<a.size();++i){\n      \
    \          const U x=U(a[i]);\n                if(x==second)++second_count;\n\
    \                else if(x!=first){changed|=first^x;++i;two_values=false;break;}\n\
    \            }\n            if(two_values){build_two_values(a,first,second,second_count);return;}\n\
    \        }\n        while(i<a.size()&&u64(changed)!=full_mask){\n            std::size_t\
    \ end=i+std::min<std::size_t>(1024,a.size()-i);\n            for(;i<end;++i)changed|=U(a[i])^first;\n\
    \        }\n        if constexpr(LOG==effective_bits){\n            if(u64(changed)==full_mask){build_levels<false>(a,first,changed);return;}\n\
    \        }\n        build_levels<true>(a,first,changed);\n    }\n\n    // Opt-in\
    \ for small sets of distinct wide values. The result is an\n    // ordinary fully\
    \ mutable matrix; a rejected input is built normally.\n    void build_small_alphabet(const\
    \ std::vector<T>& a){\n        if constexpr(LOG>=24&&std::numeric_limits<T>::digits>=24){\n\
    \            if(a.size()>=4096){\n                assert(a.size()<=std::size_t(INT_MAX));\n\
    \                invalidate_quad();n=int(a.size());\n                if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();\n\
    \                for([[maybe_unused]] T x:a)assert(valid_value(x));\n        \
    \        if(try_build_few_values(a))return;\n            }\n        }\n      \
    \  build(a);\n    }\n\n    // Construct [0,count) without materializing the values.\
    \ All subsequent\n    // operations and query preparation use the ordinary mutable\
    \ data structure.\n    void build_iota(int count){\n        using Plane=detail::WaveletIotaPlane;\n\
    \        assert(count>=0);\n        if(count){\n            assert(u64(count-1)<=u64(std::numeric_limits<T>::max()));\n\
    \            if constexpr(LOG<64)assert((u64(count-1)>>LOG)==0);\n        }\n\
    \        invalidate_quad();\n        n=count;\n        if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();\n\
    \        std::vector<u64> words((std::size_t(n)+63)/64),low;\n        u64 preceding=0;\n\
    \        for(int level=0;level<LOG;++level){\n            const int shift=LOG-level-1;\n\
    \            const auto order=Plane::make(n,shift,preceding);\n            const\
    \ int zero=mid[level]=Plane::zeros(n,shift);\n            // Only leading planes\
    \ can be all zero; words starts zeroed.\n            if(zero<n)order.emit(words,n,shift);\n\
    \            if(quad){\n                const bool single=(LOG&1)&&level==0;\n\
    \                if(single){\n                    if(zero==n)quad->append_uniform(n,level,0);\n\
    \                    else quad->template append_one_plane<false>(words,n,level,0);\n\
    \                }else if constexpr(LOG>1){\n                    if(((LOG-level)&1)==0){\n\
    \                        const int low_zero=Plane::zeros(n,shift-1);\n       \
    \                 if(low_zero==n)quad->append_uniform(n,level,0);\n          \
    \              else{\n                            if(low.empty())low.resize(words.size());\n\
    \                            // Both Quad planes are in the high bit's input order,\n\
    \                            // not the order after its binary stable partition.\n\
    \                            order.emit(low,n,shift-1);\n                    \
    \        if(zero==n)quad->template append_one_plane<false>(low,n,level,0);\n \
    \                           else quad->append_planes(words,low,n,level);\n   \
    \                     }\n                    }\n                }\n          \
    \  }\n            bv[level].build_packed(words,n,!quad);\n            // On appending\
    \ b to the truncated prefix, reversed order first\n            // separates parity.\
    \ The earlier same-parity count is preserved;\n            // when b=1, all p+1\
    \ smaller even prefixes come before it.\n            if(0<shift&&shift<31&&((u64(n)>>shift)&1))\n\
    \                preceding+=(u64(n)>>(shift+1))+1;\n        }\n        quad_valid=bool(quad);\n\
    \    }\n\n    T access(int k)const{\n        assert(0<=k&&k<n);\n        if(quad_valid)return\
    \ quad->access(k);\n        u64 x=0;\n        int p=k;\n        for(int level=0;level<LOG;++level){\n\
    \            auto [b,o]=bv[level].access_rank(p);\n            x=(x<<1)|u64(b);\n\
    \            p=b?mid[level]+o:p-o;\n        }\n        return (T)x;\n    }\n \
    \   T get(int k)const{return access(k);}\n    T operator[](int k)const{return\
    \ access(k);}\n    // Output must not overlap indices. Repeated and unsorted positions\
    \ are allowed.\n    void access_many(const int* indices,std::size_t count,T* output)const{\n\
    \        assert(count==0||(indices&&output));\n        if(quad_valid){quad->access_many(indices,count,output);return;}\n\
    \        std::size_t i=0;\n        for(;count-i>=8;i+=8){\n            int pos[8],ranks[8];bool\
    \ bits[8];u64 values[8]{};\n            for(int j=0;j<8;++j)pos[j]=indices[i+j];\n\
    \            for(int level=0;level<LOG;++level){\n                bv[level].template\
    \ access_rank_batch<8>(pos,bits,ranks);\n                for(int j=0;j<8;++j){\n\
    \                    values[j]=(values[j]<<1)|u64(bits[j]);\n                \
    \    pos[j]=bits[j]?mid[level]+ranks[j]:pos[j]-ranks[j];\n                }\n\
    \            }\n            for(int j=0;j<8;++j)output[i+j]=T(values[j]);\n  \
    \      }\n        for(;i<count;++i)output[i]=access(indices[i]);\n    }\n    std::vector<T>\
    \ access_many(const std::vector<int>& indices)const{\n        std::vector<T> result(indices.size());access_many(indices.data(),indices.size(),result.data());return\
    \ result;\n    }\n    // Return the current sequence in position order without\
    \ a rank tree\n    // traversal per element, leaving any prepared indexes available.\n\
    \    std::vector<T> to_vector()const{\n        if(!n)return {};\n        if(quad_valid)return\
    \ quad->to_vector();\n        detail::WaveletInverse<T> result(n);\n        for(int\
    \ level=LOG-1;level>=0;--level){\n            const int shift=LOG-1-level,zeros=mid[level];\n\
    \            if(zeros==0||zeros==n){result.fixed(unsigned(zeros==0),shift);continue;}\n\
    \            const auto packed=bv[level].packed_snapshot();\n            result.scatter(std::array<int,2>{0,zeros},shift,[&](const\
    \ auto& put){\n                for(int pos=0;pos<n;){\n                    u64\
    \ word=packed[pos>>6];const int width=std::min(64,n-pos);\n                  \
    \  for(int j=0;j<width;++j){put(unsigned(word&1));word>>=1;}\n               \
    \     pos+=width;\n                }\n            });\n        }\n        return\
    \ result.finish();\n    }\n\n    void insert(int k,T x){\n        invalidate_quad();\n\
    \        assert(0<=k&&k<=n);\n        assert(valid_value(x));\n        u64 v=as_u64(x);\n\
    \        int p=k;\n        for(int level=0;level<LOG;++level){\n            bool\
    \ b=bit(v,level);\n            int o=bv[level].insert_rank(p,b);\n           \
    \ int np=b?mid[level]+o:p-o;\n            if(!b)++mid[level];\n            p=np;\n\
    \        }\n        ++n;\n    }\n    void push_back(T x){insert(n,x);}\n\n   \
    \ T erase(int k){\n        invalidate_quad();\n        assert(0<=k&&k<n);\n  \
    \      u64 x=0;\n        int p=k;\n        for(int level=0;level<LOG;++level){\n\
    \            auto [b,o]=bv[level].erase_rank(p);\n            int np=b?mid[level]+o:p-o;\n\
    \            if(b)x|=u64(1)<<(LOG-1-level);\n\n            if(!b)--mid[level];\n\
    \            p=np;\n        }\n        --n;\n        return (T)x;\n    }\n   \
    \ T pop_back(){\n        assert(n);\n        return erase(n-1);\n    }\n    T\
    \ set(int k,T x){\n        assert(0<=k&&k<n);assert(valid_value(x));\n       \
    \ if(quad_valid&&quad->access(k)==x)return x;\n        invalidate_quad();\n  \
    \      int from=k,to=k;u64 old=0,v=as_u64(x);\n        for(int level=0;level<LOG;++level){\n\
    \            bool b=bit(v,level),ob;int old_rank,new_rank;\n            if(from==to){auto\
    \ q=bv[level].set_rank(from,b);ob=q.first;old_rank=new_rank=q.second;}\n     \
    \       else{\n                auto q=bv[level].move_rank(from,to,b);ob=q.previous;old_rank=q.old_rank;new_rank=q.new_rank;\n\
    \            }\n            old=(old<<1)|u64(ob);\n            int next_from=ob?mid[level]+old_rank:from-old_rank;\n\
    \            int after_erase=mid[level]-int(!ob);\n            int next_to=b?after_erase+new_rank:to-new_rank;\n\
    \            mid[level]=after_erase+int(!b);from=next_from;to=next_to;\n     \
    \   }\n        return T(old);\n    }\n\n    int rank(T x,int l,int r)const{\n\
    \        range_check(l,r);\n        if(!valid_value(x))return 0;\n        u64\
    \ v=as_u64(x);\n\n        if(quad_valid)return quad->equal(x,l,r);\n        for(int\
    \ level=0;level<LOG && l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            if(bit(v,level)){\n                l=mid[level]+ol;\n           \
    \     r=mid[level]+orr;\n            }else{\n                l-=ol;\n        \
    \        r-=orr;\n            }\n        }\n        return r-l;\n    }\n    int\
    \ rank(T x,int r)const{return rank(x,0,r);}\n\n    // Original position of the\
    \ zero-based kth occurrence of x in [l,r), or -1.\n    int range_select(int l,int\
    \ r,T x,int k)const{\n        range_check(l,r);\n        if(k<0||k>=r-l||!valid_value(x))return\
    \ -1;\n        if(r-l==1)return access(l)==x?l:-1;\n        // The prepared digit\
    \ layout differs from two binary levels;\n        // invert within that same prepared\
    \ layout without a second index.\n        if(quad_valid){\n            if(r-l<=16){\n\
    \                if(r-l>4&&quad->equal(x,l,r)<=k)return -1;\n                for(int\
    \ p=l;p<r;++p)if(quad->access(p)==x&&k--==0)return p;\n                return\
    \ -1;\n            }\n            if(n>=1024)return quad->select_value(x,l,r,k);\n\
    \            const int right=quad->equal(x,0,r);\n            if(right<=k)return\
    \ -1;\n            const int left=l?quad->equal(x,0,l):0, count=right-left;\n\
    \            if(k>=count)return -1;\n            if(count==r-l)return l+k;\n \
    \           const int goal=left+k;\n            for(--r;l<r;){\n             \
    \   const int m=l+(r-l)/2;\n                if(quad->equal(x,0,m+1)>goal)r=m;else\
    \ l=m+1;\n            }\n            return l;\n        }\n        const u64 v=as_u64(x);\n\
    \        int level=0;\n        for(;level<LOG&&r-l>1;++level){\n            const\
    \ auto [a,b]=bv[level].rank1_pair(l,r);\n            if(bit(v,level)){l=mid[level]+a;r=mid[level]+b;}\n\
    \            else{l-=a;r-=b;}\n            if(k>=r-l)return -1;\n        }\n \
    \       // A singleton needs only a suffix equality check; undoing its\n     \
    \   // remaining partitions would take us back to this same position.\n      \
    \  if(level<LOG){\n            int p=l;\n            for(int j=level;j<LOG;++j){\n\
    \                const auto [b,o]=bv[j].access_rank(p);\n                if(b!=bit(v,j))return\
    \ -1;\n                p=b?mid[j]+o:p-o;\n            }\n        }\n        //\
    \ Stable digit partitions preserve occurrence order within the value.\n      \
    \  int p=l+k;\n        while(level-->0)\n            p=bit(v,level)?bv[level].select1(p-mid[level]):bv[level].select0(p);\n\
    \        return p;\n    }\n    int select(T x,int k)const{return range_select(0,n,x,k);}\n\
    \    // Bit j denotes whether position l+j contains x. Padding bits are zero.\n\
    \    std::vector<std::uint64_t> equal_positions_packed(int l,int r,T x)const{\n\
    \        range_check(l,r);\n        const int len=r-l;\n        if(!len||!valid_value(x))return\
    \ std::vector<u64>((std::size_t(len)+63)/64);\n        if(len<=4){\n         \
    \   u64 word=0;\n            if(quad_valid){\n                std::array<int,4>\
    \ ids{};\n                std::array<T,4> values{};\n                for(int j=0;j<len;++j)ids[j]=l+j;\n\
    \                quad->access_many(ids.data(),std::size_t(len),values.data());\n\
    \                for(int j=0;j<len;++j)word|=u64(values[j]==x)<<j;\n         \
    \   }else for(int j=0;j<len;++j)word|=u64(access(l+j)==x)<<j;\n            return\
    \ {word};\n        }\n        const u64 value=as_u64(x);\n        if(quad_valid)return\
    \ quad->equal_positions_packed(l,r,value);\n        return detail::equal_mask_reverse<LOG>(l,r,\n\
    \            [&](int level,int a,int b){\n                const auto [u,v]=bv[level].rank1_pair(a,b);\n\
    \                if(bit(value,level))return std::pair<int,int>{mid[level]+u,mid[level]+v};\n\
    \                return std::pair<int,int>{a-u,b-v};\n            },\n       \
    \     [&](int level,int a,int b,const auto& emit){\n                const bool\
    \ want=bit(value,level);\n                bv[level].visit_packed_slice(a,b,[&](u64\
    \ bits,int width){emit(want?bits:~bits,width);});\n            },\n          \
    \  [&](int level,int,int,int p){\n                return bit(value,level)?bv[level].select1(p-mid[level]):bv[level].select0(p);\n\
    \            },[](u64 x){return DynamicBitVector::pc(x);});\n    }\n    std::vector<std::uint64_t>\
    \ equal_positions_packed(T x)const{return equal_positions_packed(0,n,x);}\n  \
    \  // Bit j denotes whether the value at l+j is strictly below bound.\n    //\
    \ No live slot or prepared index changes; high tail bits are zero.\n    std::vector<std::uint64_t>\
    \ less_positions_packed(int l,int r,T bound)const{\n        range_check(l,r);\n\
    \        const int len=r-l;\n        if(!len||bound<=T(0))return detail::constant_position_mask(len,false);\n\
    \        if(!valid_value(bound))return detail::constant_position_mask(len,true);\n\
    \        if(len<=4){\n            u64 word=0;\n            if(quad_valid){\n \
    \               std::array<int,4> ids{};\n                std::array<T,4> values{};\n\
    \                for(int j=0;j<len;++j)ids[j]=l+j;\n                quad->access_many(ids.data(),std::size_t(len),values.data());\n\
    \                for(int j=0;j<len;++j)word|=u64(values[j]<bound)<<j;\n      \
    \      }else for(int j=0;j<len;++j)word|=u64(access(l+j)<bound)<<j;\n        \
    \    return {word};\n        }\n        const u64 value=as_u64(bound);\n     \
    \   if(quad_valid)return quad->less_positions_packed(l,r,value);\n        return\
    \ detail::less_mask_reverse<LOG>(l,r,\n            [&](int level,int a,int b){\n\
    \                const auto [u,v]=bv[level].rank1_pair(a,b);\n               \
    \ if(bit(value,level))return detail::PackedThresholdStep{mid[level]+u,mid[level]+v,(b-v)-(a-u)};\n\
    \                return detail::PackedThresholdStep{a-u,b-v,0};\n            },\n\
    \            [&](int level,int a,int b,const auto& emit){\n                const\
    \ bool one=bit(value,level);\n                bv[level].visit_packed_slice(a,b,[&](u64\
    \ x,int width){emit(one?x:~x,one?~x:0,width);});\n            },[](u64 x){return\
    \ DynamicBitVector::pc(x);});\n    }\n    std::vector<std::uint64_t> less_positions_packed(T\
    \ bound)const{return less_positions_packed(0,n,bound);}\n    int count(int l,int\
    \ r,T x)const{return rank(x,l,r);}\n\n    Quantile kth_smallest_with_count(int\
    \ l,int r,int k)const{\n        range_check(l,r);\n        assert(0<=k&&k<r-l);\n\
    \n        if(quad_valid){auto q=quad->kth(l,r,k);return {q.value,q.less,q.equal};}\n\
    \        u64 x=0;int original_k=k;\n        for(int level=0;level<LOG && l<r;++level){\n\
    \            auto [ol,orr]=bv[level].rank1_pair(l,r);\n            int zl=l-ol,zr=r-orr;\n\
    \            int z=zr-zl;\n\n            if(k<z){\n                l=zl;\n   \
    \             r=zr;\n            }else{\n                x|=u64(1)<<(LOG-1-level);\n\
    \                k-=z;\n                l=mid[level]+ol;\n                r=mid[level]+orr;\n\
    \            }\n        }\n        return {T(x),original_k-k,r-l};\n    }\n  \
    \  T kth_smallest(int l,int r,int k)const{return kth_smallest_with_count(l,r,k).value;}\n\
    \    T kth_largest(int l,int r,int k)const{\n        range_check(l,r);\n     \
    \   assert(0<=k&&k<r-l);\n        return kth_smallest(l,r,r-l-1-k);\n    }\n\n\
    \    int range_freq(int l,int r,T upper)const{\n        range_check(l,r);\n  \
    \      if(negative(upper))return 0;\n\n        u64 v=as_u64(upper);\n        if\
    \ constexpr(LOG<64){\n            if(v>=(u64(1)<<LOG))return r-l;\n        }\n\
    \n        if(quad_valid)return quad->less(upper,l,r);\n        int ans=0;\n  \
    \      for(int level=0;level<LOG && l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            int zl=l-ol,zr=r-orr;\n\n            if(bit(v,level)){\n        \
    \        ans+=zr-zl;\n                l=mid[level]+ol;\n                r=mid[level]+orr;\n\
    \            }else{\n                l=zl;\n                r=zr;\n          \
    \  }\n        }\n        return ans;\n    }\n    int range_freq(int l,int r,T\
    \ lower,T upper)const{\n        range_check(l,r);\n        if(!(lower<upper))return\
    \ 0;\n        if constexpr(LOG>4){\n            // Keep the ordinary pair counters\
    \ for widely separated bounds.\n            if(quad_valid&&((as_u64(lower)^as_u64(upper))>>(LOG-4))==0\n\
    \               &&valid_value(lower)&&valid_value(upper))\n                return\
    \ quad->between(lower,upper,l,r);\n        }\n        auto result=count_less_pair(l,r,lower,upper);return\
    \ result.second-result.first;\n    }\n\n    Counts rank_all(int l,int r,T x)const{\n\
    \        range_check(l,r);int total=r-l;\n        if(negative(x))return {0,0,total};\n\
    \        if(!valid_value(x))return {total,0,0};\n        if(quad_valid){auto q=quad->less_equal(x,l,r);return\
    \ {q.first,q.second,total-q.first-q.second};}\n        int less=0;u64 v=as_u64(x);\n\
    \        for(int level=0;level<LOG&&l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            if(bit(v,level)){less+=(r-l)-(orr-ol);l=mid[level]+ol;r=mid[level]+orr;}\n\
    \            else{l-=ol;r-=orr;}\n        }\n        return {less,r-l,total-less-(r-l)};\n\
    \    }\n    // Counts values <lower and <upper, sharing their common bit prefix.\n\
    \    std::pair<int,int> count_less_pair(int l,int r,T lower,T upper)const{\n \
    \       range_check(l,r);assert(lower<=upper);\n        if(lower==upper){int c=range_freq(l,r,lower);return\
    \ {c,c};}\n        if(!valid_value(lower)||!valid_value(upper))return {range_freq(l,r,lower),range_freq(l,r,upper)};\n\
    \        if(quad_valid)return quad->less_pair(lower,upper,l,r);\n        u64 lo=as_u64(lower),hi=as_u64(upper);int\
    \ ans=0;\n        for(int level=0;level<LOG&&l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            int zl=l-ol,zr=r-orr;bool a=bit(lo,level),b=bit(hi,level);\n    \
    \        if(a!=b)return {less_suffix(level+1,zl,zr,lo,ans),less_suffix(level+1,mid[level]+ol,mid[level]+orr,hi,ans+(zr-zl))};\n\
    \            if(a){ans+=zr-zl;l=mid[level]+ol;r=mid[level]+orr;}else{l=zl;r=zr;}\n\
    \        }\n        return {ans,ans};\n    }\n    Neighbors neighbors(int l,int\
    \ r,T x)const{return neighbors_impl<true,true>(l,r,x);}\n\n    std::optional<T>\
    \ prev_value(int l,int r,T upper)const{\n        return neighbors_impl<true,false>(l,r,upper).previous;\n\
    \    }\n    std::optional<T> next_value(int l,int r,T lower)const{\n        return\
    \ neighbors_impl<false,true>(l,r,lower).next;\n    }\n};\n\n}\n\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/DynamicWaveletMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/DynamicWaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cassert>\n#include <climits>\n\
    #include <cstdint>\n#include <cstring>\n#include <new>\n#include <limits>\n#include\
    \ <memory>\n#include <optional>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n#if (defined(__AVX2__) || defined(__BMI2__) || defined(__SSE2__))\
    \ && !defined(EEZ_NO_SIMD)\n#include <immintrin.h>\n#endif\n\n#ifndef EEZ_WM_QUAD_INDEX\n\
    #define EEZ_WM_QUAD_INDEX 1\n#endif\n#ifndef EEZ_BV_RANGE_UPDATE\n#define EEZ_BV_RANGE_UPDATE\
    \ 0\n#endif\n#ifndef EEZ_BV_MOVE_PAIR\n#define EEZ_BV_MOVE_PAIR 0\n#endif\n#ifndef\
    \ EEZ_BV_LEAF_SIMD\n#define EEZ_BV_LEAF_SIMD 0\n#endif\n#ifndef EEZ_QUAD_RETAIN\n\
    #define EEZ_QUAD_RETAIN 1\n#endif\nnamespace eez {\n\n#ifndef EEZ_BV_WORDS\n#define\
    \ EEZ_BV_WORDS 64\n#endif\n#ifndef EEZ_BV_FANOUT\n#define EEZ_BV_FANOUT 16\n#endif\n\
    #ifndef EEZ_BV_GROUP\n#define EEZ_BV_GROUP 4\n#endif\n#ifndef EEZ_BV_SIMD_SHIFT\n\
    #define EEZ_BV_SIMD_SHIFT 1\n#endif\n#ifndef EEZ_BV_PREFETCH\n#define EEZ_BV_PREFETCH\
    \ 0\n#endif\n#ifndef EEZ_BV_SEARCH\n#define EEZ_BV_SEARCH 0\n#endif\n#ifndef EEZ_BV_STATIC_INDEX\n\
    #define EEZ_BV_STATIC_INDEX 1\n#endif\n#ifndef EEZ_BV_BUFFER\n#define EEZ_BV_BUFFER\
    \ 0\n#endif\n#ifndef EEZ_BV_FILL\n#define EEZ_BV_FILL 80\n#endif\nnamespace detail\
    \ {\n// A contiguous arena for trivial nodes. Unused capacity is never zero-filled.\n\
    // Allocation creates all object lifetimes with new T[], retaining C++17 support.\n\
    template<class T> class NodeArena {\n    static_assert(std::is_trivial_v<T> &&\
    \ std::is_trivially_copyable_v<T>);\n    std::unique_ptr<T[]> data_;\n    std::uint32_t\
    \ used_ = 0, capacity_ = 0;\npublic:\n    NodeArena() = default;\n    NodeArena(const\
    \ NodeArena& other) {\n        reserve(other.used_); used_ = other.used_;\n  \
    \      if (used_) std::memcpy(data_.get(),other.data_.get(),std::size_t(used_)*sizeof(T));\n\
    \    }\n    NodeArena& operator=(const NodeArena& other) { if (this != &other)\
    \ { NodeArena tmp(other); swap(tmp); } return *this; }\n    NodeArena(NodeArena&&\
    \ other) noexcept { swap(other); }\n    NodeArena& operator=(NodeArena&& other)\
    \ noexcept { if (this != &other) { NodeArena tmp(std::move(other)); swap(tmp);\
    \ } return *this; }\n    void swap(NodeArena& other) noexcept {\n        data_.swap(other.data_);\
    \ std::swap(used_,other.used_); std::swap(capacity_,other.capacity_);\n    }\n\
    \    T& operator[](std::size_t i) noexcept { return data_[i]; }\n    const T&\
    \ operator[](std::size_t i) const noexcept { return data_[i]; }\n    std::size_t\
    \ size() const noexcept { return used_; }\n    std::size_t capacity() const noexcept\
    \ { return capacity_; }\n    void clear() noexcept { used_ = 0; }\n    void reserve(std::size_t\
    \ n) {\n        if (n <= capacity_) return;\n        if (n > std::size_t(INT_MAX))\
    \ throw std::bad_alloc();\n        std::unique_ptr<T[]> next(new T[n]);\n    \
    \    if (used_) std::memcpy(next.get(),data_.get(),std::size_t(used_)*sizeof(T));\n\
    \        data_.swap(next); capacity_ = std::uint32_t(n);\n    }\n    void emplace_back()\
    \ {\n        if (used_ == capacity_) reserve(capacity_ ? std::min(std::size_t(INT_MAX),std::size_t(capacity_)*2)\
    \ : 16);\n        if (used_ == std::uint32_t(INT_MAX)) throw std::bad_alloc();\n\
    \        ++used_; // The caller initializes the live fields, not padding/capacity.\n\
    \    }\n};\n}\n\ntemplate<class T,int LOG> class QuadIndex;\ntemplate<class T,int\
    \ LOG> class DynamicWaveletMatrix;\n\n// B+ tree with independently tuned leaf\
    \ blocks and SIMD-searchable inner nodes.\n// A negative handle encodes a leaf\
    \ index (~index); other handles are inner nodes.\nclass DynamicBitVector {\n \
    \   template<class,int> friend class DynamicWaveletMatrix;\n    template<class,int>\
    \ friend class QuadIndex;\n    using u64 = std::uint64_t;\n    static constexpr\
    \ int WORDS = EEZ_BV_WORDS, FANOUT = EEZ_BV_FANOUT, GROUP = EEZ_BV_GROUP;\n  \
    \  static constexpr int CAP = WORDS*64, HALF = WORDS/2, GROUPS = (WORDS+GROUP-1)/GROUP;\n\
    \    static constexpr int BUILD_WORDS = WORDS*EEZ_BV_FILL/100 > 0 ? WORDS*EEZ_BV_FILL/100\
    \ : 1;\n    static constexpr int BUILD_BITS = BUILD_WORDS*64;\n    static_assert(WORDS\
    \ >= 2 && WORDS <= 128);\n    static_assert(FANOUT >= 8 && FANOUT <= 64 && (FANOUT&(FANOUT-1))\
    \ == 0);\n    static_assert(GROUP == 1 || GROUP == 2 || GROUP == 4 || GROUP ==\
    \ 8);\n    static_assert(EEZ_BV_FILL >= 50 && EEZ_BV_FILL <= 100);\n    struct\
    \ alignas(64) Leaf {\n        u64 words[WORDS];\n        std::uint16_t ones[GROUPS];\n\
    \        int count;\n#if EEZ_BV_BUFFER > 0\n        std::uint32_t edits[EEZ_BV_BUFFER];\n\
    \        int edit_count;\n        static_assert(EEZ_BV_BUFFER <= 16);\n#endif\n\
    \    };\n    struct alignas(64) Node {\n        int sizes[FANOUT], ones[FANOUT],\
    \ child[FANOUT];\n        int count;\n    };\n#ifdef EEZ_BV_STD_VECTOR\n    std::vector<Leaf>\
    \ leaves;\n    std::vector<Node> pool;\n#else\n    detail::NodeArena<Leaf> leaves;\n\
    \    detail::NodeArena<Node> pool;\n#endif\n    int root = -1, free_leaf = -1,\
    \ free_node = -1;\n    int length = 0, total_ones = 0;\n#if EEZ_BV_STATIC_INDEX\n\
    \    struct StaticWord { u64 bits; int prefix; };\n    std::unique_ptr<StaticWord[]>\
    \ read_index;\n    std::pair<bool,int> indexed_access_rank(int k) const noexcept\
    \ {\n        const auto& w = read_index[k >> 6];\n        return {bool((w.bits\
    \ >> (k & 63)) & 1),w.prefix+pc(w.bits & mask(k & 63))};\n    }\n    int indexed_rank(int\
    \ k) const noexcept {\n        if (k == length) return total_ones;\n        const\
    \ auto& w = read_index[k >> 6]; return w.prefix+pc(w.bits & mask(k & 63));\n \
    \   }\n    void collect_words(int p,StaticWord* output,int& offset) {\n      \
    \  if (p >= 0) { const auto& a = pool[p]; for (int i = 0; i < a.count; ++i) collect_words(a.child[i],output,offset);\
    \ return; }\n        auto& a = leaves[~p];\n#if EEZ_BV_BUFFER > 0\n        flush_leaf(a);\n\
    #endif\n        for (int j = 0; j*64 < a.count; ++j) {\n            int count\
    \ = std::min(64,a.count-j*64), shift = offset & 63;\n            u64 w = a.words[j]\
    \ & mask(count); int dst = offset >> 6;\n            output[dst].bits |= w <<\
    \ shift;\n            if (shift && count > 64-shift) output[dst+1].bits |= w >>\
    \ (64-shift);\n            offset += count;\n        }\n    }\n    void index_packed(const\
    \ u64* words) {\n        if (!total_ones || total_ones == length) return;\n  \
    \      std::size_t count = (std::size_t(length)+63)/64;\n        std::unique_ptr<StaticWord[]>\
    \ next(new StaticWord[count]); int rank = 0;\n        for (std::size_t i = 0;\
    \ i < count; ++i) {\n            u64 w = words[i]; if (i+1 == count && (length\
    \ & 63)) w &= mask(length & 63);\n            next[i].bits = w; next[i].prefix\
    \ = rank; rank += pc(w);\n        }\n        read_index = std::move(next);\n \
    \   }\n#endif\n    static void append_packed_leaf(const Leaf& a,u64* out,int&\
    \ offset){\n        for(int j=0;j*64<a.count;++j){\n            int count=std::min(64,a.count-j*64),shift=offset&63;u64\
    \ word=a.words[j]&mask(count);\n            out[offset>>6]|=word<<shift;\n   \
    \         if(shift&&count>64-shift)out[(offset>>6)+1]|=word>>(64-shift);\n   \
    \         offset+=count;\n        }\n    }\n    template<class Self>static void\
    \ collect_packed(Self& self,int p,u64* out,int& offset){\n        if(p>=0){\n\
    \            const auto& a=self.pool[p];\n            for(int i=0;i<a.count;++i)collect_packed(self,a.child[i],out,offset);\n\
    \            return;\n        }\n        auto& a=self.leaves[~p];\n#if EEZ_BV_BUFFER\
    \ > 0\n        if(a.edit_count){\n            if constexpr(std::is_const_v<Self>){\n\
    \                auto copy=a;flush_leaf(copy);append_packed_leaf(copy,out,offset);return;\n\
    \            }else flush_leaf(a);\n        }\n#endif\n        append_packed_leaf(a,out,offset);\n\
    \    }\n    template<class Self>static std::vector<u64> packed_copy(Self& self){\n\
    \        const int n=self.length;\n        std::vector<u64> out((std::size_t(n)+63)/64,self.total_ones==n?~u64(0):0);\n\
    \        if(self.total_ones&&self.total_ones!=n){\n#if EEZ_BV_STATIC_INDEX\n \
    \           if constexpr(std::is_const_v<Self>){\n                if(self.read_index){\n\
    \                    for(std::size_t i=0;i<out.size();++i)out[i]=self.read_index[i].bits;\n\
    \                    return out;\n                }\n            }\n#endif\n \
    \           int offset=0;collect_packed(self,self.root,out.data(),offset);assert(offset==n);\n\
    \        }\n        if((n&63)&&!out.empty())out.back()&=mask(n&63);\n        return\
    \ out;\n    }\n    std::vector<u64> packed_snapshot()const{return packed_copy(*this);}\n\
    \n    // Scan only [l,r), with at most word-sized chunks in physical order.\n\
    \    template<class Emit>\n    static void visit_packed_leaf(const Leaf& leaf,int\
    \ l,int r,Emit& emit){\n        for(int p=l;p<r;){\n            const int width=std::min(64-(p&63),r-p);\n\
    \            emit(leaf.words[p>>6]>>(p&63),width);\n            p+=width;\n  \
    \      }\n    }\n    template<class Emit>\n    void visit_packed_subtree(int node,int\
    \ l,int r,Emit& emit)const{\n        if(node<0){\n            const auto& leaf=leaves[~node];\n\
    #if EEZ_BV_BUFFER > 0\n            if(leaf.edit_count){\n                auto\
    \ flushed=leaf;\n                flush_leaf(flushed);\n                visit_packed_leaf(flushed,l,r,emit);\n\
    \                return;\n            }\n#endif\n            visit_packed_leaf(leaf,l,r,emit);\n\
    \            return;\n        }\n        const auto& row=pool[node];\n       \
    \ int from=0;\n        for(int i=0;i<row.count&&from<r;++i){\n            const\
    \ int to=row.sizes[i];\n            if(to>l)visit_packed_subtree(row.child[i],std::max(l,from)-from,std::min(r,to)-from,emit);\n\
    \            from=to;\n        }\n    }\n    template<class Emit>\n    void visit_packed_slice(int\
    \ l,int r,Emit&& emit)const{\n        assert(0<=l&&l<=r&&r<=length);\n       \
    \ if(l==r)return;\n#if EEZ_BV_STATIC_INDEX\n        if(read_index){\n        \
    \    for(int p=l;p<r;){\n                const int width=std::min(64-(p&63),r-p);\n\
    \                emit(read_index[p>>6].bits>>(p&63),width);\n                p+=width;\n\
    \            }\n            return;\n        }\n#endif\n        visit_packed_subtree(root,l,r,emit);\n\
    \    }\n    static u64 mask(int k) { return k == 64 ? ~u64(0) : (u64(1) << k)\
    \ - 1; }\n    static int pc(u64 x) {\n#if (defined(__GNUC__) || defined(__clang__))\
    \ && \\\n    !(defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__)\
    \ && !defined(__POPCNT__))\n        return __builtin_popcountll(x);\n#else\n \
    \       // Generic GCC x86 otherwise calls __popcountdi2 for each leaf word.\n\
    \        x -= (x >> 1) & 0x5555555555555555ull;\n        x = (x & 0x3333333333333333ull)\
    \ + ((x >> 2) & 0x3333333333333333ull);\n        x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;\n\
    \        return int((x * 0x0101010101010101ull) >> 56);\n#endif\n    }\n    void\
    \ prefetch(int p) const noexcept {\n#if EEZ_BV_PREFETCH && (defined(__GNUC__)\
    \ || defined(__clang__))\n        if (p < 0) { __builtin_prefetch(&leaves[~p],0,3);\
    \ __builtin_prefetch(leaves[~p].ones,0,3); }\n        else __builtin_prefetch(pool[p].sizes,0,3);\n\
    #else\n        (void)p;\n#endif\n    }\n    int size_of(int p) const { return\
    \ p < 0 ? leaves[~p].count : pool[p].sizes[pool[p].count-1]; }\n    int ones_of(int\
    \ p) const { return p < 0 ? leaf_total(leaves[~p]) : pool[p].ones[pool[p].count-1];\
    \ }\n    int alloc_leaf() {\n        int i;\n        if (free_leaf >= 0) { i =\
    \ free_leaf; free_leaf = leaves[i].count; leaves[i] = Leaf{}; }\n        else\
    \ { i = int(leaves.size()); leaves.emplace_back(); leaves[i] = Leaf{}; }\n   \
    \     return ~i;\n    }\n    int alloc_node() {\n        int p;\n        if (free_node\
    \ >= 0) { p = free_node; free_node = pool[p].child[0]; }\n        else { p = int(pool.size());\
    \ pool.emplace_back(); }\n        return p;\n    }\n    void release(int p) {\n\
    \        if (p < 0) { leaves[~p].count = free_leaf; free_leaf = ~p; }\n      \
    \  else { pool[p].child[0] = free_node; free_node = p; }\n    }\n    static void\
    \ leaf_counts(Leaf& a) {\n        int sum = 0;\n        for (int j = 0; j < WORDS;\
    \ ++j) { sum += pc(a.words[j]); if ((j+1)%GROUP == 0 || j+1 == WORDS) a.ones[j/GROUP]\
    \ = std::uint16_t(sum); }\n    }\n    void inner_counts(int p) {\n        auto&\
    \ a = pool[p]; int s = 0, o = 0;\n        for (int i = 0; i < a.count; ++i) {\n\
    \            s += size_of(a.child[i]); o += ones_of(a.child[i]);\n           \
    \ a.sizes[i] = s; a.ones[i] = o;\n        }\n        for (int i = a.count; i <\
    \ FANOUT; ++i) { a.sizes[i] = INT_MAX; a.ones[i] = o; }\n    }\n    static int\
    \ locate(const Node& a, int k) {\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\
    \ && EEZ_BV_SEARCH == 0\n        const auto key = _mm256_set1_epi32(k);\n    \
    \    u64 bits = 0;\n        for (int j = 0; j < FANOUT; j += 8) {\n          \
    \  auto v = _mm256_cmpgt_epi32(_mm256_load_si256(reinterpret_cast<const __m256i*>(a.sizes+j)),key);\n\
    \            bits |= u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(v))))\
    \ << j;\n        }\n        int i;\n#if defined(__GNUC__) || defined(__clang__)\n\
    \        i = bits ? __builtin_ctzll(bits) : FANOUT;\n#else\n        i = 0; while\
    \ (i < FANOUT && !(bits & (u64(1) << i))) ++i;\n#endif\n        return i < a.count\
    \ ? i : a.count-1;\n#elif defined(__SSE2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SEARCH\
    \ == 0\n        const auto key = _mm_set1_epi32(k);\n        // The last comparison\
    \ is optional: if k is at the subtree end,\n        // the public clamp chooses\
    \ the last live child anyway.\n        u64 bits = u64(1) << (FANOUT-1);\n    \
    \    for (int j = 0; j < FANOUT; j += 4) {\n            const auto v = _mm_cmpgt_epi32(_mm_load_si128(reinterpret_cast<const\
    \ __m128i*>(a.sizes+j)),key);\n            bits |= u64(unsigned(_mm_movemask_ps(_mm_castsi128_ps(v))))\
    \ << j;\n        }\n#if defined(__GNUC__) || defined(__clang__)\n        const\
    \ int i = __builtin_ctzll(bits);\n#else\n        const int i = pc((bits&-bits)-1);\n\
    #endif\n        return std::min(i,a.count-1);\n#else\n        int i = 0;\n   \
    \     for (int step = FANOUT/2; step; step >>= 1) i += step*int(a.sizes[i+step-1]\
    \ <= k);\n        i += int(a.sizes[i] <= k); return i < a.count ? i : a.count-1;\n\
    #endif\n    }\n    static std::pair<int,int> locate_two(const Node& a,int l,int\
    \ r){\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n        auto kl=_mm256_set1_epi32(l),kr=_mm256_set1_epi32(r);u64\
    \ bl=0,br=0;\n        for(int j=0;j<FANOUT;j+=8){auto v=_mm256_load_si256(reinterpret_cast<const\
    \ __m256i*>(a.sizes+j));bl|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,kl)))))<<j;br|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,kr)))))<<j;}\n\
    #if defined(__GNUC__) || defined(__clang__)\n        int i=bl?__builtin_ctzll(bl):FANOUT,j=br?__builtin_ctzll(br):FANOUT;\n\
    #else\n        int i=bl?pc((bl&-bl)-1):FANOUT,j=br?pc((br&-br)-1):FANOUT;\n#endif\n\
    \        return {std::min(i,a.count-1),std::min(j,a.count-1)};\n#else\n      \
    \  return {locate(a,l),locate(a,r)};\n#endif\n    }\n    template<bool One>\n\
    \    static int select_count(int size,int ones) {\n        return One ? ones :\
    \ size-ones;\n    }\n    static int trailing_one(u64 word) {\n        assert(word);\n\
    #if defined(__GNUC__) || defined(__clang__)\n        return __builtin_ctzll(word);\n\
    #else\n        return pc((word & (u64(0)-word))-1);\n#endif\n    }\n    static\
    \ int select_word(u64 word,int k) {\n        // At least k+1 bits are set. Therefore\
    \ k<64 and the selected mask is nonzero.\n#if defined(__BMI2__) && defined(__x86_64__)\
    \ && !defined(EEZ_NO_SIMD)\n        return trailing_one(_pdep_u64(u64(1)<<k,word));\n\
    #else\n        // Count each byte, then form bytewise inclusive prefix sums.\n\
    \        u64 counts = word-((word>>1)&0x5555555555555555ull);\n        counts\
    \ = (counts&0x3333333333333333ull)+((counts>>2)&0x3333333333333333ull);\n    \
    \    counts = (counts+(counts>>4))&0x0f0f0f0f0f0f0f0full;\n        const u64 prefix\
    \ = counts*0x0101010101010101ull;\n        const u64 target = u64(k+1)*0x0101010101010101ull;\n\
    \        // 128+prefix-target stays in [64,192] per byte: no inter-byte borrow.\n\
    \        const int shift = trailing_one(((prefix|0x8080808080808080ull)-target)&0x8080808080808080ull)&~7;\n\
    \        k -= int(((prefix<<8)>>shift)&255);\n        word >>= shift;\n      \
    \  while(k-- > 0)word &= word-1;\n        return shift+trailing_one(word);\n#endif\n\
    \    }\n    template<bool One>\n    static int select_child(const Node& a,int\
    \ k){\n        int l=0,r=a.count-1;\n        // Use only live counts: inactive\
    \ one prefixes can be stale after an edit.\n        while(l<r){\n            const\
    \ int m=l+(r-l)/2;\n            if(select_count<One>(a.sizes[m],a.ones[m])<=k)l=m+1;\n\
    \            else r=m;\n        }\n        return l;\n    }\n    static void add_leaf_ones(Leaf&\
    \ a,int first,int delta){\n        int i=first;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\
    \ && EEZ_BV_LEAF_SIMD\n        i=first&~15;\n        for(;i+16<=GROUPS;i+=16){\n\
    \            auto ix=_mm256_setr_epi16(i,i+1,i+2,i+3,i+4,i+5,i+6,i+7,i+8,i+9,i+10,i+11,i+12,i+13,i+14,i+15);\n\
    \            auto m=_mm256_cmpgt_epi16(ix,_mm256_set1_epi16(first-1));\n     \
    \       auto q=reinterpret_cast<__m256i*>(a.ones+i);_mm256_storeu_si256(q,_mm256_add_epi16(_mm256_loadu_si256(q),_mm256_and_si256(m,_mm256_set1_epi16(delta))));\n\
    \        }\n        i=std::max(i,first);\n#endif\n        for(;i<GROUPS;++i)a.ones[i]=std::uint16_t(a.ones[i]+delta);\n\
    \    }\n    static int leaf_rank_flat(const Leaf& a, int k) {\n        int j =\
    \ k >> 6, bits = k & 63, group = j/GROUP;\n        int sum = group ? a.ones[group-1]\
    \ : 0;\n        for (int w = group*GROUP; w < j; ++w) sum += pc(a.words[w]);\n\
    \        return sum + (bits ? pc(a.words[j] & mask(bits)) : 0);\n    }\n    static\
    \ bool leaf_access(const Leaf& a,int k) {\n#if EEZ_BV_BUFFER > 0\n        for\
    \ (int i = a.edit_count-1; i >= 0; --i) {\n            unsigned e = a.edits[i];\
    \ int pos = e & 65535, op = (e >> 18) & 3;\n            if (op == 0) { if (k ==\
    \ pos) return (e >> 16) & 1; k -= k > pos; }\n            else if (op == 1) k\
    \ += k >= pos;\n            else if (k == pos) return (e >> 16) & 1;\n       \
    \ }\n#endif\n        return (a.words[k >> 6] >> (k & 63)) & 1;\n    }\n    static\
    \ int leaf_rank(const Leaf& a,int k) {\n        int delta = 0;\n#if EEZ_BV_BUFFER\
    \ > 0\n        for (int i = a.edit_count-1; i >= 0; --i) {\n            unsigned\
    \ e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;\n            if (pos\
    \ < k) {\n                if (op == 0) { --k; delta += (e >> 16) & 1; }\n    \
    \            else if (op == 1) { ++k; delta -= (e >> 17) & 1; }\n            \
    \    else delta += int((e >> 16) & 1)-int((e >> 17) & 1);\n            }\n   \
    \     }\n#endif\n        return delta+leaf_rank_flat(a,k);\n    }\n    static\
    \ int leaf_total(const Leaf& a) {\n        int total = a.ones[GROUPS-1];\n#if\
    \ EEZ_BV_BUFFER > 0\n        for (int i = 0; i < a.edit_count; ++i) {\n      \
    \      unsigned e = a.edits[i]; total += int((e >> 16) & 1)-int((e >> 17) & 1);\n\
    \        }\n#endif\n        return total;\n    }\n    static std::pair<int,int>\
    \ leaf_pair(const Leaf& a,int l,int r) {\n        int dl = 0, dr = 0;\n#if EEZ_BV_BUFFER\
    \ > 0\n        for (int i = a.edit_count-1; i >= 0; --i) {\n            unsigned\
    \ e = a.edits[i]; int p = e & 65535, op = (e >> 18) & 3;\n            int left\
    \ = p < l, right = p < r;\n            int old = (e >> 17) & 1, bit = (e >> 16)\
    \ & 1;\n            if (op == 0) { dl += left*bit; dr += right*bit; l -= left;\
    \ r -= right; }\n            else if (op == 1) { dl -= left*old; dr -= right*old;\
    \ l += left; r += right; }\n            else { dl += left*(bit-old); dr += right*(bit-old);\
    \ }\n        }\n#endif\n        int first = leaf_rank_flat(a,l), last;\n     \
    \   if (l == r) last = first;\n        else if ((l >> 6) == ((r-1) >> 6)) last\
    \ = first+pc((a.words[l >> 6] >> (l & 63)) & mask(r-l));\n        else last =\
    \ leaf_rank_flat(a,r);\n        return {first+dl,last+dr};\n    }\n    template<bool\
    \ One>\n    static int leaf_select(const Leaf& a,int k) {\n#if EEZ_BV_BUFFER >\
    \ 0\n        if(a.edit_count){\n            // Search logical ranks without materializing\
    \ the edit journal.\n            int l=0,r=a.count-1;\n            while(l<r){\n\
    \                const int m=l+(r-l)/2, end=m+1;\n                if(select_count<One>(end,leaf_rank(a,end))<=k)l=m+1;\n\
    \                else r=m;\n            }\n            return l;\n        }\n\
    #endif\n        const int words=(a.count+63)/64;\n        int l=0,r=(words-1)/GROUP;\n\
    \        // A tested midpoint is never the final group, so its bits are all live.\n\
    \        while(l<r){\n            const int m=l+(r-l)/2;\n            if(select_count<One>((m+1)*GROUP*64,a.ones[m])<=k)l=m+1;\n\
    \            else r=m;\n        }\n        int j=l*GROUP;\n        if(l)k-=select_count<One>(j*64,a.ones[l-1]);\n\
    \        const int end=std::min(words,j+GROUP);\n        for(;j<end;++j){\n  \
    \          u64 word=One?a.words[j]:~a.words[j];\n            if(j+1==words&&(a.count&63))word&=mask(a.count&63);\n\
    \            const int count=pc(word);\n            if(k<count)return j*64+select_word(word,k);\n\
    \            k-=count;\n        }\n        assert(false); // The chosen group\
    \ contains the requested occurrence.\n        return -1;\n    }\n    template<bool\
    \ One>\n    int select_impl(int k) const {\n        const int count=select_count<One>(length,total_ones);\n\
    \        if(k<0||k>=count)return -1;\n        if(count==length)return k;\n   \
    \     int p=root,offset=0;\n        while(p>=0){\n            const auto& a=pool[p];\n\
    \            const int i=select_child<One>(a,k);\n            if(i){\n       \
    \         const int preceding=a.sizes[i-1];\n                offset+=preceding;k-=select_count<One>(preceding,a.ones[i-1]);\n\
    \            }\n            p=a.child[i];prefetch(p);\n        }\n        const\
    \ int local=leaf_select<One>(leaves[~p],k);\n        assert(local>=0);\n     \
    \   return offset+local;\n    }\n    static std::pair<bool,int> leaf_access_rank(const\
    \ Leaf& a,int k) {\n#if EEZ_BV_BUFFER > 0\n        auto q = leaf_pair(a,k,k+1);\
    \ return {q.first != q.second,q.first};\n#else\n        return {leaf_access(a,k),leaf_rank_flat(a,k)};\n\
    #endif\n    }\n#if EEZ_BV_BUFFER > 0\n    // Materialize the journal by copying\
    \ unchanged bit ranges once, rather\n    // than shifting the whole leaf separately\
    \ for every buffered operation.\n    static void flush_leaf(Leaf& a) {\n     \
    \   if (!a.edit_count) return;\n        struct Run { int start, length; } runs[2*EEZ_BV_BUFFER+3];\n\
    \        int base_count = a.count;\n        for (int i = 0; i < a.edit_count;\
    \ ++i) { int op = (a.edits[i] >> 18) & 3; base_count += int(op == 1)-int(op ==\
    \ 0); }\n        int nr = 1; runs[0] = {0,base_count};\n        auto erase_at\
    \ = [&](int position) {\n            int r = 0, offset = position;\n         \
    \   while (r < nr && offset >= runs[r].length) { offset -= runs[r].length; ++r;\
    \ }\n            assert(r < nr);\n            Run old = runs[r];\n           \
    \ if (old.length == 1) { std::memmove(runs+r,runs+r+1,std::size_t(nr-r-1)*sizeof(Run));\
    \ --nr; }\n            else if (!offset) { if (old.start >= 0) ++runs[r].start;\
    \ --runs[r].length; }\n            else if (offset+1 == old.length) --runs[r].length;\n\
    \            else {\n                std::memmove(runs+r+2,runs+r+1,std::size_t(nr-r-1)*sizeof(Run));\
    \ ++nr;\n                runs[r] = {old.start,offset};\n                runs[r+1]\
    \ = {old.start+offset+1,old.length-offset-1};\n            }\n        };\n   \
    \     auto insert_at = [&](int position,bool bit) {\n            int r = 0, offset\
    \ = position;\n            while (r < nr && offset >= runs[r].length) { offset\
    \ -= runs[r].length; ++r; }\n            if (r == nr || !offset) {\n         \
    \       std::memmove(runs+r+1,runs+r,std::size_t(nr-r)*sizeof(Run));\n       \
    \         runs[r] = {bit ? -2 : -1,1}; ++nr;\n            } else {\n         \
    \       Run old = runs[r];\n                std::memmove(runs+r+3,runs+r+1,std::size_t(nr-r-1)*sizeof(Run));\
    \ nr += 2;\n                runs[r] = {old.start,offset}; runs[r+1] = {bit ? -2\
    \ : -1,1};\n                runs[r+2] = {old.start+offset,old.length-offset};\n\
    \            }\n        };\n        for (int i = 0; i < a.edit_count; ++i) {\n\
    \            unsigned e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;\n\
    \            if (op != 0) erase_at(pos);\n            if (op != 1) insert_at(pos,(e\
    \ >> 16) & 1);\n        }\n        u64 out[WORDS]{}; int dst = 0;\n        for\
    \ (int i = 0; i < nr; ++i) {\n            auto run = runs[i];\n            if\
    \ (run.start < 0) { if (run.start == -2) out[dst >> 6] |= u64(1) << (dst & 63);\
    \ dst += run.length; continue; }\n            int src = run.start, remaining =\
    \ run.length;\n            while (remaining) {\n                int count = std::min(64-(dst\
    \ & 63),remaining), word = src >> 6, shift = src & 63;\n                u64 bits\
    \ = a.words[word] >> shift;\n                if (shift && word+1 < WORDS) bits\
    \ |= a.words[word+1] << (64-shift);\n                out[dst >> 6] |= (bits &\
    \ mask(count)) << (dst & 63);\n                dst += count; src += count; remaining\
    \ -= count;\n            }\n        }\n        assert(dst == a.count);\n     \
    \   std::memcpy(a.words,out,sizeof(out)); a.edit_count = 0; leaf_counts(a);\n\
    \    }\n    static void record_edit(Leaf& a,int pos,int op,bool old,bool bit)\
    \ {\n        a.edits[a.edit_count++] = unsigned(pos) | (unsigned(bit) << 16) |\
    \ (unsigned(old) << 17) | (unsigned(op) << 18);\n        if (a.edit_count == EEZ_BV_BUFFER)\
    \ flush_leaf(a);\n    }\n#endif\n#if EEZ_BV_RANGE_UPDATE\n    static void adjust_range(Node&\
    \ a,int first,int last,int ds,int d1) {\n        if(first==last || (!ds&&!d1))return;\n\
    #if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n        alignas(32) static constexpr\
    \ auto masks=[](){\n            std::array<std::array<int,8>,9> out{};\n     \
    \       for(int i=0;i<=8;++i)for(int j=i;j<8;++j)out[i][j]=-1;\n            return\
    \ out;\n        }();\n        for(int j=first&~7;j<last;j+=8){\n            int\
    \ lo=std::max(0,first-j),hi=std::min(8,last-j);\n            auto m=_mm256_xor_si256(_mm256_load_si256(reinterpret_cast<const\
    \ __m256i*>(masks[lo].data())),_mm256_load_si256(reinterpret_cast<const __m256i*>(masks[hi].data())));\n\
    \            if(ds){auto q=reinterpret_cast<__m256i*>(a.sizes+j);_mm256_store_si256(q,_mm256_add_epi32(_mm256_load_si256(q),_mm256_and_si256(m,_mm256_set1_epi32(ds))));}\n\
    \            if(d1){auto q=reinterpret_cast<__m256i*>(a.ones+j);_mm256_store_si256(q,_mm256_add_epi32(_mm256_load_si256(q),_mm256_and_si256(m,_mm256_set1_epi32(d1))));}\n\
    \        }\n#else\n        for(int j=first;j<last;++j){a.sizes[j]+=ds;a.ones[j]+=d1;}\n\
    #endif\n    }\n    static void adjust(Node& a,int first,int ds,int d1){adjust_range(a,first,a.count,ds,d1);}\n\
    #else\n    static void adjust(Node& a, int first, int ds, int d1) {\n#if defined(__AVX2__)\
    \ && !defined(EEZ_NO_SIMD)\n        const auto begin = _mm256_set1_epi32(first-1),\
    \ end = _mm256_set1_epi32(a.count);\n        for (int j = first & ~7; j < a.count;\
    \ j += 8) {\n            auto ix = _mm256_setr_epi32(j,j+1,j+2,j+3,j+4,j+5,j+6,j+7);\n\
    \            auto m = _mm256_and_si256(_mm256_cmpgt_epi32(ix,begin), _mm256_cmpgt_epi32(end,ix));\n\
    \            auto s = reinterpret_cast<__m256i*>(a.sizes+j);\n            auto\
    \ o = reinterpret_cast<__m256i*>(a.ones+j);\n            if (ds) _mm256_store_si256(s,_mm256_add_epi32(_mm256_load_si256(s),_mm256_and_si256(m,_mm256_set1_epi32(ds))));\n\
    \            if (d1) _mm256_store_si256(o,_mm256_add_epi32(_mm256_load_si256(o),_mm256_and_si256(m,_mm256_set1_epi32(d1))));\n\
    \        }\n#else\n        for (int i = first; i < a.count; ++i) { a.sizes[i]\
    \ += ds; a.ones[i] += d1; }\n#endif\n    }\n#endif\n    static void insert_plain(Leaf&\
    \ a,int k,bool bit) {\n        int j = k >> 6, b = k & 63, limit = (a.count+64)/64;\n\
    \        int total = a.ones[GROUPS-1]+int(bit);\n        u64 w = a.words[j];\n\
    \        a.words[j] = (w & mask(b)) | ((w & ~mask(b)) << 1) | (u64(bit) << b);\n\
    \        u64 carry = w >> 63;\n        if ((j+1)%GROUP == 0) a.ones[j/GROUP] =\
    \ std::uint16_t(a.ones[j/GROUP]+int(bit)-int(carry));\n        int i = j+1;\n\
    #if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SIMD_SHIFT\n        if\
    \ constexpr(GROUP == 4) {\n            for (; i < limit && (i & 3); ++i) {\n \
    \               u64 old = a.words[i]; a.words[i] = (old << 1) | carry; carry =\
    \ old >> 63;\n                if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));\n\
    \            }\n            for (; i+4 <= limit; i += 4) {\n                auto\
    \ p = reinterpret_cast<__m256i*>(a.words+i);\n                auto old = _mm256_load_si256(p);\n\
    \                auto incoming = _mm256_srli_epi64(_mm256_permute4x64_epi64(old,0x90),63);\n\
    \                incoming = _mm256_blend_epi32(incoming,_mm256_set_epi64x(0,0,0,carry),0x03);\n\
    \                u64 next = a.words[i+3] >> 63;\n                _mm256_store_si256(p,_mm256_or_si256(_mm256_slli_epi64(old,1),incoming));\n\
    \                carry = next; a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));\n\
    \            }\n        }\n#endif\n        for (; i < limit; ++i) {\n        \
    \    u64 old = a.words[i]; a.words[i] = (old << 1) | carry; carry = old >> 63;\n\
    \            if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));\n\
    \        }\n        for (int g = limit/GROUP; g < GROUPS; ++g) a.ones[g] = std::uint16_t(total);\n\
    \        ++a.count;\n    }\n    static void erase_plain(Leaf& a,int k,bool bit)\
    \ {\n        int j = k >> 6, b = k & 63, limit = (a.count+63)/64;\n        int\
    \ total = a.ones[GROUPS-1]-int(bit);\n        u64 w = a.words[j], incoming = j+1\
    \ < limit ? a.words[j+1]&1 : 0;\n        a.words[j] = (w & mask(b)) | (b == 63\
    \ ? 0 : (w >> (b+1)) << b) | (incoming << 63);\n        if ((j+1)%GROUP == 0)\
    \ a.ones[j/GROUP] = std::uint16_t(a.ones[j/GROUP]+int(incoming)-int(bit));\n \
    \       int i = j+1;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SIMD_SHIFT\n\
    \        if constexpr(GROUP == 4) {\n            for (; i < limit && (i & 3);\
    \ ++i) {\n                u64 next = i+1 < limit ? a.words[i+1]&1 : 0;\n     \
    \           a.words[i] = (a.words[i] >> 1) | (next << 63);\n                if\
    \ ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));\n\
    \            }\n            for (; i+4 <= limit; i += 4) {\n                auto\
    \ p = reinterpret_cast<__m256i*>(a.words+i);\n                auto old = _mm256_load_si256(p);\
    \ u64 next = i+4 < limit ? a.words[i+4]&1 : 0;\n                auto carries =\
    \ _mm256_slli_epi64(_mm256_permute4x64_epi64(old,0xf9),63);\n                carries\
    \ = _mm256_blend_epi32(carries,_mm256_set_epi64x(next << 63,0,0,0),0xc0);\n  \
    \              _mm256_store_si256(p,_mm256_or_si256(_mm256_srli_epi64(old,1),carries));\n\
    \                a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));\n\
    \            }\n        }\n#endif\n        for (; i < limit; ++i) {\n        \
    \    u64 next = i+1 < limit ? a.words[i+1]&1 : 0;\n            a.words[i] = (a.words[i]\
    \ >> 1) | (next << 63);\n            if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));\n\
    \        }\n        for (int g = limit/GROUP; g < GROUPS; ++g) a.ones[g] = std::uint16_t(total);\n\
    \        --a.count;\n    }\n    std::pair<bool,int> replace(int p,int k,bool bit)\
    \ {\n        if (p < 0) {\n            auto& a = leaves[~p];\n#if EEZ_BV_BUFFER\
    \ > 0\n            auto q = leaf_access_rank(a,k); bool old = q.first; int rank\
    \ = q.second;\n            if (old != bit) record_edit(a,k,2,old,bit);\n     \
    \       return {old,rank};\n#else\n            int j = k >> 6;\n            bool\
    \ old = (a.words[j] >> (k&63)) & 1; int rank = leaf_rank(a,k);\n            if\
    \ (old != bit) {\n                a.words[j] ^= u64(1) << (k&63);\n          \
    \      add_leaf_ones(a,j/GROUP,int(bit)-int(old));\n            }\n          \
    \  return {old,rank};\n#endif\n        }\n        auto& a = pool[p]; int i = locate(a,k),\
    \ o = i ? a.ones[i-1] : 0;\n        auto result = replace(a.child[i],k-(i ? a.sizes[i-1]\
    \ : 0),bit);\n        if (result.first != bit) adjust(a,i,0,int(bit)-int(result.first));\n\
    \        result.second += o; return result;\n    }\n    // Returns whether a split\
    \ occurred; sibling handles may be negative.\n    bool ins(int p,int k,bool bit,int&\
    \ rank,int& sibling) {\n        if (p < 0) {\n            auto& a = leaves[~p];\n\
    #if EEZ_BV_BUFFER > 0\n            if (a.count == CAP) flush_leaf(a);\n      \
    \      else if (a.edit_count || !((!bit && !a.ones[GROUPS-1]) || (bit && a.ones[GROUPS-1]\
    \ == a.count))) {\n                rank += leaf_rank(a,k); ++a.count; record_edit(a,k,0,false,bit);\
    \ return false;\n            }\n#endif\n            if (a.count < CAP) {\n   \
    \             if (!bit && !a.ones[GROUPS-1]) { ++a.count; return false; }\n  \
    \              if (bit && a.ones[GROUPS-1] == a.count) {\n                   \
    \ rank += k; int j = a.count >> 6;\n                    a.words[j] |= u64(1) <<\
    \ (a.count & 63);\n                    add_leaf_ones(a,j/GROUP,1);\n         \
    \           ++a.count; return false;\n                }\n            }\n     \
    \       rank += leaf_rank(a,k);\n            int len = a.count, j = k >> 6, b\
    \ = k & 63; u64 carry = u64(bit);\n            if (len < CAP) { insert_plain(a,k,bit);\
    \ return false; }\n            u64 w[WORDS+1]{};\n            for (int i = 0;\
    \ i < WORDS; ++i) w[i] = a.words[i];\n            for (int i = j; i < WORDS+1;\
    \ ++i) {\n                u64 old = w[i];\n                if (i == j) w[i] =\
    \ (old & mask(b)) | ((old & ~mask(b)) << 1) | (carry << b);\n                else\
    \ w[i] = (old << 1) | carry;\n                carry = old >> 63;\n           \
    \ }\n            int q = alloc_leaf(); // May move the leaf arena: reacquire both\
    \ leaves.\n            auto& left = leaves[~p]; auto& right = leaves[~q];\n  \
    \          for (int i = 0; i < WORDS; ++i) { left.words[i] = i < HALF ? w[i] :\
    \ 0; right.words[i] = i < WORDS-HALF+1 ? w[i+HALF] : 0; }\n            left.count\
    \ = HALF*64; right.count = CAP+1-HALF*64;\n#if EEZ_BV_BUFFER > 0\n           \
    \ left.edit_count = right.edit_count = 0;\n#endif\n            leaf_counts(left);\
    \ leaf_counts(right);\n            sibling = q; return true;\n        }\n    \
    \    int i = locate(pool[p],k), offset = i ? pool[p].sizes[i-1] : 0;\n       \
    \ rank += i ? pool[p].ones[i-1] : 0;\n        int q;\n        if (!ins(pool[p].child[i],k-offset,bit,rank,q))\
    \ { adjust(pool[p],i,1,int(bit)); return false; }\n        int children[FANOUT+1],\
    \ count = pool[p].count;\n        for (int j = 0; j <= i; ++j) children[j] = pool[p].child[j];\n\
    \        children[i+1] = q;\n        for (int j = i+1; j < count; ++j) children[j+1]\
    \ = pool[p].child[j];\n        if (count < FANOUT) {\n            pool[p].count\
    \ = count+1;\n            for (int j = 0; j <= count; ++j) pool[p].child[j] =\
    \ children[j];\n            inner_counts(p); return false;\n        }\n      \
    \  sibling = alloc_node(); pool[p].count = FANOUT/2; pool[sibling].count = FANOUT/2+1;\n\
    \        for (int j = 0; j < FANOUT/2; ++j) pool[p].child[j] = children[j];\n\
    \        for (int j = 0; j < FANOUT/2+1; ++j) pool[sibling].child[j] = children[j+FANOUT/2];\n\
    \        inner_counts(p); inner_counts(sibling); return true;\n    }\n    // Empty\
    \ nodes are removed by their parent, keeping live leaves at equal depth.\n   \
    \ bool del(int p,int k,int& rank,bool& bit) {\n        if (p < 0) {\n        \
    \    auto& a = leaves[~p];\n#if EEZ_BV_BUFFER > 0\n            if (a.edit_count\
    \ || (a.ones[GROUPS-1] && a.ones[GROUPS-1] != a.count)) {\n                auto\
    \ q = leaf_access_rank(a,k); rank += q.second; bit = q.first; --a.count; record_edit(a,k,1,bit,false);\
    \ return a.count == 0;\n            }\n#endif\n            if (!a.ones[GROUPS-1])\
    \ { bit = false; return --a.count == 0; }\n            if (a.ones[GROUPS-1] ==\
    \ a.count) {\n                bit = true; rank += k; --a.count; int j = a.count\
    \ >> 6;\n                a.words[j] &= ~(u64(1) << (a.count & 63));\n        \
    \        add_leaf_ones(a,j/GROUP,-1);\n                return a.count == 0;\n\
    \            }\n            rank += leaf_rank(a,k); bit = (a.words[k >> 6] >>\
    \ (k & 63)) & 1;\n            erase_plain(a,k,bit); return a.count == 0;\n   \
    \     }\n        auto& a = pool[p]; int i = locate(a,k); rank += i ? a.ones[i-1]\
    \ : 0;\n        if (!del(a.child[i],k-(i ? a.sizes[i-1] : 0),rank,bit)) { adjust(a,i,-1,-int(bit));\
    \ return false; }\n        release(a.child[i]);\n        for (int j = i+1; j <\
    \ a.count; ++j) a.child[j-1] = a.child[j];\n        if (--a.count == 0) return\
    \ true;\n        inner_counts(p); return false;\n    }\n    struct PathStep {\
    \ int node, child; };\n    // Insert an already-split right sibling into an inner\
    \ node.\n    bool attach(int p,int i,int& sibling) {\n        int count = pool[p].count;\n\
    \        if (count < FANOUT) {\n            auto& a = pool[p];\n            std::memmove(a.child+i+2,a.child+i+1,std::size_t(count-i-1)*sizeof(int));\n\
    \            a.child[i+1] = sibling; ++a.count; inner_counts(p); return false;\n\
    \        }\n        int children[FANOUT+1];\n        std::memcpy(children,pool[p].child,std::size_t(i+1)*sizeof(int));\n\
    \        children[i+1] = sibling;\n        std::memcpy(children+i+2,pool[p].child+i+1,std::size_t(count-i-1)*sizeof(int));\n\
    \        sibling = alloc_node(); pool[p].count = FANOUT/2; pool[sibling].count\
    \ = FANOUT/2+1;\n        std::memcpy(pool[p].child,children,std::size_t(FANOUT/2)*sizeof(int));\n\
    \        std::memcpy(pool[sibling].child,children+FANOUT/2,std::size_t(FANOUT/2+1)*sizeof(int));\n\
    \        inner_counts(p); inner_counts(sibling); return true;\n    }\n#if EEZ_BV_RANGE_UPDATE\n\
    \    static void adjust_move(Node& a,int from,int to,bool old,bool bit){\n   \
    \     if(from<to){adjust_range(a,from,to,-1,-int(old));adjust_range(a,to,a.count,0,int(bit)-int(old));}\n\
    \        else if(to<from){adjust_range(a,to,from,1,int(bit));adjust_range(a,from,a.count,0,int(bit)-int(old));}\n\
    \        else adjust_range(a,from,a.count,0,int(bit)-int(old));\n    }\n#else\n\
    \    static void adjust_move(Node& a,int from,int to,bool old,bool bit) {\n#if\
    \ defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n        const auto f = _mm256_set1_epi32(from-1),\
    \ t = _mm256_set1_epi32(to-1);\n        const auto end = _mm256_set1_epi32(a.count);\n\
    \        for (int j = std::min(from,to) & ~7; j < a.count; j += 8) {\n       \
    \     auto ix = _mm256_setr_epi32(j,j+1,j+2,j+3,j+4,j+5,j+6,j+7);\n          \
    \  auto live = _mm256_cmpgt_epi32(end,ix);\n            auto fm = _mm256_and_si256(live,_mm256_cmpgt_epi32(ix,f));\n\
    \            auto tm = _mm256_and_si256(live,_mm256_cmpgt_epi32(ix,t));\n    \
    \        if (from != to) {\n                auto p = reinterpret_cast<__m256i*>(a.sizes+j);\n\
    \                _mm256_store_si256(p,_mm256_add_epi32(_mm256_load_si256(p),_mm256_sub_epi32(fm,tm)));\n\
    \            }\n            if (old || bit) {\n                auto p = reinterpret_cast<__m256i*>(a.ones+j);\n\
    \                auto d = _mm256_sub_epi32(_mm256_and_si256(fm,_mm256_set1_epi32(-int(old))),_mm256_and_si256(tm,_mm256_set1_epi32(-int(bit))));\n\
    \                _mm256_store_si256(p,_mm256_add_epi32(_mm256_load_si256(p),d));\n\
    \            }\n        }\n#else\n        for (int j = std::min(from,to); j <\
    \ a.count; ++j) {\n            a.sizes[j] += int(j >= to)-int(j >= from);\n  \
    \          a.ones[j] += int(bit && j >= to)-int(old && j >= from);\n        }\n\
    #endif\n    }\n#endif\npublic:\n    DynamicBitVector() = default;\n    DynamicBitVector(const\
    \ DynamicBitVector& other)\n        : leaves(other.leaves),pool(other.pool),root(other.root),free_leaf(other.free_leaf),free_node(other.free_node),length(other.length),total_ones(other.total_ones)\
    \ {\n#if EEZ_BV_STATIC_INDEX\n        if (other.read_index) {\n            std::size_t\
    \ count = (std::size_t(length)+63)/64;\n            read_index.reset(new StaticWord[count]);\
    \ std::memcpy(read_index.get(),other.read_index.get(),count*sizeof(StaticWord));\n\
    \        }\n#endif\n    }\n    DynamicBitVector& operator=(const DynamicBitVector&\
    \ b) { if (this != &b) { DynamicBitVector tmp(b); swap(tmp); } return *this; }\n\
    \    DynamicBitVector(DynamicBitVector&& b) noexcept { swap(b); }\n    DynamicBitVector&\
    \ operator=(DynamicBitVector&& b) noexcept { if (this != &b) { DynamicBitVector\
    \ tmp(std::move(b)); swap(tmp); } return *this; }\n    void swap(DynamicBitVector&\
    \ b) noexcept {\n#if EEZ_BV_STATIC_INDEX\n        read_index.swap(b.read_index);\n\
    #endif\n        using std::swap; swap(leaves,b.leaves); swap(pool,b.pool); swap(root,b.root);\n\
    \        swap(free_leaf,b.free_leaf); swap(free_node,b.free_node); swap(length,b.length);\
    \ swap(total_ones,b.total_ones);\n    }\n    int size() const { return length;\
    \ }\n    bool empty() const { return length == 0; }\n    void clear() {\n#if EEZ_BV_STATIC_INDEX\n\
    \        read_index.reset();\n#endif\n        leaves.clear(); pool.clear(); root\
    \ = -1; free_leaf = free_node = -1; length = total_ones = 0; }\n    void reserve(int\
    \ n) { assert(n >= 0); leaves.reserve(std::size_t(n)/(HALF*64)+2); pool.reserve(std::size_t(n)/(HALF*64)/(FANOUT/2)+16);\
    \ }\n    std::vector<u64> export_packed(){return packed_copy(*this);}\n    void\
    \ discard_query_index(){\n#if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n\
    #endif\n    }\n    // Packed input is little-endian within each word; padding\
    \ bits are ignored.\n    void build_packed(const std::vector<u64>& words,int n){build_packed(words,n,true);}\n\
    \    void build_packed(const std::vector<u64>& words,int n,bool use_index) {\n\
    \        assert(n >= 0 && words.size() >= (std::size_t(n)+63)/64);\n        clear();\
    \ reserve(n); if (!n) return;\n        std::vector<int> layer; layer.reserve((std::size_t(n)+BUILD_BITS-1)/BUILD_BITS);\n\
    \        for (int pos = 0; pos < n;) {\n            int p = alloc_leaf(), len\
    \ = std::min(BUILD_BITS,n-pos); auto& leaf = leaves[~p];\n            leaf.count\
    \ = len; int count = (len+63)/64;\n            for (int j = 0; j < count; ++j)\
    \ leaf.words[j] = words[std::size_t(pos)/64+j];\n            if (len & 63) leaf.words[count-1]\
    \ &= mask(len & 63);\n            leaf_counts(leaf); layer.push_back(p); pos +=\
    \ len;\n        }\n        while (layer.size() > 1) {\n            std::vector<int>\
    \ next; next.reserve((layer.size()+FANOUT-1)/FANOUT);\n            for (std::size_t\
    \ i = 0; i < layer.size();) {\n                int p = alloc_node(), count = int(std::min<std::size_t>(FANOUT,layer.size()-i));\
    \ pool[p].count = count;\n                for (int j = 0; j < count; ++j) pool[p].child[j]\
    \ = layer[i+j];\n                inner_counts(p); next.push_back(p); i += count;\n\
    \            }\n            layer.swap(next);\n        }\n        root = layer[0];\
    \ length = n; total_ones = ones_of(root);\n#if EEZ_BV_STATIC_INDEX\n        if(use_index)index_packed(words.data());\n\
    #endif\n    }\n    void build(const std::vector<std::uint8_t>& a){build(a,true);}\n\
    \    void build(const std::vector<std::uint8_t>& a,bool use_index) {\n       \
    \ assert(a.size() <= std::size_t(INT_MAX));\n        clear(); reserve(int(a.size()));\
    \ if (a.empty()) return;\n        std::vector<int> layer; layer.reserve((a.size()+BUILD_BITS-1)/BUILD_BITS);\n\
    \        for (std::size_t pos = 0; pos < a.size();) {\n            int p = alloc_leaf(),\
    \ len = int(std::min<std::size_t>(BUILD_BITS,a.size()-pos)); auto& leaf = leaves[~p];\n\
    \            leaf.count = len; int j = 0;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n\
    \            for (; j+64 <= len; j += 64) {\n                const auto zero =\
    \ _mm256_setzero_si256();\n                auto lo = _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(a.data()+pos+j));\n                auto hi = _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(a.data()+pos+j+32));\n                auto l = std::uint32_t(~_mm256_movemask_epi8(_mm256_cmpeq_epi8(lo,zero)));\n\
    \                auto h = std::uint32_t(~_mm256_movemask_epi8(_mm256_cmpeq_epi8(hi,zero)));\n\
    \                leaf.words[j>>6] = u64(l) | (u64(h)<<32);\n            }\n  \
    \          for (; j < len; ++j) leaf.words[j>>6] |= u64(a[pos+j] != 0) << (j&63);\n\
    #else\n#if defined(__SSE2__) && !defined(EEZ_NO_SIMD)\n            const auto\
    \ zero = _mm_setzero_si128();\n            for (; j+64 <= len; j += 64) {\n  \
    \              u64 word = 0;\n                for (int i = 0; i < 64; i += 16)\
    \ {\n                    const auto bytes = _mm_loadu_si128(reinterpret_cast<const\
    \ __m128i*>(a.data()+pos+j+i));\n                    const auto eq = _mm_movemask_epi8(_mm_cmpeq_epi8(bytes,zero));\n\
    \                    word |= u64(unsigned(eq) ^ 0xffffu) << i;\n             \
    \   }\n                leaf.words[j>>6] = word;\n            }\n#else\n      \
    \      // Pack complete words in registers without read-modify-write\n       \
    \     // dependencies between individual bits.\n            for (; j+64 <= len;\
    \ j += 64) {\n                u64 word = 0;\n                for (int i = 0; i\
    \ < 64; ++i) word |= u64(a[pos+j+i] != 0) << i;\n                leaf.words[j>>6]\
    \ = word;\n            }\n#endif\n            if (j < len) {\n               \
    \ u64 word = 0;\n                for (int i = 0; j+i < len; ++i) word |= u64(a[pos+j+i]\
    \ != 0) << i;\n                leaf.words[j>>6] = word;\n            }\n#endif\n\
    \            leaf_counts(leaf); layer.push_back(p); pos += len;\n        }\n \
    \       while (layer.size() > 1) {\n            std::vector<int> next; next.reserve((layer.size()+FANOUT-1)/FANOUT);\n\
    \            for (std::size_t i = 0; i < layer.size();) {\n                int\
    \ p = alloc_node(), count = int(std::min<std::size_t>(FANOUT,layer.size()-i));\
    \ pool[p].count = count;\n                for (int j = 0; j < count; ++j) pool[p].child[j]\
    \ = layer[i+j];\n                inner_counts(p); next.push_back(p); i += count;\n\
    \            }\n            layer.swap(next);\n        }\n        root = layer[0];\
    \ length = int(a.size()); total_ones = ones_of(root);\n#if EEZ_BV_STATIC_INDEX\n\
    \        if(use_index)prepare_queries();\n#endif\n    }\n#if defined(__GNUC__)\
    \ || defined(__clang__)\n    __attribute__((always_inline)) inline\n#elif defined(_MSC_VER)\n\
    \    __forceinline\n#endif\n    std::pair<bool,int> access_rank(int k) const {\n\
    \        assert(0 <= k && k < size());\n        if (!total_ones) return {false,0};\n\
    \        if (total_ones == length) return {true,k};\n#if EEZ_BV_STATIC_INDEX\n\
    \        if (read_index) return indexed_access_rank(k);\n#endif\n        int p\
    \ = root, rank = 0;\n        while (p >= 0) {\n            const auto& a = pool[p];\
    \ int i = locate(a,k);\n            if (i) { k -= a.sizes[i-1]; rank += a.ones[i-1];\
    \ } p = a.child[i]; prefetch(p);\n        }\n        auto q = leaf_access_rank(leaves[~p],k);\
    \ q.second += rank; return q;\n    }\n    bool access(int k) const {\n       \
    \ assert(0 <= k && k < size());\n        if (!total_ones) return false;\n    \
    \    if (total_ones == length) return true;\n#if EEZ_BV_STATIC_INDEX\n       \
    \ if (read_index) return (read_index[k >> 6].bits >> (k & 63)) & 1;\n#endif\n\
    \        int p = root;\n        while (p >= 0) { const auto& a = pool[p]; int\
    \ i = locate(a,k); if (i) k -= a.sizes[i-1]; p = a.child[i]; prefetch(p); }\n\
    \        return leaf_access(leaves[~p],k);\n    }\n    int rank1(int k) const\
    \ {\n        assert(0 <= k && k <= size()); if (!k || !total_ones) return 0;\n\
    \        if (total_ones == length) return k;\n        if (k == length) return\
    \ total_ones;\n#if EEZ_BV_STATIC_INDEX\n        if (read_index) return indexed_rank(k);\n\
    #endif\n        int p = root, rank = 0;\n        while (p >= 0) { const auto&\
    \ a = pool[p]; int i = locate(a,k); if (i) { k -= a.sizes[i-1]; rank += a.ones[i-1];\
    \ } p = a.child[i]; prefetch(p); }\n        return rank+leaf_rank(leaves[~p],k);\n\
    \    }\n    int rank0(int k) const { return k-rank1(k); }\n#if defined(__GNUC__)\
    \ || defined(__clang__)\n    __attribute__((always_inline)) inline\n#elif defined(_MSC_VER)\n\
    \    __forceinline\n#endif\n    std::pair<int,int> rank1_pair(int l,int r) const\
    \ {\n        assert(0 <= l && l <= r && r <= size());\n        if (!total_ones)\
    \ return {0,0};\n        if (total_ones == length) return {l,r};\n#if EEZ_BV_STATIC_INDEX\n\
    \        if (read_index) return {indexed_rank(l),indexed_rank(r)};\n#endif\n \
    \       if (l == r) { int o = rank1(l); return {o,o}; }\n        if (r-l == 1)\
    \ { auto q = access_rank(l); return {q.second,q.second+int(q.first)}; }\n    \
    \    if (!l) return {0,rank1(r)};\n        if (r == length) return {rank1(l),total_ones};\n\
    \        int p = root, base = 0;\n        while (p >= 0) {\n            const\
    \ auto& a = pool[p]; int i = locate(a,l), j = r <= a.sizes[i] ? i : locate(a,r);\n\
    \            if (i != j) {\n                int ol = i ? a.ones[i-1] : 0, orr\
    \ = j ? a.ones[j-1] : 0;\n                l -= i ? a.sizes[i-1] : 0; r -= j ?\
    \ a.sizes[j-1] : 0;\n                int left = a.child[i], right = a.child[j];\n\
    \                while (left >= 0) {\n                    const auto& al = pool[left];\
    \ const auto& ar = pool[right];\n                    int il = locate(al,l), ir\
    \ = locate(ar,r);\n                    if (il) { l -= al.sizes[il-1]; ol += al.ones[il-1];\
    \ }\n                    if (ir) { r -= ar.sizes[ir-1]; orr += ar.ones[ir-1];\
    \ }\n                    left = al.child[il]; right = ar.child[ir]; prefetch(left);\
    \ prefetch(right);\n                }\n                return {base+ol+leaf_rank(leaves[~left],l),base+orr+leaf_rank(leaves[~right],r)};\n\
    \            }\n            if (i) { l -= a.sizes[i-1]; r -= a.sizes[i-1]; base\
    \ += a.ones[i-1]; }\n            p = a.child[i]; prefetch(p);\n        }\n   \
    \     auto q = leaf_pair(leaves[~p],l,r); q.first += base; q.second += base; return\
    \ q;\n    }\n    // Original position of the zero-based kth occurrence, or -1\
    \ if absent.\n    int select0(int k) const { return select_impl<false>(k); }\n\
    \    int select1(int k) const { return select_impl<true>(k); }\n    int count1(int\
    \ l,int r) const { auto q = rank1_pair(l,r); return q.second-q.first; }\n    std::pair<bool,int>\
    \ set_rank(int k,bool bit) {\n        assert(0 <= k && k < size());\n        if\
    \ (!total_ones && !bit) return {false,0};\n        if (total_ones == length &&\
    \ bit) return {true,k};\n#if EEZ_BV_STATIC_INDEX\n        if (read_index) { auto\
    \ q = indexed_access_rank(k); if (q.first == bit) return q; read_index.reset();\
    \ }\n#endif\n        PathStep path[16]; int depth = 0, p = root, local = k, rank\
    \ = 0;\n        while (p >= 0 && depth < 16) {\n            const auto& a = pool[p];\
    \ int i = locate(a,local);\n            path[depth++] = {p,i};\n            if\
    \ (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }\n            p = a.child[i];\
    \ prefetch(p);\n        }\n        std::pair<bool,int> result;\n        if (p\
    \ >= 0) result = replace(root,k,bit);\n        else {\n            result = replace(p,local,bit);\
    \ result.second += rank;\n            if (result.first != bit) for (int d = depth-1;\
    \ d >= 0; --d) adjust(pool[path[d].node],path[d].child,0,int(bit)-int(result.first));\n\
    \        }\n        total_ones += int(bit)-int(result.first); return result;\n\
    \    }\n    bool set(int k,bool bit) { return set_rank(k,bit).first; }\n    struct\
    \ MoveRanks { bool previous; int old_rank, new_rank; };\n    // Equivalent to\
    \ erase_rank(from), then insert_rank(to,bit). 'to' is\n    // an insertion position\
    \ after erasure. Fuse searches when no split/removal\n    // is needed; fall back\
    \ to the general operations for structural changes.\n    MoveRanks move_rank(int\
    \ from,int to,bool bit) {\n        assert(0 <= from && from < length && 0 <= to\
    \ && to < length);\n        if (!total_ones && !bit) return {false,0,0};\n   \
    \     if (total_ones == length && bit) return {true,from,to};\n        if (from\
    \ == to) { auto q = set_rank(from,bit); return {q.first,q.second,q.second}; }\n\
    #if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n#endif\n        struct Step\
    \ { int node, child; } left_path[16], right_path[16];\n        int left = root,\
    \ right = root, l = from, r = to, ol = 0, orr = 0, depth = 0;\n        while (left\
    \ >= 0) {\n            if (depth == 16) { auto q = erase_rank(from); int o = insert_rank(to,bit);\
    \ return {q.first,q.second,o}; }\n            const auto& a = pool[left]; const\
    \ auto& b = pool[right];\n            int i,j;\n#if EEZ_BV_MOVE_PAIR\n       \
    \     if(left==right){auto q=locate_two(a,l,r);i=q.first;j=q.second;}\n      \
    \      else\n#endif\n            {i=locate(a,l);j=locate(b,r);}\n            left_path[depth]\
    \ = {left,i}; right_path[depth] = {right,j}; ++depth;\n            if (i) { l\
    \ -= a.sizes[i-1]; ol += a.ones[i-1]; }\n            if (j) { r -= b.sizes[j-1];\
    \ orr += b.ones[j-1]; }\n            left = a.child[i]; right = b.child[j];\n\
    \        }\n        if (left != right && (leaves[~left].count == 1 || leaves[~right].count\
    \ == CAP)) {\n            auto q = erase_rank(from); int o = insert_rank(to,bit);\
    \ return {q.first,q.second,o};\n        }\n        bool old; del(left,l,ol,old);\n\
    \        if (left != right && from < to) { ++r; orr -= int(old); }\n        int\
    \ unused; [[maybe_unused]] bool split = ins(right,r,bit,orr,unused); assert(!split);\n\
    \        for (int d = 0; d < depth; ++d) {\n            auto a = left_path[d],\
    \ b = right_path[d];\n            if (a.node == b.node) {\n                if\
    \ (a.child != b.child || old != bit) adjust_move(pool[a.node],a.child,b.child,old,bit);\n\
    \            } else {\n                adjust(pool[a.node],a.child,-1,-int(old));\n\
    \                adjust(pool[b.node],b.child,1,int(bit));\n            }\n   \
    \     }\n        total_ones += int(bit)-int(old); return {old,ol,orr};\n    }\n\
    \    template<int WIDTH> void access_rank_batch(const int* indices,bool* bits,int*\
    \ ranks) const {\n        static_assert(WIDTH > 0); int nodes[WIDTH], offsets[WIDTH];\n\
    #if EEZ_BV_STATIC_INDEX\n        if (read_index) {\n            for (int j = 0;\
    \ j < WIDTH; ++j) { assert(0 <= indices[j] && indices[j] < size()); auto q = indexed_access_rank(indices[j]);\
    \ bits[j] = q.first; ranks[j] = q.second; }\n            return;\n        }\n\
    #endif\n        if (!total_ones || total_ones == length) {\n            bool bit\
    \ = total_ones != 0;\n            for (int j = 0; j < WIDTH; ++j) { assert(0 <=\
    \ indices[j] && indices[j] < size()); bits[j] = bit; ranks[j] = bit ? indices[j]\
    \ : 0; }\n            return;\n        }\n        for (int j = 0; j < WIDTH; ++j)\
    \ { assert(0 <= indices[j] && indices[j] < size()); nodes[j] = root; offsets[j]\
    \ = indices[j]; ranks[j] = 0; }\n        while (nodes[0] >= 0) {\n           \
    \ for (int j = 0; j < WIDTH; ++j) {\n                const auto& a = pool[nodes[j]];\
    \ int i = locate(a,offsets[j]);\n                if (i) { offsets[j] -= a.sizes[i-1];\
    \ ranks[j] += a.ones[i-1]; } nodes[j] = a.child[i]; prefetch(nodes[j]);\n    \
    \        }\n        }\n        for (int j = 0; j < WIDTH; ++j) { const auto& a\
    \ = leaves[~nodes[j]]; int k = offsets[j]; auto q = leaf_access_rank(a,k); bits[j]\
    \ = q.first; ranks[j] += q.second; }\n    }\n    // Optional after an update batch.\
    \ Const queries never allocate or mutate.\n    void prepare_queries() {\n#if EEZ_BV_STATIC_INDEX\n\
    \        if (read_index || !total_ones || total_ones == length) return;\n    \
    \    std::size_t count = (std::size_t(length)+63)/64;\n        std::unique_ptr<StaticWord[]>\
    \ next(new StaticWord[count]);\n        for (std::size_t i = 0; i < count; ++i)\
    \ next[i].bits = 0;\n        int offset = 0; collect_words(root,next.get(),offset);\
    \ assert(offset == length);\n        int rank = 0;\n        for (std::size_t i\
    \ = 0; i < count; ++i) { next[i].prefix = rank; rank += pc(next[i].bits); }\n\
    \        read_index = std::move(next);\n#endif\n    }\n    int insert_rank(int\
    \ k,bool bit) {\n        assert(0 <= k && k <= size()); assert(length < INT_MAX);\n\
    #if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n#endif\n        if (!length)\
    \ root = alloc_leaf();\n        PathStep path[16]; int depth = 0, p = root, local\
    \ = k, rank = 0, sibling;\n        while (p >= 0 && depth < 16) {\n          \
    \  const auto& a = pool[p]; int i = locate(a,local);\n            path[depth++]\
    \ = {p,i};\n            if (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }\n\
    \            p = a.child[i]; prefetch(p);\n        }\n        bool split;\n  \
    \      if (p >= 0) { rank = 0; split = ins(root,k,bit,rank,sibling); }\n     \
    \   else {\n            split = ins(p,local,bit,rank,sibling);\n            for\
    \ (int d = depth-1; d >= 0; --d) {\n                if (split) split = attach(path[d].node,path[d].child,sibling);\n\
    \                else adjust(pool[path[d].node],path[d].child,1,int(bit));\n \
    \           }\n        }\n        if (split) {\n            p = alloc_node();\
    \ pool[p].count = 2;\n            pool[p].child[0] = root; pool[p].child[1] =\
    \ sibling; inner_counts(p); root = p;\n        }\n        ++length; total_ones\
    \ += int(bit); return rank;\n    }\n    void insert(int k,bool bit) { (void)insert_rank(k,bit);\
    \ }\n    std::pair<bool,int> erase_rank(int k) {\n        assert(0 <= k && k <\
    \ size());\n#if EEZ_BV_STATIC_INDEX\n        read_index.reset();\n#endif\n   \
    \     PathStep path[16]; int depth = 0, p = root, local = k, rank = 0; bool bit;\n\
    \        while (p >= 0 && depth < 16) {\n            const auto& a = pool[p];\
    \ int i = locate(a,local);\n            path[depth++] = {p,i};\n            if\
    \ (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }\n            p = a.child[i];\
    \ prefetch(p);\n        }\n        bool empty;\n        if (p >= 0) { rank = 0;\
    \ empty = del(root,k,rank,bit); }\n        else {\n            empty = del(p,local,rank,bit);\n\
    \            for (int d = depth-1; d >= 0; --d) {\n                auto& a = pool[path[d].node];\
    \ int i = path[d].child;\n                if (!empty) adjust(a,i,-1,-int(bit));\n\
    \                else {\n                    release(a.child[i]);\n          \
    \          std::memmove(a.child+i,a.child+i+1,std::size_t(a.count-i-1)*sizeof(int));\n\
    \                    empty = --a.count == 0;\n                    if (!empty)\
    \ inner_counts(path[d].node);\n                }\n            }\n        }\n \
    \       if (empty) { release(root); root = -1; }\n        else while (root >=\
    \ 0 && pool[root].count == 1) { int old = root; root = pool[old].child[0]; release(old);\
    \ }\n        --length; total_ones -= int(bit); return {bit,rank};\n    }\n   \
    \ bool erase(int k) { return erase_rank(k).first; }\n};\n\n\n// Read-only 4-ary\
    \ wavelet matrix, invalidated before any edit.\n#if !defined(__BMI2__) || !defined(__x86_64__)\
    \ || defined(EEZ_NO_SIMD)\nnamespace detail {\n// For a byte mask with k selected\
    \ positions there are just 2^k possible\n// outputs. Store those outputs contiguously;\
    \ the 256 rows total 3^8 bytes.\nstruct QuadByteDeposit {\n    struct Row {std::uint16_t\
    \ offset;std::uint8_t count,keep;};\n    std::array<Row,256> row{};\n    std::array<std::uint8_t,6561>\
    \ bytes{};\n    constexpr QuadByteDeposit(){\n        int offset=0;\n        for(unsigned\
    \ m=0;m<256;++m){\n            int count=0;for(unsigned r=m;r;r&=r-1)++count;\n\
    \            unsigned limit=1u<<count;\n            row[m]={std::uint16_t(offset),std::uint8_t(count),std::uint8_t(limit-1)};\n\
    \            for(unsigned x=0;x<limit;++x){\n                unsigned y=x,out=0;\n\
    \                for(unsigned r=m;r;r&=r-1,y>>=1)out|=(r&-r)*(y&1);\n        \
    \        bytes[offset++]=std::uint8_t(out);\n            }\n        }\n    }\n\
    \    constexpr std::uint64_t deposit(std::uint64_t value,std::uint64_t mask)const\
    \ noexcept{\n        if(mask==0||mask==~std::uint64_t(0))return value&mask;\n\
    \        std::uint64_t out=0;\n        for(int i=0;i<64;i+=8){\n            const\
    \ auto& r=row[std::uint8_t(mask)];\n            out|=std::uint64_t(bytes[r.offset+(std::uint8_t(value)&r.keep)])<<i;\n\
    \            value>>=r.count;mask>>=8;\n        }\n        return out;\n    }\n\
    };\ninline constexpr QuadByteDeposit quad_byte_deposit;\n}\n#endif\n\nnamespace\
    \ detail {\nusing EqualityWord=std::uint64_t;\ninline constexpr EqualityWord equality_mask(int\
    \ n){\n    return n==64?~EqualityWord(0):(EqualityWord(1)<<n)-1;\n}\ninline EqualityWord\
    \ equality_deposit(EqualityWord x,EqualityWord m){\n#if defined(__BMI2__) && defined(__x86_64__)\
    \ && !defined(EEZ_NO_SIMD)\n    return _pdep_u64(x,m);\n#else\n    return quad_byte_deposit.deposit(x,m);\n\
    #endif\n}\ninline EqualityWord equality_read(const std::vector<EqualityWord>&\
    \ words,int p,int width){\n    assert(width>0);\n    const int shift=p&63;\n \
    \   EqualityWord x=words[p>>6]>>shift;\n    if(shift&&width>64-shift)x|=words[(p>>6)+1]<<(64-shift);\n\
    \    return x&equality_mask(width);\n}\ntemplate<int Levels,class Project,class\
    \ Visit,class Inverse,class Popcount>\nstd::vector<EqualityWord> equal_mask_reverse(int\
    \ first,int last,Project&& project,Visit&& visit,\n                          \
    \                   Inverse&& inverse,Popcount&& pc){\n    const int n=last-first;\n\
    \    const auto words=[](int len){return (std::size_t(len)+63)/64;};\n    std::array<int,Levels+1>\
    \ left{},right{};\n    left[0]=first;right[0]=last;\n    for(int l=0;l<Levels;++l){\n\
    \        if(left[l]==right[l])return std::vector<EqualityWord>(words(n));\n  \
    \      const auto range=project(l,left[l],right[l]);\n        left[l+1]=range.first;right[l+1]=range.second;\n\
    \    }\n    int len=right.back()-left.back();\n    if(!len)return std::vector<EqualityWord>(words(n));\n\
    \    if(len==n){\n        std::vector<EqualityWord> out(words(n),~EqualityWord(0));\n\
    \        if(n&63)out.back()&=equality_mask(n&63);\n        return out;\n    }\n\
    \    // A few isolated matches are faster to invert individually in a\n    //\
    \ long interval. Reuse the forward path; do not repeat any ranks.\n    if(len<=16&&len<=n/512){\n\
    \        std::vector<EqualityWord> out(words(n));\n        for(int k=0;k<len;++k){\n\
    \            int pos=left.back()+k;\n            for(int level=Levels;level-->0;){\n\
    \                if(right[level]-left[level]==right[level+1]-left[level+1])\n\
    \                    pos+=left[level]-left[level+1];\n                else pos=inverse(level,left[level],right[level],pos);\n\
    \            }\n            pos-=first;\n            assert(0<=pos&&pos<n);\n\
    \            out[pos>>6]|=EqualityWord(1)<<(pos&63);\n        }\n        return\
    \ out;\n    }\n    std::vector<EqualityWord> current(words(len),~EqualityWord(0)),previous;\n\
    \    if(len&63)current.back()&=equality_mask(len&63);\n    for(int level=Levels;level-->0;){\n\
    \        const int width=right[level]-left[level];\n        if(width==len)continue;\
    \ // All candidates survive; local order is unchanged.\n        previous.assign(words(width),0);\n\
    \        int source=0,dest=0;\n        visit(level,left[level],right[level],[&](EqualityWord\
    \ selected,int chunk){\n            const EqualityWord active=equality_mask(chunk);\n\
    \            selected&=active;\n            if(selected){\n                const\
    \ int count=selected==active?chunk:pc(selected);\n                const EqualityWord\
    \ pick=equality_read(current,source,count);\n                source+=count;\n\
    \                if(pick){\n                    const EqualityWord spread=selected==active?pick:\n\
    \                        (pick==equality_mask(count)?selected:equality_deposit(pick,selected));\n\
    \                    const int shift=dest&63;\n                    previous[dest>>6]|=spread<<shift;\n\
    \                    if(shift&&chunk>64-shift)previous[(dest>>6)+1]|=spread>>(64-shift);\n\
    \                }\n            }\n            dest+=chunk;\n        });\n   \
    \     assert(source==len&&dest==width);\n        len=width;current.swap(previous);\n\
    \    }\n    return current;\n}\n\nstruct PackedThresholdStep{int left,right,less;};\n\
    inline std::vector<EqualityWord> constant_position_mask(int len,bool value){\n\
    \    std::vector<EqualityWord> result((std::size_t(len)+63)/64,value?~EqualityWord(0):0);\n\
    \    if(value&&(len&63))result.back()&=equality_mask(len&63);\n    return result;\n\
    }\ntemplate<int Levels,class Project,class Visit,class Popcount>\nstd::vector<EqualityWord>\
    \ less_mask_reverse(int first,int last,Project&& project,Visit&& visit,\n    \
    \                                        Popcount&& pc){\n    const auto words=[](int\
    \ len){return (std::size_t(len)+63)/64;};\n    std::array<int,Levels+1> left{},right{};\n\
    \    std::array<int,Levels> lower{};\n    left[0]=first;right[0]=last;\n    int\
    \ depth=0,total=0;\n    for(;depth<Levels&&left[depth]<right[depth];++depth){\n\
    \        const auto step=project(depth,left[depth],right[depth]);\n        left[depth+1]=step.left;right[depth+1]=step.right;\n\
    \        lower[depth]=step.less;total+=step.less;\n    }\n    const int size=last-first;\n\
    \    if(total==0||total==size)return constant_position_mask(size,total!=0);\n\
    \    int len=right[depth]-left[depth],ones=0;\n    std::vector<EqualityWord> current,previous;\n\
    \    // Exact equality at the terminal depth is not a strict predecessor.\n  \
    \  // An empty equal cohort still needs its prior layers lifted.\n    while(depth-->0){\n\
    \        const int width=right[depth]-left[depth];\n        if(width==len)continue;\
    \ // Every digit matches this step of the bound.\n        const int next_ones=ones+lower[depth];\n\
    \        if(next_ones==0||next_ones==width){\n            current.clear();len=width;ones=next_ones;\n\
    \            continue; // Keep a uniform child mask implicit until it mixes.\n\
    \        }\n        previous.assign(words(width),0);\n        int source=0,dest=0;\n\
    \        const bool read=0<ones&&ones<len;\n        visit(depth,left[depth],right[depth],[&](EqualityWord\
    \ eq,EqualityWord small,int chunk){\n            const EqualityWord active=equality_mask(chunk);\n\
    \            eq&=active;\n            EqualityWord spread=small&active;\n    \
    \        if(read&&eq){\n                const int count=eq==active?chunk:pc(eq);\n\
    \                const EqualityWord pick=equality_read(current,source,count);\n\
    \                source+=count;\n                if(pick)spread|=eq==active?pick:\n\
    \                    (pick==equality_mask(count)?eq:equality_deposit(pick,eq));\n\
    \            }else if(ones)spread|=eq;\n            const int shift=dest&63;\n\
    \            previous[dest>>6]|=spread<<shift;\n            if(shift&&chunk>64-shift)previous[(dest>>6)+1]|=spread>>(64-shift);\n\
    \            dest+=chunk;\n        });\n        assert((!read||source==len)&&dest==width);\n\
    \        len=width;ones=next_ones;current.swap(previous);\n    }\n    assert(ones==total&&len==size);\n\
    \    return current;\n}\n\n// Undo a stable partition in original-position order.\
    \ Each bucket is a\n// consecutive segment of the next layer; consume that segment\
    \ front-to-back.\ntemplate<class T>class WaveletInverse {\n    using U=std::uint64_t;\n\
    \    int n;\n    U constant=0;\n    std::vector<T> current,previous;\npublic:\n\
    \    explicit WaveletInverse(int size):n(size){}\n    void fixed(unsigned digit,int\
    \ shift){constant|=U(digit)<<shift;}\n    template<std::size_t R,class Visit>\n\
    \    void scatter(std::array<int,R> start,int shift,const Visit& visit){\n   \
    \     previous.resize(n);int at=0;\n        if(current.empty())visit([&](unsigned\
    \ d){previous[at++]=T(U(d)<<shift);});\n        else visit([&](unsigned d){previous[at++]=T(U(current[start[d]++])|(U(d)<<shift));});\n\
    \        assert(at==n);current.swap(previous);\n    }\n    std::vector<T> finish(){\n\
    \        if(current.empty())return std::vector<T>(std::size_t(n),T(constant));\n\
    \        if(constant)for(T& x:current)x=T(U(x)|constant);\n        return std::move(current);\n\
    \    }\n};\n} // namespace detail\n\ntemplate<class T,int LOG> class QuadIndex\
    \ {\n    template<class,int> friend class DynamicWaveletMatrix;\n    using U=std::uint64_t;\n\
    \    static constexpr int LEVELS=(LOG+1)/2;\n    struct Block { U low,high; int\
    \ prefix[4]; };\n    std::array<std::vector<Block>,LEVELS> data;\n    std::array<std::array<int,4>,LEVELS>\
    \ start,total;\n    int n=0;\n    std::array<int,LEVELS> uniform;\n    static\
    \ U mask(int k){return k==64?~U(0):(U(1)<<k)-1;}\n    static int pc(U x){\n#if\
    \ defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) && !defined(__POPCNT__)\n\
    \        // Stay inline on generic GCC x86-64, as in the mutable bitvector.\n\
    \        x -= (x >> 1) & 0x5555555555555555ull;\n        x = (x & 0x3333333333333333ull)\
    \ + ((x >> 2) & 0x3333333333333333ull);\n        x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;\n\
    \        return int((x * 0x0101010101010101ull) >> 56);\n#elif defined(__GNUC__)\
    \ || defined(__clang__)\n        return __builtin_popcountll(x);\n#else\n    \
    \    int n=0;while(x){x&=x-1;++n;}return n;\n#endif\n    }\n    static U matches(const\
    \ Block& b,int c){return (c&1?b.low:~b.low)&(c&2?b.high:~b.high);}\n    int rank(int\
    \ level,int c,int k)const{\n        if(uniform[level]>=0)return uniform[level]==c?k:0;\n\
    \        if(k==n)return total[level][c];\n        const auto& b=data[level][k>>6];return\
    \ b.prefix[c]+pc(matches(b,c)&mask(k&63));\n    }\n    static void accumulate(std::array<int,4>&\
    \ count,U low,U high,int valid){\n        int lo=pc(low),hi=pc(high),both=pc(low&high);\n\
    \        count[0]+=valid-lo-hi+both;count[1]+=lo-both;\n        count[2]+=hi-both;count[3]+=both;\n\
    \    }\n    void finish(int level,bool single,const std::array<int,4>& count){\n\
    \        total[level]=count;uniform[level]=-1;\n        for(int c=0;c<4;++c)if(count[c]==n){\n\
    \            uniform[level]=c;std::vector<Block>().swap(data[level]);break;\n\
    \        }\n        int sum=0;\n        for(int j=0;j<4;++j){\n            int\
    \ c=single?j:((j&1)<<1)|(j>>1);\n            start[level][c]=sum;sum+=count[c];\n\
    \        }\n    }\n    int select_digit_in_blocks(int level,int c,int lo,int hi,int\
    \ p)const{\n        const int z=p-start[level][c];\n        const auto& blocks=data[level];\n\
    \        while(lo<hi){\n            const int mid=lo+(hi-lo+1)/2;\n          \
    \  if(blocks[mid].prefix[c]<=z)lo=mid;else hi=mid-1;\n        }\n        const\
    \ auto& w=blocks[lo];\n        U bits=matches(w,c);\n        if(std::size_t(lo)+1==blocks.size()&&(n&63))bits&=mask(n&63);\n\
    \        return (lo<<6)+DynamicBitVector::select_word(bits,z-w.prefix[c]);\n \
    \   }\n    std::vector<U> equal_positions_packed(int first,int last,U value)const{\n\
    \        const auto digit=[&](int level){return int((value>>(2*(LEVELS-1-level)))&3);};\n\
    \        return detail::equal_mask_reverse<LEVELS>(first,last,\n            [&](int\
    \ level,int l,int r){\n                const int c=digit(level),base=start[level][c];\n\
    \                return std::pair<int,int>{base+rank(level,c,l),base+rank(level,c,r)};\n\
    \            },\n            [&](int level,int l,int r,const auto& emit){\n  \
    \              assert(uniform[level]<0); // Entirely uniform levels are skipped.\n\
    \                const int c=digit(level);\n                for(int i=l;i<r;){\n\
    \                    const int len=std::min(64-(i&63),r-i);\n                \
    \    emit(matches(data[level][i>>6],c)>>(i&63),len);\n                    i+=len;\n\
    \                }\n            },\n            [&](int level,int l,int r,int\
    \ p){\n                return select_digit_in_blocks(level,digit(level),l>>6,(r-1)>>6,p);\n\
    \            },[](U x){return pc(x);});\n    }\n    std::vector<U> less_positions_packed(int\
    \ first,int last,U bound)const{\n        const auto digit=[&](int level){return\
    \ int((bound>>(2*(LEVELS-1-level)))&3);};\n        return detail::less_mask_reverse<LEVELS>(first,last,\n\
    \            [&](int level,int l,int r){\n                const int c=digit(level),base=start[level][c];\n\
    \                const auto [a,al]=rank_less(level,c,l);\n                const\
    \ auto [b,bl]=rank_less(level,c,r);\n                return detail::PackedThresholdStep{base+a,base+b,bl-al};\n\
    \            },\n            [&](int level,int l,int r,const auto& emit){\n  \
    \              assert(uniform[level]<0);\n                const int c=digit(level);\n\
    \                for(int i=l;i<r;){\n                    const int shift=i&63,len=std::min(64-shift,r-i);\n\
    \                    const auto& block=data[level][i>>6];\n                  \
    \  const U smaller=c==0?0:c==1?~(block.low|block.high):\n                    \
    \    c==2?~block.high:~(block.low&block.high);\n                    emit(matches(block,c)>>shift,smaller>>shift,len);\n\
    \                    i+=len;\n                }\n            },[](U x){return\
    \ pc(x);});\n    }\n    // Only the original prepared partition order may be used\
    \ for inverse\n    // selection. Each nonuniform step either shifts an entire\
    \ slice or\n    // searches the digit's prefix counts within that slice's source\
    \ blocks.\n    // Keep the tracing buffer and its register pressure off other\
    \ paths.\n#if defined(__GNUC__) || defined(__clang__)\n    __attribute__((noinline))\n\
    #elif defined(_MSC_VER)\n    __declspec(noinline)\n#endif\n    int select_value(T\
    \ value,int l,int r,int k)const{\n        struct Step {int level,lo,hi;};\n  \
    \      std::array<Step,LEVELS> path;\n        const int original=l, initial=r-l;\n\
    \        int depth=0,level=0;\n        const auto digit=[&](int j){return int((U(value)>>(2*(LEVELS-j-1)))&3);};\n\
    \        for(;level<LEVELS&&r-l>1;++level){\n            const int c=digit(level),fixed=uniform[level];\n\
    \            if(fixed>=0){if(fixed!=c)return -1;continue;}\n            const\
    \ int start_c=start[level][c],block=l>>6;\n            int a,b;\n            if(r<n&&block==(r>>6)){\n\
    \                const auto& w=data[level][block];\n                const U bits=matches(w,c);\n\
    \                const int base=start_c+w.prefix[c];\n                a=base+pc(bits&mask(l&63));\
    \ b=base+pc(bits&mask(r&63));\n            }else{\n                a=start_c+rank(level,c,l);\
    \ b=start_c+rank(level,c,r);\n            }\n            if(k>=b-a)return -1;\n\
    \            if(b-a==r-l)path[depth++]={level,l-a,-1};\n            else path[depth++]={level,block,(r-1)>>6};\n\
    \            l=a;r=b;\n        }\n        if(level<LEVELS){\n            // When\
    \ one candidate remains, confirm its suffix without then\n            // unwinding\
    \ any of the partitions visited for that check.\n            int p=l;\n      \
    \      for(int j=level;j<LEVELS;++j){\n                const int c=digit(j),fixed=uniform[j];\n\
    \                if(fixed>=0){if(fixed!=c)return -1;continue;}\n             \
    \   const auto& w=data[j][p>>6];const int shift=p&63;\n                const U\
    \ bits=matches(w,c);\n                if(((bits>>shift)&1)==0)return -1;\n   \
    \             if(j+1<LEVELS)p=start[j][c]+w.prefix[c]+pc(bits&mask(shift));\n\
    \            }\n        }\n        if(r-l==initial)return original+k;\n      \
    \  int p=l+k;\n        while(depth){\n            const auto t=path[--depth];\n\
    \            if(t.hi<0){p+=t.lo;continue;}\n            const int c=digit(t.level),\
    \ z=p-start[t.level][c];\n            const auto& blocks=data[t.level];\n    \
    \        int lo=t.lo,hi=t.hi;\n            while(lo<hi){\n                const\
    \ int mid=lo+(hi-lo+1)/2;\n                if(blocks[mid].prefix[c]<=z)lo=mid;else\
    \ hi=mid-1;\n            }\n            const auto& w=blocks[lo];\n          \
    \  U bits=matches(w,c);\n            if(std::size_t(lo)+1==blocks.size()&&(n&63))bits&=mask(n&63);\n\
    \            p=(lo<<6)+DynamicBitVector::select_word(bits,z-w.prefix[c]);\n  \
    \      }\n        return p;\n    }\npublic:\n    QuadIndex(){uniform.fill(-1);}\n\
    \    void append_uniform(int length,int binary_level,int digit){\n        n=length;std::array<int,4>\
    \ count{};\n        count[digit]=n;finish((binary_level+1)/2,(LOG&1)&&binary_level==0,count);\n\
    \    }\n    // If one plane is constant, no inverse stable partition is needed\
    \ to\n    // combine the two levels. The nonconstant plane remains in original\
    \ order.\n    template<bool HIGH>void append_one_plane(const std::vector<U>& words,int\
    \ length,int binary_level,int fixed){\n        n=length;\n        const bool single=(LOG&1)&&binary_level==0;\n\
    \        const int level=(binary_level+1)/2;\n        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n\
    \        std::array<int,4> count{};\n        for(int i=0;i<n;){\n            const\
    \ int valid=std::min(64,n-i);\n            auto& b=blocks[i>>6];\n           \
    \ for(int c=0;c<4;++c)b.prefix[c]=count[c];\n            const U w=words[i>>6]&mask(valid),other=fixed?mask(valid):0;\n\
    \            if constexpr(HIGH){b.high=w;b.low=other;}\n            else{b.high=other;b.low=w;}\n\
    \            const int ones=pc(w),base=HIGH?fixed:2*fixed;\n            count[base]+=valid-ones;count[base+(HIGH?2:1)]+=ones;\n\
    \            i+=valid;\n        }\n        finish(level,single,count);\n    }\n\
    \    template<class Membership>\n    void append_two_symbols(int length,int binary_level,int\
    \ first,int second,Membership member){\n        assert(first!=second);\n     \
    \   n=length;\n        const bool single=(LOG&1)&&binary_level==0;\n        const\
    \ int level=(binary_level+1)/2;\n        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n\
    \        std::array<int,4> count{};\n        for(int pos=0;pos<n;){\n        \
    \    const int valid=std::min(64,n-pos);\n            auto& b=blocks[pos>>6];\n\
    \            for(int c=0;c<4;++c)b.prefix[c]=count[c];\n            const U y=member(pos,valid),x=mask(valid)^y;\n\
    \            b.low=(first&1?x:0)|(second&1?y:0);\n            b.high=(first&2?x:0)|(second&2?y:0);\n\
    \            int ones=pc(y);count[first]+=valid-ones;count[second]+=ones;\n  \
    \          pos+=valid;\n        }\n        finish(level,single,count);\n    }\n\
    \    // The binary builder orders each pair's buckets 0,2,1,3.\n    void append(const\
    \ std::vector<T>& cur,int binary_level){\n        bool single=(LOG&1)&&binary_level==0;\n\
    \        if(!single && ((LOG-binary_level)&1))return;\n        n=int(cur.size());int\
    \ level=(binary_level+1)/2;uniform[level]=-1;\n        int shift=2*(LEVELS-level-1);\n\
    \        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n   \
    \     std::array<int,4> count{};\n        for(int i=0;i<n;){\n            auto&\
    \ b=blocks[i>>6];b.low=b.high=0;\n            for(int c=0;c<4;++c)b.prefix[c]=count[c];\n\
    \            int end=i+std::min(64,n-i),j=i;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n\
    \            if constexpr(sizeof(T)==4){\n                auto sh=_mm256_set1_epi32(shift),one=_mm256_set1_epi32(1);\n\
    \                for(;end-j>=8;j+=8){\n                    auto v=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+j));v=_mm256_srlv_epi32(v,sh);\n                    auto\
    \ lo=_mm256_cmpeq_epi32(_mm256_and_si256(v,one),one);\n                    auto\
    \ hi=_mm256_cmpeq_epi32(_mm256_and_si256(_mm256_srli_epi32(v,1),one),one);\n \
    \                   b.low|=U(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(lo))))<<(j-i);\n\
    \                    b.high|=U(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(hi))))<<(j-i);\n\
    \                }\n            }\n#endif\n            for(;j<end;++j){int c=int((U(cur[j])>>shift)&3);b.low|=U(c&1)<<(j-i);b.high|=U(c>>1)<<(j-i);}\n\
    \            accumulate(count,b.low,b.high,end-i);\n            i=end;\n     \
    \   }\n        finish(level,single,count);\n    }\n    std::array<int,4> append_planes(const\
    \ std::vector<U>& high,const std::vector<U>& low,\n                          \
    \          int length,int binary_level){\n        n=length;int level=(binary_level+1)/2;\n\
    \        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n   \
    \     std::array<int,4> count{};\n        for(int pos=0;pos<n;){\n           \
    \ const int valid=std::min(64,n-pos);\n            auto& b=blocks[pos>>6];\n \
    \           for(int c=0;c<4;++c)b.prefix[c]=count[c];\n            b.high=high[pos>>6]&mask(valid);\n\
    \            b.low=low[pos>>6]&mask(valid);\n            accumulate(count,b.low,b.high,valid);\n\
    \            pos+=valid;\n        }\n        finish(level,false,count);\n    \
    \    return count;\n    }\n    static U take(const std::vector<U>& words,int pos,int\
    \ count){\n        if(!count)return 0;\n        int shift=pos&63;U value=words[std::size_t(pos)/64]>>shift;\n\
    \        if(shift&&count>64-shift)value|=words[std::size_t(pos)/64+1]<<(64-shift);\n\
    \        return value&mask(count);\n    }\n    static U deposit(U value,U positions){\n\
    #if defined(__BMI2__) && defined(__x86_64__) && !defined(EEZ_NO_SIMD)\n      \
    \  return _pdep_u64(value,positions);\n#else\n        return detail::quad_byte_deposit.deposit(value,positions);\n\
    #endif\n    }\n    void append_binary(const std::vector<U>& high,const std::vector<U>&\
    \ low,int length,int binary_level,int zeros){\n        if((LOG&1)&&binary_level==0){\n\
    \            append_one_plane<false>(high,length,binary_level,0);\n          \
    \  return;\n        }\n        n=length;int level=(binary_level+1)/2;uniform[level]=-1;\n\
    \        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);\n   \
    \     std::array<int,4> count{};int zp=0,op=zeros;\n        for(int i=0;i<n;){\n\
    \            int valid=std::min(64,n-i);auto& b=blocks[i>>6];\n            for(int\
    \ c=0;c<4;++c)b.prefix[c]=count[c];\n            b.high=high[i>>6]&mask(valid);int\
    \ ones=pc(b.high),zero=valid-ones;\n            b.low=deposit(take(low,zp,zero),~b.high&mask(valid))|deposit(take(low,op,ones),b.high);\n\
    \            zp+=zero;op+=ones;\n            accumulate(count,b.low,b.high,valid);\n\
    \            i+=valid;\n        }\n        finish(level,false,count);\n    }\n\
    \    int less_rank(int level,int c,int k)const{\n        if(uniform[level]>=0)return\
    \ uniform[level]<c?k:0;\n        if(!c)return 0;\n        if(c==1)return rank(level,0,k);\n\
    \        if(c==3)return k-rank(level,3,k);\n        if(k==n)return total[level][0]+total[level][1];\n\
    \        const auto& b=data[level][k>>6];return b.prefix[0]+b.prefix[1]+pc(~b.high&mask(k&63));\n\
    \    }\n    T access(int k)const{\n        U value=0;\n        for(int level=0;level<LEVELS;++level){\n\
    \            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}\n\
    \            const auto& b=data[level][k>>6];int shift=k&63;\n            int\
    \ c=int((b.low>>shift)&1)|int(((b.high>>shift)&1)<<1);\n            value=(value<<2)|U(c);k=start[level][c]+b.prefix[c]+pc(matches(b,c)&mask(shift));\n\
    \        }\n        return T(value);\n    }\n    void access_many(const int* ix,std::size_t\
    \ count,T* output)const{\n        for(std::size_t base=0;base<count;base+=8){\n\
    \            int size=int(std::min<std::size_t>(8,count-base));int pos[8];U values[8]{};\n\
    \            for(int j=0;j<size;++j){assert(ix[base+j]>=0&&ix[base+j]<n);pos[j]=ix[base+j];}\n\
    \            for(int level=0;level<LEVELS;++level)for(int j=0;j<size;++j){\n \
    \               if(uniform[level]>=0){values[j]=(values[j]<<2)|U(uniform[level]);continue;}\n\
    \                int k=pos[j],shift=k&63;const auto& b=data[level][k>>6];\n  \
    \              int c=int((b.low>>shift)&1)|int(((b.high>>shift)&1)<<1);\n    \
    \            values[j]=(values[j]<<2)|U(c);pos[j]=start[level][c]+b.prefix[c]+pc(matches(b,c)&mask(shift));\n\
    \            }\n            for(int j=0;j<size;++j)output[base+j]=T(values[j]);\n\
    \        }\n    }\n    int equal(T value,int l,int r)const{\n        for(int level=0;level<LEVELS&&l<r;++level){int\
    \ c=int((U(value)>>(2*(LEVELS-level-1)))&3);l=start[level][c]+rank(level,c,l);r=start[level][c]+rank(level,c,r);}\n\
    \        return r-l;\n    }\n    std::pair<int,int> rank_less(int level,int c,int\
    \ k)const{\n        if(uniform[level]>=0)return {uniform[level]==c?k:0,uniform[level]<c?k:0};\n\
    \        if(k==n){int less=0;for(int j=0;j<c;++j)less+=total[level][j];return\
    \ {total[level][c],less};}\n        const auto& b=data[level][k>>6];U m=mask(k&63);\n\
    \        int equal=b.prefix[c]+pc(matches(b,c)&m);\n        if(c==0)return {equal,0};\n\
    \        if(c==3)return {equal,k-equal};\n        int less=c==1?b.prefix[0]+pc(~(b.high|b.low)&m):b.prefix[0]+b.prefix[1]+pc(~b.high&m);\n\
    \        return {equal,less};\n    }\n    T extreme(int level,int l,int r,U value,bool\
    \ maximum)const{\n        for(;level<LEVELS;++level){\n            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}\n\
    \            int c=maximum?3:0,nl=0,nr=0;\n            for(;;){nl=rank(level,c,l);nr=rank(level,c,r);if(nl<nr)break;c+=maximum?-1:1;}\n\
    \            value=(value<<2)|U(c);l=start[level][c]+nl;r=start[level][c]+nr;\n\
    \        }\n        return T(value);\n    }\n    template<bool PREV,bool NEXT>std::pair<std::optional<T>,std::optional<T>>\
    \ neighbors(T x,int l,int r)const{\n        struct Candidate{int level=-1,l=0,r=0;U\
    \ prefix=0;};Candidate prev,next;U value=0;\n        std::pair<std::optional<T>,std::optional<T>>\
    \ result;\n        for(int level=0;level<LEVELS&&l<r;++level){\n            int\
    \ c=int((U(x)>>(2*(LEVELS-level-1)))&3);\n            if constexpr(PREV)for(int\
    \ d=c-1;d>=0;--d){int a=rank(level,d,l),b=rank(level,d,r);if(a<b){prev={level+1,start[level][d]+a,start[level][d]+b,(value<<2)|U(d)};break;}}\n\
    \            if constexpr(NEXT)for(int d=c+1;d<4;++d){int a=rank(level,d,l),b=rank(level,d,r);if(a<b){next={level+1,start[level][d]+a,start[level][d]+b,(value<<2)|U(d)};break;}}\n\
    \            value=(value<<2)|U(c);l=start[level][c]+rank(level,c,l);r=start[level][c]+rank(level,c,r);\n\
    \        }\n        if constexpr(PREV)if(prev.level>=0)result.first=extreme(prev.level,prev.l,prev.r,prev.prefix,true);\n\
    \        if constexpr(NEXT){if(l<r)result.second=x;else if(next.level>=0)result.second=extreme(next.level,next.l,next.r,next.prefix,false);}\n\
    \        return result;\n    }\n    int less_from(U value,int l,int r,int level,int\
    \ answer)const{\n        for(;level<LEVELS&&l<r;++level){\n            int c=int((value>>(2*(LEVELS-level-1)))&3);\n\
    \            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;\n\
    \            l=start[level][c]+a.first;r=start[level][c]+b.first;\n        }\n\
    \        return answer;\n    }\n    int less(T value,int l,int r)const{\n    \
    \    int answer=0;\n        for(int level=0;level<LEVELS&&l<r;++level){\n    \
    \        int c=int((U(value)>>(2*(LEVELS-level-1)))&3);\n            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;\n\
    \            l=start[level][c]+a.first;r=start[level][c]+b.first;\n        }\n\
    \        return answer;\n    }\n    // Continue together while both bounds choose\
    \ the same radix-4 bucket.\n    // At divergence the two suffixes each see only\
    \ their own bucket.\n    std::pair<int,int> less_pair(T lower,T upper,int l,int\
    \ r)const{\n        U lo=U(lower),hi=U(upper);int common=0;\n        for(int level=0;level<LEVELS&&l<r;++level){\n\
    \            int shift=2*(LEVELS-level-1);\n            int a=int((lo>>shift)&3),b=int((hi>>shift)&3);\n\
    \            if(int d=uniform[level];d>=0){\n                if(a==b){\n     \
    \               if(d!=a){int ans=common+(d<a?r-l:0);return {ans,ans};}\n     \
    \               continue;\n                }\n                int width=r-l;\n\
    \                if(d<a)return {common+width,common+width};\n                if(d==a)return\
    \ {less_from(lo,l,r,level+1,common),common+width};\n                if(d<b)return\
    \ {common,common+width};\n                if(d==b)return {common,less_from(hi,l,r,level+1,common)};\n\
    \                return {common,common};\n            }\n            auto al=rank_less(level,a,l),ar=rank_less(level,a,r);\n\
    \            int before_a=common+(ar.second-al.second);\n            int a_start=start[level][a];\n\
    \            if(a==b){\n                common=before_a;l=a_start+al.first;r=a_start+ar.first;\n\
    \                continue;\n            }\n            auto bl=rank_less(level,b,l),br=rank_less(level,b,r);\n\
    \            int before_b=common+(br.second-bl.second);\n            int b_start=start[level][b];\n\
    \            return {less_from(lo,a_start+al.first,a_start+ar.first,level+1,before_a),\n\
    \                    less_from(hi,b_start+bl.first,b_start+br.first,level+1,before_b)};\n\
    \        }\n        return {common,common};\n    }\n    // Shared-prefix contributions\
    \ cancel in a two-bound frequency. At\n    // divergence take the upper piece\
    \ of digit a, all intervening digits,\n    // and the lower piece of digit b (numeric,\
    \ not packed, digit order).\n    int between(T lower,T upper,int l,int r)const{\n\
    \        U lo=U(lower),hi=U(upper);\n        for(int level=0;level<LEVELS&&l<r;++level){\n\
    \            int shift=2*(LEVELS-level-1);\n            int a=int((lo>>shift)&3),b=int((hi>>shift)&3);\n\
    \            if(int d=uniform[level];d>=0){\n                if(d<a||d>b)return\
    \ 0;\n                if(a==b)continue;\n                if(d==a)return (r-l)-less_from(lo,l,r,level+1,0);\n\
    \                if(d==b)return less_from(hi,l,r,level+1,0);\n               \
    \ return r-l;\n            }\n            int al=rank(level,a,l),ar=rank(level,a,r),sa=start[level][a];\n\
    \            if(a==b){l=sa+al;r=sa+ar;continue;}\n            int bl=rank(level,b,l),br=rank(level,b,r),sb=start[level][b];\n\
    \            int inside=ar-al;\n            if(b-a==2)inside+=rank(level,a+1,r)-rank(level,a+1,l);\n\
    \            if(b-a==3)inside=(r-l)-(br-bl);\n            return inside-less_from(lo,sa+al,sa+ar,level+1,0)\n\
    \                         +less_from(hi,sb+bl,sb+br,level+1,0);\n        }\n \
    \       return 0;\n    }\n    std::pair<int,int> less_equal(T value,int l,int\
    \ r)const{\n        int answer=0;\n        for(int level=0;level<LEVELS&&l<r;++level){\n\
    \            int c=int((U(value)>>(2*(LEVELS-level-1)))&3);\n            auto\
    \ a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;\n \
    \           l=start[level][c]+a.first;r=start[level][c]+b.first;\n        }\n\
    \        return {answer,r-l};\n    }\n    std::vector<T> to_vector()const{\n \
    \       if(!n)return {};\n        detail::WaveletInverse<T> result(n);\n     \
    \   for(int level=LEVELS-1;level>=0;--level){\n            const int shift=2*(LEVELS-1-level);\n\
    \            if(uniform[level]>=0){result.fixed(unsigned(uniform[level]),shift);continue;}\n\
    \            result.scatter(start[level],shift,[&](const auto& put){\n       \
    \         for(int pos=0;pos<n;){\n                    const auto& block=data[level][pos>>6];\n\
    \                    U lo=block.low,hi=block.high;\n                    const\
    \ int width=std::min(64,n-pos);\n                    for(int j=0;j<width;++j){put(unsigned((lo&1)|((hi&1)<<1)));lo>>=1;hi>>=1;}\n\
    \                    pos+=width;\n                }\n            });\n       \
    \ }\n        return result.finish();\n    }\n    struct Result {T value;int less,equal;};\n\
    \    Result kth(int l,int r,int k)const{\n        U value=0;int less=0;\n    \
    \    for(int level=0;level<LEVELS;++level){\n            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}\n\
    \            int hl=less_rank(level,2,l),hr=less_rank(level,2,r),zeros=hr-hl,c;\n\
    \            int nl,nr;\n            if(k<zeros){\n                int zl=rank(level,0,l),zr=rank(level,0,r),z=zr-zl;\n\
    \                if(k<z){c=0;nl=zl;nr=zr;}else{c=1;k-=z;less+=z;nl=hl-zl;nr=hr-zr;}\n\
    \            }else{\n                k-=zeros;less+=zeros;int zl=rank(level,2,l),zr=rank(level,2,r),z=zr-zl;\n\
    \                if(k<z){c=2;nl=zl;nr=zr;}else{c=3;k-=z;less+=z;nl=l-hl-zl;nr=r-hr-zr;}\n\
    \            }\n            value=(value<<2)|U(c);l=start[level][c]+nl;r=start[level][c]+nr;\n\
    \        }\n        return {T(value),less,r-l};\n    }\n};\n\nnamespace detail\
    \ {\n// The order at a binary stage is full prefix groups in bit-reversed\n//\
    \ prefix order, with at most one shorter prefix group. Cut out its missing\n//\
    \ suffix by delaying the periodic stream after its last real position.\nstruct\
    \ WaveletIotaPlane {\n    using Word=std::uint64_t;\n    int boundary, removed;\n\
    \n    static WaveletIotaPlane make(int n,int shift,Word preceding){\n        if(shift>=31)return\
    \ {n,0}; // Higher prefixes are all zero with int-sized n.\n        const Word\
    \ group=Word(1)<<(shift+1), tail=Word(n)&(group-1);\n        return tail?WaveletIotaPlane{int(preceding*group+tail),int(tail)}\n\
    \                   :WaveletIotaPlane{n,0};\n    }\n\n    static int zeros(int\
    \ n,int shift){\n        if(shift>=31)return n;\n        const Word half=Word(1)<<shift;\n\
    \        return int((Word(n)>>(shift+1))*half+std::min(Word(n)&(2*half-1),half));\n\
    \    }\n\n    static constexpr Word mask(int len){\n        return len==64?~Word(0):(Word(1)<<len)-1;\n\
    \    }\n    static Word bits(Word start,int len,int shift){\n        if(shift<6){\n\
    \            constexpr Word pattern[]={\n                0xaaaaaaaaaaaaaaaaULL,0xccccccccccccccccULL,0xf0f0f0f0f0f0f0f0ULL,\n\
    \                0xff00ff00ff00ff00ULL,0xffff0000ffff0000ULL,0xffffffff00000000ULL\n\
    \            };\n            const int offset=int(start&63);\n            const\
    \ Word p=pattern[shift];\n            return (offset?((p>>offset)|(p<<(64-offset))):p)&mask(len);\n\
    \        }\n        const Word half=Word(1)<<shift;\n        const Word before=mask(int(std::min(Word(len),half-(start&(half-1)))));\n\
    \        return start&half?before:mask(len)^before;\n    }\n    void emit(std::vector<Word>&\
    \ out,int n,int shift)const{\n        const int prefix_words=boundary>>6;\n  \
    \      for(int i=0;i<prefix_words;++i)out[i]=bits(Word(i)*64,64,shift);\n    \
    \    int p=prefix_words*64;\n        if(p<boundary){\n            const int a=boundary-p,len=std::min(64,n-p);\n\
    \            Word w=bits(Word(p),a,shift);\n            if(a<len)w|=bits(Word(boundary-removed),len-a,shift)<<a;\n\
    \            out[p>>6]=w;\n            p+=len;\n        }\n        for(;p<n;){\n\
    \            const int len=std::min(64,n-p);\n            out[p>>6]=bits(Word(p-removed),len,shift);\n\
    \            p+=len;\n        }\n    }\n};\n}\n\ntemplate<class T=int,int LOG=std::numeric_limits<T>::digits>\n\
    class DynamicWaveletMatrix{\n    std::optional<QuadIndex<T,LOG>> quad;\n    bool\
    \ quad_valid=false;\n    void invalidate_quad(){quad_valid=false;if constexpr(!EEZ_QUAD_RETAIN)quad.reset();}\n\
    public:\n    struct Counts { int less,equal,greater; };\n    struct Quantile {\
    \ T value; int less,equal; };\n    struct Neighbors { std::optional<T> previous,next;\
    \ };\nprivate:\n    static_assert(std::is_integral_v<T>);\n    static_assert(!std::is_same_v<T,bool>);\n\
    \    static_assert(1<=LOG&&LOG<=64);\n\n    using U=std::make_unsigned_t<T>;\n\
    \    using u64=std::uint64_t;\n\n    std::array<DynamicBitVector,LOG> bv;\n  \
    \  std::array<int,LOG> mid{};\n    int n=0;\n\n    static bool negative(T x){\n\
    \        if constexpr(std::is_signed_v<T>)return x<0;\n        else return false;\n\
    \    }\n    static u64 as_u64(T x){\n        return (u64)(U)x;\n    }\n    static\
    \ bool valid_value(T x){\n        if(negative(x))return false;\n        if constexpr(LOG==64)return\
    \ true;\n        else return as_u64(x)<(u64(1)<<LOG);\n    }\n    static bool\
    \ bit(u64 x,int level){\n        return (x>>(LOG-1-level))&1;\n    }\n    void\
    \ range_check([[maybe_unused]] int l,[[maybe_unused]] int r)const{\n        assert(0<=l&&l<=r&&r<=n);\n\
    \    }\n    int less_suffix(int level,int l,int r,u64 v,int ans)const{\n     \
    \   for(;level<LOG&&l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            if(bit(v,level)){ans+=(r-l)-(orr-ol);l=mid[level]+ol;r=mid[level]+orr;}\n\
    \            else{l-=ol;r-=orr;}\n        }\n        return ans;\n    }\n    T\
    \ extreme_suffix(int level,int l,int r,u64 value,bool maximum)const{\n       \
    \ for(;level<LOG;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            int zeros=(r-l)-(orr-ol);\n            bool b=maximum?(orr>ol):(zeros==0);\n\
    \            if(b){value|=u64(1)<<(LOG-1-level);l=mid[level]+ol;r=mid[level]+orr;}\n\
    \            else{l-=ol;r-=orr;}\n        }\n        return T(value);\n    }\n\
    \    template<bool PREV,bool NEXT>\n    Neighbors neighbors_impl(int l,int r,T\
    \ x)const{\n        range_check(l,r);Neighbors result{};if(l==r)return result;\n\
    \        if(quad_valid){\n            if(negative(x)){if constexpr(NEXT)result.next=quad->extreme(0,l,r,0,false);return\
    \ result;}\n            if(!valid_value(x)){if constexpr(PREV)result.previous=quad->extreme(0,l,r,0,true);return\
    \ result;}\n            auto q=quad->template neighbors<PREV,NEXT>(x,l,r);return\
    \ {q.first,q.second};\n        }\n\n        if(negative(x)){if constexpr(NEXT)result.next=extreme_suffix(0,l,r,0,false);return\
    \ result;}\n        if(!valid_value(x)){if constexpr(PREV)result.previous=extreme_suffix(0,l,r,0,true);return\
    \ result;}\n        struct Candidate{int level=-1,l=0,r=0;u64 value=0;};\n   \
    \     Candidate prev,next;u64 prefix=0,v=as_u64(x);\n        for(int level=0;level<LOG&&l<r;++level){\n\
    \            auto [ol,orr]=bv[level].rank1_pair(l,r);\n            int zl=l-ol,zr=r-orr;u64\
    \ m=u64(1)<<(LOG-1-level);\n            if(bit(v,level)){\n                if\
    \ constexpr(PREV)if(zl<zr)prev={level+1,zl,zr,prefix};\n                prefix|=m;l=mid[level]+ol;r=mid[level]+orr;\n\
    \            }else{\n                if constexpr(NEXT)if(ol<orr)next={level+1,mid[level]+ol,mid[level]+orr,prefix|m};\n\
    \                l=zl;r=zr;\n            }\n        }\n        if constexpr(PREV)if(prev.level>=0)result.previous=extreme_suffix(prev.level,prev.l,prev.r,prev.value,true);\n\
    \        if constexpr(NEXT){\n            if(l<r)result.next=x;\n            else\
    \ if(next.level>=0)result.next=extreme_suffix(next.level,next.l,next.r,next.value,false);\n\
    \        }\n        return result;\n    }\n\npublic:\n    using value_type=T;\n\
    \n    DynamicWaveletMatrix()=default;\n    explicit DynamicWaveletMatrix(const\
    \ std::vector<T>& a){build(a);}\n\n    int size()const{return n;}\n    bool empty()const{return\
    \ n==0;}\n\n    void clear(){\n        quad.reset();quad_valid=false; n=0;\n \
    \       mid.fill(0);\n        for(auto& b:bv)b.clear();\n    }\n    // Rebuild\
    \ read-only rank indexes after a batch of edits. Any later edit\n    // invalidates\
    \ its affected layers automatically; all existing APIs remain usable.\n    void\
    \ prepare_queries(){ if(quad_valid)return;for(auto& b:bv)b.prepare_queries();\
    \ }\n    // Rebuild directly from binary levels; no value-array reconstruction.\n\
    \    void prepare_quad_queries(){\n        if constexpr(!EEZ_WM_QUAD_INDEX)return;\n\
    \        if(quad_valid)return;\n        if(!quad)quad.emplace();\n        auto&\
    \ index=*quad;\n        for(int level=0;level<LOG;){\n            const bool single=(LOG&1)&&level==0;\n\
    \            int hi=mid[level]==0?1:mid[level]==n?0:-1;\n            if(single){\n\
    \                if(hi>=0)index.append_uniform(n,level,hi);\n                else\
    \ index.template append_one_plane<false>(bv[level].export_packed(),n,level,0);\n\
    \            }else if constexpr(LOG>1){\n                int lo=mid[level+1]==0?1:mid[level+1]==n?0:-1;\n\
    \                if(hi>=0&&lo>=0)index.append_uniform(n,level,(hi<<1)|lo);\n \
    \               else if(hi>=0)index.template append_one_plane<false>(bv[level+1].export_packed(),n,level,hi);\n\
    \                else if(lo>=0)index.template append_one_plane<true>(bv[level].export_packed(),n,level,lo);\n\
    \                else index.append_binary(bv[level].export_packed(),bv[level+1].export_packed(),n,level,mid[level]);\n\
    \            }\n            level+=single?1:2;\n        }\n        quad_valid=true;\n\
    \        for(auto& b:bv)b.discard_query_index();\n    }\n    void reserve(int\
    \ m){\n        for(auto& b:bv)b.reserve(m);\n    }\nprivate:\n    void build_two_values(const\
    \ std::vector<T>& a,u64 first,u64 second,int second_count){\n        const auto\
    \ words_count=(std::size_t(n)+63)/64;\n        std::vector<u64> input_second(words_count),packed(words_count);\n\
    \        const int first_count=n-second_count;\n        auto mask=[](int bits){return\
    \ bits==64?~u64(0):(u64(1)<<bits)-1;};\n        for(int pos=0;pos<n;){\n     \
    \       int len=std::min(64,n-pos);u64 word=0;\n            for(int j=0;j<len;++j)word|=u64(as_u64(a[pos+j])==second)<<j;\n\
    \            input_second[pos>>6]=word;pos+=len;\n        }\n        bool grouped=false,second_first=false;\n\
    \        auto member=[&](int pos,int len)->u64{\n            if(!grouped)return\
    \ input_second[pos>>6];\n            if(second_first)return mask(std::clamp(second_count-pos,0,len));\n\
    \            return mask(len)^mask(std::clamp(first_count-pos,0,len));\n     \
    \   };\n        // After the first distinguishing bit, the sequence consists of\
    \ two\n        // contiguous runs. Every later partition keeps or swaps those\
    \ runs.\n        for(int level=0;level<LOG;++level){\n            const bool b0=bit(first,level),b1=bit(second,level);\n\
    \            if(quad){\n                const bool single=(LOG&1)&&level==0;\n\
    \                if(single||((LOG-level)&1)==0){\n                    const int\
    \ shift=LOG-level-(single?1:2),digit_mask=single?1:3;\n                    const\
    \ int x=int((first>>shift)&digit_mask),y=int((second>>shift)&digit_mask);\n  \
    \                  if(x==y)quad->append_uniform(n,level,x);\n                \
    \    else quad->append_two_symbols(n,level,x,y,member);\n                }\n \
    \           }\n            for(int pos=0;pos<n;){\n                int len=std::min(64,n-pos);const\
    \ u64 valid=mask(len);\n                if(b0==b1)packed[pos>>6]=b0?valid:0;\n\
    \                else{\n                    u64 y=member(pos,len);\n         \
    \           packed[pos>>6]=b1?y:valid^y;\n                }\n                pos+=len;\n\
    \            }\n            bv[level].build_packed(packed,n,!quad);\n        \
    \    mid[level]=(b0?0:first_count)+(b1?0:second_count);\n            if(b0!=b1){grouped=true;second_first=!b1;}\n\
    \        }\n        quad_valid=bool(quad);\n    }\n\n    bool try_build_few_values(const\
    \ std::vector<T>& a){\n        if(n<4096)return false;\n        constexpr int\
    \ D=8;\n        int groups=0;\n        std::array<u64,D> symbol{};\n        std::array<int,D>\
    \ freq{};\n        auto observe=[&](u64 x){\n            for(int d=0;d<groups;++d){\n\
    \                const u64 diff=symbol[d]^x;\n                if(!diff)return\
    \ d;\n                // Coinciding after removing eight low bits leaves fewer\n\
    \                // than eight eligible tail levels even if no more symbols occur.\n\
    \                if(diff<256)return -1;\n            }\n            if(groups==D)return\
    \ -1;\n            symbol[groups]=x;return groups++;\n        };\n        // Reject\
    \ a large alphabet without examining or allocating the full input.\n        for(std::size_t\
    \ j=0;j<24;++j)\n            if(observe(as_u64(a[std::uint64_t(j)*(a.size()-1)/23]))<0)return\
    \ false;\n        if(groups<3)return false;\n#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)\n\
    \        if constexpr(sizeof(T)==4||sizeof(T)==8){\n            // Validate long\
    \ nearly-small alphabets before allocating a code\n            // array. Handle\
    \ previously unseen symbols only in unmatched blocks.\n            if(n>=16384){\n\
    \                constexpr int lanes=32/sizeof(T);\n                __m256i broadcast[D];\n\
    \                auto refresh=[&]{\n                    for(int d=0;d<groups;++d){\n\
    \                        if constexpr(sizeof(T)==8){\n                       \
    \     std::int64_t x;std::memcpy(&x,&symbol[d],sizeof(x));\n                 \
    \           broadcast[d]=_mm256_set1_epi64x(x);\n                        }else{\n\
    \                            const std::uint32_t value=std::uint32_t(symbol[d]);\n\
    \                            std::int32_t x;std::memcpy(&x,&value,sizeof(x));\n\
    \                            broadcast[d]=_mm256_set1_epi32(x);\n            \
    \            }\n                    }\n                };\n                refresh();\n\
    \                int i=0;\n                for(;n-i>=lanes;i+=lanes){\n      \
    \              const auto x=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a.data()+i));\n\
    \                    __m256i matching=_mm256_setzero_si256();\n              \
    \      for(int d=0;d<groups;++d){\n                        if constexpr(sizeof(T)==8)matching=_mm256_or_si256(matching,_mm256_cmpeq_epi64(x,broadcast[d]));\n\
    \                        else matching=_mm256_or_si256(matching,_mm256_cmpeq_epi32(x,broadcast[d]));\n\
    \                    }\n                    if(_mm256_movemask_epi8(matching)!=-1){\n\
    \                        for(int j=0;j<lanes;++j)if(observe(as_u64(a[i+j]))<0)return\
    \ false;\n                        refresh();\n                    }\n        \
    \        }\n                for(;i<n;++i)if(observe(as_u64(a[i]))<0)return false;\n\
    \            }\n        }\n#endif\n        std::vector<std::uint8_t> codes(a.size());\n\
    \        for(int i=0;i<n;++i){\n            int d=observe(as_u64(a[i]));\n   \
    \         if(d<0)return false;\n            codes[i]=std::uint8_t(d);++freq[d];\n\
    \        }\n        if(groups<3)return false;\n        int tail=LOG;\n       \
    \ u64 varying=0;\n        for(int d=0;d<groups;++d){\n            varying|=symbol[0]^symbol[d];\n\
    \            for(int e=0;e<d;++e){\n                u64 diff=symbol[d]^symbol[e];\n\
    \                int shift=0;\n                for(;diff>>1;diff>>=1)++shift;\n\
    \                tail=std::min(tail,shift);\n            }\n        }\n      \
    \  auto mask=[](int bits){return bits==64?~u64(0):(u64(1)<<bits)-1;};\n      \
    \  u64 suffix=varying&mask(tail);\n        int varying_tail=0;\n        for(;suffix;suffix&=suffix-1)++varying_tail;\n\
    \        if(varying_tail<8)return false;\n        const int split_level=LOG-tail;\n\
    \        const auto blocks=(std::size_t(n)+63)/64;\n        std::vector<std::uint8_t>\
    \ next(a.size());\n        std::vector<u64> words(blocks),low(quad?blocks:0);\n\
    \        std::array<std::array<int,2>,LOG> counts{};\n        for(int level=0;level<LOG;++level)\n\
    \            for(int d=0;d<groups;++d)counts[level][bit(symbol[d],level)]+=freq[d];\n\
    \n        std::array<std::uint8_t,D> order{};\n        auto emit=[&](int level,std::vector<u64>&\
    \ dst,bool runs){\n            if(!counts[level][0]||!counts[level][1]){\n   \
    \             std::fill(dst.begin(),dst.end(),counts[level][0]?0:~u64(0));return;\n\
    \            }\n            if(!runs){\n                for(int i=0;i<n;){\n \
    \                   int length=std::min(64,n-i);u64 word=0;\n                \
    \    for(int j=0;j<length;++j)word|=u64(bit(symbol[codes[i+j]],level))<<j;\n \
    \                   dst[i>>6]=word;i+=length;\n                }\n           \
    \ }else{\n                std::fill(dst.begin(),dst.end(),0);\n              \
    \  int l=0;\n                for(int j=0;j<groups;++j){\n                    int\
    \ d=order[j],r=l+freq[d];\n                    if(bit(symbol[d],level)){\n   \
    \                     int first=l>>6,last=(r-1)>>6;\n                        u64\
    \ lo=~mask(l&63),hi=mask(((r-1)&63)+1);\n                        if(first==last)dst[first]|=lo&hi;\n\
    \                        else{\n                            dst[first]|=lo;\n\
    \                            std::fill(dst.begin()+first+1,dst.begin()+last,~u64(0));\n\
    \                            dst[last]|=hi;\n                        }\n     \
    \               }\n                    l=r;\n                }\n            }\n\
    \        };\n\n        for(int level=0;level<LOG;++level){\n            const\
    \ bool runs=level>=split_level;\n            emit(level,words,runs);\n       \
    \     if(quad){\n                const bool single=(LOG&1)&&level==0;\n      \
    \          if(single){\n                    if(!counts[level][0]||!counts[level][1])quad->append_uniform(n,level,!counts[level][0]);\n\
    \                    else quad->template append_one_plane<false>(words,n,level,0);\n\
    \                }else if constexpr(LOG>1){\n                    if(((LOG-level)&1)==0&&level+1<LOG){\n\
    \                        const bool hi_fixed=!counts[level][0]||!counts[level][1];\n\
    \                        const bool lo_fixed=!counts[level+1][0]||!counts[level+1][1];\n\
    \                        const int hi=!counts[level][0],lo=!counts[level+1][0];\n\
    \                        if(hi_fixed&&lo_fixed)quad->append_uniform(n,level,hi*2+lo);\n\
    \                        else if(lo_fixed)quad->template append_one_plane<true>(words,n,level,lo);\n\
    \                        else{\n                            emit(level+1,low,runs);\n\
    \                            if(hi_fixed)quad->template append_one_plane<false>(low,n,level,hi);\n\
    \                            else quad->append_planes(words,low,n,level);\n  \
    \                      }\n                    }\n                }\n         \
    \   }\n            bv[level].build_packed(words,n,!quad);\n            int zero=mid[level]=counts[level][0];\n\
    \            if(zero&&zero!=n){\n                if(runs){\n                 \
    \   auto old=order;int k=0;\n                    for(int bit_value=0;bit_value<2;++bit_value)\n\
    \                        for(int j=0;j<groups;++j)\n                         \
    \   if(bit(symbol[old[j]],level)==bool(bit_value))order[k++]=old[j];\n       \
    \         }else{\n                    int l=0,r=zero;\n                    for(auto\
    \ d:codes)if(bit(symbol[d],level))next[r++]=d;else next[l++]=d;\n            \
    \        codes.swap(next);\n                }\n            }\n            if(level+1==split_level){\n\
    \                int i=0;\n                for(int j=0;j<groups;++j){\n      \
    \              const auto d=codes[i];order[j]=d;i+=freq[d];\n                }\n\
    \                assert(i==n);\n            }\n        }\n        quad_valid=bool(quad);\n\
    \        return true;\n    }\n\n    template<bool HAS_CONSTANT>void build_levels(const\
    \ std::vector<T>& a,u64 first,u64 varying){\n        // For all-varying data,\
    \ compile out the constant-layer checks in the\n        // original packing and\
    \ stable partition loops.\n        std::array<std::vector<u64>,HAS_CONSTANT?2:0>\
    \ constant_words;\n        auto build_uniform=[&](int level){\n            if(bit(varying,level))return\
    \ false;\n            bool b=bit(first,level);\n            auto& words=constant_words[b];\n\
    \            if(words.empty()&&n)words.assign((std::size_t(n)+63)/64,b?~u64(0):u64(0));\n\
    \            bv[level].build_packed(words,n,!quad);\n            mid[level]=b?0:n;\n\
    \            return true;\n        };\n        auto build_quad_level=[&](const\
    \ std::vector<T>& cur,int level){\n            if(!quad)return;\n            const\
    \ bool single=(LOG&1)&&level==0;\n            if(!single&&((LOG-level)&1))return;\n\
    \            int shift=LOG-level-(single?1:2);\n            u64 mask=single?1:3;\n\
    \            if(((varying>>shift)&mask)==0)quad->append_uniform(n,level,int((u64(first)>>shift)&mask));\n\
    \            else quad->append(cur,level);\n        };\n        int last_varying=LOG-1;\n\
    \        if constexpr(HAS_CONSTANT){\n            if(!varying){\n            \
    \    for(int level=0;level<LOG;++level){build_quad_level(a,level);build_uniform(level);}\n\
    \                quad_valid=bool(quad);return;\n            }\n            for(u64\
    \ tail=varying;!(tail&1);tail>>=1)--last_varying;\n        }\n\n#if defined(__AVX2__)\
    \ && !defined(EEZ_NO_SIMD)\n        // Extract 8 x 32-bit or 4 x 64-bit values\
    \ per vector directly into\n        // packed leaves, avoiding the intermediate\
    \ byte-per-bit array.\n        if constexpr(sizeof(T)==4 || sizeof(T)==8) {\n\
    \            std::vector<T> cur=a,nxt(n);\n            std::vector<u64> packed((std::size_t(n)+63)/64);\n\
    #if defined(__BMI2__) && defined(__x86_64__)\n            std::vector<u64> low_original,low_binary;\n\
    \            auto append_bits=[](std::vector<u64>& out,int pos,u64 word,int count){\n\
    \                if(!count)return;\n                int offset=pos&63;\n     \
    \           out[std::size_t(pos)/64]|=word<<offset;\n                if(offset&&count>64-offset)out[std::size_t(pos)/64+1]|=word>>(64-offset);\n\
    \            };\n#endif\n            for(int level=0;level<LOG;++level){\n#if\
    \ defined(__BMI2__) && defined(__x86_64__)\n                // Build both binary\
    \ slices and their four-way read index from\n                // the same two original-order\
    \ planes. The second binary slice\n                // is stable by the high bit;\
    \ PEXT packs either high-bit cohort.\n                if constexpr(LOG>=2)\n \
    \               if(quad&&n>=1024&&level+1<LOG&&((LOG-level)&1)==0\n          \
    \         &&(!HAS_CONSTANT||(bit(varying,level)&&bit(varying,level+1)))){\n  \
    \                  low_original.resize(packed.size());\n                    low_binary.assign(packed.size(),0);\n\
    \                    const int digit_shift=LOG-level-2;\n                    const\
    \ auto shift=_mm_cvtsi32_si128(digit_shift);\n                    for(int pos=0;pos<n;){\n\
    \                        int len=std::min(64,n-pos),j=0;u64 high=0,low=0;\n  \
    \                      if constexpr(sizeof(T)==4){\n                         \
    \   for(;j+8<=len;j+=8){\n                                auto v=_mm256_srl_epi32(_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j)),shift);\n                                auto lo=_mm256_slli_epi32(v,31),hi=_mm256_slli_epi32(v,30);\n\
    \                                low|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(lo))))<<j;\n\
    \                                high|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(hi))))<<j;\n\
    \                            }\n                        }else{\n             \
    \               for(;j+4<=len;j+=4){\n                                auto v=_mm256_srl_epi64(_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j)),shift);\n                                auto lo=_mm256_slli_epi64(v,63),hi=_mm256_slli_epi64(v,62);\n\
    \                                low|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(lo))))<<j;\n\
    \                                high|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(hi))))<<j;\n\
    \                            }\n                        }\n                  \
    \      for(;j<len;++j){\n                            u64 c=(as_u64(cur[pos+j])>>digit_shift)&3;\n\
    \                            low|=(c&1)<<j;high|=(c>>1)<<j;\n                \
    \        }\n                        packed[pos>>6]=high;low_original[pos>>6]=low;pos+=len;\n\
    \                    }\n                    auto buckets=quad->append_planes(packed,low_original,n,level);\n\
    \                    int p0=0,p1=buckets[0]+buckets[1];\n                    const\
    \ int low_zero=buckets[0]+buckets[2];\n                    mid[level]=p1;mid[level+1]=low_zero;\n\
    \                    for(int pos=0;pos<n;){\n                        const int\
    \ len=std::min(64,n-pos);\n                        const u64 high=packed[pos>>6],low=low_original[pos>>6];\n\
    \                        const u64 selected0=~high&(len==64?~u64(0):(u64(1)<<len)-1);\n\
    \                        const int ones=__builtin_popcountll(high);\n        \
    \                append_bits(low_binary,p0,_pext_u64(low,selected0),len-ones);\n\
    \                        append_bits(low_binary,p1,_pext_u64(low,high),ones);\n\
    \                        p0+=len-ones;p1+=ones;pos+=len;\n                   \
    \ }\n                    bv[level].build_packed(packed,n,false);\n           \
    \         bv[level+1].build_packed(low_binary,n,false);\n                    if\
    \ constexpr(LOG>=4){\n                        if(level+1<last_varying){\n    \
    \                        // Low partitions the high-stable order, yielding 0,2,1,3.\n\
    \                            std::array<int,4> out{0,low_zero,buckets[0],low_zero+buckets[1]};\n\
    \                            for(int i=0;i<n;++i){\n                         \
    \       T x=cur[i];auto c=(as_u64(x)>>digit_shift)&3;\n                      \
    \          nxt[out[c]++]=x;\n                            }\n                 \
    \           cur.swap(nxt);\n                        }\n                    }\n\
    \                    ++level;\n                    continue;\n               \
    \ }\n#endif\n                if constexpr(HAS_CONSTANT){\n                   \
    \ build_quad_level(cur,level);\n                    if(build_uniform(level))continue;\n\
    \                }else if(quad)quad->append(cur,level);\n                const\
    \ auto shift=_mm_cvtsi32_si128(LOG-1-level);\n                for(int pos=0;pos<n;)\
    \ {\n                    int len=std::min(64,n-pos),j=0;u64 word=0;\n        \
    \            if constexpr(sizeof(T)==4) {\n                        for(;j+8<=len;j+=8)\
    \ {\n                            auto v=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j));\n                            v=_mm256_slli_epi32(_mm256_srl_epi32(v,shift),31);\n\
    \                            word|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(v))))<<j;\n\
    \                        }\n                    } else {\n                   \
    \     for(;j+4<=len;j+=4) {\n                            auto v=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(cur.data()+pos+j));\n                            v=_mm256_slli_epi64(_mm256_srl_epi64(v,shift),63);\n\
    \                            word|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(v))))<<j;\n\
    \                        }\n                    }\n                    for(;j<len;++j)word|=u64(bit(as_u64(cur[pos+j]),level))<<j;\n\
    \                    packed[std::size_t(pos)/64]=word;pos+=len;\n            \
    \    }\n                bv[level].build_packed(packed,n,!quad);\n            \
    \    int z=n-bv[level].rank1(n);mid[level]=z;\n                if constexpr(HAS_CONSTANT){\n\
    \                    if(level==last_varying)continue;\n                }else if(level+1==LOG)break;\n\
    \                int p0=0,p1=z;\n                for(int i=0;i<n;++i) {\n    \
    \                int b=bit(as_u64(cur[i]),level);nxt[b?p1:p0]=cur[i];p1+=b;p0+=1-b;\n\
    \                }\n                cur.swap(nxt);\n            }\n          \
    \  quad_valid=bool(quad);return;\n        }\n#endif\n\n        std::vector<T>\
    \ cur=a,nxt(n);\n        std::vector<std::uint8_t> bits(n);\n\n        for(int\
    \ level=0;level<LOG;++level){\n            if constexpr(HAS_CONSTANT){\n     \
    \           build_quad_level(cur,level);\n                if(build_uniform(level))continue;\n\
    \            }else if(quad)quad->append(cur,level);\n            int z=0;\n  \
    \          for(int i=0;i<n;++i){\n                bool b=bit(as_u64(cur[i]),level);\n\
    \                bits[i]=(std::uint8_t)b;\n                z+=!b;\n          \
    \  }\n            mid[level]=z;\n            bv[level].build(bits,!quad);\n\n\
    \            if constexpr(HAS_CONSTANT){\n                if(level==last_varying)continue;\n\
    \            }else if(level+1==LOG)break;\n\n            int p0=0,p1=z;\n    \
    \        for(int i=0;i<n;++i){\n                int b=bits[i];nxt[b?p1:p0]=cur[i];p1+=b;p0+=1-b;\n\
    \            }\n            cur.swap(nxt);\n        }\n\n        quad_valid=bool(quad);\n\
    \    }\npublic:\n    void build(const std::vector<T>& a){\n        assert(a.size()<=std::size_t(INT_MAX));\n\
    \        invalidate_quad(); n=(int)a.size();\n        if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();\n\
    \        for([[maybe_unused]] T x:a)assert(valid_value(x));\n\n        // Saturating\
    \ OR: once all representable bits have varied, later\n        // samples cannot\
    \ change the result. Use a short first block for wide\n        // data, then fully\
    \ vectorizable chunks for narrow data.\n        constexpr int effective_bits=std::min(LOG,std::numeric_limits<T>::digits);\n\
    \        constexpr u64 full_mask=~u64(0)>>(64-effective_bits);\n        const\
    \ U first=a.empty()?U(0):U(a.front());\n        U changed=0;std::size_t i=0;\n\
    \        if(n>=1024){\n            for(;i<a.size()&&U(a[i])==first;++i){}\n  \
    \          if(i==a.size()){build_levels<true>(a,first,0);return;}\n          \
    \  const U second=U(a[i]);changed=first^second;\n            int second_count=0;\n\
    \            bool two_values=true;\n            for(;i<a.size();++i){\n      \
    \          const U x=U(a[i]);\n                if(x==second)++second_count;\n\
    \                else if(x!=first){changed|=first^x;++i;two_values=false;break;}\n\
    \            }\n            if(two_values){build_two_values(a,first,second,second_count);return;}\n\
    \        }\n        while(i<a.size()&&u64(changed)!=full_mask){\n            std::size_t\
    \ end=i+std::min<std::size_t>(1024,a.size()-i);\n            for(;i<end;++i)changed|=U(a[i])^first;\n\
    \        }\n        if constexpr(LOG==effective_bits){\n            if(u64(changed)==full_mask){build_levels<false>(a,first,changed);return;}\n\
    \        }\n        build_levels<true>(a,first,changed);\n    }\n\n    // Opt-in\
    \ for small sets of distinct wide values. The result is an\n    // ordinary fully\
    \ mutable matrix; a rejected input is built normally.\n    void build_small_alphabet(const\
    \ std::vector<T>& a){\n        if constexpr(LOG>=24&&std::numeric_limits<T>::digits>=24){\n\
    \            if(a.size()>=4096){\n                assert(a.size()<=std::size_t(INT_MAX));\n\
    \                invalidate_quad();n=int(a.size());\n                if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();\n\
    \                for([[maybe_unused]] T x:a)assert(valid_value(x));\n        \
    \        if(try_build_few_values(a))return;\n            }\n        }\n      \
    \  build(a);\n    }\n\n    // Construct [0,count) without materializing the values.\
    \ All subsequent\n    // operations and query preparation use the ordinary mutable\
    \ data structure.\n    void build_iota(int count){\n        using Plane=detail::WaveletIotaPlane;\n\
    \        assert(count>=0);\n        if(count){\n            assert(u64(count-1)<=u64(std::numeric_limits<T>::max()));\n\
    \            if constexpr(LOG<64)assert((u64(count-1)>>LOG)==0);\n        }\n\
    \        invalidate_quad();\n        n=count;\n        if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();\n\
    \        std::vector<u64> words((std::size_t(n)+63)/64),low;\n        u64 preceding=0;\n\
    \        for(int level=0;level<LOG;++level){\n            const int shift=LOG-level-1;\n\
    \            const auto order=Plane::make(n,shift,preceding);\n            const\
    \ int zero=mid[level]=Plane::zeros(n,shift);\n            // Only leading planes\
    \ can be all zero; words starts zeroed.\n            if(zero<n)order.emit(words,n,shift);\n\
    \            if(quad){\n                const bool single=(LOG&1)&&level==0;\n\
    \                if(single){\n                    if(zero==n)quad->append_uniform(n,level,0);\n\
    \                    else quad->template append_one_plane<false>(words,n,level,0);\n\
    \                }else if constexpr(LOG>1){\n                    if(((LOG-level)&1)==0){\n\
    \                        const int low_zero=Plane::zeros(n,shift-1);\n       \
    \                 if(low_zero==n)quad->append_uniform(n,level,0);\n          \
    \              else{\n                            if(low.empty())low.resize(words.size());\n\
    \                            // Both Quad planes are in the high bit's input order,\n\
    \                            // not the order after its binary stable partition.\n\
    \                            order.emit(low,n,shift-1);\n                    \
    \        if(zero==n)quad->template append_one_plane<false>(low,n,level,0);\n \
    \                           else quad->append_planes(words,low,n,level);\n   \
    \                     }\n                    }\n                }\n          \
    \  }\n            bv[level].build_packed(words,n,!quad);\n            // On appending\
    \ b to the truncated prefix, reversed order first\n            // separates parity.\
    \ The earlier same-parity count is preserved;\n            // when b=1, all p+1\
    \ smaller even prefixes come before it.\n            if(0<shift&&shift<31&&((u64(n)>>shift)&1))\n\
    \                preceding+=(u64(n)>>(shift+1))+1;\n        }\n        quad_valid=bool(quad);\n\
    \    }\n\n    T access(int k)const{\n        assert(0<=k&&k<n);\n        if(quad_valid)return\
    \ quad->access(k);\n        u64 x=0;\n        int p=k;\n        for(int level=0;level<LOG;++level){\n\
    \            auto [b,o]=bv[level].access_rank(p);\n            x=(x<<1)|u64(b);\n\
    \            p=b?mid[level]+o:p-o;\n        }\n        return (T)x;\n    }\n \
    \   T get(int k)const{return access(k);}\n    T operator[](int k)const{return\
    \ access(k);}\n    // Output must not overlap indices. Repeated and unsorted positions\
    \ are allowed.\n    void access_many(const int* indices,std::size_t count,T* output)const{\n\
    \        assert(count==0||(indices&&output));\n        if(quad_valid){quad->access_many(indices,count,output);return;}\n\
    \        std::size_t i=0;\n        for(;count-i>=8;i+=8){\n            int pos[8],ranks[8];bool\
    \ bits[8];u64 values[8]{};\n            for(int j=0;j<8;++j)pos[j]=indices[i+j];\n\
    \            for(int level=0;level<LOG;++level){\n                bv[level].template\
    \ access_rank_batch<8>(pos,bits,ranks);\n                for(int j=0;j<8;++j){\n\
    \                    values[j]=(values[j]<<1)|u64(bits[j]);\n                \
    \    pos[j]=bits[j]?mid[level]+ranks[j]:pos[j]-ranks[j];\n                }\n\
    \            }\n            for(int j=0;j<8;++j)output[i+j]=T(values[j]);\n  \
    \      }\n        for(;i<count;++i)output[i]=access(indices[i]);\n    }\n    std::vector<T>\
    \ access_many(const std::vector<int>& indices)const{\n        std::vector<T> result(indices.size());access_many(indices.data(),indices.size(),result.data());return\
    \ result;\n    }\n    // Return the current sequence in position order without\
    \ a rank tree\n    // traversal per element, leaving any prepared indexes available.\n\
    \    std::vector<T> to_vector()const{\n        if(!n)return {};\n        if(quad_valid)return\
    \ quad->to_vector();\n        detail::WaveletInverse<T> result(n);\n        for(int\
    \ level=LOG-1;level>=0;--level){\n            const int shift=LOG-1-level,zeros=mid[level];\n\
    \            if(zeros==0||zeros==n){result.fixed(unsigned(zeros==0),shift);continue;}\n\
    \            const auto packed=bv[level].packed_snapshot();\n            result.scatter(std::array<int,2>{0,zeros},shift,[&](const\
    \ auto& put){\n                for(int pos=0;pos<n;){\n                    u64\
    \ word=packed[pos>>6];const int width=std::min(64,n-pos);\n                  \
    \  for(int j=0;j<width;++j){put(unsigned(word&1));word>>=1;}\n               \
    \     pos+=width;\n                }\n            });\n        }\n        return\
    \ result.finish();\n    }\n\n    void insert(int k,T x){\n        invalidate_quad();\n\
    \        assert(0<=k&&k<=n);\n        assert(valid_value(x));\n        u64 v=as_u64(x);\n\
    \        int p=k;\n        for(int level=0;level<LOG;++level){\n            bool\
    \ b=bit(v,level);\n            int o=bv[level].insert_rank(p,b);\n           \
    \ int np=b?mid[level]+o:p-o;\n            if(!b)++mid[level];\n            p=np;\n\
    \        }\n        ++n;\n    }\n    void push_back(T x){insert(n,x);}\n\n   \
    \ T erase(int k){\n        invalidate_quad();\n        assert(0<=k&&k<n);\n  \
    \      u64 x=0;\n        int p=k;\n        for(int level=0;level<LOG;++level){\n\
    \            auto [b,o]=bv[level].erase_rank(p);\n            int np=b?mid[level]+o:p-o;\n\
    \            if(b)x|=u64(1)<<(LOG-1-level);\n\n            if(!b)--mid[level];\n\
    \            p=np;\n        }\n        --n;\n        return (T)x;\n    }\n   \
    \ T pop_back(){\n        assert(n);\n        return erase(n-1);\n    }\n    T\
    \ set(int k,T x){\n        assert(0<=k&&k<n);assert(valid_value(x));\n       \
    \ if(quad_valid&&quad->access(k)==x)return x;\n        invalidate_quad();\n  \
    \      int from=k,to=k;u64 old=0,v=as_u64(x);\n        for(int level=0;level<LOG;++level){\n\
    \            bool b=bit(v,level),ob;int old_rank,new_rank;\n            if(from==to){auto\
    \ q=bv[level].set_rank(from,b);ob=q.first;old_rank=new_rank=q.second;}\n     \
    \       else{\n                auto q=bv[level].move_rank(from,to,b);ob=q.previous;old_rank=q.old_rank;new_rank=q.new_rank;\n\
    \            }\n            old=(old<<1)|u64(ob);\n            int next_from=ob?mid[level]+old_rank:from-old_rank;\n\
    \            int after_erase=mid[level]-int(!ob);\n            int next_to=b?after_erase+new_rank:to-new_rank;\n\
    \            mid[level]=after_erase+int(!b);from=next_from;to=next_to;\n     \
    \   }\n        return T(old);\n    }\n\n    int rank(T x,int l,int r)const{\n\
    \        range_check(l,r);\n        if(!valid_value(x))return 0;\n        u64\
    \ v=as_u64(x);\n\n        if(quad_valid)return quad->equal(x,l,r);\n        for(int\
    \ level=0;level<LOG && l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            if(bit(v,level)){\n                l=mid[level]+ol;\n           \
    \     r=mid[level]+orr;\n            }else{\n                l-=ol;\n        \
    \        r-=orr;\n            }\n        }\n        return r-l;\n    }\n    int\
    \ rank(T x,int r)const{return rank(x,0,r);}\n\n    // Original position of the\
    \ zero-based kth occurrence of x in [l,r), or -1.\n    int range_select(int l,int\
    \ r,T x,int k)const{\n        range_check(l,r);\n        if(k<0||k>=r-l||!valid_value(x))return\
    \ -1;\n        if(r-l==1)return access(l)==x?l:-1;\n        // The prepared digit\
    \ layout differs from two binary levels;\n        // invert within that same prepared\
    \ layout without a second index.\n        if(quad_valid){\n            if(r-l<=16){\n\
    \                if(r-l>4&&quad->equal(x,l,r)<=k)return -1;\n                for(int\
    \ p=l;p<r;++p)if(quad->access(p)==x&&k--==0)return p;\n                return\
    \ -1;\n            }\n            if(n>=1024)return quad->select_value(x,l,r,k);\n\
    \            const int right=quad->equal(x,0,r);\n            if(right<=k)return\
    \ -1;\n            const int left=l?quad->equal(x,0,l):0, count=right-left;\n\
    \            if(k>=count)return -1;\n            if(count==r-l)return l+k;\n \
    \           const int goal=left+k;\n            for(--r;l<r;){\n             \
    \   const int m=l+(r-l)/2;\n                if(quad->equal(x,0,m+1)>goal)r=m;else\
    \ l=m+1;\n            }\n            return l;\n        }\n        const u64 v=as_u64(x);\n\
    \        int level=0;\n        for(;level<LOG&&r-l>1;++level){\n            const\
    \ auto [a,b]=bv[level].rank1_pair(l,r);\n            if(bit(v,level)){l=mid[level]+a;r=mid[level]+b;}\n\
    \            else{l-=a;r-=b;}\n            if(k>=r-l)return -1;\n        }\n \
    \       // A singleton needs only a suffix equality check; undoing its\n     \
    \   // remaining partitions would take us back to this same position.\n      \
    \  if(level<LOG){\n            int p=l;\n            for(int j=level;j<LOG;++j){\n\
    \                const auto [b,o]=bv[j].access_rank(p);\n                if(b!=bit(v,j))return\
    \ -1;\n                p=b?mid[j]+o:p-o;\n            }\n        }\n        //\
    \ Stable digit partitions preserve occurrence order within the value.\n      \
    \  int p=l+k;\n        while(level-->0)\n            p=bit(v,level)?bv[level].select1(p-mid[level]):bv[level].select0(p);\n\
    \        return p;\n    }\n    int select(T x,int k)const{return range_select(0,n,x,k);}\n\
    \    // Bit j denotes whether position l+j contains x. Padding bits are zero.\n\
    \    std::vector<std::uint64_t> equal_positions_packed(int l,int r,T x)const{\n\
    \        range_check(l,r);\n        const int len=r-l;\n        if(!len||!valid_value(x))return\
    \ std::vector<u64>((std::size_t(len)+63)/64);\n        if(len<=4){\n         \
    \   u64 word=0;\n            if(quad_valid){\n                std::array<int,4>\
    \ ids{};\n                std::array<T,4> values{};\n                for(int j=0;j<len;++j)ids[j]=l+j;\n\
    \                quad->access_many(ids.data(),std::size_t(len),values.data());\n\
    \                for(int j=0;j<len;++j)word|=u64(values[j]==x)<<j;\n         \
    \   }else for(int j=0;j<len;++j)word|=u64(access(l+j)==x)<<j;\n            return\
    \ {word};\n        }\n        const u64 value=as_u64(x);\n        if(quad_valid)return\
    \ quad->equal_positions_packed(l,r,value);\n        return detail::equal_mask_reverse<LOG>(l,r,\n\
    \            [&](int level,int a,int b){\n                const auto [u,v]=bv[level].rank1_pair(a,b);\n\
    \                if(bit(value,level))return std::pair<int,int>{mid[level]+u,mid[level]+v};\n\
    \                return std::pair<int,int>{a-u,b-v};\n            },\n       \
    \     [&](int level,int a,int b,const auto& emit){\n                const bool\
    \ want=bit(value,level);\n                bv[level].visit_packed_slice(a,b,[&](u64\
    \ bits,int width){emit(want?bits:~bits,width);});\n            },\n          \
    \  [&](int level,int,int,int p){\n                return bit(value,level)?bv[level].select1(p-mid[level]):bv[level].select0(p);\n\
    \            },[](u64 x){return DynamicBitVector::pc(x);});\n    }\n    std::vector<std::uint64_t>\
    \ equal_positions_packed(T x)const{return equal_positions_packed(0,n,x);}\n  \
    \  // Bit j denotes whether the value at l+j is strictly below bound.\n    //\
    \ No live slot or prepared index changes; high tail bits are zero.\n    std::vector<std::uint64_t>\
    \ less_positions_packed(int l,int r,T bound)const{\n        range_check(l,r);\n\
    \        const int len=r-l;\n        if(!len||bound<=T(0))return detail::constant_position_mask(len,false);\n\
    \        if(!valid_value(bound))return detail::constant_position_mask(len,true);\n\
    \        if(len<=4){\n            u64 word=0;\n            if(quad_valid){\n \
    \               std::array<int,4> ids{};\n                std::array<T,4> values{};\n\
    \                for(int j=0;j<len;++j)ids[j]=l+j;\n                quad->access_many(ids.data(),std::size_t(len),values.data());\n\
    \                for(int j=0;j<len;++j)word|=u64(values[j]<bound)<<j;\n      \
    \      }else for(int j=0;j<len;++j)word|=u64(access(l+j)<bound)<<j;\n        \
    \    return {word};\n        }\n        const u64 value=as_u64(bound);\n     \
    \   if(quad_valid)return quad->less_positions_packed(l,r,value);\n        return\
    \ detail::less_mask_reverse<LOG>(l,r,\n            [&](int level,int a,int b){\n\
    \                const auto [u,v]=bv[level].rank1_pair(a,b);\n               \
    \ if(bit(value,level))return detail::PackedThresholdStep{mid[level]+u,mid[level]+v,(b-v)-(a-u)};\n\
    \                return detail::PackedThresholdStep{a-u,b-v,0};\n            },\n\
    \            [&](int level,int a,int b,const auto& emit){\n                const\
    \ bool one=bit(value,level);\n                bv[level].visit_packed_slice(a,b,[&](u64\
    \ x,int width){emit(one?x:~x,one?~x:0,width);});\n            },[](u64 x){return\
    \ DynamicBitVector::pc(x);});\n    }\n    std::vector<std::uint64_t> less_positions_packed(T\
    \ bound)const{return less_positions_packed(0,n,bound);}\n    int count(int l,int\
    \ r,T x)const{return rank(x,l,r);}\n\n    Quantile kth_smallest_with_count(int\
    \ l,int r,int k)const{\n        range_check(l,r);\n        assert(0<=k&&k<r-l);\n\
    \n        if(quad_valid){auto q=quad->kth(l,r,k);return {q.value,q.less,q.equal};}\n\
    \        u64 x=0;int original_k=k;\n        for(int level=0;level<LOG && l<r;++level){\n\
    \            auto [ol,orr]=bv[level].rank1_pair(l,r);\n            int zl=l-ol,zr=r-orr;\n\
    \            int z=zr-zl;\n\n            if(k<z){\n                l=zl;\n   \
    \             r=zr;\n            }else{\n                x|=u64(1)<<(LOG-1-level);\n\
    \                k-=z;\n                l=mid[level]+ol;\n                r=mid[level]+orr;\n\
    \            }\n        }\n        return {T(x),original_k-k,r-l};\n    }\n  \
    \  T kth_smallest(int l,int r,int k)const{return kth_smallest_with_count(l,r,k).value;}\n\
    \    T kth_largest(int l,int r,int k)const{\n        range_check(l,r);\n     \
    \   assert(0<=k&&k<r-l);\n        return kth_smallest(l,r,r-l-1-k);\n    }\n\n\
    \    int range_freq(int l,int r,T upper)const{\n        range_check(l,r);\n  \
    \      if(negative(upper))return 0;\n\n        u64 v=as_u64(upper);\n        if\
    \ constexpr(LOG<64){\n            if(v>=(u64(1)<<LOG))return r-l;\n        }\n\
    \n        if(quad_valid)return quad->less(upper,l,r);\n        int ans=0;\n  \
    \      for(int level=0;level<LOG && l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            int zl=l-ol,zr=r-orr;\n\n            if(bit(v,level)){\n        \
    \        ans+=zr-zl;\n                l=mid[level]+ol;\n                r=mid[level]+orr;\n\
    \            }else{\n                l=zl;\n                r=zr;\n          \
    \  }\n        }\n        return ans;\n    }\n    int range_freq(int l,int r,T\
    \ lower,T upper)const{\n        range_check(l,r);\n        if(!(lower<upper))return\
    \ 0;\n        if constexpr(LOG>4){\n            // Keep the ordinary pair counters\
    \ for widely separated bounds.\n            if(quad_valid&&((as_u64(lower)^as_u64(upper))>>(LOG-4))==0\n\
    \               &&valid_value(lower)&&valid_value(upper))\n                return\
    \ quad->between(lower,upper,l,r);\n        }\n        auto result=count_less_pair(l,r,lower,upper);return\
    \ result.second-result.first;\n    }\n\n    Counts rank_all(int l,int r,T x)const{\n\
    \        range_check(l,r);int total=r-l;\n        if(negative(x))return {0,0,total};\n\
    \        if(!valid_value(x))return {total,0,0};\n        if(quad_valid){auto q=quad->less_equal(x,l,r);return\
    \ {q.first,q.second,total-q.first-q.second};}\n        int less=0;u64 v=as_u64(x);\n\
    \        for(int level=0;level<LOG&&l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            if(bit(v,level)){less+=(r-l)-(orr-ol);l=mid[level]+ol;r=mid[level]+orr;}\n\
    \            else{l-=ol;r-=orr;}\n        }\n        return {less,r-l,total-less-(r-l)};\n\
    \    }\n    // Counts values <lower and <upper, sharing their common bit prefix.\n\
    \    std::pair<int,int> count_less_pair(int l,int r,T lower,T upper)const{\n \
    \       range_check(l,r);assert(lower<=upper);\n        if(lower==upper){int c=range_freq(l,r,lower);return\
    \ {c,c};}\n        if(!valid_value(lower)||!valid_value(upper))return {range_freq(l,r,lower),range_freq(l,r,upper)};\n\
    \        if(quad_valid)return quad->less_pair(lower,upper,l,r);\n        u64 lo=as_u64(lower),hi=as_u64(upper);int\
    \ ans=0;\n        for(int level=0;level<LOG&&l<r;++level){\n            auto [ol,orr]=bv[level].rank1_pair(l,r);\n\
    \            int zl=l-ol,zr=r-orr;bool a=bit(lo,level),b=bit(hi,level);\n    \
    \        if(a!=b)return {less_suffix(level+1,zl,zr,lo,ans),less_suffix(level+1,mid[level]+ol,mid[level]+orr,hi,ans+(zr-zl))};\n\
    \            if(a){ans+=zr-zl;l=mid[level]+ol;r=mid[level]+orr;}else{l=zl;r=zr;}\n\
    \        }\n        return {ans,ans};\n    }\n    Neighbors neighbors(int l,int\
    \ r,T x)const{return neighbors_impl<true,true>(l,r,x);}\n\n    std::optional<T>\
    \ prev_value(int l,int r,T upper)const{\n        return neighbors_impl<true,false>(l,r,upper).previous;\n\
    \    }\n    std::optional<T> next_value(int l,int r,T lower)const{\n        return\
    \ neighbors_impl<false,true>(l,r,lower).next;\n    }\n};\n\n}\n\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/DynamicWaveletMatrix.hpp
  requiredBy:
  - tests/fast_dynamic_wavelet_matrix.cpp
  - tests/fast_dynamic_wavelet_equal_positions.cpp
  - tests/fast_dynamic_wavelet_iota.cpp
  - tests/fast_dynamic_wavelet_export.cpp
  - tests/experimental_hot_pivot_wavelet_matrix.cpp
  - tests/fast_dynamic_wavelet_less_positions.cpp
  - tests/fast_dynamic_wavelet_select.cpp
  - data-structure/DynamicWaveletMatrix.hpp
  - benchmarks/dynamic_wavelet_equal_positions.cpp
  - benchmarks/dynamic_wavelet_small_alphabet.cpp
  - benchmarks/dynamic_wavelet_export.cpp
  - benchmarks/dynamic_wavelet_range_freq.cpp
  - benchmarks/experimental_hot_pivot_retune.cpp
  - benchmarks/dynamic_wavelet_select.cpp
  - benchmarks/dynamic_wavelet_less_positions.cpp
  - benchmarks/dynamic_wavelet_matrix.cpp
  - benchmarks/dynamic_wavelet_iota.cpp
  - benchmarks/dynamic_wavelet_select_prepared.cpp
  - benchmarks/experimental_hot_pivot_wavelet_matrix.cpp
  - fast/data-structure/HotPivotWaveletMatrix.hpp
  timestamp: '2026-12-22 22:48:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/DynamicWaveletMatrix.hpp
layout: document
title: "\u52D5\u7684 Wavelet Matrix\uFF08\u633F\u5165\u30FB\u524A\u9664\u30FB\u533A\
  \u9593\u9806\u4F4D\u30FB\u5024\u57DF\u983B\u5EA6\uFF09"
---

<!-- eez:problem-statement -->

## 問題

非負整数列に対し、位置を指定した挿入・削除・上書きを処理する。
各照会で、区間 $[l,r)$ の $k$ 番目に小さい値、値が $[a,b)$ に入る要素数、
値 $x$ が $k$ 番目に現れる添字、または $x$ に等しい・$b$ 未満の位置のビット列を求める。

## 制約（適用条件）

- `T` は `bool` 以外の整数型、`LOG` は 1〜64。
- 格納する値 $x$ は `T` で表せる非負整数で、$x < 2^{\mathrm{LOG}}$。
- 列の長さは `int` に収まる。位置・順位は 0 始まり、区間は半開区間。

負の値を要素として格納するときは、取り得る値を順序を保って座標圧縮する。

## API

名前空間は `eez`。型は `DynamicWaveletMatrix<T, LOG>`。

- `build_small_alphabet(a)`：値の種類が少ないと分かっている幅広い整数列を構築する。条件から外れる入力は通常どおり構築する。

- `build_iota(n)`：列を $0,1,\dots,n-1$ で置き換える。$n=0$ なら空列。
  $n>0$ なら $n-1$ が型とビット幅の両方に収まること。構築後は任意の格納可能な値を挿入・上書きできる。
- `insert(i,x)`、`erase(i)`、`set(i,x)`：位置 $i$ に挿入、削除、上書きする。`erase` と `set` は変更前の値を返す。
- `kth_smallest(l,r,k)`：区間の $k$ 番目に小さい値。`kth_smallest_with_count` は、その値より小さい要素数と等しい要素数も返す。
- `range_freq(l,r,a,b)`：$a\le x<b$ となる要素数。`range_freq(l,r,b)` は $x<b$ となる要素数。
- `count_less_pair(l,r,a,b)`：$a\le b$ を指定し、$x<a$ と $x<b$ の個数を同時に返す。
- `rank_all(l,r,x)`：$x$ より小さい、等しい、大きい要素数。
- `select(x,k)`、`range_select(l,r,x,k)`：値 $x$ が全体、または $[l,r)$ に
  $k$ 番目に現れる添字。$k$ は 0 始まりで、添字は元の列での位置を返す。
  $k<0$、$k$ 番目の出現がない、または $x$ が格納可能範囲外なら `-1`。
- `equal_positions_packed(l,r,x)`：値 $x$ に等しい位置を、区間の先頭を基準にした
  `std::vector<std::uint64_t>` で返す。$a_{l+j}=x$ のとき、ワード $\lfloor j/64\rfloor$ の下から
  $j\bmod 64$ ビット目が 1。区間が空なら空配列、受け取った値が格納可能範囲外なら全ビットが 0。
  最後のワードの余りは 0。`equal_positions_packed(x)` は全体を対象にする。
- `less_positions_packed(l,r,b)`：値が $b$ 未満の位置を、上と同じ区間相対の形式で返す。
  `less_positions_packed(b)` は全体を対象にする。$b\le 0$ なら全ビットが 0。
  受け取った境界が格納可能な最大値を超えるなら、区間内のビットはすべて 1。
  境界に等しい要素は含めず、最後のワードの余りは 0。
- `neighbors(l,r,x)`：$x$ 未満の最大値と $x$ 以上の最小値。存在しなければ `std::nullopt`。
- `access(i)`、`access_many(indices)`：指定位置の値。後者は元の問い合わせ順に返す。
- `to_vector()`：現在の列を元の順序で `std::vector<T>` に戻す。照会用の索引は変更しない。

### 更新後に照会が続く場合

既定の設定では、構築時に読み取り用の索引も作る。
更新後も準備なしですべての照会を使える。まとまった更新の後に照会が続く場合は、
`prepare_queries()` で二進の rank 索引を、または `prepare_quad_queries()` で
2 ビットずつたどる照会用の索引を作れる。値や列長が変わる更新では索引が無効になる。

## 計算量

長さを $N$、ビット幅を $W$ として、構築 $O(NW)$、更新・照会 $O(W\log(N+1))$。
照会用の索引が使える間、1 点の参照や区間の順位・個数の照会は $O(W)$。

2 ビットずつたどる照会用の索引がない場合、出現位置は各段のビット列で逆にたどる。
根から葉までの節点数の最大を $H$ として、照会は $O(WH)$ 時間で、追加索引は不要。
安定分割なので、同じ値の出現順序は変わらない。ある接頭辞で候補が 1 個になれば、
残りは候補の値を確認するだけで、その先の段を逆にたどる必要はない。

2 ビットの索引が有効な場合も同じ安定分割を逆にたどれる。各段で候補を含む
64 ビットブロックだけを二分探索し、同じ桁が続く区間では添字をずらすだけでよい。
最悪 $O(W\log(N+1))$ 時間、照会中の作業領域は $O(W)$、追加索引は不要。
短い区間は直接調べ、それ以外でも要素数 1,024 未満の列では接頭辞の個数による二分探索を使う。

ビット列だけを使う場合は、同じヘッダの `eez::DynamicBitVector::select0(k)` と
`select1(k)` で、0 または 1 の $k$ 番目の添字を求められる。ここでも $k$ は 0 始まりで、
見つからなければ `-1`。別の索引は不要で、ビット列の木の根から葉までの節点数に比例する。

全要素を取り出すときは、`to_vector()` が各段の安定分割を後ろから逆にたどる。
各桁について、次の段で連続して並ぶ値を先頭から戻す。全要素で同じ桁の段では並べ替えない。
時間は照会用の索引があれば $O(NW)$、なければ $O(NW+V)$。
$V$ は読み出したビット列の木で訪問した節点の総数（削除後に残っている内部節点も含む）。
返す配列のほかに $O(N)$ の作業領域を使う。木を直接読むときは、その高さ分の呼び出しスタックも使う。
一部の位置だけ必要なら `access_many` を使う。

### 一致する位置をまとめて取り出す

値が $x$ の候補だけを各段へ送り、安定分割でできた区間を記録する。最後の段で残る位置を 1 とし、
各段の元の区間へ順に戻す。同じ桁の候補がすべて残った段は、順序が変わらないので読み直さない。
長い区間で一致位置が数個しかない場合は、記録した区間を使って位置を一つずつ逆にたどる。
短い区間は直接参照する。どの経路も列や準備済みの索引を変更しない。

区間長を $M$、出力のワード数を $B=\lceil M/64\rceil$ とする。
二進の木を使う場合は $O(W(H+B)+V)$ 時間。$H$ は木の高さ、$V$ は区間内のビット列を
木から読み出す際に訪問した節点の総数。2 ビットの索引がある場合、ビット列としてまとめて
戻す経路は $O(WB)$ 時間（空区間は定数時間）で、少数の位置を個別に戻す経路も含めると
最悪 $O(W(\log(N+1)+B))$ 時間。返り値とは別に $O(B+W)$ の作業領域を使い、
木から読む場合は高さ分のスタックも使う。1 件の出現位置だけが必要なら
`range_select` を使うほうが、ビット列を確保せずに済む。

### 境界未満の位置をまとめて取り出す

ある段で境界より小さい桁は、その時点で答えに入る。境界と同じ桁だけを次の段へ送る。
最後から安定分割を逆にたどり、次の段で得たビット列を同じ桁の位置に戻し、小さい桁の位置を加える。
途中で次の段の候補がなくなっても、それまでに見つけた小さい桁は戻す。照会で列や索引は変わらない。
同じ位置区間で得た「$b$ 未満」のワードと「$a$ 未満」のワードを `hi & ~lo` で組み合わせると、
$a\le b$ のとき値が $[a,b)$ に入る位置を取り出せる。末尾の余りは 0 のまま。

時間は二進の木を使う場合 $O(W(H+B)+V)$、2 ビットの索引がある場合 $O(WB)$。
$H,B,V$ の意味は上と同じ。空区間は定数時間。追加領域は $O(B+W)$ で、木を読むスタックは別。

## 高速化が効く入力

- 全要素で同じビットでは、安定分割を省く。値が 2 種類だけなら、最初に分かれてできた 2 つの並びを使い回す。
- AVX2・BMI2 の両方が使える x86-64 では、構築時に隣り合う 2 ビットをまとめて処理する。
  これらを使わないビルドも、同じ API で動く。
- 2 つの値を境界とする照会では、同じ先頭桁を持つ間、読み取り用の索引を一度だけたどる。
  準備済みの索引で 2 つの境界の上位 4 ビットが一致するときは、差で消える共通桁の個数を数えず次の区間だけを求める。
  境界が早く分かれる場合や更新が多い場合は、この効果は小さい。

GCC 14 `-O3`、Xeon Platinum 8573C の同一コア。旧版 `e5bd49e4` と同じ入力・操作を
交互に 7 回実行したスレッド CPU 時間の中央値。構築と照会は別計測。

| 条件 | 計測対象 | 旧版 | 高速化後 |
| --- | --- | ---: | ---: |
| AVX2・BMI2、28 万要素、31 ビット一様 | 構築 | 102 ms | 21.9 ms |
| AVX2・BMI2、20 万要素、64 ビット一様 | 構築 | 229 ms | 38.8 ms |
| AVX2・POPCNT なし、28 万要素、5 ビットに収まる値 | 構築 | 89.3 ms | 16.7 ms |
| AVX2・BMI2、14 万要素、共通の上位ビットを持つ境界 | 両側の頻度照会 12 万件 | 95.1 ms | 62.8 ms |
| AVX2・POPCNT なし、14 万要素、更新後に索引を作り直さない | 混合照会 10 万件 | 479 ms | 353 ms |
| AVX2・BMI2、96 要素から始まる細い区間の混合操作 | 6 万操作（構築込み） | 134 ms | 142 ms |

小さな列で更新を繰り返すと同等か遅くなる場合もある。
幅の広い値での更新と照会の混合や、境界同士が離れた照会では差が小さい場合もある。
比較コードは `benchmarks/dynamic_wavelet_matrix.cpp`。たとえば共通の上位ビットを持つ境界は
`rf_common 140000 120000 31 0 7` で再現できる。

### 上位桁が共通する値範囲の個数

実際に区間に含まれる要素を基準に上位ビットが共通する境界を作り、
GCC 14.2・同じコアで照会部分を 9 回ずつ交互に測った。
各回のスレッド CPU 時間から旧方式に対する倍率を求め、その中央値を示す。
比較元のヘッダは blob `1e8355a5`。

| 条件 | AVX・BMI2・POPCNT なし | AVX2・BMI2・POPCNT |
| --- | ---: | ---: |
| 31 ビット、13.1 万要素、共通の上位ビットがある 8.4 万照会 | 1.11 倍 | 1.23 倍 |
| 64 ビット、8.2 万要素、共通の上位ビットがある 6.8 万照会 | 1.17 倍 | 1.23 倍 |
| 31 ビット、同じ規模で離れた境界 | 1.11 倍 | 0.97 倍 |

幅広い境界やほかの API と混ぜた照会では同程度か、測定によっては数％遅い場合もあった。
比較コードは `benchmarks/dynamic_wavelet_range_freq.cpp`。

### 出現位置の計測（API 追加時）

GCC 14.2・Xeon Platinum 8573C の同一コアで、従来の `rank` を使った位置の二分探索と
同じ入力で交互に 5 回実行した。二分探索は、出現なし・区間のすべてが一致の場合に早期終了する。
表は構築と索引の準備を除いたスレッド CPU 時間の中央値（ミリ秒）。
比較実装のヘッダは blob `a6cdd326`、再現コードは
`benchmarks/dynamic_wavelet_select.cpp`。すべての照会結果と更新前の値が一致した。

| 条件 | 操作数 | AVX・POPCNT なし：二分探索 → この API | AVX2・BMI2・POPCNT：二分探索 → この API |
| --- | ---: | ---: | ---: |
| 索引なし・8 万要素・値 32 種類 | 12,600 | 61.71 → 14.70 | 60.98 → 12.69 |
| 索引なし・8 万要素・64 ビット一様 | 9,000 | 222.03 → 43.98 | 185.15 → 41.48 |
| 6.8 万要素・上書きと照会の混合 | 10,000 | 90.80 → 28.06 | 71.21 → 25.30 |
| 二進索引あり・8 万要素・値 32 種類 | 12,600 | 23.50 → 10.57 | 15.35 → 8.46 |
| 2 ビットの索引あり・8 万要素・64 ビット一様 | 9,000 | 36.00 → 37.87 | 30.88 → 23.38 |
| 索引なし・8 万要素・すべて該当なし | 16,000 | 0.55 → 0.82 | 0.70 → 0.96 |

特に更新後の広い区間で効果が大きい。2 ビットの索引が使える列では差が小さい場合もある。
短い区間を直接参照するだけのコードがさらに速い条件や、該当なしだけの照会で二分探索が速い条件もあった。

ビット列単体でも、0 と 1 をそれぞれ等確率で選んだ 19 万ビットに対する位置照会 6 万件を比較した。
従来の `rank` による二分探索、daily 版の木での `select`、fast 版の `select0/1` は、
AVX・POPCNT なしでは順に 40.38、35.07、8.33 ms。AVX2・BMI2・POPCNT ありでは
34.02、35.69、6.25 ms だった。ここでも構築時間は含まない。

### 2 ビットの索引での出現位置

従来の 2 ビット索引での位置二分探索（列抽出と共通接頭辞の値域照会を含む版、
ヘッダ blob `845b8d1`）と、同じ GCC 14.2・CPU で交互に 7 回計測した。
スレッド CPU 時間の中央値（ミリ秒）で、初回の構築・準備は含まない。
混合の条件には操作途中の再準備を含む。比較コードは
`benchmarks/dynamic_wavelet_select_prepared.cpp`。参照ヘッダを
`EEZ_WM_SELECT_REFERENCE` に指定すると、`m0` が従来版、`m1` が現行版になる。

| 入力 | 操作数 | AVX・BMI2・POPCNT なし：従来 → 現行 | AVX2・BMI2・POPCNT：従来 → 現行 |
| --- | ---: | ---: | ---: |
| 8 万要素、値 32 種類 | 12,600 | 24.65 → 7.72 | 15.16 → 3.98 |
| 8 万要素、64 ビット一様 | 9,000 | 59.80 → 18.93 | 37.94 → 11.13 |
| 8 万要素、約 94% が同じ値 | 9,000 | 135.10 → 17.12 | 108.36 → 10.58 |
| 2.7 万要素、保存した状態への照会・更新・再準備の混合 | 7,500 | 23.57 → 13.31 | 14.93 → 7.50 |

位置と更新前の値はすべて一致。小さな列や短い区間は別の経路を使うため、同じようには
速くならない。AVX・BMI2・POPCNT なしの上書き混合では 34.03 → 35.87 ms、
短い区間で該当なしの 1.6 万照会では 0.79 → 1.38 ms だった。AVX2・BMI2・POPCNT ありで
索引なしの該当なし 1.6 万照会は 0.78 → 0.95 ms と、遅くなる条件もあった。

### 少数の値が現れる幅広い列の構築

`build_small_alphabet(a)` は、実際に現れる値が 3〜8 種類で、上位ビットで早めに区別できる列向け。
長さが 4,096 未満の列やビット幅が 24 未満の場合など、条件に合わなければ通常版に戻る。
種類数は実際に列全体を確認する。通常のコンストラクターと `build(a)` は変更していない。

値を区別できる深さまでは安定分割する。その後は、各値の位置が連続するので、
値ごとの並び順と長さから残りのビット列をまとめて書く。
種類数を $D$、値を区別するまでの深さを $p$ とすると、条件を満たす場合は
$O(Np + (W-p)(D+\lceil N/64\rceil))$ のワード操作と $O(N)$ の作業領域で構築する。
座標圧縮で値を保存するわけではなく、あとから初期列になかった値も通常どおり挿入できる。

GCC 14.2・同じコアで、通常の構築と同じ入力を交互に 7 回処理した。
構築にかかったスレッド CPU 時間の中央値（ミリ秒）。比較元は blob `845b8d1d`、
比較コードは `benchmarks/dynamic_wavelet_small_alphabet.cpp`。

| 条件 | AVX・BMI2・POPCNT なし：通常 → 専用 | AVX2・BMI2・POPCNT：通常 → 専用 |
| --- | ---: | ---: |
| 18 万要素、64 ビットの値が 3 種類 | 31.55 → 7.16 | 22.91 → 5.96 |
| 18 万要素、64 ビットの値が 8 種類 | 33.02 → 11.35 | 23.53 → 11.28 |
| 22 万要素、31 ビットの値が 6 種類 | 20.20 → 10.05 | 12.43 → 8.68 |
| 18 万要素、標本にない 9 種類目が末尾付近にある | 68.96 → 69.64 | 27.34 → 27.60 |

種類が多い場合、値が 1〜2 種類だけの場合や、上位ビットで種類を区別できない場合は
専用経路の試行で遅くなることがある。こうした入力では通常の構築を選ぶ。

### 一致する位置のビット列を求める計測例

64 ビット値を含む 18 万要素の列で、同じビット列を返す各方式を同じ入力で交互に 5 回計測した。
GCC 14.2・Xeon Platinum 8573C の同一コア。通常の照会は `f45d338d` 相当。
構築と索引の準備を除いたスレッド CPU 時間の中央値（ミリ秒）を示す。

| 条件 | 比較方式 | AVX・BMI2・POPCNT なし | AVX2・BMI2・POPCNT |
| --- | --- | ---: | ---: |
| 更新後、全体の 95% が一致 | 全列を取り出して変換 | 41.11 → 0.527 | 46.91 → 0.455 |
| 二進の索引あり、全体の 15% が一致 | 全列を取り出して変換 | 27.89 → 0.235 | 26.93 → 0.202 |
| 2 ビットの索引あり、幅 127,014 の部分区間に 27,000 個 | 全列を取り出して変換 | 11.61 → 0.105 | 10.84 → 0.0542 |
| 2 ビットの索引あり、全体に 256 個 | 出現位置を列挙して変換 | 0.226 → 0.0545 | 0.143 → 0.0342 |
| 2 ビットの索引あり、全体に 16 個 | 出現位置を列挙して変換 | 0.0228 → 0.0123 | 0.0183 → 0.0138 |
| 2 ビットの索引あり、全体に 32 個 | 出現位置を列挙して変換 | 0.0373 → 0.0392 | 0.0285 → 0.0285 |

部分区間の `access_many` からも同じマスクを作って比較した。幅 4 の照会では 2 ビットの索引が
あれば一括取得とほぼ同じ。更新後に準備していない幅 4 では、条件によって既存の照会の組み合わせが
速かった（AVX2・BMI2・POPCNT ありの例は 10.4 → 12.7 マイクロ秒）。
元の配列を呼び出し側が保持しているなら、配列から直接作るほうが速い場合もある。その保持費用は別。
再現コードは `benchmarks/dynamic_wavelet_equal_positions.cpp`。各方式ですべてのビット列が一致した。

### 連番で初期化する場合

初期列が $0,1,\dots,N-1$ なら `build_iota(N)` を使う。たとえば、頂点番号を昇順に並べた列を
後から挿入・削除しながら区間の順位を求める場合に使える。値の配列を作る必要はない。
各段では、接頭辞のグループがビット反転順に並ぶ（Fischer・Kurpicz・Löbel,
[ALENEX 2018 §5.1](https://doi.org/10.1137/1.9781611975055.2)）。
連番の場合、各グループに同じビットの周期が現れ、最後まで埋まらないグループは高々一つ。
その場所だけ周期の位相をずらし、64 ビットずつ直接作る。2 ビットの索引も通常どおり構築する。

$N>0$ のとき、$W$ 段の構築に $O(W\lceil N/64\rceil)$ ワード操作を使う。
データ構造自身を除く作業領域は $O(\lceil N/64\rceil)$ ワード。空列の初期化は $O(W)$ 時間。

GCC 14.2 `-O3`、Xeon Platinum 8573C の同一コアで、同じ初期列を作る方式を交互に 7 回計測した。
左辺は連番の配列を作って通常構築、右辺は `build_iota`。スレッド CPU 時間の中央値（ミリ秒）。
SIMD を使わない計測では `-DEEZ_NO_SIMD` も指定した。
列の破棄と照会は計測に含めない。通常構築の比較元はヘッダ blob `db94c505`。

| 条件 | AVX・BMI2・POPCNT なし | AVX2・BMI2・POPCNT |
| --- | ---: | ---: |
| 31 ビット、180,013 要素 | 12.96 → 0.98 | 5.29 → 0.83 |
| 31 ビット、262,145 要素 | 18.83 → 1.57 | 8.71 → 0.87 |
| 64 ビット、1,000,003 要素 | 91.19 → 11.77 | 49.21 → 9.62 |
| 31 ビット、63 要素 | 0.0576 → 0.0598 | 0.0481 → 0.0518 |

64 ビットの 1,000,003 要素では、配列をすでに持つ場合の通常構築も 89.80 / 46.30 ミリ秒だった。
小さな列では差が小さく、通常構築が速い場合もある。実測は 1,000,003 要素までで、
長さの上限まで構築できるかはメモリ容量による。再現コードは `benchmarks/dynamic_wavelet_iota.cpp`。

### 境界未満の位置の計測例

GCC 14.2・Xeon Platinum 8573C の同一コアで、64 ビット値の 16 万要素に対して
同じマスクを作る方式を交互に 5 回計測した。通常の照会はヘッダ blob `1682aeae` 相当。
スレッド CPU 時間の中央値（ミリ秒）で、Wavelet Matrix の構築と索引の準備を除く。
複数の境界を使う比較では、元の列を取り出すのは最初の一回だけ。

| 条件 | 比較方式 | AVX・BMI2・POPCNT なし | AVX2・BMI2・POPCNT |
| --- | --- | ---: | ---: |
| 更新後、幅 72,330 の部分区間 | 全列を取り出して変換 | 22.25 → 0.0553 | 20.72 → 0.0331 |
| 2 ビットの索引あり、幅 129,675 の部分区間 | 全列を取り出して変換 | 13.02 → 0.0644 | 11.68 → 0.0364 |
| 2 ビットの索引あり、全体に異なる 64 境界 | 一度だけ列を取り出して使い回す | 22.14 → 4.73 | 19.54 → 2.19 |
| 2 ビットの索引あり、全体に 9 個だけ該当 | 順位照会と出現位置の列挙 | 0.0148 → 0.0173 | 0.0123 → 0.00996 |
| 2 ビットの索引あり、幅 17 の部分区間 | 一括取得して変換 | 0.00457 → 0.000192 | 0.00415 → 0.000122 |

幅 4 の部分区間では一括取得と同程度か少し遅く、全要素が同じ場合は個数照会から
マスクを埋めても速い。昇順と分かっている列も、個数を数えて先頭だけを 1 にできる。
元配列を持っていれば直接の比較が速い条件もある。元配列を保持する費用は含めていない。
再現コードは `benchmarks/dynamic_wavelet_less_positions.cpp`。全方式でマスクが一致した。

## 使用例

~~~cpp
#include "fast/data-structure/DynamicWaveletMatrix.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    eez::DynamicWaveletMatrix<int,8> w(std::vector<int>{5,2,2,9});
    assert(w.kth_smallest(0,4,1)==2);
    assert(w.select(2,1)==2);
    assert(w.range_select(2,4,2,0)==2);
    assert(w.range_select(2,4,2,1)==-1);
    assert(w.set(1,7)==2);
    w.prepare_quad_queries();
    assert(w.range_freq(0,4,5,9)==2);
    auto count=w.count_less_pair(0,4,5,9);
    assert(count.first==1 && count.second==3);
    assert(w.to_vector()==std::vector<int>({5,7,2,9}));
    const auto matches=w.equal_positions_packed(1,4,2);  // [7, 2, 9]
    assert(matches.size()==1 && matches[0]==0b010);
    assert(w.less_positions_packed(1,4,7)[0]==0b010);  // 7 は含めない
    assert(w.less_positions_packed(8)[0]==0b0111);

    eez::DynamicWaveletMatrix<int,8> order;
    order.build_iota(5);  // [0, 1, 2, 3, 4]
    assert(order.erase(2)==2);
    order.insert(1,7);
    assert(order.range_select(0,5,7,0)==1);

    const std::uint64_t labels[] = {
        0x8415668882006551ULL, 0x2bad4f0fffed7d17ULL, 0xe21f43411a736020ULL
    };
    std::vector<std::uint64_t> a(4096);
    for (std::size_t i=0; i<a.size(); ++i) a[i]=labels[i%3];
    eez::DynamicWaveletMatrix<std::uint64_t,64> wide;
    wide.build_small_alphabet(a);
    wide.insert(3,1);
    assert(wide[3]==1);
}
~~~
