---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/RangeBitwiseStatistics.hpp
    title: "\u533A\u9593\u30D3\u30C3\u30C8\u6F14\u7B97\u3068\u30D3\u30C3\u30C8\u5225\
      \u30FB\u6570\u5024\u96C6\u8A08"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RangeBitwiseStatistics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeBitwiseStatistics.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<unsigned Width = 64>\nclass RangeBitwiseStatistics {\n    static_assert(1\
    \ <= Width && Width <= 64);\npublic:\n    using Word = std::uint64_t;\n    using\
    \ Count = std::uint32_t;\n    static constexpr Word mask = std::numeric_limits<Word>::max()>>(64-Width);\n\
    \    struct Sum {\n        Word hi = 0,lo = 0;\n        friend bool operator==(Sum,Sum)\
    \ = default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ out;\n            bool more;\n            do {\n                Word carry =\
    \ 0;\n                more = false;\n                for (auto i = words.size();\
    \ i--;) {\n                    const auto n = (carry<<32)|words[i];\n        \
    \            words[i] = std::uint32_t(n/10);\n                    carry = n%10;\n\
    \                    more |= words[i] != 0;\n                }\n             \
    \   out.push_back(char('0'+carry));\n            } while (more);\n           \
    \ std::reverse(out.begin(),out.end());\n            return out;\n        }\n \
    \   };\n    struct Statistics {\n        std::array<Count,Width> ones{};\n   \
    \     Sum sum;\n        Word bit_or = 0,bit_and = mask;\n        friend bool operator==(const\
    \ Statistics&,const Statistics&) = default;\n    };\n\nprivate:\n    struct Tag\
    \ { Word keep=mask,flip=0; };\n    using Counts = std::array<Count,Width>;\n \
    \   struct Node { Counts counts{}; Tag pending; };\n    std::size_t n_,base_ =\
    \ 1;\n    std::vector<Node> tree_;\n\n    static Tag then(Tag a,Tag b) {\n   \
    \     return {a.keep&b.keep,(a.flip&b.keep)^b.flip};\n    }\n    static Count\
    \ transformed(Count x,Count n,unsigned i,Tag t) {\n        const bool flip = (t.flip>>i)&1;\n\
    \        if (!((t.keep>>i)&1)) return flip ? n : 0;\n        return flip ? n-x\
    \ : x;\n    }\n    static void check_word(Word x) {\n        if (x > mask) throw\
    \ std::out_of_range(\"bitwise word width\");\n    }\n    static void check_bit(unsigned\
    \ bit) {\n        if (bit >= Width) throw std::out_of_range(\"bitwise bit index\"\
    );\n    }\n    void check(std::size_t l,std::size_t r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"bitwise range\");\n    }\n    void\
    \ pull(std::size_t p) {\n        for (unsigned i = 0; i < Width; ++i)\n      \
    \      tree_[p].counts[i] = tree_[2*p].counts[i]+tree_[2*p+1].counts[i];\n   \
    \ }\n    void apply(std::size_t p,std::size_t len,Tag t) {\n        auto active\
    \ = (mask^t.keep)|t.flip;\n        while (active) {\n            const auto i\
    \ = unsigned(std::countr_zero(active));\n            tree_[p].counts[i] = transformed(tree_[p].counts[i],Count(len),i,t);\n\
    \            active &= active-1;\n        }\n        tree_[p].pending = then(tree_[p].pending,t);\n\
    \    }\n    void push(std::size_t p,std::size_t len) {\n        const auto t =\
    \ tree_[p].pending;\n        if (t.keep == mask && t.flip == 0) return;\n    \
    \    apply(2*p,len/2,t);\n        apply(2*p+1,len/2,t);\n        tree_[p].pending\
    \ = {};\n    }\n    void edit(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,Tag t) {\n        if (b <= l || r <= a) return;\n        if\
    \ (l <= a && b <= r) { apply(p,b-a,t); return; }\n        push(p,b-a);\n     \
    \   const auto m = a+(b-a)/2;\n        edit(2*p,a,m,l,r,t);\n        edit(2*p+1,m,b,l,r,t);\n\
    \        pull(p);\n    }\n    template<class Visit>\n    void collect(std::size_t\
    \ p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,\n               \
    \  Tag after,Visit& visit) const {\n        if (b <= l || r <= a) return;\n  \
    \      if (l <= a && b <= r) { visit(tree_[p].counts,Count(b-a),after); return;\
    \ }\n        const auto next = then(tree_[p].pending,after);\n        const auto\
    \ m = a+(b-a)/2;\n        collect(2*p,a,m,l,r,next,visit);\n        collect(2*p+1,m,b,l,r,next,visit);\n\
    \    }\n    std::size_t select(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,\n                       unsigned bit,std::size_t& k,bool value,Tag\
    \ after) const {\n        if (b <= l || r <= a) return n_;\n        if (l <= a\
    \ && b <= r) {\n            const auto ones = transformed(tree_[p].counts[bit],Count(b-a),bit,after);\n\
    \            const auto count = value ? ones : b-a-ones;\n            if (count\
    \ <= k) { k -= count; return n_; }\n            if (b-a == 1) return a;\n    \
    \    }\n        const auto next = then(tree_[p].pending,after);\n        const\
    \ auto m = a+(b-a)/2;\n        const auto x = select(2*p,a,m,l,r,bit,k,value,next);\n\
    \        return x != n_ ? x : select(2*p+1,m,b,l,r,bit,k,value,next);\n    }\n\
    \npublic:\n    explicit RangeBitwiseStatistics(std::span<const Word> values) :\
    \ n_(values.size()) {\n        if (n_ > std::numeric_limits<Count>::max()) throw\
    \ std::length_error(\"bitwise array size\");\n        while (base_ < n_) {\n \
    \           if (base_ > tree_.max_size()/4) throw std::length_error(\"bitwise\
    \ tree size\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) {\n            auto x = values[i];\n\
    \            check_word(x);\n            while (x) {\n                tree_[base_+i].counts[std::countr_zero(x)]\
    \ = 1;\n                x &= x-1;\n            }\n        }\n        for (auto\
    \ i = base_; i > 1;) pull(--i);\n    }\n    std::size_t size() const { return\
    \ n_; }\n\n    // x -> (x & keep) ^ flip.\n    void transform(std::size_t l,std::size_t\
    \ r,Word keep,Word flip) {\n        check(l,r);\n        check_word(keep);\n \
    \       check_word(flip);\n        if (l != r) edit(1,0,base_,l,r,{keep,flip});\n\
    \    }\n    void range_and(std::size_t l,std::size_t r,Word x) { transform(l,r,x,0);\
    \ }\n    void range_or(std::size_t l,std::size_t r,Word x) { transform(l,r,mask^x,x);\
    \ }\n    void range_xor(std::size_t l,std::size_t r,Word x) { transform(l,r,mask,x);\
    \ }\n    void assign(std::size_t l,std::size_t r,Word x) { transform(l,r,0,x);\
    \ }\n\n    Statistics query(std::size_t l,std::size_t r) const {\n        check(l,r);\n\
    \        Statistics out;\n        if (l == r) return out;\n        auto visit\
    \ = [&](const Counts& a,Count len,Tag t) {\n            for (unsigned i = 0; i\
    \ < Width; ++i) out.ones[i] += transformed(a[i],len,i,t);\n        };\n      \
    \  collect(1,0,base_,l,r,{},visit);\n        for (unsigned i = 0; i < Width; ++i)\
    \ {\n            const Word n = out.ones[i];\n            if (n) out.bit_or |=\
    \ Word{1}<<i;\n            if (n != r-l) out.bit_and &= ~(Word{1}<<i);\n     \
    \       const auto low = n<<i;\n            const auto sum = out.sum.lo+low;\n\
    \            out.sum.hi += (i ? n>>(64-i) : 0)+(sum<out.sum.lo);\n           \
    \ out.sum.lo = sum;\n        }\n        return out;\n    }\n    Count count_bit(std::size_t\
    \ l,std::size_t r,unsigned bit,bool value = true) const {\n        check(l,r);\n\
    \        check_bit(bit);\n        if (l == r) return 0;\n        Count sum = 0;\n\
    \        auto visit = [&](const Counts& a,Count len,Tag t) { sum += transformed(a[bit],len,bit,t);\
    \ };\n        collect(1,0,base_,l,r,{},visit);\n        return value ? sum : Count(r-l)-sum;\n\
    \    }\n    std::optional<std::size_t> kth_bit(std::size_t l,std::size_t r,unsigned\
    \ bit,std::size_t k,\n                                       bool value = true)\
    \ const {\n        check(l,r);\n        check_bit(bit);\n        if (l == r) return\
    \ std::nullopt;\n        const auto i = select(1,0,base_,l,r,bit,k,value,{});\n\
    \        if (i == n_) return std::nullopt;\n        return i;\n    }\n};\n\n}\
    \  // namespace eez::daily\n#line 2 \"tests/daily_range_bitwise_statistics.cpp\"\
    \n\n#line 5 \"tests/daily_range_bitwise_statistics.cpp\"\n#include <cassert>\n\
    #line 7 \"tests/daily_range_bitwise_statistics.cpp\"\n#include <random>\n#line\
    \ 10 \"tests/daily_range_bitwise_statistics.cpp\"\n\nusing U = std::uint64_t;\n\
    constexpr auto high = std::numeric_limits<U>::max();\ntemplate<unsigned W>\nstatic\
    \ void check(const eez::daily::RangeBitwiseStatistics<W>& d,const std::vector<U>&\
    \ a,\n                  std::size_t l,std::size_t r,bool all) {\n    typename\
    \ eez::daily::RangeBitwiseStatistics<W>::Statistics want;\n    std::array<std::vector<std::size_t>,W>\
    \ yes,no;\n    std::array<std::uint32_t,4> sum{};\n    for (auto i=l;i<r;++i)\
    \ {\n        U carry = a[i];\n        for (auto& chunk : sum) {\n            U\
    \ next = U(chunk)+std::uint32_t(carry);\n            chunk = std::uint32_t(next);\n\
    \            carry = (carry>>32)+(next>>32);\n        }\n        assert(!carry);\n\
    \        want.bit_and &= a[i];\n        want.bit_or |= a[i];\n        for (unsigned\
    \ b=0;b<W;++b) {\n            if ((a[i]>>b)&1) { ++want.ones[b]; yes[b].push_back(i);\
    \ }\n            else no[b].push_back(i);\n        }\n    }\n    want.sum = {(U(sum[3])<<32)|sum[2],(U(sum[1])<<32)|sum[0]};\n\
    \    assert(d.query(l,r) == want);\n    for (unsigned b=0;b<W;++b) {\n       \
    \ if (!all && b%7 != 0) continue;\n        assert(d.count_bit(l,r,b) == yes[b].size());\n\
    \        assert(d.count_bit(l,r,b,false) == no[b].size());\n        for (bool\
    \ v : {false,true}) {\n            const auto& set = v ? yes[b] : no[b];\n   \
    \         assert(!d.kth_bit(l,r,b,set.size(),v));\n            if (all) {\n  \
    \              for (std::size_t k=0;k<set.size();++k) assert(d.kth_bit(l,r,b,k,v)==set[k]);\n\
    \            } else if (!set.empty()) assert(d.kth_bit(l,r,b,set.size()/2,v)==set[set.size()/2]);\n\
    \        }\n    }\n}\ntemplate<unsigned W>\nstatic void random_cases(unsigned\
    \ seed) {\n    using Index = eez::daily::RangeBitwiseStatistics<W>;\n    std::mt19937_64\
    \ rng(seed);\n    for (int t=0;t<215;++t) {\n        const auto n = 1+rng()%91;\n\
    \        std::vector<U> a(n);\n        for (auto& x : a) x = rng()&Index::mask;\n\
    \        Index d(a);\n        for (int i=0;i<170;++i) {\n            auto l =\
    \ rng()%(n+1),r=rng()%(n+1);\n            if (l>r) std::swap(l,r);\n         \
    \   const auto x = rng()&Index::mask,y=rng()&Index::mask;\n            const auto\
    \ op = rng()%5;\n            if (op==0) d.range_and(l,r,x);\n            if (op==1)\
    \ d.range_or(l,r,x);\n            if (op==2) d.range_xor(l,r,x);\n           \
    \ if (op==3) d.assign(l,r,x);\n            if (op==4) d.transform(l,r,x,y);\n\
    \            for (auto j=l;j<r;++j) {\n                if (op==0) a[j]&=x;\n \
    \               if (op==1) a[j]|=x;\n                if (op==2) a[j]^=x;\n   \
    \             if (op==3) a[j]=x;\n                if (op==4) a[j]=(a[j]&x)^y;\n\
    \            }\n            l=rng()%(n+1);r=rng()%(n+1);\n            if(l>r)\
    \ std::swap(l,r);\n            check(d,a,l,r,i%97==0);\n        }\n    }\n}\n\
    int main() {\n    using eez::daily::RangeBitwiseStatistics;\n    const RangeBitwiseStatistics<1>\
    \ empty({});\n    check(empty,{},0,0,true);\n    bool bad = false;\n    try {\
    \ (void)RangeBitwiseStatistics<4>(std::vector<U>{16}); } catch (const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n    bad = false;\n    try { (void)empty.count_bit(0,0,1);\
    \ } catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n\n    for\
    \ (int code=0;code<256;++code) {\n        std::vector<U> a(4);\n        int x=code;\n\
    \        for(auto& v:a){v=x%4;x/=4;}\n        for(U keep=0;keep<4;++keep) for(U\
    \ flip=0;flip<4;++flip) {\n            RangeBitwiseStatistics<2> d(a);\n     \
    \       auto b=a;\n            d.transform(0,3,keep,flip);\n            for(int\
    \ i=0;i<3;++i) b[i]=(b[i]&keep)^flip;\n            d.transform(1,4,flip,keep);\n\
    \            for(int i=1;i<4;++i) b[i]=(b[i]&flip)^keep;\n            for(std::size_t\
    \ l=0;l<=4;++l) for(auto r=l;r<=4;++r) check(d,b,l,r,true);\n        }\n    }\n\
    \    random_cases<1>(28372);\n    random_cases<13>(5722);\n    random_cases<64>(4664);\n\
    \n    using Index = RangeBitwiseStatistics<>;\n    Index first(std::vector<U>{4,10,3,13,7});\n\
    \    assert(first.query(1,4).sum.lo == 26);\n    first.range_xor(0,3,3);\n   \
    \ assert(first.query(1,4).sum.lo == 22 && first.query(2,3).sum.lo == 0);\n   \
    \ first.range_xor(1,5,5);\n    assert(first.query(0,5).sum.lo == 34);\n    first.range_xor(0,2,10);\n\
    \    assert(first.query(1,3).sum.lo == 11);\n    Index second(std::vector<U>{4,7,4,0,7,3});\n\
    \    second.range_xor(1,3,8);\n    assert(second.query(0,5).sum.lo == 38);\n \
    \   second.range_xor(2,5,1);\n    second.range_xor(3,5,6);\n    assert(second.query(1,3).sum.lo\
    \ == 28);\n\n    constexpr std::size_t n=100000;\n    RangeBitwiseStatistics<20>\
    \ large(std::vector<U>(n,0));\n    large.assign(0,n,1025);\n    large.range_or(10,n-10,2);\n\
    \    large.range_xor(110,140,1);\n    assert(large.count_bit(0,n,1)==n-20 && large.count_bit(0,n,0)==n-30);\n\
    \    assert(large.kth_bit(0,n,0,110)==140 && large.kth_bit(0,n,1,0,false)==0);\n\
    \    Index wide(std::vector<U>(1500,high));\n    assert(wide.query(0,1500).sum.decimal()==\"\
    27670116110564327422500\");\n}\n"
  code: "#include \"../daily/data-structure/RangeBitwiseStatistics.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <limits>\n#include\
    \ <random>\n#include <stdexcept>\n#include <vector>\n\nusing U = std::uint64_t;\n\
    constexpr auto high = std::numeric_limits<U>::max();\ntemplate<unsigned W>\nstatic\
    \ void check(const eez::daily::RangeBitwiseStatistics<W>& d,const std::vector<U>&\
    \ a,\n                  std::size_t l,std::size_t r,bool all) {\n    typename\
    \ eez::daily::RangeBitwiseStatistics<W>::Statistics want;\n    std::array<std::vector<std::size_t>,W>\
    \ yes,no;\n    std::array<std::uint32_t,4> sum{};\n    for (auto i=l;i<r;++i)\
    \ {\n        U carry = a[i];\n        for (auto& chunk : sum) {\n            U\
    \ next = U(chunk)+std::uint32_t(carry);\n            chunk = std::uint32_t(next);\n\
    \            carry = (carry>>32)+(next>>32);\n        }\n        assert(!carry);\n\
    \        want.bit_and &= a[i];\n        want.bit_or |= a[i];\n        for (unsigned\
    \ b=0;b<W;++b) {\n            if ((a[i]>>b)&1) { ++want.ones[b]; yes[b].push_back(i);\
    \ }\n            else no[b].push_back(i);\n        }\n    }\n    want.sum = {(U(sum[3])<<32)|sum[2],(U(sum[1])<<32)|sum[0]};\n\
    \    assert(d.query(l,r) == want);\n    for (unsigned b=0;b<W;++b) {\n       \
    \ if (!all && b%7 != 0) continue;\n        assert(d.count_bit(l,r,b) == yes[b].size());\n\
    \        assert(d.count_bit(l,r,b,false) == no[b].size());\n        for (bool\
    \ v : {false,true}) {\n            const auto& set = v ? yes[b] : no[b];\n   \
    \         assert(!d.kth_bit(l,r,b,set.size(),v));\n            if (all) {\n  \
    \              for (std::size_t k=0;k<set.size();++k) assert(d.kth_bit(l,r,b,k,v)==set[k]);\n\
    \            } else if (!set.empty()) assert(d.kth_bit(l,r,b,set.size()/2,v)==set[set.size()/2]);\n\
    \        }\n    }\n}\ntemplate<unsigned W>\nstatic void random_cases(unsigned\
    \ seed) {\n    using Index = eez::daily::RangeBitwiseStatistics<W>;\n    std::mt19937_64\
    \ rng(seed);\n    for (int t=0;t<215;++t) {\n        const auto n = 1+rng()%91;\n\
    \        std::vector<U> a(n);\n        for (auto& x : a) x = rng()&Index::mask;\n\
    \        Index d(a);\n        for (int i=0;i<170;++i) {\n            auto l =\
    \ rng()%(n+1),r=rng()%(n+1);\n            if (l>r) std::swap(l,r);\n         \
    \   const auto x = rng()&Index::mask,y=rng()&Index::mask;\n            const auto\
    \ op = rng()%5;\n            if (op==0) d.range_and(l,r,x);\n            if (op==1)\
    \ d.range_or(l,r,x);\n            if (op==2) d.range_xor(l,r,x);\n           \
    \ if (op==3) d.assign(l,r,x);\n            if (op==4) d.transform(l,r,x,y);\n\
    \            for (auto j=l;j<r;++j) {\n                if (op==0) a[j]&=x;\n \
    \               if (op==1) a[j]|=x;\n                if (op==2) a[j]^=x;\n   \
    \             if (op==3) a[j]=x;\n                if (op==4) a[j]=(a[j]&x)^y;\n\
    \            }\n            l=rng()%(n+1);r=rng()%(n+1);\n            if(l>r)\
    \ std::swap(l,r);\n            check(d,a,l,r,i%97==0);\n        }\n    }\n}\n\
    int main() {\n    using eez::daily::RangeBitwiseStatistics;\n    const RangeBitwiseStatistics<1>\
    \ empty({});\n    check(empty,{},0,0,true);\n    bool bad = false;\n    try {\
    \ (void)RangeBitwiseStatistics<4>(std::vector<U>{16}); } catch (const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n    bad = false;\n    try { (void)empty.count_bit(0,0,1);\
    \ } catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n\n    for\
    \ (int code=0;code<256;++code) {\n        std::vector<U> a(4);\n        int x=code;\n\
    \        for(auto& v:a){v=x%4;x/=4;}\n        for(U keep=0;keep<4;++keep) for(U\
    \ flip=0;flip<4;++flip) {\n            RangeBitwiseStatistics<2> d(a);\n     \
    \       auto b=a;\n            d.transform(0,3,keep,flip);\n            for(int\
    \ i=0;i<3;++i) b[i]=(b[i]&keep)^flip;\n            d.transform(1,4,flip,keep);\n\
    \            for(int i=1;i<4;++i) b[i]=(b[i]&flip)^keep;\n            for(std::size_t\
    \ l=0;l<=4;++l) for(auto r=l;r<=4;++r) check(d,b,l,r,true);\n        }\n    }\n\
    \    random_cases<1>(28372);\n    random_cases<13>(5722);\n    random_cases<64>(4664);\n\
    \n    using Index = RangeBitwiseStatistics<>;\n    Index first(std::vector<U>{4,10,3,13,7});\n\
    \    assert(first.query(1,4).sum.lo == 26);\n    first.range_xor(0,3,3);\n   \
    \ assert(first.query(1,4).sum.lo == 22 && first.query(2,3).sum.lo == 0);\n   \
    \ first.range_xor(1,5,5);\n    assert(first.query(0,5).sum.lo == 34);\n    first.range_xor(0,2,10);\n\
    \    assert(first.query(1,3).sum.lo == 11);\n    Index second(std::vector<U>{4,7,4,0,7,3});\n\
    \    second.range_xor(1,3,8);\n    assert(second.query(0,5).sum.lo == 38);\n \
    \   second.range_xor(2,5,1);\n    second.range_xor(3,5,6);\n    assert(second.query(1,3).sum.lo\
    \ == 28);\n\n    constexpr std::size_t n=100000;\n    RangeBitwiseStatistics<20>\
    \ large(std::vector<U>(n,0));\n    large.assign(0,n,1025);\n    large.range_or(10,n-10,2);\n\
    \    large.range_xor(110,140,1);\n    assert(large.count_bit(0,n,1)==n-20 && large.count_bit(0,n,0)==n-30);\n\
    \    assert(large.kth_bit(0,n,0,110)==140 && large.kth_bit(0,n,1,0,false)==0);\n\
    \    Index wide(std::vector<U>(1500,high));\n    assert(wide.query(0,1500).sum.decimal()==\"\
    27670116110564327422500\");\n}\n"
  dependsOn:
  - daily/data-structure/RangeBitwiseStatistics.hpp
  isVerificationFile: false
  path: tests/daily_range_bitwise_statistics.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_range_bitwise_statistics.cpp
layout: document
redirect_from:
- /library/tests/daily_range_bitwise_statistics.cpp
- /library/tests/daily_range_bitwise_statistics.cpp.html
title: tests/daily_range_bitwise_statistics.cpp
---
