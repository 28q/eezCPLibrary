#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/DynamicWaveletMatrix.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/DynamicWaveletMatrix.hpp.html
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstdint>
#include <cstring>
#include <new>
#include <limits>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>
#if (defined(__AVX2__) || defined(__BMI2__) || defined(__SSE2__)) && !defined(EEZ_NO_SIMD)
#include <immintrin.h>
#endif

#ifndef EEZ_WM_QUAD_INDEX
#define EEZ_WM_QUAD_INDEX 1
#endif
#ifndef EEZ_BV_RANGE_UPDATE
#define EEZ_BV_RANGE_UPDATE 0
#endif
#ifndef EEZ_BV_MOVE_PAIR
#define EEZ_BV_MOVE_PAIR 0
#endif
#ifndef EEZ_BV_LEAF_SIMD
#define EEZ_BV_LEAF_SIMD 0
#endif
#ifndef EEZ_QUAD_RETAIN
#define EEZ_QUAD_RETAIN 1
#endif
namespace eez {

#ifndef EEZ_BV_WORDS
#define EEZ_BV_WORDS 64
#endif
#ifndef EEZ_BV_FANOUT
#define EEZ_BV_FANOUT 16
#endif
#ifndef EEZ_BV_GROUP
#define EEZ_BV_GROUP 4
#endif
#ifndef EEZ_BV_SIMD_SHIFT
#define EEZ_BV_SIMD_SHIFT 1
#endif
#ifndef EEZ_BV_PREFETCH
#define EEZ_BV_PREFETCH 0
#endif
#ifndef EEZ_BV_SEARCH
#define EEZ_BV_SEARCH 0
#endif
#ifndef EEZ_BV_STATIC_INDEX
#define EEZ_BV_STATIC_INDEX 1
#endif
#ifndef EEZ_BV_BUFFER
#define EEZ_BV_BUFFER 0
#endif
#ifndef EEZ_BV_FILL
#define EEZ_BV_FILL 80
#endif
namespace detail {
// A contiguous arena for trivial nodes. Unused capacity is never zero-filled.
// Allocation creates all object lifetimes with new T[], retaining C++17 support.
template<class T> class NodeArena {
    static_assert(std::is_trivial_v<T> && std::is_trivially_copyable_v<T>);
    std::unique_ptr<T[]> data_;
    std::uint32_t used_ = 0, capacity_ = 0;
public:
    NodeArena() = default;
    NodeArena(const NodeArena& other) {
        reserve(other.used_); used_ = other.used_;
        if (used_) std::memcpy(data_.get(),other.data_.get(),std::size_t(used_)*sizeof(T));
    }
    NodeArena& operator=(const NodeArena& other) { if (this != &other) { NodeArena tmp(other); swap(tmp); } return *this; }
    NodeArena(NodeArena&& other) noexcept { swap(other); }
    NodeArena& operator=(NodeArena&& other) noexcept { if (this != &other) { NodeArena tmp(std::move(other)); swap(tmp); } return *this; }
    void swap(NodeArena& other) noexcept {
        data_.swap(other.data_); std::swap(used_,other.used_); std::swap(capacity_,other.capacity_);
    }
    T& operator[](std::size_t i) noexcept { return data_[i]; }
    const T& operator[](std::size_t i) const noexcept { return data_[i]; }
    std::size_t size() const noexcept { return used_; }
    std::size_t capacity() const noexcept { return capacity_; }
    void clear() noexcept { used_ = 0; }
    void reserve(std::size_t n) {
        if (n <= capacity_) return;
        if (n > std::size_t(INT_MAX)) throw std::bad_alloc();
        std::unique_ptr<T[]> next(new T[n]);
        if (used_) std::memcpy(next.get(),data_.get(),std::size_t(used_)*sizeof(T));
        data_.swap(next); capacity_ = std::uint32_t(n);
    }
    void emplace_back() {
        if (used_ == capacity_) reserve(capacity_ ? std::min(std::size_t(INT_MAX),std::size_t(capacity_)*2) : 16);
        if (used_ == std::uint32_t(INT_MAX)) throw std::bad_alloc();
        ++used_; // The caller initializes the live fields, not padding/capacity.
    }
};
}

template<class T,int LOG> class QuadIndex;
template<class T,int LOG> class DynamicWaveletMatrix;

// B+ tree with independently tuned leaf blocks and SIMD-searchable inner nodes.
// A negative handle encodes a leaf index (~index); other handles are inner nodes.
class DynamicBitVector {
    template<class,int> friend class DynamicWaveletMatrix;
    template<class,int> friend class QuadIndex;
    using u64 = std::uint64_t;
    static constexpr int WORDS = EEZ_BV_WORDS, FANOUT = EEZ_BV_FANOUT, GROUP = EEZ_BV_GROUP;
    static constexpr int CAP = WORDS*64, HALF = WORDS/2, GROUPS = (WORDS+GROUP-1)/GROUP;
    static constexpr int BUILD_WORDS = WORDS*EEZ_BV_FILL/100 > 0 ? WORDS*EEZ_BV_FILL/100 : 1;
    static constexpr int BUILD_BITS = BUILD_WORDS*64;
    static_assert(WORDS >= 2 && WORDS <= 128);
    static_assert(FANOUT >= 8 && FANOUT <= 64 && (FANOUT&(FANOUT-1)) == 0);
    static_assert(GROUP == 1 || GROUP == 2 || GROUP == 4 || GROUP == 8);
    static_assert(EEZ_BV_FILL >= 50 && EEZ_BV_FILL <= 100);
    struct alignas(64) Leaf {
        u64 words[WORDS];
        std::uint16_t ones[GROUPS];
        int count;
#if EEZ_BV_BUFFER > 0
        std::uint32_t edits[EEZ_BV_BUFFER];
        int edit_count;
        static_assert(EEZ_BV_BUFFER <= 16);
#endif
    };
    struct alignas(64) Node {
        int sizes[FANOUT], ones[FANOUT], child[FANOUT];
        int count;
    };
#ifdef EEZ_BV_STD_VECTOR
    std::vector<Leaf> leaves;
    std::vector<Node> pool;
#else
    detail::NodeArena<Leaf> leaves;
    detail::NodeArena<Node> pool;
#endif
    int root = -1, free_leaf = -1, free_node = -1;
    int length = 0, total_ones = 0;
#if EEZ_BV_STATIC_INDEX
    struct StaticWord { u64 bits; int prefix; };
    std::unique_ptr<StaticWord[]> read_index;
    std::pair<bool,int> indexed_access_rank(int k) const noexcept {
        const auto& w = read_index[k >> 6];
        return {bool((w.bits >> (k & 63)) & 1),w.prefix+pc(w.bits & mask(k & 63))};
    }
    int indexed_rank(int k) const noexcept {
        if (k == length) return total_ones;
        const auto& w = read_index[k >> 6]; return w.prefix+pc(w.bits & mask(k & 63));
    }
    void collect_words(int p,StaticWord* output,int& offset) {
        if (p >= 0) { const auto& a = pool[p]; for (int i = 0; i < a.count; ++i) collect_words(a.child[i],output,offset); return; }
        auto& a = leaves[~p];
#if EEZ_BV_BUFFER > 0
        flush_leaf(a);
#endif
        for (int j = 0; j*64 < a.count; ++j) {
            int count = std::min(64,a.count-j*64), shift = offset & 63;
            u64 w = a.words[j] & mask(count); int dst = offset >> 6;
            output[dst].bits |= w << shift;
            if (shift && count > 64-shift) output[dst+1].bits |= w >> (64-shift);
            offset += count;
        }
    }
    void index_packed(const u64* words) {
        if (!total_ones || total_ones == length) return;
        std::size_t count = (std::size_t(length)+63)/64;
        std::unique_ptr<StaticWord[]> next(new StaticWord[count]); int rank = 0;
        for (std::size_t i = 0; i < count; ++i) {
            u64 w = words[i]; if (i+1 == count && (length & 63)) w &= mask(length & 63);
            next[i].bits = w; next[i].prefix = rank; rank += pc(w);
        }
        read_index = std::move(next);
    }
#endif
    static void append_packed_leaf(const Leaf& a,u64* out,int& offset){
        for(int j=0;j*64<a.count;++j){
            int count=std::min(64,a.count-j*64),shift=offset&63;u64 word=a.words[j]&mask(count);
            out[offset>>6]|=word<<shift;
            if(shift&&count>64-shift)out[(offset>>6)+1]|=word>>(64-shift);
            offset+=count;
        }
    }
    template<class Self>static void collect_packed(Self& self,int p,u64* out,int& offset){
        if(p>=0){
            const auto& a=self.pool[p];
            for(int i=0;i<a.count;++i)collect_packed(self,a.child[i],out,offset);
            return;
        }
        auto& a=self.leaves[~p];
#if EEZ_BV_BUFFER > 0
        if(a.edit_count){
            if constexpr(std::is_const_v<Self>){
                auto copy=a;flush_leaf(copy);append_packed_leaf(copy,out,offset);return;
            }else flush_leaf(a);
        }
#endif
        append_packed_leaf(a,out,offset);
    }
    template<class Self>static std::vector<u64> packed_copy(Self& self){
        const int n=self.length;
        std::vector<u64> out((std::size_t(n)+63)/64,self.total_ones==n?~u64(0):0);
        if(self.total_ones&&self.total_ones!=n){
#if EEZ_BV_STATIC_INDEX
            if constexpr(std::is_const_v<Self>){
                if(self.read_index){
                    for(std::size_t i=0;i<out.size();++i)out[i]=self.read_index[i].bits;
                    return out;
                }
            }
#endif
            int offset=0;collect_packed(self,self.root,out.data(),offset);assert(offset==n);
        }
        if((n&63)&&!out.empty())out.back()&=mask(n&63);
        return out;
    }
    std::vector<u64> packed_snapshot()const{return packed_copy(*this);}

    // Scan only [l,r), with at most word-sized chunks in physical order.
    template<class Emit>
    static void visit_packed_leaf(const Leaf& leaf,int l,int r,Emit& emit){
        for(int p=l;p<r;){
            const int width=std::min(64-(p&63),r-p);
            emit(leaf.words[p>>6]>>(p&63),width);
            p+=width;
        }
    }
    template<class Emit>
    void visit_packed_subtree(int node,int l,int r,Emit& emit)const{
        if(node<0){
            const auto& leaf=leaves[~node];
#if EEZ_BV_BUFFER > 0
            if(leaf.edit_count){
                auto flushed=leaf;
                flush_leaf(flushed);
                visit_packed_leaf(flushed,l,r,emit);
                return;
            }
#endif
            visit_packed_leaf(leaf,l,r,emit);
            return;
        }
        const auto& row=pool[node];
        int from=0;
        for(int i=0;i<row.count&&from<r;++i){
            const int to=row.sizes[i];
            if(to>l)visit_packed_subtree(row.child[i],std::max(l,from)-from,std::min(r,to)-from,emit);
            from=to;
        }
    }
    template<class Emit>
    void visit_packed_slice(int l,int r,Emit&& emit)const{
        assert(0<=l&&l<=r&&r<=length);
        if(l==r)return;
#if EEZ_BV_STATIC_INDEX
        if(read_index){
            for(int p=l;p<r;){
                const int width=std::min(64-(p&63),r-p);
                emit(read_index[p>>6].bits>>(p&63),width);
                p+=width;
            }
            return;
        }
#endif
        visit_packed_subtree(root,l,r,emit);
    }
    static u64 mask(int k) { return k == 64 ? ~u64(0) : (u64(1) << k) - 1; }
    static int pc(u64 x) {
#if (defined(__GNUC__) || defined(__clang__)) && \
    !(defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) && !defined(__POPCNT__))
        return __builtin_popcountll(x);
#else
        // Generic GCC x86 otherwise calls __popcountdi2 for each leaf word.
        x -= (x >> 1) & 0x5555555555555555ull;
        x = (x & 0x3333333333333333ull) + ((x >> 2) & 0x3333333333333333ull);
        x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;
        return int((x * 0x0101010101010101ull) >> 56);
#endif
    }
    void prefetch(int p) const noexcept {
#if EEZ_BV_PREFETCH && (defined(__GNUC__) || defined(__clang__))
        if (p < 0) { __builtin_prefetch(&leaves[~p],0,3); __builtin_prefetch(leaves[~p].ones,0,3); }
        else __builtin_prefetch(pool[p].sizes,0,3);
#else
        (void)p;
#endif
    }
    int size_of(int p) const { return p < 0 ? leaves[~p].count : pool[p].sizes[pool[p].count-1]; }
    int ones_of(int p) const { return p < 0 ? leaf_total(leaves[~p]) : pool[p].ones[pool[p].count-1]; }
    int alloc_leaf() {
        int i;
        if (free_leaf >= 0) { i = free_leaf; free_leaf = leaves[i].count; leaves[i] = Leaf{}; }
        else { i = int(leaves.size()); leaves.emplace_back(); leaves[i] = Leaf{}; }
        return ~i;
    }
    int alloc_node() {
        int p;
        if (free_node >= 0) { p = free_node; free_node = pool[p].child[0]; }
        else { p = int(pool.size()); pool.emplace_back(); }
        return p;
    }
    void release(int p) {
        if (p < 0) { leaves[~p].count = free_leaf; free_leaf = ~p; }
        else { pool[p].child[0] = free_node; free_node = p; }
    }
    static void leaf_counts(Leaf& a) {
        int sum = 0;
        for (int j = 0; j < WORDS; ++j) { sum += pc(a.words[j]); if ((j+1)%GROUP == 0 || j+1 == WORDS) a.ones[j/GROUP] = std::uint16_t(sum); }
    }
    void inner_counts(int p) {
        auto& a = pool[p]; int s = 0, o = 0;
        for (int i = 0; i < a.count; ++i) {
            s += size_of(a.child[i]); o += ones_of(a.child[i]);
            a.sizes[i] = s; a.ones[i] = o;
        }
        for (int i = a.count; i < FANOUT; ++i) { a.sizes[i] = INT_MAX; a.ones[i] = o; }
    }
    static int locate(const Node& a, int k) {
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SEARCH == 0
        const auto key = _mm256_set1_epi32(k);
        u64 bits = 0;
        for (int j = 0; j < FANOUT; j += 8) {
            auto v = _mm256_cmpgt_epi32(_mm256_load_si256(reinterpret_cast<const __m256i*>(a.sizes+j)),key);
            bits |= u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(v)))) << j;
        }
        int i;
#if defined(__GNUC__) || defined(__clang__)
        i = bits ? __builtin_ctzll(bits) : FANOUT;
#else
        i = 0; while (i < FANOUT && !(bits & (u64(1) << i))) ++i;
#endif
        return i < a.count ? i : a.count-1;
#elif defined(__SSE2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SEARCH == 0
        const auto key = _mm_set1_epi32(k);
        // The last comparison is optional: if k is at the subtree end,
        // the public clamp chooses the last live child anyway.
        u64 bits = u64(1) << (FANOUT-1);
        for (int j = 0; j < FANOUT; j += 4) {
            const auto v = _mm_cmpgt_epi32(_mm_load_si128(reinterpret_cast<const __m128i*>(a.sizes+j)),key);
            bits |= u64(unsigned(_mm_movemask_ps(_mm_castsi128_ps(v)))) << j;
        }
#if defined(__GNUC__) || defined(__clang__)
        const int i = __builtin_ctzll(bits);
#else
        const int i = pc((bits&-bits)-1);
#endif
        return std::min(i,a.count-1);
#else
        int i = 0;
        for (int step = FANOUT/2; step; step >>= 1) i += step*int(a.sizes[i+step-1] <= k);
        i += int(a.sizes[i] <= k); return i < a.count ? i : a.count-1;
#endif
    }
    static std::pair<int,int> locate_two(const Node& a,int l,int r){
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
        auto kl=_mm256_set1_epi32(l),kr=_mm256_set1_epi32(r);u64 bl=0,br=0;
        for(int j=0;j<FANOUT;j+=8){auto v=_mm256_load_si256(reinterpret_cast<const __m256i*>(a.sizes+j));bl|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,kl)))))<<j;br|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v,kr)))))<<j;}
#if defined(__GNUC__) || defined(__clang__)
        int i=bl?__builtin_ctzll(bl):FANOUT,j=br?__builtin_ctzll(br):FANOUT;
#else
        int i=bl?pc((bl&-bl)-1):FANOUT,j=br?pc((br&-br)-1):FANOUT;
#endif
        return {std::min(i,a.count-1),std::min(j,a.count-1)};
#else
        return {locate(a,l),locate(a,r)};
#endif
    }
    template<bool One>
    static int select_count(int size,int ones) {
        return One ? ones : size-ones;
    }
    static int trailing_one(u64 word) {
        assert(word);
#if defined(__GNUC__) || defined(__clang__)
        return __builtin_ctzll(word);
#else
        return pc((word & (u64(0)-word))-1);
#endif
    }
    static int select_word(u64 word,int k) {
        // At least k+1 bits are set. Therefore k<64 and the selected mask is nonzero.
#if defined(__BMI2__) && defined(__x86_64__) && !defined(EEZ_NO_SIMD)
        return trailing_one(_pdep_u64(u64(1)<<k,word));
#else
        // Count each byte, then form bytewise inclusive prefix sums.
        u64 counts = word-((word>>1)&0x5555555555555555ull);
        counts = (counts&0x3333333333333333ull)+((counts>>2)&0x3333333333333333ull);
        counts = (counts+(counts>>4))&0x0f0f0f0f0f0f0f0full;
        const u64 prefix = counts*0x0101010101010101ull;
        const u64 target = u64(k+1)*0x0101010101010101ull;
        // 128+prefix-target stays in [64,192] per byte: no inter-byte borrow.
        const int shift = trailing_one(((prefix|0x8080808080808080ull)-target)&0x8080808080808080ull)&~7;
        k -= int(((prefix<<8)>>shift)&255);
        word >>= shift;
        while(k-- > 0)word &= word-1;
        return shift+trailing_one(word);
#endif
    }
    template<bool One>
    static int select_child(const Node& a,int k){
        int l=0,r=a.count-1;
        // Use only live counts: inactive one prefixes can be stale after an edit.
        while(l<r){
            const int m=l+(r-l)/2;
            if(select_count<One>(a.sizes[m],a.ones[m])<=k)l=m+1;
            else r=m;
        }
        return l;
    }
    static void add_leaf_ones(Leaf& a,int first,int delta){
        int i=first;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_LEAF_SIMD
        i=first&~15;
        for(;i+16<=GROUPS;i+=16){
            auto ix=_mm256_setr_epi16(i,i+1,i+2,i+3,i+4,i+5,i+6,i+7,i+8,i+9,i+10,i+11,i+12,i+13,i+14,i+15);
            auto m=_mm256_cmpgt_epi16(ix,_mm256_set1_epi16(first-1));
            auto q=reinterpret_cast<__m256i*>(a.ones+i);_mm256_storeu_si256(q,_mm256_add_epi16(_mm256_loadu_si256(q),_mm256_and_si256(m,_mm256_set1_epi16(delta))));
        }
        i=std::max(i,first);
#endif
        for(;i<GROUPS;++i)a.ones[i]=std::uint16_t(a.ones[i]+delta);
    }
    static int leaf_rank_flat(const Leaf& a, int k) {
        int j = k >> 6, bits = k & 63, group = j/GROUP;
        int sum = group ? a.ones[group-1] : 0;
        for (int w = group*GROUP; w < j; ++w) sum += pc(a.words[w]);
        return sum + (bits ? pc(a.words[j] & mask(bits)) : 0);
    }
    static bool leaf_access(const Leaf& a,int k) {
#if EEZ_BV_BUFFER > 0
        for (int i = a.edit_count-1; i >= 0; --i) {
            unsigned e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;
            if (op == 0) { if (k == pos) return (e >> 16) & 1; k -= k > pos; }
            else if (op == 1) k += k >= pos;
            else if (k == pos) return (e >> 16) & 1;
        }
#endif
        return (a.words[k >> 6] >> (k & 63)) & 1;
    }
    static int leaf_rank(const Leaf& a,int k) {
        int delta = 0;
#if EEZ_BV_BUFFER > 0
        for (int i = a.edit_count-1; i >= 0; --i) {
            unsigned e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;
            if (pos < k) {
                if (op == 0) { --k; delta += (e >> 16) & 1; }
                else if (op == 1) { ++k; delta -= (e >> 17) & 1; }
                else delta += int((e >> 16) & 1)-int((e >> 17) & 1);
            }
        }
#endif
        return delta+leaf_rank_flat(a,k);
    }
    static int leaf_total(const Leaf& a) {
        int total = a.ones[GROUPS-1];
#if EEZ_BV_BUFFER > 0
        for (int i = 0; i < a.edit_count; ++i) {
            unsigned e = a.edits[i]; total += int((e >> 16) & 1)-int((e >> 17) & 1);
        }
#endif
        return total;
    }
    static std::pair<int,int> leaf_pair(const Leaf& a,int l,int r) {
        int dl = 0, dr = 0;
#if EEZ_BV_BUFFER > 0
        for (int i = a.edit_count-1; i >= 0; --i) {
            unsigned e = a.edits[i]; int p = e & 65535, op = (e >> 18) & 3;
            int left = p < l, right = p < r;
            int old = (e >> 17) & 1, bit = (e >> 16) & 1;
            if (op == 0) { dl += left*bit; dr += right*bit; l -= left; r -= right; }
            else if (op == 1) { dl -= left*old; dr -= right*old; l += left; r += right; }
            else { dl += left*(bit-old); dr += right*(bit-old); }
        }
#endif
        int first = leaf_rank_flat(a,l), last;
        if (l == r) last = first;
        else if ((l >> 6) == ((r-1) >> 6)) last = first+pc((a.words[l >> 6] >> (l & 63)) & mask(r-l));
        else last = leaf_rank_flat(a,r);
        return {first+dl,last+dr};
    }
    template<bool One>
    static int leaf_select(const Leaf& a,int k) {
#if EEZ_BV_BUFFER > 0
        if(a.edit_count){
            // Search logical ranks without materializing the edit journal.
            int l=0,r=a.count-1;
            while(l<r){
                const int m=l+(r-l)/2, end=m+1;
                if(select_count<One>(end,leaf_rank(a,end))<=k)l=m+1;
                else r=m;
            }
            return l;
        }
#endif
        const int words=(a.count+63)/64;
        int l=0,r=(words-1)/GROUP;
        // A tested midpoint is never the final group, so its bits are all live.
        while(l<r){
            const int m=l+(r-l)/2;
            if(select_count<One>((m+1)*GROUP*64,a.ones[m])<=k)l=m+1;
            else r=m;
        }
        int j=l*GROUP;
        if(l)k-=select_count<One>(j*64,a.ones[l-1]);
        const int end=std::min(words,j+GROUP);
        for(;j<end;++j){
            u64 word=One?a.words[j]:~a.words[j];
            if(j+1==words&&(a.count&63))word&=mask(a.count&63);
            const int count=pc(word);
            if(k<count)return j*64+select_word(word,k);
            k-=count;
        }
        assert(false); // The chosen group contains the requested occurrence.
        return -1;
    }
    template<bool One>
    int select_impl(int k) const {
        const int count=select_count<One>(length,total_ones);
        if(k<0||k>=count)return -1;
        if(count==length)return k;
        int p=root,offset=0;
        while(p>=0){
            const auto& a=pool[p];
            const int i=select_child<One>(a,k);
            if(i){
                const int preceding=a.sizes[i-1];
                offset+=preceding;k-=select_count<One>(preceding,a.ones[i-1]);
            }
            p=a.child[i];prefetch(p);
        }
        const int local=leaf_select<One>(leaves[~p],k);
        assert(local>=0);
        return offset+local;
    }
    static std::pair<bool,int> leaf_access_rank(const Leaf& a,int k) {
#if EEZ_BV_BUFFER > 0
        auto q = leaf_pair(a,k,k+1); return {q.first != q.second,q.first};
#else
        return {leaf_access(a,k),leaf_rank_flat(a,k)};
#endif
    }
#if EEZ_BV_BUFFER > 0
    // Materialize the journal by copying unchanged bit ranges once, rather
    // than shifting the whole leaf separately for every buffered operation.
    static void flush_leaf(Leaf& a) {
        if (!a.edit_count) return;
        struct Run { int start, length; } runs[2*EEZ_BV_BUFFER+3];
        int base_count = a.count;
        for (int i = 0; i < a.edit_count; ++i) { int op = (a.edits[i] >> 18) & 3; base_count += int(op == 1)-int(op == 0); }
        int nr = 1; runs[0] = {0,base_count};
        auto erase_at = [&](int position) {
            int r = 0, offset = position;
            while (r < nr && offset >= runs[r].length) { offset -= runs[r].length; ++r; }
            assert(r < nr);
            Run old = runs[r];
            if (old.length == 1) { std::memmove(runs+r,runs+r+1,std::size_t(nr-r-1)*sizeof(Run)); --nr; }
            else if (!offset) { if (old.start >= 0) ++runs[r].start; --runs[r].length; }
            else if (offset+1 == old.length) --runs[r].length;
            else {
                std::memmove(runs+r+2,runs+r+1,std::size_t(nr-r-1)*sizeof(Run)); ++nr;
                runs[r] = {old.start,offset};
                runs[r+1] = {old.start+offset+1,old.length-offset-1};
            }
        };
        auto insert_at = [&](int position,bool bit) {
            int r = 0, offset = position;
            while (r < nr && offset >= runs[r].length) { offset -= runs[r].length; ++r; }
            if (r == nr || !offset) {
                std::memmove(runs+r+1,runs+r,std::size_t(nr-r)*sizeof(Run));
                runs[r] = {bit ? -2 : -1,1}; ++nr;
            } else {
                Run old = runs[r];
                std::memmove(runs+r+3,runs+r+1,std::size_t(nr-r-1)*sizeof(Run)); nr += 2;
                runs[r] = {old.start,offset}; runs[r+1] = {bit ? -2 : -1,1};
                runs[r+2] = {old.start+offset,old.length-offset};
            }
        };
        for (int i = 0; i < a.edit_count; ++i) {
            unsigned e = a.edits[i]; int pos = e & 65535, op = (e >> 18) & 3;
            if (op != 0) erase_at(pos);
            if (op != 1) insert_at(pos,(e >> 16) & 1);
        }
        u64 out[WORDS]{}; int dst = 0;
        for (int i = 0; i < nr; ++i) {
            auto run = runs[i];
            if (run.start < 0) { if (run.start == -2) out[dst >> 6] |= u64(1) << (dst & 63); dst += run.length; continue; }
            int src = run.start, remaining = run.length;
            while (remaining) {
                int count = std::min(64-(dst & 63),remaining), word = src >> 6, shift = src & 63;
                u64 bits = a.words[word] >> shift;
                if (shift && word+1 < WORDS) bits |= a.words[word+1] << (64-shift);
                out[dst >> 6] |= (bits & mask(count)) << (dst & 63);
                dst += count; src += count; remaining -= count;
            }
        }
        assert(dst == a.count);
        std::memcpy(a.words,out,sizeof(out)); a.edit_count = 0; leaf_counts(a);
    }
    static void record_edit(Leaf& a,int pos,int op,bool old,bool bit) {
        a.edits[a.edit_count++] = unsigned(pos) | (unsigned(bit) << 16) | (unsigned(old) << 17) | (unsigned(op) << 18);
        if (a.edit_count == EEZ_BV_BUFFER) flush_leaf(a);
    }
#endif
#if EEZ_BV_RANGE_UPDATE
    static void adjust_range(Node& a,int first,int last,int ds,int d1) {
        if(first==last || (!ds&&!d1))return;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
        alignas(32) static constexpr auto masks=[](){
            std::array<std::array<int,8>,9> out{};
            for(int i=0;i<=8;++i)for(int j=i;j<8;++j)out[i][j]=-1;
            return out;
        }();
        for(int j=first&~7;j<last;j+=8){
            int lo=std::max(0,first-j),hi=std::min(8,last-j);
            auto m=_mm256_xor_si256(_mm256_load_si256(reinterpret_cast<const __m256i*>(masks[lo].data())),_mm256_load_si256(reinterpret_cast<const __m256i*>(masks[hi].data())));
            if(ds){auto q=reinterpret_cast<__m256i*>(a.sizes+j);_mm256_store_si256(q,_mm256_add_epi32(_mm256_load_si256(q),_mm256_and_si256(m,_mm256_set1_epi32(ds))));}
            if(d1){auto q=reinterpret_cast<__m256i*>(a.ones+j);_mm256_store_si256(q,_mm256_add_epi32(_mm256_load_si256(q),_mm256_and_si256(m,_mm256_set1_epi32(d1))));}
        }
#else
        for(int j=first;j<last;++j){a.sizes[j]+=ds;a.ones[j]+=d1;}
#endif
    }
    static void adjust(Node& a,int first,int ds,int d1){adjust_range(a,first,a.count,ds,d1);}
#else
    static void adjust(Node& a, int first, int ds, int d1) {
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
        const auto begin = _mm256_set1_epi32(first-1), end = _mm256_set1_epi32(a.count);
        for (int j = first & ~7; j < a.count; j += 8) {
            auto ix = _mm256_setr_epi32(j,j+1,j+2,j+3,j+4,j+5,j+6,j+7);
            auto m = _mm256_and_si256(_mm256_cmpgt_epi32(ix,begin), _mm256_cmpgt_epi32(end,ix));
            auto s = reinterpret_cast<__m256i*>(a.sizes+j);
            auto o = reinterpret_cast<__m256i*>(a.ones+j);
            if (ds) _mm256_store_si256(s,_mm256_add_epi32(_mm256_load_si256(s),_mm256_and_si256(m,_mm256_set1_epi32(ds))));
            if (d1) _mm256_store_si256(o,_mm256_add_epi32(_mm256_load_si256(o),_mm256_and_si256(m,_mm256_set1_epi32(d1))));
        }
#else
        for (int i = first; i < a.count; ++i) { a.sizes[i] += ds; a.ones[i] += d1; }
#endif
    }
#endif
    static void insert_plain(Leaf& a,int k,bool bit) {
        int j = k >> 6, b = k & 63, limit = (a.count+64)/64;
        int total = a.ones[GROUPS-1]+int(bit);
        u64 w = a.words[j];
        a.words[j] = (w & mask(b)) | ((w & ~mask(b)) << 1) | (u64(bit) << b);
        u64 carry = w >> 63;
        if ((j+1)%GROUP == 0) a.ones[j/GROUP] = std::uint16_t(a.ones[j/GROUP]+int(bit)-int(carry));
        int i = j+1;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SIMD_SHIFT
        if constexpr(GROUP == 4) {
            for (; i < limit && (i & 3); ++i) {
                u64 old = a.words[i]; a.words[i] = (old << 1) | carry; carry = old >> 63;
                if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));
            }
            for (; i+4 <= limit; i += 4) {
                auto p = reinterpret_cast<__m256i*>(a.words+i);
                auto old = _mm256_load_si256(p);
                auto incoming = _mm256_srli_epi64(_mm256_permute4x64_epi64(old,0x90),63);
                incoming = _mm256_blend_epi32(incoming,_mm256_set_epi64x(0,0,0,carry),0x03);
                u64 next = a.words[i+3] >> 63;
                _mm256_store_si256(p,_mm256_or_si256(_mm256_slli_epi64(old,1),incoming));
                carry = next; a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));
            }
        }
#endif
        for (; i < limit; ++i) {
            u64 old = a.words[i]; a.words[i] = (old << 1) | carry; carry = old >> 63;
            if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(bit)-int(carry));
        }
        for (int g = limit/GROUP; g < GROUPS; ++g) a.ones[g] = std::uint16_t(total);
        ++a.count;
    }
    static void erase_plain(Leaf& a,int k,bool bit) {
        int j = k >> 6, b = k & 63, limit = (a.count+63)/64;
        int total = a.ones[GROUPS-1]-int(bit);
        u64 w = a.words[j], incoming = j+1 < limit ? a.words[j+1]&1 : 0;
        a.words[j] = (w & mask(b)) | (b == 63 ? 0 : (w >> (b+1)) << b) | (incoming << 63);
        if ((j+1)%GROUP == 0) a.ones[j/GROUP] = std::uint16_t(a.ones[j/GROUP]+int(incoming)-int(bit));
        int i = j+1;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD) && EEZ_BV_SIMD_SHIFT
        if constexpr(GROUP == 4) {
            for (; i < limit && (i & 3); ++i) {
                u64 next = i+1 < limit ? a.words[i+1]&1 : 0;
                a.words[i] = (a.words[i] >> 1) | (next << 63);
                if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));
            }
            for (; i+4 <= limit; i += 4) {
                auto p = reinterpret_cast<__m256i*>(a.words+i);
                auto old = _mm256_load_si256(p); u64 next = i+4 < limit ? a.words[i+4]&1 : 0;
                auto carries = _mm256_slli_epi64(_mm256_permute4x64_epi64(old,0xf9),63);
                carries = _mm256_blend_epi32(carries,_mm256_set_epi64x(next << 63,0,0,0),0xc0);
                _mm256_store_si256(p,_mm256_or_si256(_mm256_srli_epi64(old,1),carries));
                a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));
            }
        }
#endif
        for (; i < limit; ++i) {
            u64 next = i+1 < limit ? a.words[i+1]&1 : 0;
            a.words[i] = (a.words[i] >> 1) | (next << 63);
            if ((i+1)%GROUP == 0) a.ones[i/GROUP] = std::uint16_t(a.ones[i/GROUP]+int(next)-int(bit));
        }
        for (int g = limit/GROUP; g < GROUPS; ++g) a.ones[g] = std::uint16_t(total);
        --a.count;
    }
    std::pair<bool,int> replace(int p,int k,bool bit) {
        if (p < 0) {
            auto& a = leaves[~p];
#if EEZ_BV_BUFFER > 0
            auto q = leaf_access_rank(a,k); bool old = q.first; int rank = q.second;
            if (old != bit) record_edit(a,k,2,old,bit);
            return {old,rank};
#else
            int j = k >> 6;
            bool old = (a.words[j] >> (k&63)) & 1; int rank = leaf_rank(a,k);
            if (old != bit) {
                a.words[j] ^= u64(1) << (k&63);
                add_leaf_ones(a,j/GROUP,int(bit)-int(old));
            }
            return {old,rank};
#endif
        }
        auto& a = pool[p]; int i = locate(a,k), o = i ? a.ones[i-1] : 0;
        auto result = replace(a.child[i],k-(i ? a.sizes[i-1] : 0),bit);
        if (result.first != bit) adjust(a,i,0,int(bit)-int(result.first));
        result.second += o; return result;
    }
    // Returns whether a split occurred; sibling handles may be negative.
    bool ins(int p,int k,bool bit,int& rank,int& sibling) {
        if (p < 0) {
            auto& a = leaves[~p];
#if EEZ_BV_BUFFER > 0
            if (a.count == CAP) flush_leaf(a);
            else if (a.edit_count || !((!bit && !a.ones[GROUPS-1]) || (bit && a.ones[GROUPS-1] == a.count))) {
                rank += leaf_rank(a,k); ++a.count; record_edit(a,k,0,false,bit); return false;
            }
#endif
            if (a.count < CAP) {
                if (!bit && !a.ones[GROUPS-1]) { ++a.count; return false; }
                if (bit && a.ones[GROUPS-1] == a.count) {
                    rank += k; int j = a.count >> 6;
                    a.words[j] |= u64(1) << (a.count & 63);
                    add_leaf_ones(a,j/GROUP,1);
                    ++a.count; return false;
                }
            }
            rank += leaf_rank(a,k);
            int len = a.count, j = k >> 6, b = k & 63; u64 carry = u64(bit);
            if (len < CAP) { insert_plain(a,k,bit); return false; }
            u64 w[WORDS+1]{};
            for (int i = 0; i < WORDS; ++i) w[i] = a.words[i];
            for (int i = j; i < WORDS+1; ++i) {
                u64 old = w[i];
                if (i == j) w[i] = (old & mask(b)) | ((old & ~mask(b)) << 1) | (carry << b);
                else w[i] = (old << 1) | carry;
                carry = old >> 63;
            }
            int q = alloc_leaf(); // May move the leaf arena: reacquire both leaves.
            auto& left = leaves[~p]; auto& right = leaves[~q];
            for (int i = 0; i < WORDS; ++i) { left.words[i] = i < HALF ? w[i] : 0; right.words[i] = i < WORDS-HALF+1 ? w[i+HALF] : 0; }
            left.count = HALF*64; right.count = CAP+1-HALF*64;
#if EEZ_BV_BUFFER > 0
            left.edit_count = right.edit_count = 0;
#endif
            leaf_counts(left); leaf_counts(right);
            sibling = q; return true;
        }
        int i = locate(pool[p],k), offset = i ? pool[p].sizes[i-1] : 0;
        rank += i ? pool[p].ones[i-1] : 0;
        int q;
        if (!ins(pool[p].child[i],k-offset,bit,rank,q)) { adjust(pool[p],i,1,int(bit)); return false; }
        int children[FANOUT+1], count = pool[p].count;
        for (int j = 0; j <= i; ++j) children[j] = pool[p].child[j];
        children[i+1] = q;
        for (int j = i+1; j < count; ++j) children[j+1] = pool[p].child[j];
        if (count < FANOUT) {
            pool[p].count = count+1;
            for (int j = 0; j <= count; ++j) pool[p].child[j] = children[j];
            inner_counts(p); return false;
        }
        sibling = alloc_node(); pool[p].count = FANOUT/2; pool[sibling].count = FANOUT/2+1;
        for (int j = 0; j < FANOUT/2; ++j) pool[p].child[j] = children[j];
        for (int j = 0; j < FANOUT/2+1; ++j) pool[sibling].child[j] = children[j+FANOUT/2];
        inner_counts(p); inner_counts(sibling); return true;
    }
    // Empty nodes are removed by their parent, keeping live leaves at equal depth.
    bool del(int p,int k,int& rank,bool& bit) {
        if (p < 0) {
            auto& a = leaves[~p];
#if EEZ_BV_BUFFER > 0
            if (a.edit_count || (a.ones[GROUPS-1] && a.ones[GROUPS-1] != a.count)) {
                auto q = leaf_access_rank(a,k); rank += q.second; bit = q.first; --a.count; record_edit(a,k,1,bit,false); return a.count == 0;
            }
#endif
            if (!a.ones[GROUPS-1]) { bit = false; return --a.count == 0; }
            if (a.ones[GROUPS-1] == a.count) {
                bit = true; rank += k; --a.count; int j = a.count >> 6;
                a.words[j] &= ~(u64(1) << (a.count & 63));
                add_leaf_ones(a,j/GROUP,-1);
                return a.count == 0;
            }
            rank += leaf_rank(a,k); bit = (a.words[k >> 6] >> (k & 63)) & 1;
            erase_plain(a,k,bit); return a.count == 0;
        }
        auto& a = pool[p]; int i = locate(a,k); rank += i ? a.ones[i-1] : 0;
        if (!del(a.child[i],k-(i ? a.sizes[i-1] : 0),rank,bit)) { adjust(a,i,-1,-int(bit)); return false; }
        release(a.child[i]);
        for (int j = i+1; j < a.count; ++j) a.child[j-1] = a.child[j];
        if (--a.count == 0) return true;
        inner_counts(p); return false;
    }
    struct PathStep { int node, child; };
    // Insert an already-split right sibling into an inner node.
    bool attach(int p,int i,int& sibling) {
        int count = pool[p].count;
        if (count < FANOUT) {
            auto& a = pool[p];
            std::memmove(a.child+i+2,a.child+i+1,std::size_t(count-i-1)*sizeof(int));
            a.child[i+1] = sibling; ++a.count; inner_counts(p); return false;
        }
        int children[FANOUT+1];
        std::memcpy(children,pool[p].child,std::size_t(i+1)*sizeof(int));
        children[i+1] = sibling;
        std::memcpy(children+i+2,pool[p].child+i+1,std::size_t(count-i-1)*sizeof(int));
        sibling = alloc_node(); pool[p].count = FANOUT/2; pool[sibling].count = FANOUT/2+1;
        std::memcpy(pool[p].child,children,std::size_t(FANOUT/2)*sizeof(int));
        std::memcpy(pool[sibling].child,children+FANOUT/2,std::size_t(FANOUT/2+1)*sizeof(int));
        inner_counts(p); inner_counts(sibling); return true;
    }
#if EEZ_BV_RANGE_UPDATE
    static void adjust_move(Node& a,int from,int to,bool old,bool bit){
        if(from<to){adjust_range(a,from,to,-1,-int(old));adjust_range(a,to,a.count,0,int(bit)-int(old));}
        else if(to<from){adjust_range(a,to,from,1,int(bit));adjust_range(a,from,a.count,0,int(bit)-int(old));}
        else adjust_range(a,from,a.count,0,int(bit)-int(old));
    }
#else
    static void adjust_move(Node& a,int from,int to,bool old,bool bit) {
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
        const auto f = _mm256_set1_epi32(from-1), t = _mm256_set1_epi32(to-1);
        const auto end = _mm256_set1_epi32(a.count);
        for (int j = std::min(from,to) & ~7; j < a.count; j += 8) {
            auto ix = _mm256_setr_epi32(j,j+1,j+2,j+3,j+4,j+5,j+6,j+7);
            auto live = _mm256_cmpgt_epi32(end,ix);
            auto fm = _mm256_and_si256(live,_mm256_cmpgt_epi32(ix,f));
            auto tm = _mm256_and_si256(live,_mm256_cmpgt_epi32(ix,t));
            if (from != to) {
                auto p = reinterpret_cast<__m256i*>(a.sizes+j);
                _mm256_store_si256(p,_mm256_add_epi32(_mm256_load_si256(p),_mm256_sub_epi32(fm,tm)));
            }
            if (old || bit) {
                auto p = reinterpret_cast<__m256i*>(a.ones+j);
                auto d = _mm256_sub_epi32(_mm256_and_si256(fm,_mm256_set1_epi32(-int(old))),_mm256_and_si256(tm,_mm256_set1_epi32(-int(bit))));
                _mm256_store_si256(p,_mm256_add_epi32(_mm256_load_si256(p),d));
            }
        }
#else
        for (int j = std::min(from,to); j < a.count; ++j) {
            a.sizes[j] += int(j >= to)-int(j >= from);
            a.ones[j] += int(bit && j >= to)-int(old && j >= from);
        }
#endif
    }
#endif
public:
    DynamicBitVector() = default;
    DynamicBitVector(const DynamicBitVector& other)
        : leaves(other.leaves),pool(other.pool),root(other.root),free_leaf(other.free_leaf),free_node(other.free_node),length(other.length),total_ones(other.total_ones) {
#if EEZ_BV_STATIC_INDEX
        if (other.read_index) {
            std::size_t count = (std::size_t(length)+63)/64;
            read_index.reset(new StaticWord[count]); std::memcpy(read_index.get(),other.read_index.get(),count*sizeof(StaticWord));
        }
#endif
    }
    DynamicBitVector& operator=(const DynamicBitVector& b) { if (this != &b) { DynamicBitVector tmp(b); swap(tmp); } return *this; }
    DynamicBitVector(DynamicBitVector&& b) noexcept { swap(b); }
    DynamicBitVector& operator=(DynamicBitVector&& b) noexcept { if (this != &b) { DynamicBitVector tmp(std::move(b)); swap(tmp); } return *this; }
    void swap(DynamicBitVector& b) noexcept {
#if EEZ_BV_STATIC_INDEX
        read_index.swap(b.read_index);
#endif
        using std::swap; swap(leaves,b.leaves); swap(pool,b.pool); swap(root,b.root);
        swap(free_leaf,b.free_leaf); swap(free_node,b.free_node); swap(length,b.length); swap(total_ones,b.total_ones);
    }
    int size() const { return length; }
    bool empty() const { return length == 0; }
    void clear() {
#if EEZ_BV_STATIC_INDEX
        read_index.reset();
#endif
        leaves.clear(); pool.clear(); root = -1; free_leaf = free_node = -1; length = total_ones = 0; }
    void reserve(int n) { assert(n >= 0); leaves.reserve(std::size_t(n)/(HALF*64)+2); pool.reserve(std::size_t(n)/(HALF*64)/(FANOUT/2)+16); }
    std::vector<u64> export_packed(){return packed_copy(*this);}
    void discard_query_index(){
#if EEZ_BV_STATIC_INDEX
        read_index.reset();
#endif
    }
    // Packed input is little-endian within each word; padding bits are ignored.
    void build_packed(const std::vector<u64>& words,int n){build_packed(words,n,true);}
    void build_packed(const std::vector<u64>& words,int n,bool use_index) {
        assert(n >= 0 && words.size() >= (std::size_t(n)+63)/64);
        clear(); reserve(n); if (!n) return;
        std::vector<int> layer; layer.reserve((std::size_t(n)+BUILD_BITS-1)/BUILD_BITS);
        for (int pos = 0; pos < n;) {
            int p = alloc_leaf(), len = std::min(BUILD_BITS,n-pos); auto& leaf = leaves[~p];
            leaf.count = len; int count = (len+63)/64;
            for (int j = 0; j < count; ++j) leaf.words[j] = words[std::size_t(pos)/64+j];
            if (len & 63) leaf.words[count-1] &= mask(len & 63);
            leaf_counts(leaf); layer.push_back(p); pos += len;
        }
        while (layer.size() > 1) {
            std::vector<int> next; next.reserve((layer.size()+FANOUT-1)/FANOUT);
            for (std::size_t i = 0; i < layer.size();) {
                int p = alloc_node(), count = int(std::min<std::size_t>(FANOUT,layer.size()-i)); pool[p].count = count;
                for (int j = 0; j < count; ++j) pool[p].child[j] = layer[i+j];
                inner_counts(p); next.push_back(p); i += count;
            }
            layer.swap(next);
        }
        root = layer[0]; length = n; total_ones = ones_of(root);
#if EEZ_BV_STATIC_INDEX
        if(use_index)index_packed(words.data());
#endif
    }
    void build(const std::vector<std::uint8_t>& a){build(a,true);}
    void build(const std::vector<std::uint8_t>& a,bool use_index) {
        assert(a.size() <= std::size_t(INT_MAX));
        clear(); reserve(int(a.size())); if (a.empty()) return;
        std::vector<int> layer; layer.reserve((a.size()+BUILD_BITS-1)/BUILD_BITS);
        for (std::size_t pos = 0; pos < a.size();) {
            int p = alloc_leaf(), len = int(std::min<std::size_t>(BUILD_BITS,a.size()-pos)); auto& leaf = leaves[~p];
            leaf.count = len; int j = 0;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
            for (; j+64 <= len; j += 64) {
                const auto zero = _mm256_setzero_si256();
                auto lo = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a.data()+pos+j));
                auto hi = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a.data()+pos+j+32));
                auto l = std::uint32_t(~_mm256_movemask_epi8(_mm256_cmpeq_epi8(lo,zero)));
                auto h = std::uint32_t(~_mm256_movemask_epi8(_mm256_cmpeq_epi8(hi,zero)));
                leaf.words[j>>6] = u64(l) | (u64(h)<<32);
            }
            for (; j < len; ++j) leaf.words[j>>6] |= u64(a[pos+j] != 0) << (j&63);
#else
#if defined(__SSE2__) && !defined(EEZ_NO_SIMD)
            const auto zero = _mm_setzero_si128();
            for (; j+64 <= len; j += 64) {
                u64 word = 0;
                for (int i = 0; i < 64; i += 16) {
                    const auto bytes = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a.data()+pos+j+i));
                    const auto eq = _mm_movemask_epi8(_mm_cmpeq_epi8(bytes,zero));
                    word |= u64(unsigned(eq) ^ 0xffffu) << i;
                }
                leaf.words[j>>6] = word;
            }
#else
            // Pack complete words in registers without read-modify-write
            // dependencies between individual bits.
            for (; j+64 <= len; j += 64) {
                u64 word = 0;
                for (int i = 0; i < 64; ++i) word |= u64(a[pos+j+i] != 0) << i;
                leaf.words[j>>6] = word;
            }
#endif
            if (j < len) {
                u64 word = 0;
                for (int i = 0; j+i < len; ++i) word |= u64(a[pos+j+i] != 0) << i;
                leaf.words[j>>6] = word;
            }
#endif
            leaf_counts(leaf); layer.push_back(p); pos += len;
        }
        while (layer.size() > 1) {
            std::vector<int> next; next.reserve((layer.size()+FANOUT-1)/FANOUT);
            for (std::size_t i = 0; i < layer.size();) {
                int p = alloc_node(), count = int(std::min<std::size_t>(FANOUT,layer.size()-i)); pool[p].count = count;
                for (int j = 0; j < count; ++j) pool[p].child[j] = layer[i+j];
                inner_counts(p); next.push_back(p); i += count;
            }
            layer.swap(next);
        }
        root = layer[0]; length = int(a.size()); total_ones = ones_of(root);
#if EEZ_BV_STATIC_INDEX
        if(use_index)prepare_queries();
#endif
    }
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((always_inline)) inline
#elif defined(_MSC_VER)
    __forceinline
#endif
    std::pair<bool,int> access_rank(int k) const {
        assert(0 <= k && k < size());
        if (!total_ones) return {false,0};
        if (total_ones == length) return {true,k};
#if EEZ_BV_STATIC_INDEX
        if (read_index) return indexed_access_rank(k);
#endif
        int p = root, rank = 0;
        while (p >= 0) {
            const auto& a = pool[p]; int i = locate(a,k);
            if (i) { k -= a.sizes[i-1]; rank += a.ones[i-1]; } p = a.child[i]; prefetch(p);
        }
        auto q = leaf_access_rank(leaves[~p],k); q.second += rank; return q;
    }
    bool access(int k) const {
        assert(0 <= k && k < size());
        if (!total_ones) return false;
        if (total_ones == length) return true;
#if EEZ_BV_STATIC_INDEX
        if (read_index) return (read_index[k >> 6].bits >> (k & 63)) & 1;
#endif
        int p = root;
        while (p >= 0) { const auto& a = pool[p]; int i = locate(a,k); if (i) k -= a.sizes[i-1]; p = a.child[i]; prefetch(p); }
        return leaf_access(leaves[~p],k);
    }
    int rank1(int k) const {
        assert(0 <= k && k <= size()); if (!k || !total_ones) return 0;
        if (total_ones == length) return k;
        if (k == length) return total_ones;
#if EEZ_BV_STATIC_INDEX
        if (read_index) return indexed_rank(k);
#endif
        int p = root, rank = 0;
        while (p >= 0) { const auto& a = pool[p]; int i = locate(a,k); if (i) { k -= a.sizes[i-1]; rank += a.ones[i-1]; } p = a.child[i]; prefetch(p); }
        return rank+leaf_rank(leaves[~p],k);
    }
    int rank0(int k) const { return k-rank1(k); }
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((always_inline)) inline
#elif defined(_MSC_VER)
    __forceinline
#endif
    std::pair<int,int> rank1_pair(int l,int r) const {
        assert(0 <= l && l <= r && r <= size());
        if (!total_ones) return {0,0};
        if (total_ones == length) return {l,r};
#if EEZ_BV_STATIC_INDEX
        if (read_index) return {indexed_rank(l),indexed_rank(r)};
#endif
        if (l == r) { int o = rank1(l); return {o,o}; }
        if (r-l == 1) { auto q = access_rank(l); return {q.second,q.second+int(q.first)}; }
        if (!l) return {0,rank1(r)};
        if (r == length) return {rank1(l),total_ones};
        int p = root, base = 0;
        while (p >= 0) {
            const auto& a = pool[p]; int i = locate(a,l), j = r <= a.sizes[i] ? i : locate(a,r);
            if (i != j) {
                int ol = i ? a.ones[i-1] : 0, orr = j ? a.ones[j-1] : 0;
                l -= i ? a.sizes[i-1] : 0; r -= j ? a.sizes[j-1] : 0;
                int left = a.child[i], right = a.child[j];
                while (left >= 0) {
                    const auto& al = pool[left]; const auto& ar = pool[right];
                    int il = locate(al,l), ir = locate(ar,r);
                    if (il) { l -= al.sizes[il-1]; ol += al.ones[il-1]; }
                    if (ir) { r -= ar.sizes[ir-1]; orr += ar.ones[ir-1]; }
                    left = al.child[il]; right = ar.child[ir]; prefetch(left); prefetch(right);
                }
                return {base+ol+leaf_rank(leaves[~left],l),base+orr+leaf_rank(leaves[~right],r)};
            }
            if (i) { l -= a.sizes[i-1]; r -= a.sizes[i-1]; base += a.ones[i-1]; }
            p = a.child[i]; prefetch(p);
        }
        auto q = leaf_pair(leaves[~p],l,r); q.first += base; q.second += base; return q;
    }
    // Original position of the zero-based kth occurrence, or -1 if absent.
    int select0(int k) const { return select_impl<false>(k); }
    int select1(int k) const { return select_impl<true>(k); }
    int count1(int l,int r) const { auto q = rank1_pair(l,r); return q.second-q.first; }
    std::pair<bool,int> set_rank(int k,bool bit) {
        assert(0 <= k && k < size());
        if (!total_ones && !bit) return {false,0};
        if (total_ones == length && bit) return {true,k};
#if EEZ_BV_STATIC_INDEX
        if (read_index) { auto q = indexed_access_rank(k); if (q.first == bit) return q; read_index.reset(); }
#endif
        PathStep path[16]; int depth = 0, p = root, local = k, rank = 0;
        while (p >= 0 && depth < 16) {
            const auto& a = pool[p]; int i = locate(a,local);
            path[depth++] = {p,i};
            if (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }
            p = a.child[i]; prefetch(p);
        }
        std::pair<bool,int> result;
        if (p >= 0) result = replace(root,k,bit);
        else {
            result = replace(p,local,bit); result.second += rank;
            if (result.first != bit) for (int d = depth-1; d >= 0; --d) adjust(pool[path[d].node],path[d].child,0,int(bit)-int(result.first));
        }
        total_ones += int(bit)-int(result.first); return result;
    }
    bool set(int k,bool bit) { return set_rank(k,bit).first; }
    struct MoveRanks { bool previous; int old_rank, new_rank; };
    // Equivalent to erase_rank(from), then insert_rank(to,bit). 'to' is
    // an insertion position after erasure. Fuse searches when no split/removal
    // is needed; fall back to the general operations for structural changes.
    MoveRanks move_rank(int from,int to,bool bit) {
        assert(0 <= from && from < length && 0 <= to && to < length);
        if (!total_ones && !bit) return {false,0,0};
        if (total_ones == length && bit) return {true,from,to};
        if (from == to) { auto q = set_rank(from,bit); return {q.first,q.second,q.second}; }
#if EEZ_BV_STATIC_INDEX
        read_index.reset();
#endif
        struct Step { int node, child; } left_path[16], right_path[16];
        int left = root, right = root, l = from, r = to, ol = 0, orr = 0, depth = 0;
        while (left >= 0) {
            if (depth == 16) { auto q = erase_rank(from); int o = insert_rank(to,bit); return {q.first,q.second,o}; }
            const auto& a = pool[left]; const auto& b = pool[right];
            int i,j;
#if EEZ_BV_MOVE_PAIR
            if(left==right){auto q=locate_two(a,l,r);i=q.first;j=q.second;}
            else
#endif
            {i=locate(a,l);j=locate(b,r);}
            left_path[depth] = {left,i}; right_path[depth] = {right,j}; ++depth;
            if (i) { l -= a.sizes[i-1]; ol += a.ones[i-1]; }
            if (j) { r -= b.sizes[j-1]; orr += b.ones[j-1]; }
            left = a.child[i]; right = b.child[j];
        }
        if (left != right && (leaves[~left].count == 1 || leaves[~right].count == CAP)) {
            auto q = erase_rank(from); int o = insert_rank(to,bit); return {q.first,q.second,o};
        }
        bool old; del(left,l,ol,old);
        if (left != right && from < to) { ++r; orr -= int(old); }
        int unused; [[maybe_unused]] bool split = ins(right,r,bit,orr,unused); assert(!split);
        for (int d = 0; d < depth; ++d) {
            auto a = left_path[d], b = right_path[d];
            if (a.node == b.node) {
                if (a.child != b.child || old != bit) adjust_move(pool[a.node],a.child,b.child,old,bit);
            } else {
                adjust(pool[a.node],a.child,-1,-int(old));
                adjust(pool[b.node],b.child,1,int(bit));
            }
        }
        total_ones += int(bit)-int(old); return {old,ol,orr};
    }
    template<int WIDTH> void access_rank_batch(const int* indices,bool* bits,int* ranks) const {
        static_assert(WIDTH > 0); int nodes[WIDTH], offsets[WIDTH];
#if EEZ_BV_STATIC_INDEX
        if (read_index) {
            for (int j = 0; j < WIDTH; ++j) { assert(0 <= indices[j] && indices[j] < size()); auto q = indexed_access_rank(indices[j]); bits[j] = q.first; ranks[j] = q.second; }
            return;
        }
#endif
        if (!total_ones || total_ones == length) {
            bool bit = total_ones != 0;
            for (int j = 0; j < WIDTH; ++j) { assert(0 <= indices[j] && indices[j] < size()); bits[j] = bit; ranks[j] = bit ? indices[j] : 0; }
            return;
        }
        for (int j = 0; j < WIDTH; ++j) { assert(0 <= indices[j] && indices[j] < size()); nodes[j] = root; offsets[j] = indices[j]; ranks[j] = 0; }
        while (nodes[0] >= 0) {
            for (int j = 0; j < WIDTH; ++j) {
                const auto& a = pool[nodes[j]]; int i = locate(a,offsets[j]);
                if (i) { offsets[j] -= a.sizes[i-1]; ranks[j] += a.ones[i-1]; } nodes[j] = a.child[i]; prefetch(nodes[j]);
            }
        }
        for (int j = 0; j < WIDTH; ++j) { const auto& a = leaves[~nodes[j]]; int k = offsets[j]; auto q = leaf_access_rank(a,k); bits[j] = q.first; ranks[j] += q.second; }
    }
    // Optional after an update batch. Const queries never allocate or mutate.
    void prepare_queries() {
#if EEZ_BV_STATIC_INDEX
        if (read_index || !total_ones || total_ones == length) return;
        std::size_t count = (std::size_t(length)+63)/64;
        std::unique_ptr<StaticWord[]> next(new StaticWord[count]);
        for (std::size_t i = 0; i < count; ++i) next[i].bits = 0;
        int offset = 0; collect_words(root,next.get(),offset); assert(offset == length);
        int rank = 0;
        for (std::size_t i = 0; i < count; ++i) { next[i].prefix = rank; rank += pc(next[i].bits); }
        read_index = std::move(next);
#endif
    }
    int insert_rank(int k,bool bit) {
        assert(0 <= k && k <= size()); assert(length < INT_MAX);
#if EEZ_BV_STATIC_INDEX
        read_index.reset();
#endif
        if (!length) root = alloc_leaf();
        PathStep path[16]; int depth = 0, p = root, local = k, rank = 0, sibling;
        while (p >= 0 && depth < 16) {
            const auto& a = pool[p]; int i = locate(a,local);
            path[depth++] = {p,i};
            if (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }
            p = a.child[i]; prefetch(p);
        }
        bool split;
        if (p >= 0) { rank = 0; split = ins(root,k,bit,rank,sibling); }
        else {
            split = ins(p,local,bit,rank,sibling);
            for (int d = depth-1; d >= 0; --d) {
                if (split) split = attach(path[d].node,path[d].child,sibling);
                else adjust(pool[path[d].node],path[d].child,1,int(bit));
            }
        }
        if (split) {
            p = alloc_node(); pool[p].count = 2;
            pool[p].child[0] = root; pool[p].child[1] = sibling; inner_counts(p); root = p;
        }
        ++length; total_ones += int(bit); return rank;
    }
    void insert(int k,bool bit) { (void)insert_rank(k,bit); }
    std::pair<bool,int> erase_rank(int k) {
        assert(0 <= k && k < size());
#if EEZ_BV_STATIC_INDEX
        read_index.reset();
#endif
        PathStep path[16]; int depth = 0, p = root, local = k, rank = 0; bool bit;
        while (p >= 0 && depth < 16) {
            const auto& a = pool[p]; int i = locate(a,local);
            path[depth++] = {p,i};
            if (i) { local -= a.sizes[i-1]; rank += a.ones[i-1]; }
            p = a.child[i]; prefetch(p);
        }
        bool empty;
        if (p >= 0) { rank = 0; empty = del(root,k,rank,bit); }
        else {
            empty = del(p,local,rank,bit);
            for (int d = depth-1; d >= 0; --d) {
                auto& a = pool[path[d].node]; int i = path[d].child;
                if (!empty) adjust(a,i,-1,-int(bit));
                else {
                    release(a.child[i]);
                    std::memmove(a.child+i,a.child+i+1,std::size_t(a.count-i-1)*sizeof(int));
                    empty = --a.count == 0;
                    if (!empty) inner_counts(path[d].node);
                }
            }
        }
        if (empty) { release(root); root = -1; }
        else while (root >= 0 && pool[root].count == 1) { int old = root; root = pool[old].child[0]; release(old); }
        --length; total_ones -= int(bit); return {bit,rank};
    }
    bool erase(int k) { return erase_rank(k).first; }
};


// Read-only 4-ary wavelet matrix, invalidated before any edit.
#if !defined(__BMI2__) || !defined(__x86_64__) || defined(EEZ_NO_SIMD)
namespace detail {
// For a byte mask with k selected positions there are just 2^k possible
// outputs. Store those outputs contiguously; the 256 rows total 3^8 bytes.
struct QuadByteDeposit {
    struct Row {std::uint16_t offset;std::uint8_t count,keep;};
    std::array<Row,256> row{};
    std::array<std::uint8_t,6561> bytes{};
    constexpr QuadByteDeposit(){
        int offset=0;
        for(unsigned m=0;m<256;++m){
            int count=0;for(unsigned r=m;r;r&=r-1)++count;
            unsigned limit=1u<<count;
            row[m]={std::uint16_t(offset),std::uint8_t(count),std::uint8_t(limit-1)};
            for(unsigned x=0;x<limit;++x){
                unsigned y=x,out=0;
                for(unsigned r=m;r;r&=r-1,y>>=1)out|=(r&-r)*(y&1);
                bytes[offset++]=std::uint8_t(out);
            }
        }
    }
    constexpr std::uint64_t deposit(std::uint64_t value,std::uint64_t mask)const noexcept{
        if(mask==0||mask==~std::uint64_t(0))return value&mask;
        std::uint64_t out=0;
        for(int i=0;i<64;i+=8){
            const auto& r=row[std::uint8_t(mask)];
            out|=std::uint64_t(bytes[r.offset+(std::uint8_t(value)&r.keep)])<<i;
            value>>=r.count;mask>>=8;
        }
        return out;
    }
};
inline constexpr QuadByteDeposit quad_byte_deposit;
}
#endif

namespace detail {
using EqualityWord=std::uint64_t;
inline constexpr EqualityWord equality_mask(int n){
    return n==64?~EqualityWord(0):(EqualityWord(1)<<n)-1;
}
inline EqualityWord equality_deposit(EqualityWord x,EqualityWord m){
#if defined(__BMI2__) && defined(__x86_64__) && !defined(EEZ_NO_SIMD)
    return _pdep_u64(x,m);
#else
    return quad_byte_deposit.deposit(x,m);
#endif
}
inline EqualityWord equality_read(const std::vector<EqualityWord>& words,int p,int width){
    assert(width>0);
    const int shift=p&63;
    EqualityWord x=words[p>>6]>>shift;
    if(shift&&width>64-shift)x|=words[(p>>6)+1]<<(64-shift);
    return x&equality_mask(width);
}
template<int Levels,class Project,class Visit,class Inverse,class Popcount>
std::vector<EqualityWord> equal_mask_reverse(int first,int last,Project&& project,Visit&& visit,
                                             Inverse&& inverse,Popcount&& pc){
    const int n=last-first;
    const auto words=[](int len){return (std::size_t(len)+63)/64;};
    std::array<int,Levels+1> left{},right{};
    left[0]=first;right[0]=last;
    for(int l=0;l<Levels;++l){
        if(left[l]==right[l])return std::vector<EqualityWord>(words(n));
        const auto range=project(l,left[l],right[l]);
        left[l+1]=range.first;right[l+1]=range.second;
    }
    int len=right.back()-left.back();
    if(!len)return std::vector<EqualityWord>(words(n));
    if(len==n){
        std::vector<EqualityWord> out(words(n),~EqualityWord(0));
        if(n&63)out.back()&=equality_mask(n&63);
        return out;
    }
    // A few isolated matches are faster to invert individually in a
    // long interval. Reuse the forward path; do not repeat any ranks.
    if(len<=16&&len<=n/512){
        std::vector<EqualityWord> out(words(n));
        for(int k=0;k<len;++k){
            int pos=left.back()+k;
            for(int level=Levels;level-->0;){
                if(right[level]-left[level]==right[level+1]-left[level+1])
                    pos+=left[level]-left[level+1];
                else pos=inverse(level,left[level],right[level],pos);
            }
            pos-=first;
            assert(0<=pos&&pos<n);
            out[pos>>6]|=EqualityWord(1)<<(pos&63);
        }
        return out;
    }
    std::vector<EqualityWord> current(words(len),~EqualityWord(0)),previous;
    if(len&63)current.back()&=equality_mask(len&63);
    for(int level=Levels;level-->0;){
        const int width=right[level]-left[level];
        if(width==len)continue; // All candidates survive; local order is unchanged.
        previous.assign(words(width),0);
        int source=0,dest=0;
        visit(level,left[level],right[level],[&](EqualityWord selected,int chunk){
            const EqualityWord active=equality_mask(chunk);
            selected&=active;
            if(selected){
                const int count=selected==active?chunk:pc(selected);
                const EqualityWord pick=equality_read(current,source,count);
                source+=count;
                if(pick){
                    const EqualityWord spread=selected==active?pick:
                        (pick==equality_mask(count)?selected:equality_deposit(pick,selected));
                    const int shift=dest&63;
                    previous[dest>>6]|=spread<<shift;
                    if(shift&&chunk>64-shift)previous[(dest>>6)+1]|=spread>>(64-shift);
                }
            }
            dest+=chunk;
        });
        assert(source==len&&dest==width);
        len=width;current.swap(previous);
    }
    return current;
}

struct PackedThresholdStep{int left,right,less;};
inline std::vector<EqualityWord> constant_position_mask(int len,bool value){
    std::vector<EqualityWord> result((std::size_t(len)+63)/64,value?~EqualityWord(0):0);
    if(value&&(len&63))result.back()&=equality_mask(len&63);
    return result;
}
template<int Levels,class Project,class Visit,class Popcount>
std::vector<EqualityWord> less_mask_reverse(int first,int last,Project&& project,Visit&& visit,
                                            Popcount&& pc){
    const auto words=[](int len){return (std::size_t(len)+63)/64;};
    std::array<int,Levels+1> left{},right{};
    std::array<int,Levels> lower{};
    left[0]=first;right[0]=last;
    int depth=0,total=0;
    for(;depth<Levels&&left[depth]<right[depth];++depth){
        const auto step=project(depth,left[depth],right[depth]);
        left[depth+1]=step.left;right[depth+1]=step.right;
        lower[depth]=step.less;total+=step.less;
    }
    const int size=last-first;
    if(total==0||total==size)return constant_position_mask(size,total!=0);
    int len=right[depth]-left[depth],ones=0;
    std::vector<EqualityWord> current,previous;
    // Exact equality at the terminal depth is not a strict predecessor.
    // An empty equal cohort still needs its prior layers lifted.
    while(depth-->0){
        const int width=right[depth]-left[depth];
        if(width==len)continue; // Every digit matches this step of the bound.
        const int next_ones=ones+lower[depth];
        if(next_ones==0||next_ones==width){
            current.clear();len=width;ones=next_ones;
            continue; // Keep a uniform child mask implicit until it mixes.
        }
        previous.assign(words(width),0);
        int source=0,dest=0;
        const bool read=0<ones&&ones<len;
        visit(depth,left[depth],right[depth],[&](EqualityWord eq,EqualityWord small,int chunk){
            const EqualityWord active=equality_mask(chunk);
            eq&=active;
            EqualityWord spread=small&active;
            if(read&&eq){
                const int count=eq==active?chunk:pc(eq);
                const EqualityWord pick=equality_read(current,source,count);
                source+=count;
                if(pick)spread|=eq==active?pick:
                    (pick==equality_mask(count)?eq:equality_deposit(pick,eq));
            }else if(ones)spread|=eq;
            const int shift=dest&63;
            previous[dest>>6]|=spread<<shift;
            if(shift&&chunk>64-shift)previous[(dest>>6)+1]|=spread>>(64-shift);
            dest+=chunk;
        });
        assert((!read||source==len)&&dest==width);
        len=width;ones=next_ones;current.swap(previous);
    }
    assert(ones==total&&len==size);
    return current;
}

// Undo a stable partition in original-position order. Each bucket is a
// consecutive segment of the next layer; consume that segment front-to-back.
template<class T>class WaveletInverse {
    using U=std::uint64_t;
    int n;
    U constant=0;
    std::vector<T> current,previous;
public:
    explicit WaveletInverse(int size):n(size){}
    void fixed(unsigned digit,int shift){constant|=U(digit)<<shift;}
    template<std::size_t R,class Visit>
    void scatter(std::array<int,R> start,int shift,const Visit& visit){
        previous.resize(n);int at=0;
        if(current.empty())visit([&](unsigned d){previous[at++]=T(U(d)<<shift);});
        else visit([&](unsigned d){previous[at++]=T(U(current[start[d]++])|(U(d)<<shift));});
        assert(at==n);current.swap(previous);
    }
    std::vector<T> finish(){
        if(current.empty())return std::vector<T>(std::size_t(n),T(constant));
        if(constant)for(T& x:current)x=T(U(x)|constant);
        return std::move(current);
    }
};
} // namespace detail

template<class T,int LOG> class QuadIndex {
    template<class,int> friend class DynamicWaveletMatrix;
    using U=std::uint64_t;
    static constexpr int LEVELS=(LOG+1)/2;
    struct Block { U low,high; int prefix[4]; };
    std::array<std::vector<Block>,LEVELS> data;
    std::array<std::array<int,4>,LEVELS> start,total;
    int n=0;
    std::array<int,LEVELS> uniform;
    static U mask(int k){return k==64?~U(0):(U(1)<<k)-1;}
    static int pc(U x){
#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) && !defined(__POPCNT__)
        // Stay inline on generic GCC x86-64, as in the mutable bitvector.
        x -= (x >> 1) & 0x5555555555555555ull;
        x = (x & 0x3333333333333333ull) + ((x >> 2) & 0x3333333333333333ull);
        x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0full;
        return int((x * 0x0101010101010101ull) >> 56);
#elif defined(__GNUC__) || defined(__clang__)
        return __builtin_popcountll(x);
#else
        int n=0;while(x){x&=x-1;++n;}return n;
#endif
    }
    static U matches(const Block& b,int c){return (c&1?b.low:~b.low)&(c&2?b.high:~b.high);}
    int rank(int level,int c,int k)const{
        if(uniform[level]>=0)return uniform[level]==c?k:0;
        if(k==n)return total[level][c];
        const auto& b=data[level][k>>6];return b.prefix[c]+pc(matches(b,c)&mask(k&63));
    }
    static void accumulate(std::array<int,4>& count,U low,U high,int valid){
        int lo=pc(low),hi=pc(high),both=pc(low&high);
        count[0]+=valid-lo-hi+both;count[1]+=lo-both;
        count[2]+=hi-both;count[3]+=both;
    }
    void finish(int level,bool single,const std::array<int,4>& count){
        total[level]=count;uniform[level]=-1;
        for(int c=0;c<4;++c)if(count[c]==n){
            uniform[level]=c;std::vector<Block>().swap(data[level]);break;
        }
        int sum=0;
        for(int j=0;j<4;++j){
            int c=single?j:((j&1)<<1)|(j>>1);
            start[level][c]=sum;sum+=count[c];
        }
    }
    int select_digit_in_blocks(int level,int c,int lo,int hi,int p)const{
        const int z=p-start[level][c];
        const auto& blocks=data[level];
        while(lo<hi){
            const int mid=lo+(hi-lo+1)/2;
            if(blocks[mid].prefix[c]<=z)lo=mid;else hi=mid-1;
        }
        const auto& w=blocks[lo];
        U bits=matches(w,c);
        if(std::size_t(lo)+1==blocks.size()&&(n&63))bits&=mask(n&63);
        return (lo<<6)+DynamicBitVector::select_word(bits,z-w.prefix[c]);
    }
    std::vector<U> equal_positions_packed(int first,int last,U value)const{
        const auto digit=[&](int level){return int((value>>(2*(LEVELS-1-level)))&3);};
        return detail::equal_mask_reverse<LEVELS>(first,last,
            [&](int level,int l,int r){
                const int c=digit(level),base=start[level][c];
                return std::pair<int,int>{base+rank(level,c,l),base+rank(level,c,r)};
            },
            [&](int level,int l,int r,const auto& emit){
                assert(uniform[level]<0); // Entirely uniform levels are skipped.
                const int c=digit(level);
                for(int i=l;i<r;){
                    const int len=std::min(64-(i&63),r-i);
                    emit(matches(data[level][i>>6],c)>>(i&63),len);
                    i+=len;
                }
            },
            [&](int level,int l,int r,int p){
                return select_digit_in_blocks(level,digit(level),l>>6,(r-1)>>6,p);
            },[](U x){return pc(x);});
    }
    std::vector<U> less_positions_packed(int first,int last,U bound)const{
        const auto digit=[&](int level){return int((bound>>(2*(LEVELS-1-level)))&3);};
        return detail::less_mask_reverse<LEVELS>(first,last,
            [&](int level,int l,int r){
                const int c=digit(level),base=start[level][c];
                const auto [a,al]=rank_less(level,c,l);
                const auto [b,bl]=rank_less(level,c,r);
                return detail::PackedThresholdStep{base+a,base+b,bl-al};
            },
            [&](int level,int l,int r,const auto& emit){
                assert(uniform[level]<0);
                const int c=digit(level);
                for(int i=l;i<r;){
                    const int shift=i&63,len=std::min(64-shift,r-i);
                    const auto& block=data[level][i>>6];
                    const U smaller=c==0?0:c==1?~(block.low|block.high):
                        c==2?~block.high:~(block.low&block.high);
                    emit(matches(block,c)>>shift,smaller>>shift,len);
                    i+=len;
                }
            },[](U x){return pc(x);});
    }
    // Only the original prepared partition order may be used for inverse
    // selection. Each nonuniform step either shifts an entire slice or
    // searches the digit's prefix counts within that slice's source blocks.
    // Keep the tracing buffer and its register pressure off other paths.
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((noinline))
#elif defined(_MSC_VER)
    __declspec(noinline)
#endif
    int select_value(T value,int l,int r,int k)const{
        struct Step {int level,lo,hi;};
        std::array<Step,LEVELS> path;
        const int original=l, initial=r-l;
        int depth=0,level=0;
        const auto digit=[&](int j){return int((U(value)>>(2*(LEVELS-j-1)))&3);};
        for(;level<LEVELS&&r-l>1;++level){
            const int c=digit(level),fixed=uniform[level];
            if(fixed>=0){if(fixed!=c)return -1;continue;}
            const int start_c=start[level][c],block=l>>6;
            int a,b;
            if(r<n&&block==(r>>6)){
                const auto& w=data[level][block];
                const U bits=matches(w,c);
                const int base=start_c+w.prefix[c];
                a=base+pc(bits&mask(l&63)); b=base+pc(bits&mask(r&63));
            }else{
                a=start_c+rank(level,c,l); b=start_c+rank(level,c,r);
            }
            if(k>=b-a)return -1;
            if(b-a==r-l)path[depth++]={level,l-a,-1};
            else path[depth++]={level,block,(r-1)>>6};
            l=a;r=b;
        }
        if(level<LEVELS){
            // When one candidate remains, confirm its suffix without then
            // unwinding any of the partitions visited for that check.
            int p=l;
            for(int j=level;j<LEVELS;++j){
                const int c=digit(j),fixed=uniform[j];
                if(fixed>=0){if(fixed!=c)return -1;continue;}
                const auto& w=data[j][p>>6];const int shift=p&63;
                const U bits=matches(w,c);
                if(((bits>>shift)&1)==0)return -1;
                if(j+1<LEVELS)p=start[j][c]+w.prefix[c]+pc(bits&mask(shift));
            }
        }
        if(r-l==initial)return original+k;
        int p=l+k;
        while(depth){
            const auto t=path[--depth];
            if(t.hi<0){p+=t.lo;continue;}
            const int c=digit(t.level), z=p-start[t.level][c];
            const auto& blocks=data[t.level];
            int lo=t.lo,hi=t.hi;
            while(lo<hi){
                const int mid=lo+(hi-lo+1)/2;
                if(blocks[mid].prefix[c]<=z)lo=mid;else hi=mid-1;
            }
            const auto& w=blocks[lo];
            U bits=matches(w,c);
            if(std::size_t(lo)+1==blocks.size()&&(n&63))bits&=mask(n&63);
            p=(lo<<6)+DynamicBitVector::select_word(bits,z-w.prefix[c]);
        }
        return p;
    }
public:
    QuadIndex(){uniform.fill(-1);}
    void append_uniform(int length,int binary_level,int digit){
        n=length;std::array<int,4> count{};
        count[digit]=n;finish((binary_level+1)/2,(LOG&1)&&binary_level==0,count);
    }
    // If one plane is constant, no inverse stable partition is needed to
    // combine the two levels. The nonconstant plane remains in original order.
    template<bool HIGH>void append_one_plane(const std::vector<U>& words,int length,int binary_level,int fixed){
        n=length;
        const bool single=(LOG&1)&&binary_level==0;
        const int level=(binary_level+1)/2;
        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);
        std::array<int,4> count{};
        for(int i=0;i<n;){
            const int valid=std::min(64,n-i);
            auto& b=blocks[i>>6];
            for(int c=0;c<4;++c)b.prefix[c]=count[c];
            const U w=words[i>>6]&mask(valid),other=fixed?mask(valid):0;
            if constexpr(HIGH){b.high=w;b.low=other;}
            else{b.high=other;b.low=w;}
            const int ones=pc(w),base=HIGH?fixed:2*fixed;
            count[base]+=valid-ones;count[base+(HIGH?2:1)]+=ones;
            i+=valid;
        }
        finish(level,single,count);
    }
    template<class Membership>
    void append_two_symbols(int length,int binary_level,int first,int second,Membership member){
        assert(first!=second);
        n=length;
        const bool single=(LOG&1)&&binary_level==0;
        const int level=(binary_level+1)/2;
        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);
        std::array<int,4> count{};
        for(int pos=0;pos<n;){
            const int valid=std::min(64,n-pos);
            auto& b=blocks[pos>>6];
            for(int c=0;c<4;++c)b.prefix[c]=count[c];
            const U y=member(pos,valid),x=mask(valid)^y;
            b.low=(first&1?x:0)|(second&1?y:0);
            b.high=(first&2?x:0)|(second&2?y:0);
            int ones=pc(y);count[first]+=valid-ones;count[second]+=ones;
            pos+=valid;
        }
        finish(level,single,count);
    }
    // The binary builder orders each pair's buckets 0,2,1,3.
    void append(const std::vector<T>& cur,int binary_level){
        bool single=(LOG&1)&&binary_level==0;
        if(!single && ((LOG-binary_level)&1))return;
        n=int(cur.size());int level=(binary_level+1)/2;uniform[level]=-1;
        int shift=2*(LEVELS-level-1);
        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);
        std::array<int,4> count{};
        for(int i=0;i<n;){
            auto& b=blocks[i>>6];b.low=b.high=0;
            for(int c=0;c<4;++c)b.prefix[c]=count[c];
            int end=i+std::min(64,n-i),j=i;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
            if constexpr(sizeof(T)==4){
                auto sh=_mm256_set1_epi32(shift),one=_mm256_set1_epi32(1);
                for(;end-j>=8;j+=8){
                    auto v=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(cur.data()+j));v=_mm256_srlv_epi32(v,sh);
                    auto lo=_mm256_cmpeq_epi32(_mm256_and_si256(v,one),one);
                    auto hi=_mm256_cmpeq_epi32(_mm256_and_si256(_mm256_srli_epi32(v,1),one),one);
                    b.low|=U(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(lo))))<<(j-i);
                    b.high|=U(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(hi))))<<(j-i);
                }
            }
#endif
            for(;j<end;++j){int c=int((U(cur[j])>>shift)&3);b.low|=U(c&1)<<(j-i);b.high|=U(c>>1)<<(j-i);}
            accumulate(count,b.low,b.high,end-i);
            i=end;
        }
        finish(level,single,count);
    }
    std::array<int,4> append_planes(const std::vector<U>& high,const std::vector<U>& low,
                                    int length,int binary_level){
        n=length;int level=(binary_level+1)/2;
        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);
        std::array<int,4> count{};
        for(int pos=0;pos<n;){
            const int valid=std::min(64,n-pos);
            auto& b=blocks[pos>>6];
            for(int c=0;c<4;++c)b.prefix[c]=count[c];
            b.high=high[pos>>6]&mask(valid);
            b.low=low[pos>>6]&mask(valid);
            accumulate(count,b.low,b.high,valid);
            pos+=valid;
        }
        finish(level,false,count);
        return count;
    }
    static U take(const std::vector<U>& words,int pos,int count){
        if(!count)return 0;
        int shift=pos&63;U value=words[std::size_t(pos)/64]>>shift;
        if(shift&&count>64-shift)value|=words[std::size_t(pos)/64+1]<<(64-shift);
        return value&mask(count);
    }
    static U deposit(U value,U positions){
#if defined(__BMI2__) && defined(__x86_64__) && !defined(EEZ_NO_SIMD)
        return _pdep_u64(value,positions);
#else
        return detail::quad_byte_deposit.deposit(value,positions);
#endif
    }
    void append_binary(const std::vector<U>& high,const std::vector<U>& low,int length,int binary_level,int zeros){
        if((LOG&1)&&binary_level==0){
            append_one_plane<false>(high,length,binary_level,0);
            return;
        }
        n=length;int level=(binary_level+1)/2;uniform[level]=-1;
        auto& blocks=data[level];blocks.resize((std::size_t(n)+63)/64);
        std::array<int,4> count{};int zp=0,op=zeros;
        for(int i=0;i<n;){
            int valid=std::min(64,n-i);auto& b=blocks[i>>6];
            for(int c=0;c<4;++c)b.prefix[c]=count[c];
            b.high=high[i>>6]&mask(valid);int ones=pc(b.high),zero=valid-ones;
            b.low=deposit(take(low,zp,zero),~b.high&mask(valid))|deposit(take(low,op,ones),b.high);
            zp+=zero;op+=ones;
            accumulate(count,b.low,b.high,valid);
            i+=valid;
        }
        finish(level,false,count);
    }
    int less_rank(int level,int c,int k)const{
        if(uniform[level]>=0)return uniform[level]<c?k:0;
        if(!c)return 0;
        if(c==1)return rank(level,0,k);
        if(c==3)return k-rank(level,3,k);
        if(k==n)return total[level][0]+total[level][1];
        const auto& b=data[level][k>>6];return b.prefix[0]+b.prefix[1]+pc(~b.high&mask(k&63));
    }
    T access(int k)const{
        U value=0;
        for(int level=0;level<LEVELS;++level){
            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}
            const auto& b=data[level][k>>6];int shift=k&63;
            int c=int((b.low>>shift)&1)|int(((b.high>>shift)&1)<<1);
            value=(value<<2)|U(c);k=start[level][c]+b.prefix[c]+pc(matches(b,c)&mask(shift));
        }
        return T(value);
    }
    void access_many(const int* ix,std::size_t count,T* output)const{
        for(std::size_t base=0;base<count;base+=8){
            int size=int(std::min<std::size_t>(8,count-base));int pos[8];U values[8]{};
            for(int j=0;j<size;++j){assert(ix[base+j]>=0&&ix[base+j]<n);pos[j]=ix[base+j];}
            for(int level=0;level<LEVELS;++level)for(int j=0;j<size;++j){
                if(uniform[level]>=0){values[j]=(values[j]<<2)|U(uniform[level]);continue;}
                int k=pos[j],shift=k&63;const auto& b=data[level][k>>6];
                int c=int((b.low>>shift)&1)|int(((b.high>>shift)&1)<<1);
                values[j]=(values[j]<<2)|U(c);pos[j]=start[level][c]+b.prefix[c]+pc(matches(b,c)&mask(shift));
            }
            for(int j=0;j<size;++j)output[base+j]=T(values[j]);
        }
    }
    int equal(T value,int l,int r)const{
        for(int level=0;level<LEVELS&&l<r;++level){int c=int((U(value)>>(2*(LEVELS-level-1)))&3);l=start[level][c]+rank(level,c,l);r=start[level][c]+rank(level,c,r);}
        return r-l;
    }
    std::pair<int,int> rank_less(int level,int c,int k)const{
        if(uniform[level]>=0)return {uniform[level]==c?k:0,uniform[level]<c?k:0};
        if(k==n){int less=0;for(int j=0;j<c;++j)less+=total[level][j];return {total[level][c],less};}
        const auto& b=data[level][k>>6];U m=mask(k&63);
        int equal=b.prefix[c]+pc(matches(b,c)&m);
        if(c==0)return {equal,0};
        if(c==3)return {equal,k-equal};
        int less=c==1?b.prefix[0]+pc(~(b.high|b.low)&m):b.prefix[0]+b.prefix[1]+pc(~b.high&m);
        return {equal,less};
    }
    T extreme(int level,int l,int r,U value,bool maximum)const{
        for(;level<LEVELS;++level){
            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}
            int c=maximum?3:0,nl=0,nr=0;
            for(;;){nl=rank(level,c,l);nr=rank(level,c,r);if(nl<nr)break;c+=maximum?-1:1;}
            value=(value<<2)|U(c);l=start[level][c]+nl;r=start[level][c]+nr;
        }
        return T(value);
    }
    template<bool PREV,bool NEXT>std::pair<std::optional<T>,std::optional<T>> neighbors(T x,int l,int r)const{
        struct Candidate{int level=-1,l=0,r=0;U prefix=0;};Candidate prev,next;U value=0;
        std::pair<std::optional<T>,std::optional<T>> result;
        for(int level=0;level<LEVELS&&l<r;++level){
            int c=int((U(x)>>(2*(LEVELS-level-1)))&3);
            if constexpr(PREV)for(int d=c-1;d>=0;--d){int a=rank(level,d,l),b=rank(level,d,r);if(a<b){prev={level+1,start[level][d]+a,start[level][d]+b,(value<<2)|U(d)};break;}}
            if constexpr(NEXT)for(int d=c+1;d<4;++d){int a=rank(level,d,l),b=rank(level,d,r);if(a<b){next={level+1,start[level][d]+a,start[level][d]+b,(value<<2)|U(d)};break;}}
            value=(value<<2)|U(c);l=start[level][c]+rank(level,c,l);r=start[level][c]+rank(level,c,r);
        }
        if constexpr(PREV)if(prev.level>=0)result.first=extreme(prev.level,prev.l,prev.r,prev.prefix,true);
        if constexpr(NEXT){if(l<r)result.second=x;else if(next.level>=0)result.second=extreme(next.level,next.l,next.r,next.prefix,false);}
        return result;
    }
    int less_from(U value,int l,int r,int level,int answer)const{
        for(;level<LEVELS&&l<r;++level){
            int c=int((value>>(2*(LEVELS-level-1)))&3);
            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;
            l=start[level][c]+a.first;r=start[level][c]+b.first;
        }
        return answer;
    }
    int less(T value,int l,int r)const{
        int answer=0;
        for(int level=0;level<LEVELS&&l<r;++level){
            int c=int((U(value)>>(2*(LEVELS-level-1)))&3);
            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;
            l=start[level][c]+a.first;r=start[level][c]+b.first;
        }
        return answer;
    }
    // Continue together while both bounds choose the same radix-4 bucket.
    // At divergence the two suffixes each see only their own bucket.
    std::pair<int,int> less_pair(T lower,T upper,int l,int r)const{
        U lo=U(lower),hi=U(upper);int common=0;
        for(int level=0;level<LEVELS&&l<r;++level){
            int shift=2*(LEVELS-level-1);
            int a=int((lo>>shift)&3),b=int((hi>>shift)&3);
            if(int d=uniform[level];d>=0){
                if(a==b){
                    if(d!=a){int ans=common+(d<a?r-l:0);return {ans,ans};}
                    continue;
                }
                int width=r-l;
                if(d<a)return {common+width,common+width};
                if(d==a)return {less_from(lo,l,r,level+1,common),common+width};
                if(d<b)return {common,common+width};
                if(d==b)return {common,less_from(hi,l,r,level+1,common)};
                return {common,common};
            }
            auto al=rank_less(level,a,l),ar=rank_less(level,a,r);
            int before_a=common+(ar.second-al.second);
            int a_start=start[level][a];
            if(a==b){
                common=before_a;l=a_start+al.first;r=a_start+ar.first;
                continue;
            }
            auto bl=rank_less(level,b,l),br=rank_less(level,b,r);
            int before_b=common+(br.second-bl.second);
            int b_start=start[level][b];
            return {less_from(lo,a_start+al.first,a_start+ar.first,level+1,before_a),
                    less_from(hi,b_start+bl.first,b_start+br.first,level+1,before_b)};
        }
        return {common,common};
    }
    // Shared-prefix contributions cancel in a two-bound frequency. At
    // divergence take the upper piece of digit a, all intervening digits,
    // and the lower piece of digit b (numeric, not packed, digit order).
    int between(T lower,T upper,int l,int r)const{
        U lo=U(lower),hi=U(upper);
        for(int level=0;level<LEVELS&&l<r;++level){
            int shift=2*(LEVELS-level-1);
            int a=int((lo>>shift)&3),b=int((hi>>shift)&3);
            if(int d=uniform[level];d>=0){
                if(d<a||d>b)return 0;
                if(a==b)continue;
                if(d==a)return (r-l)-less_from(lo,l,r,level+1,0);
                if(d==b)return less_from(hi,l,r,level+1,0);
                return r-l;
            }
            int al=rank(level,a,l),ar=rank(level,a,r),sa=start[level][a];
            if(a==b){l=sa+al;r=sa+ar;continue;}
            int bl=rank(level,b,l),br=rank(level,b,r),sb=start[level][b];
            int inside=ar-al;
            if(b-a==2)inside+=rank(level,a+1,r)-rank(level,a+1,l);
            if(b-a==3)inside=(r-l)-(br-bl);
            return inside-less_from(lo,sa+al,sa+ar,level+1,0)
                         +less_from(hi,sb+bl,sb+br,level+1,0);
        }
        return 0;
    }
    std::pair<int,int> less_equal(T value,int l,int r)const{
        int answer=0;
        for(int level=0;level<LEVELS&&l<r;++level){
            int c=int((U(value)>>(2*(LEVELS-level-1)))&3);
            auto a=rank_less(level,c,l),b=rank_less(level,c,r);answer+=b.second-a.second;
            l=start[level][c]+a.first;r=start[level][c]+b.first;
        }
        return {answer,r-l};
    }
    std::vector<T> to_vector()const{
        if(!n)return {};
        detail::WaveletInverse<T> result(n);
        for(int level=LEVELS-1;level>=0;--level){
            const int shift=2*(LEVELS-1-level);
            if(uniform[level]>=0){result.fixed(unsigned(uniform[level]),shift);continue;}
            result.scatter(start[level],shift,[&](const auto& put){
                for(int pos=0;pos<n;){
                    const auto& block=data[level][pos>>6];
                    U lo=block.low,hi=block.high;
                    const int width=std::min(64,n-pos);
                    for(int j=0;j<width;++j){put(unsigned((lo&1)|((hi&1)<<1)));lo>>=1;hi>>=1;}
                    pos+=width;
                }
            });
        }
        return result.finish();
    }
    struct Result {T value;int less,equal;};
    Result kth(int l,int r,int k)const{
        U value=0;int less=0;
        for(int level=0;level<LEVELS;++level){
            if(uniform[level]>=0){value=(value<<2)|U(uniform[level]);continue;}
            int hl=less_rank(level,2,l),hr=less_rank(level,2,r),zeros=hr-hl,c;
            int nl,nr;
            if(k<zeros){
                int zl=rank(level,0,l),zr=rank(level,0,r),z=zr-zl;
                if(k<z){c=0;nl=zl;nr=zr;}else{c=1;k-=z;less+=z;nl=hl-zl;nr=hr-zr;}
            }else{
                k-=zeros;less+=zeros;int zl=rank(level,2,l),zr=rank(level,2,r),z=zr-zl;
                if(k<z){c=2;nl=zl;nr=zr;}else{c=3;k-=z;less+=z;nl=l-hl-zl;nr=r-hr-zr;}
            }
            value=(value<<2)|U(c);l=start[level][c]+nl;r=start[level][c]+nr;
        }
        return {T(value),less,r-l};
    }
};

namespace detail {
// The order at a binary stage is full prefix groups in bit-reversed
// prefix order, with at most one shorter prefix group. Cut out its missing
// suffix by delaying the periodic stream after its last real position.
struct WaveletIotaPlane {
    using Word=std::uint64_t;
    int boundary, removed;

    static WaveletIotaPlane make(int n,int shift,Word preceding){
        if(shift>=31)return {n,0}; // Higher prefixes are all zero with int-sized n.
        const Word group=Word(1)<<(shift+1), tail=Word(n)&(group-1);
        return tail?WaveletIotaPlane{int(preceding*group+tail),int(tail)}
                   :WaveletIotaPlane{n,0};
    }

    static int zeros(int n,int shift){
        if(shift>=31)return n;
        const Word half=Word(1)<<shift;
        return int((Word(n)>>(shift+1))*half+std::min(Word(n)&(2*half-1),half));
    }

    static constexpr Word mask(int len){
        return len==64?~Word(0):(Word(1)<<len)-1;
    }
    static Word bits(Word start,int len,int shift){
        if(shift<6){
            constexpr Word pattern[]={
                0xaaaaaaaaaaaaaaaaULL,0xccccccccccccccccULL,0xf0f0f0f0f0f0f0f0ULL,
                0xff00ff00ff00ff00ULL,0xffff0000ffff0000ULL,0xffffffff00000000ULL
            };
            const int offset=int(start&63);
            const Word p=pattern[shift];
            return (offset?((p>>offset)|(p<<(64-offset))):p)&mask(len);
        }
        const Word half=Word(1)<<shift;
        const Word before=mask(int(std::min(Word(len),half-(start&(half-1)))));
        return start&half?before:mask(len)^before;
    }
    void emit(std::vector<Word>& out,int n,int shift)const{
        const int prefix_words=boundary>>6;
        for(int i=0;i<prefix_words;++i)out[i]=bits(Word(i)*64,64,shift);
        int p=prefix_words*64;
        if(p<boundary){
            const int a=boundary-p,len=std::min(64,n-p);
            Word w=bits(Word(p),a,shift);
            if(a<len)w|=bits(Word(boundary-removed),len-a,shift)<<a;
            out[p>>6]=w;
            p+=len;
        }
        for(;p<n;){
            const int len=std::min(64,n-p);
            out[p>>6]=bits(Word(p-removed),len,shift);
            p+=len;
        }
    }
};
}

template<class T=int,int LOG=std::numeric_limits<T>::digits>
class DynamicWaveletMatrix{
    std::optional<QuadIndex<T,LOG>> quad;
    bool quad_valid=false;
    void invalidate_quad(){quad_valid=false;if constexpr(!EEZ_QUAD_RETAIN)quad.reset();}
public:
    struct Counts { int less,equal,greater; };
    struct Quantile { T value; int less,equal; };
    struct Neighbors { std::optional<T> previous,next; };
private:
    static_assert(std::is_integral_v<T>);
    static_assert(!std::is_same_v<T,bool>);
    static_assert(1<=LOG&&LOG<=64);

    using U=std::make_unsigned_t<T>;
    using u64=std::uint64_t;

    std::array<DynamicBitVector,LOG> bv;
    std::array<int,LOG> mid{};
    int n=0;

    static bool negative(T x){
        if constexpr(std::is_signed_v<T>)return x<0;
        else return false;
    }
    static u64 as_u64(T x){
        return (u64)(U)x;
    }
    static bool valid_value(T x){
        if(negative(x))return false;
        if constexpr(LOG==64)return true;
        else return as_u64(x)<(u64(1)<<LOG);
    }
    static bool bit(u64 x,int level){
        return (x>>(LOG-1-level))&1;
    }
    void range_check([[maybe_unused]] int l,[[maybe_unused]] int r)const{
        assert(0<=l&&l<=r&&r<=n);
    }
    int less_suffix(int level,int l,int r,u64 v,int ans)const{
        for(;level<LOG&&l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            if(bit(v,level)){ans+=(r-l)-(orr-ol);l=mid[level]+ol;r=mid[level]+orr;}
            else{l-=ol;r-=orr;}
        }
        return ans;
    }
    T extreme_suffix(int level,int l,int r,u64 value,bool maximum)const{
        for(;level<LOG;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            int zeros=(r-l)-(orr-ol);
            bool b=maximum?(orr>ol):(zeros==0);
            if(b){value|=u64(1)<<(LOG-1-level);l=mid[level]+ol;r=mid[level]+orr;}
            else{l-=ol;r-=orr;}
        }
        return T(value);
    }
    template<bool PREV,bool NEXT>
    Neighbors neighbors_impl(int l,int r,T x)const{
        range_check(l,r);Neighbors result{};if(l==r)return result;
        if(quad_valid){
            if(negative(x)){if constexpr(NEXT)result.next=quad->extreme(0,l,r,0,false);return result;}
            if(!valid_value(x)){if constexpr(PREV)result.previous=quad->extreme(0,l,r,0,true);return result;}
            auto q=quad->template neighbors<PREV,NEXT>(x,l,r);return {q.first,q.second};
        }

        if(negative(x)){if constexpr(NEXT)result.next=extreme_suffix(0,l,r,0,false);return result;}
        if(!valid_value(x)){if constexpr(PREV)result.previous=extreme_suffix(0,l,r,0,true);return result;}
        struct Candidate{int level=-1,l=0,r=0;u64 value=0;};
        Candidate prev,next;u64 prefix=0,v=as_u64(x);
        for(int level=0;level<LOG&&l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            int zl=l-ol,zr=r-orr;u64 m=u64(1)<<(LOG-1-level);
            if(bit(v,level)){
                if constexpr(PREV)if(zl<zr)prev={level+1,zl,zr,prefix};
                prefix|=m;l=mid[level]+ol;r=mid[level]+orr;
            }else{
                if constexpr(NEXT)if(ol<orr)next={level+1,mid[level]+ol,mid[level]+orr,prefix|m};
                l=zl;r=zr;
            }
        }
        if constexpr(PREV)if(prev.level>=0)result.previous=extreme_suffix(prev.level,prev.l,prev.r,prev.value,true);
        if constexpr(NEXT){
            if(l<r)result.next=x;
            else if(next.level>=0)result.next=extreme_suffix(next.level,next.l,next.r,next.value,false);
        }
        return result;
    }

public:
    using value_type=T;

    DynamicWaveletMatrix()=default;
    explicit DynamicWaveletMatrix(const std::vector<T>& a){build(a);}

    int size()const{return n;}
    bool empty()const{return n==0;}

    void clear(){
        quad.reset();quad_valid=false; n=0;
        mid.fill(0);
        for(auto& b:bv)b.clear();
    }
    // Rebuild read-only rank indexes after a batch of edits. Any later edit
    // invalidates its affected layers automatically; all existing APIs remain usable.
    void prepare_queries(){ if(quad_valid)return;for(auto& b:bv)b.prepare_queries(); }
    // Rebuild directly from binary levels; no value-array reconstruction.
    void prepare_quad_queries(){
        if constexpr(!EEZ_WM_QUAD_INDEX)return;
        if(quad_valid)return;
        if(!quad)quad.emplace();
        auto& index=*quad;
        for(int level=0;level<LOG;){
            const bool single=(LOG&1)&&level==0;
            int hi=mid[level]==0?1:mid[level]==n?0:-1;
            if(single){
                if(hi>=0)index.append_uniform(n,level,hi);
                else index.template append_one_plane<false>(bv[level].export_packed(),n,level,0);
            }else if constexpr(LOG>1){
                int lo=mid[level+1]==0?1:mid[level+1]==n?0:-1;
                if(hi>=0&&lo>=0)index.append_uniform(n,level,(hi<<1)|lo);
                else if(hi>=0)index.template append_one_plane<false>(bv[level+1].export_packed(),n,level,hi);
                else if(lo>=0)index.template append_one_plane<true>(bv[level].export_packed(),n,level,lo);
                else index.append_binary(bv[level].export_packed(),bv[level+1].export_packed(),n,level,mid[level]);
            }
            level+=single?1:2;
        }
        quad_valid=true;
        for(auto& b:bv)b.discard_query_index();
    }
    void reserve(int m){
        for(auto& b:bv)b.reserve(m);
    }
private:
    void build_two_values(const std::vector<T>& a,u64 first,u64 second,int second_count){
        const auto words_count=(std::size_t(n)+63)/64;
        std::vector<u64> input_second(words_count),packed(words_count);
        const int first_count=n-second_count;
        auto mask=[](int bits){return bits==64?~u64(0):(u64(1)<<bits)-1;};
        for(int pos=0;pos<n;){
            int len=std::min(64,n-pos);u64 word=0;
            for(int j=0;j<len;++j)word|=u64(as_u64(a[pos+j])==second)<<j;
            input_second[pos>>6]=word;pos+=len;
        }
        bool grouped=false,second_first=false;
        auto member=[&](int pos,int len)->u64{
            if(!grouped)return input_second[pos>>6];
            if(second_first)return mask(std::clamp(second_count-pos,0,len));
            return mask(len)^mask(std::clamp(first_count-pos,0,len));
        };
        // After the first distinguishing bit, the sequence consists of two
        // contiguous runs. Every later partition keeps or swaps those runs.
        for(int level=0;level<LOG;++level){
            const bool b0=bit(first,level),b1=bit(second,level);
            if(quad){
                const bool single=(LOG&1)&&level==0;
                if(single||((LOG-level)&1)==0){
                    const int shift=LOG-level-(single?1:2),digit_mask=single?1:3;
                    const int x=int((first>>shift)&digit_mask),y=int((second>>shift)&digit_mask);
                    if(x==y)quad->append_uniform(n,level,x);
                    else quad->append_two_symbols(n,level,x,y,member);
                }
            }
            for(int pos=0;pos<n;){
                int len=std::min(64,n-pos);const u64 valid=mask(len);
                if(b0==b1)packed[pos>>6]=b0?valid:0;
                else{
                    u64 y=member(pos,len);
                    packed[pos>>6]=b1?y:valid^y;
                }
                pos+=len;
            }
            bv[level].build_packed(packed,n,!quad);
            mid[level]=(b0?0:first_count)+(b1?0:second_count);
            if(b0!=b1){grouped=true;second_first=!b1;}
        }
        quad_valid=bool(quad);
    }

    bool try_build_few_values(const std::vector<T>& a){
        if(n<4096)return false;
        constexpr int D=8;
        int groups=0;
        std::array<u64,D> symbol{};
        std::array<int,D> freq{};
        auto observe=[&](u64 x){
            for(int d=0;d<groups;++d){
                const u64 diff=symbol[d]^x;
                if(!diff)return d;
                // Coinciding after removing eight low bits leaves fewer
                // than eight eligible tail levels even if no more symbols occur.
                if(diff<256)return -1;
            }
            if(groups==D)return -1;
            symbol[groups]=x;return groups++;
        };
        // Reject a large alphabet without examining or allocating the full input.
        for(std::size_t j=0;j<24;++j)
            if(observe(as_u64(a[std::uint64_t(j)*(a.size()-1)/23]))<0)return false;
        if(groups<3)return false;
#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
        if constexpr(sizeof(T)==4||sizeof(T)==8){
            // Validate long nearly-small alphabets before allocating a code
            // array. Handle previously unseen symbols only in unmatched blocks.
            if(n>=16384){
                constexpr int lanes=32/sizeof(T);
                __m256i broadcast[D];
                auto refresh=[&]{
                    for(int d=0;d<groups;++d){
                        if constexpr(sizeof(T)==8){
                            std::int64_t x;std::memcpy(&x,&symbol[d],sizeof(x));
                            broadcast[d]=_mm256_set1_epi64x(x);
                        }else{
                            const std::uint32_t value=std::uint32_t(symbol[d]);
                            std::int32_t x;std::memcpy(&x,&value,sizeof(x));
                            broadcast[d]=_mm256_set1_epi32(x);
                        }
                    }
                };
                refresh();
                int i=0;
                for(;n-i>=lanes;i+=lanes){
                    const auto x=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a.data()+i));
                    __m256i matching=_mm256_setzero_si256();
                    for(int d=0;d<groups;++d){
                        if constexpr(sizeof(T)==8)matching=_mm256_or_si256(matching,_mm256_cmpeq_epi64(x,broadcast[d]));
                        else matching=_mm256_or_si256(matching,_mm256_cmpeq_epi32(x,broadcast[d]));
                    }
                    if(_mm256_movemask_epi8(matching)!=-1){
                        for(int j=0;j<lanes;++j)if(observe(as_u64(a[i+j]))<0)return false;
                        refresh();
                    }
                }
                for(;i<n;++i)if(observe(as_u64(a[i]))<0)return false;
            }
        }
#endif
        std::vector<std::uint8_t> codes(a.size());
        for(int i=0;i<n;++i){
            int d=observe(as_u64(a[i]));
            if(d<0)return false;
            codes[i]=std::uint8_t(d);++freq[d];
        }
        if(groups<3)return false;
        int tail=LOG;
        u64 varying=0;
        for(int d=0;d<groups;++d){
            varying|=symbol[0]^symbol[d];
            for(int e=0;e<d;++e){
                u64 diff=symbol[d]^symbol[e];
                int shift=0;
                for(;diff>>1;diff>>=1)++shift;
                tail=std::min(tail,shift);
            }
        }
        auto mask=[](int bits){return bits==64?~u64(0):(u64(1)<<bits)-1;};
        u64 suffix=varying&mask(tail);
        int varying_tail=0;
        for(;suffix;suffix&=suffix-1)++varying_tail;
        if(varying_tail<8)return false;
        const int split_level=LOG-tail;
        const auto blocks=(std::size_t(n)+63)/64;
        std::vector<std::uint8_t> next(a.size());
        std::vector<u64> words(blocks),low(quad?blocks:0);
        std::array<std::array<int,2>,LOG> counts{};
        for(int level=0;level<LOG;++level)
            for(int d=0;d<groups;++d)counts[level][bit(symbol[d],level)]+=freq[d];

        std::array<std::uint8_t,D> order{};
        auto emit=[&](int level,std::vector<u64>& dst,bool runs){
            if(!counts[level][0]||!counts[level][1]){
                std::fill(dst.begin(),dst.end(),counts[level][0]?0:~u64(0));return;
            }
            if(!runs){
                for(int i=0;i<n;){
                    int length=std::min(64,n-i);u64 word=0;
                    for(int j=0;j<length;++j)word|=u64(bit(symbol[codes[i+j]],level))<<j;
                    dst[i>>6]=word;i+=length;
                }
            }else{
                std::fill(dst.begin(),dst.end(),0);
                int l=0;
                for(int j=0;j<groups;++j){
                    int d=order[j],r=l+freq[d];
                    if(bit(symbol[d],level)){
                        int first=l>>6,last=(r-1)>>6;
                        u64 lo=~mask(l&63),hi=mask(((r-1)&63)+1);
                        if(first==last)dst[first]|=lo&hi;
                        else{
                            dst[first]|=lo;
                            std::fill(dst.begin()+first+1,dst.begin()+last,~u64(0));
                            dst[last]|=hi;
                        }
                    }
                    l=r;
                }
            }
        };

        for(int level=0;level<LOG;++level){
            const bool runs=level>=split_level;
            emit(level,words,runs);
            if(quad){
                const bool single=(LOG&1)&&level==0;
                if(single){
                    if(!counts[level][0]||!counts[level][1])quad->append_uniform(n,level,!counts[level][0]);
                    else quad->template append_one_plane<false>(words,n,level,0);
                }else if constexpr(LOG>1){
                    if(((LOG-level)&1)==0&&level+1<LOG){
                        const bool hi_fixed=!counts[level][0]||!counts[level][1];
                        const bool lo_fixed=!counts[level+1][0]||!counts[level+1][1];
                        const int hi=!counts[level][0],lo=!counts[level+1][0];
                        if(hi_fixed&&lo_fixed)quad->append_uniform(n,level,hi*2+lo);
                        else if(lo_fixed)quad->template append_one_plane<true>(words,n,level,lo);
                        else{
                            emit(level+1,low,runs);
                            if(hi_fixed)quad->template append_one_plane<false>(low,n,level,hi);
                            else quad->append_planes(words,low,n,level);
                        }
                    }
                }
            }
            bv[level].build_packed(words,n,!quad);
            int zero=mid[level]=counts[level][0];
            if(zero&&zero!=n){
                if(runs){
                    auto old=order;int k=0;
                    for(int bit_value=0;bit_value<2;++bit_value)
                        for(int j=0;j<groups;++j)
                            if(bit(symbol[old[j]],level)==bool(bit_value))order[k++]=old[j];
                }else{
                    int l=0,r=zero;
                    for(auto d:codes)if(bit(symbol[d],level))next[r++]=d;else next[l++]=d;
                    codes.swap(next);
                }
            }
            if(level+1==split_level){
                int i=0;
                for(int j=0;j<groups;++j){
                    const auto d=codes[i];order[j]=d;i+=freq[d];
                }
                assert(i==n);
            }
        }
        quad_valid=bool(quad);
        return true;
    }

    template<bool HAS_CONSTANT>void build_levels(const std::vector<T>& a,u64 first,u64 varying){
        // For all-varying data, compile out the constant-layer checks in the
        // original packing and stable partition loops.
        std::array<std::vector<u64>,HAS_CONSTANT?2:0> constant_words;
        auto build_uniform=[&](int level){
            if(bit(varying,level))return false;
            bool b=bit(first,level);
            auto& words=constant_words[b];
            if(words.empty()&&n)words.assign((std::size_t(n)+63)/64,b?~u64(0):u64(0));
            bv[level].build_packed(words,n,!quad);
            mid[level]=b?0:n;
            return true;
        };
        auto build_quad_level=[&](const std::vector<T>& cur,int level){
            if(!quad)return;
            const bool single=(LOG&1)&&level==0;
            if(!single&&((LOG-level)&1))return;
            int shift=LOG-level-(single?1:2);
            u64 mask=single?1:3;
            if(((varying>>shift)&mask)==0)quad->append_uniform(n,level,int((u64(first)>>shift)&mask));
            else quad->append(cur,level);
        };
        int last_varying=LOG-1;
        if constexpr(HAS_CONSTANT){
            if(!varying){
                for(int level=0;level<LOG;++level){build_quad_level(a,level);build_uniform(level);}
                quad_valid=bool(quad);return;
            }
            for(u64 tail=varying;!(tail&1);tail>>=1)--last_varying;
        }

#if defined(__AVX2__) && !defined(EEZ_NO_SIMD)
        // Extract 8 x 32-bit or 4 x 64-bit values per vector directly into
        // packed leaves, avoiding the intermediate byte-per-bit array.
        if constexpr(sizeof(T)==4 || sizeof(T)==8) {
            std::vector<T> cur=a,nxt(n);
            std::vector<u64> packed((std::size_t(n)+63)/64);
#if defined(__BMI2__) && defined(__x86_64__)
            std::vector<u64> low_original,low_binary;
            auto append_bits=[](std::vector<u64>& out,int pos,u64 word,int count){
                if(!count)return;
                int offset=pos&63;
                out[std::size_t(pos)/64]|=word<<offset;
                if(offset&&count>64-offset)out[std::size_t(pos)/64+1]|=word>>(64-offset);
            };
#endif
            for(int level=0;level<LOG;++level){
#if defined(__BMI2__) && defined(__x86_64__)
                // Build both binary slices and their four-way read index from
                // the same two original-order planes. The second binary slice
                // is stable by the high bit; PEXT packs either high-bit cohort.
                if constexpr(LOG>=2)
                if(quad&&n>=1024&&level+1<LOG&&((LOG-level)&1)==0
                   &&(!HAS_CONSTANT||(bit(varying,level)&&bit(varying,level+1)))){
                    low_original.resize(packed.size());
                    low_binary.assign(packed.size(),0);
                    const int digit_shift=LOG-level-2;
                    const auto shift=_mm_cvtsi32_si128(digit_shift);
                    for(int pos=0;pos<n;){
                        int len=std::min(64,n-pos),j=0;u64 high=0,low=0;
                        if constexpr(sizeof(T)==4){
                            for(;j+8<=len;j+=8){
                                auto v=_mm256_srl_epi32(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(cur.data()+pos+j)),shift);
                                auto lo=_mm256_slli_epi32(v,31),hi=_mm256_slli_epi32(v,30);
                                low|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(lo))))<<j;
                                high|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(hi))))<<j;
                            }
                        }else{
                            for(;j+4<=len;j+=4){
                                auto v=_mm256_srl_epi64(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(cur.data()+pos+j)),shift);
                                auto lo=_mm256_slli_epi64(v,63),hi=_mm256_slli_epi64(v,62);
                                low|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(lo))))<<j;
                                high|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(hi))))<<j;
                            }
                        }
                        for(;j<len;++j){
                            u64 c=(as_u64(cur[pos+j])>>digit_shift)&3;
                            low|=(c&1)<<j;high|=(c>>1)<<j;
                        }
                        packed[pos>>6]=high;low_original[pos>>6]=low;pos+=len;
                    }
                    auto buckets=quad->append_planes(packed,low_original,n,level);
                    int p0=0,p1=buckets[0]+buckets[1];
                    const int low_zero=buckets[0]+buckets[2];
                    mid[level]=p1;mid[level+1]=low_zero;
                    for(int pos=0;pos<n;){
                        const int len=std::min(64,n-pos);
                        const u64 high=packed[pos>>6],low=low_original[pos>>6];
                        const u64 selected0=~high&(len==64?~u64(0):(u64(1)<<len)-1);
                        const int ones=__builtin_popcountll(high);
                        append_bits(low_binary,p0,_pext_u64(low,selected0),len-ones);
                        append_bits(low_binary,p1,_pext_u64(low,high),ones);
                        p0+=len-ones;p1+=ones;pos+=len;
                    }
                    bv[level].build_packed(packed,n,false);
                    bv[level+1].build_packed(low_binary,n,false);
                    if constexpr(LOG>=4){
                        if(level+1<last_varying){
                            // Low partitions the high-stable order, yielding 0,2,1,3.
                            std::array<int,4> out{0,low_zero,buckets[0],low_zero+buckets[1]};
                            for(int i=0;i<n;++i){
                                T x=cur[i];auto c=(as_u64(x)>>digit_shift)&3;
                                nxt[out[c]++]=x;
                            }
                            cur.swap(nxt);
                        }
                    }
                    ++level;
                    continue;
                }
#endif
                if constexpr(HAS_CONSTANT){
                    build_quad_level(cur,level);
                    if(build_uniform(level))continue;
                }else if(quad)quad->append(cur,level);
                const auto shift=_mm_cvtsi32_si128(LOG-1-level);
                for(int pos=0;pos<n;) {
                    int len=std::min(64,n-pos),j=0;u64 word=0;
                    if constexpr(sizeof(T)==4) {
                        for(;j+8<=len;j+=8) {
                            auto v=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(cur.data()+pos+j));
                            v=_mm256_slli_epi32(_mm256_srl_epi32(v,shift),31);
                            word|=u64(unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(v))))<<j;
                        }
                    } else {
                        for(;j+4<=len;j+=4) {
                            auto v=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(cur.data()+pos+j));
                            v=_mm256_slli_epi64(_mm256_srl_epi64(v,shift),63);
                            word|=u64(unsigned(_mm256_movemask_pd(_mm256_castsi256_pd(v))))<<j;
                        }
                    }
                    for(;j<len;++j)word|=u64(bit(as_u64(cur[pos+j]),level))<<j;
                    packed[std::size_t(pos)/64]=word;pos+=len;
                }
                bv[level].build_packed(packed,n,!quad);
                int z=n-bv[level].rank1(n);mid[level]=z;
                if constexpr(HAS_CONSTANT){
                    if(level==last_varying)continue;
                }else if(level+1==LOG)break;
                int p0=0,p1=z;
                for(int i=0;i<n;++i) {
                    int b=bit(as_u64(cur[i]),level);nxt[b?p1:p0]=cur[i];p1+=b;p0+=1-b;
                }
                cur.swap(nxt);
            }
            quad_valid=bool(quad);return;
        }
#endif

        std::vector<T> cur=a,nxt(n);
        std::vector<std::uint8_t> bits(n);

        for(int level=0;level<LOG;++level){
            if constexpr(HAS_CONSTANT){
                build_quad_level(cur,level);
                if(build_uniform(level))continue;
            }else if(quad)quad->append(cur,level);
            int z=0;
            for(int i=0;i<n;++i){
                bool b=bit(as_u64(cur[i]),level);
                bits[i]=(std::uint8_t)b;
                z+=!b;
            }
            mid[level]=z;
            bv[level].build(bits,!quad);

            if constexpr(HAS_CONSTANT){
                if(level==last_varying)continue;
            }else if(level+1==LOG)break;

            int p0=0,p1=z;
            for(int i=0;i<n;++i){
                int b=bits[i];nxt[b?p1:p0]=cur[i];p1+=b;p0+=1-b;
            }
            cur.swap(nxt);
        }

        quad_valid=bool(quad);
    }
public:
    void build(const std::vector<T>& a){
        assert(a.size()<=std::size_t(INT_MAX));
        invalidate_quad(); n=(int)a.size();
        if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();
        for([[maybe_unused]] T x:a)assert(valid_value(x));

        // Saturating OR: once all representable bits have varied, later
        // samples cannot change the result. Use a short first block for wide
        // data, then fully vectorizable chunks for narrow data.
        constexpr int effective_bits=std::min(LOG,std::numeric_limits<T>::digits);
        constexpr u64 full_mask=~u64(0)>>(64-effective_bits);
        const U first=a.empty()?U(0):U(a.front());
        U changed=0;std::size_t i=0;
        if(n>=1024){
            for(;i<a.size()&&U(a[i])==first;++i){}
            if(i==a.size()){build_levels<true>(a,first,0);return;}
            const U second=U(a[i]);changed=first^second;
            int second_count=0;
            bool two_values=true;
            for(;i<a.size();++i){
                const U x=U(a[i]);
                if(x==second)++second_count;
                else if(x!=first){changed|=first^x;++i;two_values=false;break;}
            }
            if(two_values){build_two_values(a,first,second,second_count);return;}
        }
        while(i<a.size()&&u64(changed)!=full_mask){
            std::size_t end=i+std::min<std::size_t>(1024,a.size()-i);
            for(;i<end;++i)changed|=U(a[i])^first;
        }
        if constexpr(LOG==effective_bits){
            if(u64(changed)==full_mask){build_levels<false>(a,first,changed);return;}
        }
        build_levels<true>(a,first,changed);
    }

    // Opt-in for small sets of distinct wide values. The result is an
    // ordinary fully mutable matrix; a rejected input is built normally.
    void build_small_alphabet(const std::vector<T>& a){
        if constexpr(LOG>=24&&std::numeric_limits<T>::digits>=24){
            if(a.size()>=4096){
                assert(a.size()<=std::size_t(INT_MAX));
                invalidate_quad();n=int(a.size());
                if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();
                for([[maybe_unused]] T x:a)assert(valid_value(x));
                if(try_build_few_values(a))return;
            }
        }
        build(a);
    }

    // Construct [0,count) without materializing the values. All subsequent
    // operations and query preparation use the ordinary mutable data structure.
    void build_iota(int count){
        using Plane=detail::WaveletIotaPlane;
        assert(count>=0);
        if(count){
            assert(u64(count-1)<=u64(std::numeric_limits<T>::max()));
            if constexpr(LOG<64)assert((u64(count-1)>>LOG)==0);
        }
        invalidate_quad();
        n=count;
        if constexpr(EEZ_WM_QUAD_INDEX)if(!quad)quad.emplace();
        std::vector<u64> words((std::size_t(n)+63)/64),low;
        u64 preceding=0;
        for(int level=0;level<LOG;++level){
            const int shift=LOG-level-1;
            const auto order=Plane::make(n,shift,preceding);
            const int zero=mid[level]=Plane::zeros(n,shift);
            // Only leading planes can be all zero; words starts zeroed.
            if(zero<n)order.emit(words,n,shift);
            if(quad){
                const bool single=(LOG&1)&&level==0;
                if(single){
                    if(zero==n)quad->append_uniform(n,level,0);
                    else quad->template append_one_plane<false>(words,n,level,0);
                }else if constexpr(LOG>1){
                    if(((LOG-level)&1)==0){
                        const int low_zero=Plane::zeros(n,shift-1);
                        if(low_zero==n)quad->append_uniform(n,level,0);
                        else{
                            if(low.empty())low.resize(words.size());
                            // Both Quad planes are in the high bit's input order,
                            // not the order after its binary stable partition.
                            order.emit(low,n,shift-1);
                            if(zero==n)quad->template append_one_plane<false>(low,n,level,0);
                            else quad->append_planes(words,low,n,level);
                        }
                    }
                }
            }
            bv[level].build_packed(words,n,!quad);
            // On appending b to the truncated prefix, reversed order first
            // separates parity. The earlier same-parity count is preserved;
            // when b=1, all p+1 smaller even prefixes come before it.
            if(0<shift&&shift<31&&((u64(n)>>shift)&1))
                preceding+=(u64(n)>>(shift+1))+1;
        }
        quad_valid=bool(quad);
    }

    T access(int k)const{
        assert(0<=k&&k<n);
        if(quad_valid)return quad->access(k);
        u64 x=0;
        int p=k;
        for(int level=0;level<LOG;++level){
            auto [b,o]=bv[level].access_rank(p);
            x=(x<<1)|u64(b);
            p=b?mid[level]+o:p-o;
        }
        return (T)x;
    }
    T get(int k)const{return access(k);}
    T operator[](int k)const{return access(k);}
    // Output must not overlap indices. Repeated and unsorted positions are allowed.
    void access_many(const int* indices,std::size_t count,T* output)const{
        assert(count==0||(indices&&output));
        if(quad_valid){quad->access_many(indices,count,output);return;}
        std::size_t i=0;
        for(;count-i>=8;i+=8){
            int pos[8],ranks[8];bool bits[8];u64 values[8]{};
            for(int j=0;j<8;++j)pos[j]=indices[i+j];
            for(int level=0;level<LOG;++level){
                bv[level].template access_rank_batch<8>(pos,bits,ranks);
                for(int j=0;j<8;++j){
                    values[j]=(values[j]<<1)|u64(bits[j]);
                    pos[j]=bits[j]?mid[level]+ranks[j]:pos[j]-ranks[j];
                }
            }
            for(int j=0;j<8;++j)output[i+j]=T(values[j]);
        }
        for(;i<count;++i)output[i]=access(indices[i]);
    }
    std::vector<T> access_many(const std::vector<int>& indices)const{
        std::vector<T> result(indices.size());access_many(indices.data(),indices.size(),result.data());return result;
    }
    // Return the current sequence in position order without a rank tree
    // traversal per element, leaving any prepared indexes available.
    std::vector<T> to_vector()const{
        if(!n)return {};
        if(quad_valid)return quad->to_vector();
        detail::WaveletInverse<T> result(n);
        for(int level=LOG-1;level>=0;--level){
            const int shift=LOG-1-level,zeros=mid[level];
            if(zeros==0||zeros==n){result.fixed(unsigned(zeros==0),shift);continue;}
            const auto packed=bv[level].packed_snapshot();
            result.scatter(std::array<int,2>{0,zeros},shift,[&](const auto& put){
                for(int pos=0;pos<n;){
                    u64 word=packed[pos>>6];const int width=std::min(64,n-pos);
                    for(int j=0;j<width;++j){put(unsigned(word&1));word>>=1;}
                    pos+=width;
                }
            });
        }
        return result.finish();
    }

    void insert(int k,T x){
        invalidate_quad();
        assert(0<=k&&k<=n);
        assert(valid_value(x));
        u64 v=as_u64(x);
        int p=k;
        for(int level=0;level<LOG;++level){
            bool b=bit(v,level);
            int o=bv[level].insert_rank(p,b);
            int np=b?mid[level]+o:p-o;
            if(!b)++mid[level];
            p=np;
        }
        ++n;
    }
    void push_back(T x){insert(n,x);}

    T erase(int k){
        invalidate_quad();
        assert(0<=k&&k<n);
        u64 x=0;
        int p=k;
        for(int level=0;level<LOG;++level){
            auto [b,o]=bv[level].erase_rank(p);
            int np=b?mid[level]+o:p-o;
            if(b)x|=u64(1)<<(LOG-1-level);

            if(!b)--mid[level];
            p=np;
        }
        --n;
        return (T)x;
    }
    T pop_back(){
        assert(n);
        return erase(n-1);
    }
    T set(int k,T x){
        assert(0<=k&&k<n);assert(valid_value(x));
        if(quad_valid&&quad->access(k)==x)return x;
        invalidate_quad();
        int from=k,to=k;u64 old=0,v=as_u64(x);
        for(int level=0;level<LOG;++level){
            bool b=bit(v,level),ob;int old_rank,new_rank;
            if(from==to){auto q=bv[level].set_rank(from,b);ob=q.first;old_rank=new_rank=q.second;}
            else{
                auto q=bv[level].move_rank(from,to,b);ob=q.previous;old_rank=q.old_rank;new_rank=q.new_rank;
            }
            old=(old<<1)|u64(ob);
            int next_from=ob?mid[level]+old_rank:from-old_rank;
            int after_erase=mid[level]-int(!ob);
            int next_to=b?after_erase+new_rank:to-new_rank;
            mid[level]=after_erase+int(!b);from=next_from;to=next_to;
        }
        return T(old);
    }

    int rank(T x,int l,int r)const{
        range_check(l,r);
        if(!valid_value(x))return 0;
        u64 v=as_u64(x);

        if(quad_valid)return quad->equal(x,l,r);
        for(int level=0;level<LOG && l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            if(bit(v,level)){
                l=mid[level]+ol;
                r=mid[level]+orr;
            }else{
                l-=ol;
                r-=orr;
            }
        }
        return r-l;
    }
    int rank(T x,int r)const{return rank(x,0,r);}

    // Original position of the zero-based kth occurrence of x in [l,r), or -1.
    int range_select(int l,int r,T x,int k)const{
        range_check(l,r);
        if(k<0||k>=r-l||!valid_value(x))return -1;
        if(r-l==1)return access(l)==x?l:-1;
        // The prepared digit layout differs from two binary levels;
        // invert within that same prepared layout without a second index.
        if(quad_valid){
            if(r-l<=16){
                if(r-l>4&&quad->equal(x,l,r)<=k)return -1;
                for(int p=l;p<r;++p)if(quad->access(p)==x&&k--==0)return p;
                return -1;
            }
            if(n>=1024)return quad->select_value(x,l,r,k);
            const int right=quad->equal(x,0,r);
            if(right<=k)return -1;
            const int left=l?quad->equal(x,0,l):0, count=right-left;
            if(k>=count)return -1;
            if(count==r-l)return l+k;
            const int goal=left+k;
            for(--r;l<r;){
                const int m=l+(r-l)/2;
                if(quad->equal(x,0,m+1)>goal)r=m;else l=m+1;
            }
            return l;
        }
        const u64 v=as_u64(x);
        int level=0;
        for(;level<LOG&&r-l>1;++level){
            const auto [a,b]=bv[level].rank1_pair(l,r);
            if(bit(v,level)){l=mid[level]+a;r=mid[level]+b;}
            else{l-=a;r-=b;}
            if(k>=r-l)return -1;
        }
        // A singleton needs only a suffix equality check; undoing its
        // remaining partitions would take us back to this same position.
        if(level<LOG){
            int p=l;
            for(int j=level;j<LOG;++j){
                const auto [b,o]=bv[j].access_rank(p);
                if(b!=bit(v,j))return -1;
                p=b?mid[j]+o:p-o;
            }
        }
        // Stable digit partitions preserve occurrence order within the value.
        int p=l+k;
        while(level-->0)
            p=bit(v,level)?bv[level].select1(p-mid[level]):bv[level].select0(p);
        return p;
    }
    int select(T x,int k)const{return range_select(0,n,x,k);}
    // Bit j denotes whether position l+j contains x. Padding bits are zero.
    std::vector<std::uint64_t> equal_positions_packed(int l,int r,T x)const{
        range_check(l,r);
        const int len=r-l;
        if(!len||!valid_value(x))return std::vector<u64>((std::size_t(len)+63)/64);
        if(len<=4){
            u64 word=0;
            if(quad_valid){
                std::array<int,4> ids{};
                std::array<T,4> values{};
                for(int j=0;j<len;++j)ids[j]=l+j;
                quad->access_many(ids.data(),std::size_t(len),values.data());
                for(int j=0;j<len;++j)word|=u64(values[j]==x)<<j;
            }else for(int j=0;j<len;++j)word|=u64(access(l+j)==x)<<j;
            return {word};
        }
        const u64 value=as_u64(x);
        if(quad_valid)return quad->equal_positions_packed(l,r,value);
        return detail::equal_mask_reverse<LOG>(l,r,
            [&](int level,int a,int b){
                const auto [u,v]=bv[level].rank1_pair(a,b);
                if(bit(value,level))return std::pair<int,int>{mid[level]+u,mid[level]+v};
                return std::pair<int,int>{a-u,b-v};
            },
            [&](int level,int a,int b,const auto& emit){
                const bool want=bit(value,level);
                bv[level].visit_packed_slice(a,b,[&](u64 bits,int width){emit(want?bits:~bits,width);});
            },
            [&](int level,int,int,int p){
                return bit(value,level)?bv[level].select1(p-mid[level]):bv[level].select0(p);
            },[](u64 x){return DynamicBitVector::pc(x);});
    }
    std::vector<std::uint64_t> equal_positions_packed(T x)const{return equal_positions_packed(0,n,x);}
    // Bit j denotes whether the value at l+j is strictly below bound.
    // No live slot or prepared index changes; high tail bits are zero.
    std::vector<std::uint64_t> less_positions_packed(int l,int r,T bound)const{
        range_check(l,r);
        const int len=r-l;
        if(!len||bound<=T(0))return detail::constant_position_mask(len,false);
        if(!valid_value(bound))return detail::constant_position_mask(len,true);
        if(len<=4){
            u64 word=0;
            if(quad_valid){
                std::array<int,4> ids{};
                std::array<T,4> values{};
                for(int j=0;j<len;++j)ids[j]=l+j;
                quad->access_many(ids.data(),std::size_t(len),values.data());
                for(int j=0;j<len;++j)word|=u64(values[j]<bound)<<j;
            }else for(int j=0;j<len;++j)word|=u64(access(l+j)<bound)<<j;
            return {word};
        }
        const u64 value=as_u64(bound);
        if(quad_valid)return quad->less_positions_packed(l,r,value);
        return detail::less_mask_reverse<LOG>(l,r,
            [&](int level,int a,int b){
                const auto [u,v]=bv[level].rank1_pair(a,b);
                if(bit(value,level))return detail::PackedThresholdStep{mid[level]+u,mid[level]+v,(b-v)-(a-u)};
                return detail::PackedThresholdStep{a-u,b-v,0};
            },
            [&](int level,int a,int b,const auto& emit){
                const bool one=bit(value,level);
                bv[level].visit_packed_slice(a,b,[&](u64 x,int width){emit(one?x:~x,one?~x:0,width);});
            },[](u64 x){return DynamicBitVector::pc(x);});
    }
    std::vector<std::uint64_t> less_positions_packed(T bound)const{return less_positions_packed(0,n,bound);}
    int count(int l,int r,T x)const{return rank(x,l,r);}

    Quantile kth_smallest_with_count(int l,int r,int k)const{
        range_check(l,r);
        assert(0<=k&&k<r-l);

        if(quad_valid){auto q=quad->kth(l,r,k);return {q.value,q.less,q.equal};}
        u64 x=0;int original_k=k;
        for(int level=0;level<LOG && l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            int zl=l-ol,zr=r-orr;
            int z=zr-zl;

            if(k<z){
                l=zl;
                r=zr;
            }else{
                x|=u64(1)<<(LOG-1-level);
                k-=z;
                l=mid[level]+ol;
                r=mid[level]+orr;
            }
        }
        return {T(x),original_k-k,r-l};
    }
    T kth_smallest(int l,int r,int k)const{return kth_smallest_with_count(l,r,k).value;}
    T kth_largest(int l,int r,int k)const{
        range_check(l,r);
        assert(0<=k&&k<r-l);
        return kth_smallest(l,r,r-l-1-k);
    }

    int range_freq(int l,int r,T upper)const{
        range_check(l,r);
        if(negative(upper))return 0;

        u64 v=as_u64(upper);
        if constexpr(LOG<64){
            if(v>=(u64(1)<<LOG))return r-l;
        }

        if(quad_valid)return quad->less(upper,l,r);
        int ans=0;
        for(int level=0;level<LOG && l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            int zl=l-ol,zr=r-orr;

            if(bit(v,level)){
                ans+=zr-zl;
                l=mid[level]+ol;
                r=mid[level]+orr;
            }else{
                l=zl;
                r=zr;
            }
        }
        return ans;
    }
    int range_freq(int l,int r,T lower,T upper)const{
        range_check(l,r);
        if(!(lower<upper))return 0;
        if constexpr(LOG>4){
            // Keep the ordinary pair counters for widely separated bounds.
            if(quad_valid&&((as_u64(lower)^as_u64(upper))>>(LOG-4))==0
               &&valid_value(lower)&&valid_value(upper))
                return quad->between(lower,upper,l,r);
        }
        auto result=count_less_pair(l,r,lower,upper);return result.second-result.first;
    }

    Counts rank_all(int l,int r,T x)const{
        range_check(l,r);int total=r-l;
        if(negative(x))return {0,0,total};
        if(!valid_value(x))return {total,0,0};
        if(quad_valid){auto q=quad->less_equal(x,l,r);return {q.first,q.second,total-q.first-q.second};}
        int less=0;u64 v=as_u64(x);
        for(int level=0;level<LOG&&l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            if(bit(v,level)){less+=(r-l)-(orr-ol);l=mid[level]+ol;r=mid[level]+orr;}
            else{l-=ol;r-=orr;}
        }
        return {less,r-l,total-less-(r-l)};
    }
    // Counts values <lower and <upper, sharing their common bit prefix.
    std::pair<int,int> count_less_pair(int l,int r,T lower,T upper)const{
        range_check(l,r);assert(lower<=upper);
        if(lower==upper){int c=range_freq(l,r,lower);return {c,c};}
        if(!valid_value(lower)||!valid_value(upper))return {range_freq(l,r,lower),range_freq(l,r,upper)};
        if(quad_valid)return quad->less_pair(lower,upper,l,r);
        u64 lo=as_u64(lower),hi=as_u64(upper);int ans=0;
        for(int level=0;level<LOG&&l<r;++level){
            auto [ol,orr]=bv[level].rank1_pair(l,r);
            int zl=l-ol,zr=r-orr;bool a=bit(lo,level),b=bit(hi,level);
            if(a!=b)return {less_suffix(level+1,zl,zr,lo,ans),less_suffix(level+1,mid[level]+ol,mid[level]+orr,hi,ans+(zr-zl))};
            if(a){ans+=zr-zl;l=mid[level]+ol;r=mid[level]+orr;}else{l=zl;r=zr;}
        }
        return {ans,ans};
    }
    Neighbors neighbors(int l,int r,T x)const{return neighbors_impl<true,true>(l,r,x);}

    std::optional<T> prev_value(int l,int r,T upper)const{
        return neighbors_impl<true,false>(l,r,upper).previous;
    }
    std::optional<T> next_value(int l,int r,T lower)const{
        return neighbors_impl<false,true>(l,r,lower).next;
    }
};

}

