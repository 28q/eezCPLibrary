---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicDigitArithmetic.hpp
    title: "\u6841\u3092\u70B9\u66F4\u65B0\u3057\u305F\u52A0\u7B97\u30FB\u6E1B\u7B97\
      \u306E\u7167\u4F1A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicDigitArithmetic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicDigitArithmetic.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <compare>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <string>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Both operands have the same fixed length, least\
    \ significant digit first.\nclass DynamicDigitArithmetic {\npublic:\n    using\
    \ Word = std::uint64_t;\n    enum class Operation { add, subtract };\n    struct\
    \ Sum {\n        Word hi = 0,lo = 0;\n        friend bool operator==(Sum,Sum)\
    \ = default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ s;\n            bool more;\n            do {\n                Word rem = 0;\n\
    \                more = false;\n                for (auto i = words.size(); i--;)\
    \ {\n                    const auto v = (rem<<32)|words[i];\n                \
    \    words[i] = std::uint32_t(v/10);\n                    rem = v%10;\n      \
    \              more |= words[i] != 0;\n                }\n                s.push_back(char('0'+rem));\n\
    \            } while (more);\n            std::reverse(s.begin(),s.end());\n \
    \           return s;\n        }\n    };\n    struct Slice {\n        Sum digit_sum;\n\
    \        std::size_t nonzero = 0;\n        bool outgoing = false;\n        friend\
    \ bool operator==(Slice,Slice) = default;\n    };\n\nprivate:\n    using Transfer\
    \ = std::array<Slice,2>;\n    using Node = std::array<Transfer,2>;\n    Word radix_;\n\
    \    std::size_t base_ = 1;\n    std::vector<std::pair<Word,Word>> digits_;\n\
    \    std::vector<Node> tree_;\n\n    static unsigned id(Operation op) { return\
    \ op == Operation::add ? 0 : 1; }\n    static Transfer identity() { return {Slice{},Slice{{},0,true}};\
    \ }\n    static Sum add(Sum a,Sum b) {\n        const auto lo = a.lo+b.lo;\n \
    \       return {a.hi+b.hi+(lo<a.lo),lo};\n    }\n    static Transfer then(const\
    \ Transfer& a,const Transfer& b) {\n        Transfer out;\n        for (unsigned\
    \ i = 0; i < 2; ++i) {\n            const auto x = a[i],y = b[x.outgoing];\n \
    \           out[i] = {add(x.digit_sum,y.digit_sum),x.nonzero+y.nonzero,y.outgoing};\n\
    \        }\n        return out;\n    }\n    void check_digit(Word x) const {\n\
    \        if (x >= radix_) throw std::out_of_range(\"digit outside radix\");\n\
    \    }\n    void bounds(std::size_t l,std::size_t r) const {\n        if (l >\
    \ r || r > size()) throw std::out_of_range(\"digit slice\");\n    }\n    std::pair<Word,bool>\
    \ single(Word a,Word b,Operation op,bool incoming) const {\n        if (op ==\
    \ Operation::subtract) {\n            bool borrow = a < b;\n            auto digit\
    \ = borrow ? radix_-(b-a) : a-b;\n            if (incoming) {\n              \
    \  if (!digit) return {radix_-1,true};\n                --digit;\n           \
    \ }\n            return {digit,borrow};\n        }\n        const bool carry =\
    \ a >= radix_-b;\n        auto digit = carry ? a-(radix_-b) : a+b;\n        if\
    \ (incoming) {\n            if (digit == radix_-1) return {0,true};\n        \
    \    ++digit;\n        }\n        return {digit,carry};\n    }\n    Node point(Word\
    \ a,Word b) const {\n        Node n;\n        for (unsigned s = 0; s < 2; ++s)\
    \ for (unsigned i = 0; i < 2; ++i) {\n            const auto [v,out] = single(a,b,s\
    \ ? Operation::subtract : Operation::add,i != 0);\n            n[s][i] = {{0,v},std::size_t(v!=0),out};\n\
    \        }\n        return n;\n    }\n    void pull(std::size_t p) {\n       \
    \ for (unsigned s = 0; s < 2; ++s) tree_[p][s] = then(tree_[2*p][s],tree_[2*p+1][s]);\n\
    \    }\n    Slice range(std::size_t l,std::size_t r,unsigned s,bool incoming)\
    \ const {\n        Transfer a = identity(), b = identity();\n        for (l +=\
    \ base_,r += base_; l < r; l /= 2,r /= 2) {\n            if (l%2) a = then(a,tree_[l++][s]);\n\
    \            if (r%2) b = then(tree_[--r][s],b);\n        }\n        return then(a,b)[incoming];\n\
    \    }\n    std::size_t pick(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,\n                     unsigned s,bool& incoming,std::size_t&\
    \ k) const {\n        if (b <= l || r <= a) return size();\n        if (l <= a\
    \ && b <= r) {\n            const auto x = tree_[p][s][incoming];\n          \
    \  if (k >= x.nonzero) { k -= x.nonzero; incoming = x.outgoing; return size();\
    \ }\n            if (b-a == 1) return a;\n        }\n        const auto m = a+(b-a)/2;\n\
    \        const auto x = pick(2*p,a,m,l,r,s,incoming,k);\n        return x == size()\
    \ ? pick(2*p+1,m,b,l,r,s,incoming,k) : x;\n    }\n\npublic:\n    explicit DynamicDigitArithmetic(Word\
    \ radix,std::span<const Word> left,std::span<const Word> right)\n        : radix_(radix)\
    \ {\n        if (radix_ < 2 || left.size() != right.size()) throw std::invalid_argument(\"\
    digit arithmetic shape\");\n        if (left.size() > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"digit length\");\n        digits_.reserve(left.size());\n\
    \        for (std::size_t i = 0; i < left.size(); ++i) {\n            check_digit(left[i]);\n\
    \            check_digit(right[i]);\n            digits_.emplace_back(left[i],right[i]);\n\
    \        }\n        while (base_ < size()) {\n            if (base_ > tree_.max_size()/4)\
    \ throw std::length_error(\"digit arithmetic tree\");\n            base_ *= 2;\n\
    \        }\n        tree_.resize(2*base_,Node{identity(),identity()});\n     \
    \   for (std::size_t i = 0; i < size(); ++i)\n            tree_[base_+i] = point(digits_[i].first,digits_[i].second);\n\
    \        for (auto p = base_; p > 1;) pull(--p);\n    }\n    std::size_t size()\
    \ const { return digits_.size(); }\n    Word radix() const { return radix_; }\n\
    \n    void set(std::size_t i,Word a,Word b) {\n        check_digit(a);\n     \
    \   check_digit(b);\n        digits_.at(i) = {a,b};\n        auto p = base_+i;\n\
    \        tree_[p] = point(a,b);\n        while ((p /= 2) != 0) pull(p);\n    }\n\
    \    void set_left(std::size_t i,Word x) { set(i,x,digits_.at(i).second); }\n\
    \    void set_right(std::size_t i,Word x) { set(i,digits_.at(i).first,x); }\n\n\
    \    Slice total(Operation op = Operation::add) const { return tree_[1][id(op)][0];\
    \ }\n    Slice summarize(std::size_t l,std::size_t r,Operation op = Operation::add,bool\
    \ incoming = false) const {\n        bounds(l,r);\n        return range(l,r,id(op),incoming);\n\
    \    }\n    Slice result_slice(std::size_t l,std::size_t r,Operation op = Operation::add)\
    \ const {\n        bounds(l,r);\n        const auto s = id(op);\n        return\
    \ range(l,r,s,range(0,l,s,false).outgoing);\n    }\n    Word digit(std::size_t\
    \ i,Operation op = Operation::add) const {\n        const auto [a,b] = digits_.at(i);\n\
    \        return single(a,b,op,range(0,i,id(op),false).outgoing).first;\n    }\n\
    \    std::optional<std::size_t> kth_nonzero(std::size_t l,std::size_t r,std::size_t\
    \ k,\n                                           Operation op = Operation::add)\
    \ const {\n        bounds(l,r);\n        if (l == r) return std::nullopt;\n  \
    \      const auto s = id(op);\n        bool incoming = range(0,l,s,false).outgoing;\n\
    \        const auto i = pick(1,0,base_,l,r,s,incoming,k);\n        if (i == size())\
    \ return std::nullopt;\n        return i;\n    }\n    std::strong_ordering compare()\
    \ const {\n        const auto s = total(Operation::subtract);\n        if (s.outgoing)\
    \ return std::strong_ordering::less;\n        return s.nonzero ? std::strong_ordering::greater\
    \ : std::strong_ordering::equal;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 2 \"tests/daily_dynamic_digit_arithmetic.cpp\"\n\n#line 5 \"tests/daily_dynamic_digit_arithmetic.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/daily_dynamic_digit_arithmetic.cpp\"\n#include\
    \ <random>\n#line 10 \"tests/daily_dynamic_digit_arithmetic.cpp\"\n\nusing D =\
    \ eez::daily::DynamicDigitArithmetic;\nusing U = D::Word;\nusing Op = D::Operation;\n\
    constexpr auto top = std::numeric_limits<U>::max();\n\nstatic std::pair<U,bool>\
    \ step(U a,U b,U radix,Op op,bool in) {\n    if (op == Op::subtract) {\n     \
    \   b += in;\n        if (a >= b) return {a-b,false};\n        return {radix-(b-a),true};\n\
    \    }\n    const auto sum = a+b, digit = sum+in;\n    if (sum<a || digit<sum\
    \ || digit>=radix) return {digit-radix,true};\n    return {digit,false};\n}\n\
    static void check(const D& d,const std::vector<U>& a,const std::vector<U>& b,std::size_t\
    \ l,\n                  std::size_t r,bool all) {\n    for (auto mode : {Op::add,Op::subtract})\
    \ {\n        const auto base = d.radix();\n        for (bool incoming : {false,true})\
    \ {\n            D::Slice s;\n            s.outgoing=incoming;\n            for\
    \ (auto i=l;i<r;++i) {\n                const auto [x,out] = step(a[i],b[i],base,mode,s.outgoing);\n\
    \                const auto lo = s.digit_sum.lo+x;\n                s.digit_sum.hi\
    \ += lo<s.digit_sum.lo;\n                s.digit_sum.lo = lo;\n              \
    \  s.nonzero += x!=0;\n                s.outgoing = out;\n            }\n    \
    \        assert(d.summarize(l,r,mode,incoming)==s);\n        }\n        D::Slice\
    \ whole,expected;\n        std::vector<std::size_t> pos;\n        for (std::size_t\
    \ i=0;i<a.size();++i) {\n            const auto [x,out] = step(a[i],b[i],base,mode,whole.outgoing);\n\
    \            whole.outgoing=out;\n            const auto sum=whole.digit_sum.lo+x;\n\
    \            whole.digit_sum.hi += sum<whole.digit_sum.lo;\n            whole.digit_sum.lo=sum;\n\
    \            whole.nonzero += x!=0;\n            if (i>=l && i<r) {\n        \
    \        if (all || i==l) assert(d.digit(i,mode)==x);\n                if (x)\
    \ pos.push_back(i);\n                const auto t=expected.digit_sum.lo+x;\n \
    \               expected.digit_sum.hi += t<expected.digit_sum.lo;\n          \
    \      expected.digit_sum.lo=t;\n                expected.outgoing=out;\n    \
    \            expected.nonzero += x!=0;\n            } else if (l==r && i+1==l)\
    \ expected.outgoing=out;\n        }\n        assert(d.total(mode)==whole && d.result_slice(l,r,mode)==expected);\n\
    \        for (std::size_t k=0;k<pos.size();++k)\n            if (all || k==pos.size()/2)\
    \ assert(d.kth_nonzero(l,r,k,mode)==pos[k]);\n        assert(!d.kth_nonzero(l,r,pos.size(),mode));\n\
    \    }\n    const auto compare = std::lexicographical_compare_three_way(a.rbegin(),a.rend(),b.rbegin(),b.rend());\n\
    \    assert(compare == d.compare());\n}\n\nint main() {\n    check(D(2,{},{}),{},{},0,0,true);\n\
    \    bool bad=false;\n    try { (void)D(1,{},{}); } catch (const std::invalid_argument&)\
    \ { bad=true; }\n    assert(bad);\n    bad=false;\n    try { (void)D(2,std::vector<U>{2},std::vector<U>{1});\
    \ }\n    catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n  \
    \  for (unsigned x=0;x<64;++x) for (unsigned y=0;y<64;++y) {\n        std::vector<U>\
    \ a(6),b(6);\n        for (unsigned i=0;i<6;++i) { a[i]=(x>>i)&1; b[i]=(y>>i)&1;\
    \ }\n        D d(2,a,b);\n        for (std::size_t l=0;l<=6;++l) for (auto r=l;r<=6;++r)\
    \ check(d,a,b,l,r,true);\n    }\n    std::mt19937_64 rng(47018);\n    const U\
    \ radices[]{2,3,10,17,97,1000000007ULL,(U{1}<<63),top-1,top};\n    for (int t=0;t<360;++t)\
    \ {\n        const auto base=radices[t%9],n=1+rng()%100;\n        std::vector<U>\
    \ a(n),b(n);\n        for (auto& x:a) x=rng()%base;\n        for (auto& x:b) x=rng()%base;\n\
    \        D d(base,a,b);\n        for (int j=0;j<125;++j) {\n            const\
    \ auto i=rng()%n;\n            if (j%3==0) d.set_left(i,a[i]=rng()%base);\n  \
    \          if (j%3==1) d.set_right(i,b[i]=rng()%base);\n            if (j%3==2)\
    \ d.set(i,a[i]=rng()%base,b[i]=rng()%base);\n            auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if (r<l) std::swap(l,r);\n            check(d,a,b,l,r,j%31==0);\n\
    \        }\n    }\n    D sample(2,std::vector<U>(5,0),std::vector<U>(5,1));\n\
    \    sample.set_left(0,1);\n    assert(sample.total().outgoing && sample.digit(1)==0);\n\
    \    sample.set_right(2,0);\n    assert(!sample.total().outgoing);\n    constexpr\
    \ std::size_t n=120000;\n    D big(10,std::vector<U>(n,9),std::vector<U>(n,0));\n\
    \    big.set_right(0,1);\n    assert(big.total().nonzero==0 && big.total().outgoing);\n\
    \    assert(big.digit(n-1)==0 && big.compare()==std::strong_ordering::greater);\n\
    \    big.set_left(n/2,7);\n    assert(big.digit(n/2)==8 && big.digit(n-1)==9 &&\
    \ big.kth_nonzero(0,n,0)==n/2);\n    D wide(top,std::vector<U>(1500,top-1),std::vector<U>(1500,0));\n\
    \    assert(wide.total().digit_sum.decimal()==\"27670116110564327421000\");\n\
    }\n"
  code: "#include \"../daily/data-structure/DynamicDigitArithmetic.hpp\"\n\n#include\
    \ <algorithm>\n#include <compare>\n#include <cassert>\n#include <limits>\n#include\
    \ <random>\n#include <stdexcept>\n#include <vector>\n\nusing D = eez::daily::DynamicDigitArithmetic;\n\
    using U = D::Word;\nusing Op = D::Operation;\nconstexpr auto top = std::numeric_limits<U>::max();\n\
    \nstatic std::pair<U,bool> step(U a,U b,U radix,Op op,bool in) {\n    if (op ==\
    \ Op::subtract) {\n        b += in;\n        if (a >= b) return {a-b,false};\n\
    \        return {radix-(b-a),true};\n    }\n    const auto sum = a+b, digit =\
    \ sum+in;\n    if (sum<a || digit<sum || digit>=radix) return {digit-radix,true};\n\
    \    return {digit,false};\n}\nstatic void check(const D& d,const std::vector<U>&\
    \ a,const std::vector<U>& b,std::size_t l,\n                  std::size_t r,bool\
    \ all) {\n    for (auto mode : {Op::add,Op::subtract}) {\n        const auto base\
    \ = d.radix();\n        for (bool incoming : {false,true}) {\n            D::Slice\
    \ s;\n            s.outgoing=incoming;\n            for (auto i=l;i<r;++i) {\n\
    \                const auto [x,out] = step(a[i],b[i],base,mode,s.outgoing);\n\
    \                const auto lo = s.digit_sum.lo+x;\n                s.digit_sum.hi\
    \ += lo<s.digit_sum.lo;\n                s.digit_sum.lo = lo;\n              \
    \  s.nonzero += x!=0;\n                s.outgoing = out;\n            }\n    \
    \        assert(d.summarize(l,r,mode,incoming)==s);\n        }\n        D::Slice\
    \ whole,expected;\n        std::vector<std::size_t> pos;\n        for (std::size_t\
    \ i=0;i<a.size();++i) {\n            const auto [x,out] = step(a[i],b[i],base,mode,whole.outgoing);\n\
    \            whole.outgoing=out;\n            const auto sum=whole.digit_sum.lo+x;\n\
    \            whole.digit_sum.hi += sum<whole.digit_sum.lo;\n            whole.digit_sum.lo=sum;\n\
    \            whole.nonzero += x!=0;\n            if (i>=l && i<r) {\n        \
    \        if (all || i==l) assert(d.digit(i,mode)==x);\n                if (x)\
    \ pos.push_back(i);\n                const auto t=expected.digit_sum.lo+x;\n \
    \               expected.digit_sum.hi += t<expected.digit_sum.lo;\n          \
    \      expected.digit_sum.lo=t;\n                expected.outgoing=out;\n    \
    \            expected.nonzero += x!=0;\n            } else if (l==r && i+1==l)\
    \ expected.outgoing=out;\n        }\n        assert(d.total(mode)==whole && d.result_slice(l,r,mode)==expected);\n\
    \        for (std::size_t k=0;k<pos.size();++k)\n            if (all || k==pos.size()/2)\
    \ assert(d.kth_nonzero(l,r,k,mode)==pos[k]);\n        assert(!d.kth_nonzero(l,r,pos.size(),mode));\n\
    \    }\n    const auto compare = std::lexicographical_compare_three_way(a.rbegin(),a.rend(),b.rbegin(),b.rend());\n\
    \    assert(compare == d.compare());\n}\n\nint main() {\n    check(D(2,{},{}),{},{},0,0,true);\n\
    \    bool bad=false;\n    try { (void)D(1,{},{}); } catch (const std::invalid_argument&)\
    \ { bad=true; }\n    assert(bad);\n    bad=false;\n    try { (void)D(2,std::vector<U>{2},std::vector<U>{1});\
    \ }\n    catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n  \
    \  for (unsigned x=0;x<64;++x) for (unsigned y=0;y<64;++y) {\n        std::vector<U>\
    \ a(6),b(6);\n        for (unsigned i=0;i<6;++i) { a[i]=(x>>i)&1; b[i]=(y>>i)&1;\
    \ }\n        D d(2,a,b);\n        for (std::size_t l=0;l<=6;++l) for (auto r=l;r<=6;++r)\
    \ check(d,a,b,l,r,true);\n    }\n    std::mt19937_64 rng(47018);\n    const U\
    \ radices[]{2,3,10,17,97,1000000007ULL,(U{1}<<63),top-1,top};\n    for (int t=0;t<360;++t)\
    \ {\n        const auto base=radices[t%9],n=1+rng()%100;\n        std::vector<U>\
    \ a(n),b(n);\n        for (auto& x:a) x=rng()%base;\n        for (auto& x:b) x=rng()%base;\n\
    \        D d(base,a,b);\n        for (int j=0;j<125;++j) {\n            const\
    \ auto i=rng()%n;\n            if (j%3==0) d.set_left(i,a[i]=rng()%base);\n  \
    \          if (j%3==1) d.set_right(i,b[i]=rng()%base);\n            if (j%3==2)\
    \ d.set(i,a[i]=rng()%base,b[i]=rng()%base);\n            auto l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if (r<l) std::swap(l,r);\n            check(d,a,b,l,r,j%31==0);\n\
    \        }\n    }\n    D sample(2,std::vector<U>(5,0),std::vector<U>(5,1));\n\
    \    sample.set_left(0,1);\n    assert(sample.total().outgoing && sample.digit(1)==0);\n\
    \    sample.set_right(2,0);\n    assert(!sample.total().outgoing);\n    constexpr\
    \ std::size_t n=120000;\n    D big(10,std::vector<U>(n,9),std::vector<U>(n,0));\n\
    \    big.set_right(0,1);\n    assert(big.total().nonzero==0 && big.total().outgoing);\n\
    \    assert(big.digit(n-1)==0 && big.compare()==std::strong_ordering::greater);\n\
    \    big.set_left(n/2,7);\n    assert(big.digit(n/2)==8 && big.digit(n-1)==9 &&\
    \ big.kth_nonzero(0,n,0)==n/2);\n    D wide(top,std::vector<U>(1500,top-1),std::vector<U>(1500,0));\n\
    \    assert(wide.total().digit_sum.decimal()==\"27670116110564327421000\");\n\
    }\n"
  dependsOn:
  - daily/data-structure/DynamicDigitArithmetic.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_digit_arithmetic.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_digit_arithmetic.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_digit_arithmetic.cpp
- /library/tests/daily_dynamic_digit_arithmetic.cpp.html
title: tests/daily_dynamic_digit_arithmetic.cpp
---
