---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/PatersonStockmeyer.hpp
    title: "Paterson\u2013Stockmeyer \u6CD5\u306B\u3088\u308B\u591A\u9805\u5F0F\u8A55\
      \u4FA1"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/PatersonStockmeyer.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PatersonStockmeyer.hpp.html\n\
    #line 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned\
    \ k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\");\n   \
    \ if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n#line 4 \"daily/linear-algebra/PatersonStockmeyer.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #line 9 \"daily/linear-algebra/PatersonStockmeyer.hpp\"\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Value is an associative algebra\
    \ element. Multiplication is ordered: left * right.\ntemplate<class Value,class\
    \ Multiply>\nclass PatersonStockmeyer {\n    std::size_t max_terms_,block_;\n\
    \    Multiply multiply_;\n    std::vector<Value> baby_;\n    std::optional<Value>\
    \ giant_;\n\npublic:\n    PatersonStockmeyer(Value base,Value one,std::size_t\
    \ max_terms,Multiply multiply,\n                       std::size_t block=0):\n\
    \        max_terms_(max_terms),block_(block),multiply_(std::move(multiply)) {\n\
    \        if (!max_terms_||block_>max_terms_) throw std::invalid_argument(\"polynomial\
    \ evaluation block\");\n        if (!block_) {\n            block_=integer_kth_root(max_terms_,2);\n\
    \            if (block_*block_<max_terms_) ++block_;\n        }\n        baby_.reserve(block_);\n\
    \        baby_.push_back(std::move(one));\n        if (block_>1) {\n         \
    \   baby_.push_back(base);\n            for (std::size_t i=2;i<block_;++i) baby_.push_back(multiply_(std::as_const(baby_.back()),std::as_const(base)));\n\
    \        }\n        if (max_terms_>block_) {\n            if (block_==1) giant_.emplace(std::move(base));\n\
    \            else giant_.emplace(multiply_(std::as_const(baby_.back()),std::as_const(base)));\n\
    \        }\n    }\n\n    std::size_t block_size() const noexcept { return block_;\
    \ }\n    std::size_t capacity() const noexcept { return max_terms_; }\n\n    //\
    \ add_scaled(acc, coefficient, power) adds coefficient * power to acc.\n    //\
    \ Coefficients are low degree first and act on the LEFT; they need not commute\
    \ with base.\n    template<class Coefficient,class AddScaled>\n    Value evaluate(std::span<const\
    \ Coefficient> polynomial,Value zero,AddScaled&& add_scaled) {\n        if (polynomial.size()>max_terms_)\
    \ throw std::length_error(\"polynomial exceeds plan capacity\");\n        if (polynomial.empty())\
    \ return zero;\n        auto groups=1+(polynomial.size()-1)/block_;\n        const\
    \ auto largest=groups-1;\n        while (groups-->0) {\n            if (groups!=largest)\
    \ zero=multiply_(std::as_const(zero),std::as_const(*giant_));\n            const\
    \ auto offset=groups*block_;\n            const auto count=std::min(polynomial.size()-offset,block_);\n\
    \            for (std::size_t i=0;i<count;++i) add_scaled(zero,polynomial[offset+i],std::as_const(baby_[i]));\n\
    \        }\n        return zero;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"tests/daily_paterson_stockmeyer.cpp\"\n#include <array>\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing M=std::array<std::array<int,3>,3>;\n\
    static constexpr int mod=97;\n\nstatic M multiply(const M& a,const M& b) {\n \
    \   M c{};\n    for (unsigned i=0;i<3;++i)\n        for (unsigned j=0;j<3;++j)\n\
    \            for (unsigned k=0;k<3;++k) c[i][j]=(c[i][j]+a[i][k]*b[k][j])%mod;\n\
    \    return c;\n}\n\nint main() {\n    std::mt19937 rng(669257);\n    const auto\
    \ draw=[&] {\n        M out{};\n        for (auto& row:out) for (auto& v:row)\
    \ v=rng()%mod;\n        return out;\n    };\n    M identity{};\n    for (unsigned\
    \ i=0;i<3;++i) identity[i][i]=1;\n    const auto add_scaled=[](M& z,int a,const\
    \ M& x){\n        for (unsigned i=0;i<3;++i)\n            for (unsigned j=0;j<3;++j)\
    \ z[i][j]=(z[i][j]+a*x[i][j])%mod;\n    };\n    const auto matrix_scale_add=[](M&\
    \ z,const M& a,const M& x) {\n        const auto term=multiply(a,x);\n       \
    \ for (unsigned i=0;i<3;++i)\n            for (unsigned j=0;j<3;++j) z[i][j]=(z[i][j]+term[i][j])%mod;\n\
    \    };\n    for (int z=0;z<1100;++z) {\n        const auto base=draw();\n   \
    \     const std::size_t terms=1+rng()%100;\n        const std::size_t manual=z%2?rng()%(terms+1):0;\n\
    \        std::size_t calls=0;\n        const auto measured=[&](const M& x,const\
    \ M& y) { ++calls;return multiply(x,y); };\n        PatersonStockmeyer plan(base,identity,terms,measured,manual);\n\
    \        const auto block=plan.block_size();\n        const auto baked=block>1?(block-2)+(terms>block?1U:0U):0U;\n\
    \        assert(calls==baked&&plan.capacity()==terms);\n        if (!manual) assert(block*block>=terms&&(block-1)*(block-1)<terms);\n\
    \        for (int query=0;query<4;++query) {\n            const std::size_t size=rng()%(terms+1);\n\
    \            std::vector<int> scalar(size);\n            std::vector<M> matrix(size);\n\
    \            for (auto& c:scalar) c=rng()%mod;\n            for (auto& c:matrix)\
    \ c=draw();\n            M expected_scalar{},expected_matrix{};\n            for\
    \ (std::size_t i=size;i-->0;) {\n                expected_scalar=multiply(expected_scalar,base);\n\
    \                add_scaled(expected_scalar,scalar[i],identity);\n           \
    \     expected_matrix=multiply(expected_matrix,base);\n                matrix_scale_add(expected_matrix,matrix[i],identity);\n\
    \            }\n            const auto before=calls;\n            assert(plan.evaluate<int>(scalar,M{},add_scaled)==expected_scalar);\n\
    \            assert(plan.evaluate<M>(matrix,M{},matrix_scale_add)==expected_matrix);\n\
    \            assert(calls-before==(size?2*((size-1)/block):0));\n        }\n \
    \   }\n    auto q=PatersonStockmeyer(3LL,1LL,3,[](auto a,auto b){return a*b;});\n\
    \    auto combine=[](auto& acc,auto c,auto x){acc+=c*x;};\n    const std::vector<int>\
    \ p{1,2,3};\n    assert(q.evaluate<int>(p,0,combine)==34);\n    try { (void)q.evaluate<int>(std::vector<int>(4),0,combine);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)PatersonStockmeyer(3LL,1LL,2,[](auto\
    \ a,auto b){return a*b;},3);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/linear-algebra/PatersonStockmeyer.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing M=std::array<std::array<int,3>,3>;\n\
    static constexpr int mod=97;\n\nstatic M multiply(const M& a,const M& b) {\n \
    \   M c{};\n    for (unsigned i=0;i<3;++i)\n        for (unsigned j=0;j<3;++j)\n\
    \            for (unsigned k=0;k<3;++k) c[i][j]=(c[i][j]+a[i][k]*b[k][j])%mod;\n\
    \    return c;\n}\n\nint main() {\n    std::mt19937 rng(669257);\n    const auto\
    \ draw=[&] {\n        M out{};\n        for (auto& row:out) for (auto& v:row)\
    \ v=rng()%mod;\n        return out;\n    };\n    M identity{};\n    for (unsigned\
    \ i=0;i<3;++i) identity[i][i]=1;\n    const auto add_scaled=[](M& z,int a,const\
    \ M& x){\n        for (unsigned i=0;i<3;++i)\n            for (unsigned j=0;j<3;++j)\
    \ z[i][j]=(z[i][j]+a*x[i][j])%mod;\n    };\n    const auto matrix_scale_add=[](M&\
    \ z,const M& a,const M& x) {\n        const auto term=multiply(a,x);\n       \
    \ for (unsigned i=0;i<3;++i)\n            for (unsigned j=0;j<3;++j) z[i][j]=(z[i][j]+term[i][j])%mod;\n\
    \    };\n    for (int z=0;z<1100;++z) {\n        const auto base=draw();\n   \
    \     const std::size_t terms=1+rng()%100;\n        const std::size_t manual=z%2?rng()%(terms+1):0;\n\
    \        std::size_t calls=0;\n        const auto measured=[&](const M& x,const\
    \ M& y) { ++calls;return multiply(x,y); };\n        PatersonStockmeyer plan(base,identity,terms,measured,manual);\n\
    \        const auto block=plan.block_size();\n        const auto baked=block>1?(block-2)+(terms>block?1U:0U):0U;\n\
    \        assert(calls==baked&&plan.capacity()==terms);\n        if (!manual) assert(block*block>=terms&&(block-1)*(block-1)<terms);\n\
    \        for (int query=0;query<4;++query) {\n            const std::size_t size=rng()%(terms+1);\n\
    \            std::vector<int> scalar(size);\n            std::vector<M> matrix(size);\n\
    \            for (auto& c:scalar) c=rng()%mod;\n            for (auto& c:matrix)\
    \ c=draw();\n            M expected_scalar{},expected_matrix{};\n            for\
    \ (std::size_t i=size;i-->0;) {\n                expected_scalar=multiply(expected_scalar,base);\n\
    \                add_scaled(expected_scalar,scalar[i],identity);\n           \
    \     expected_matrix=multiply(expected_matrix,base);\n                matrix_scale_add(expected_matrix,matrix[i],identity);\n\
    \            }\n            const auto before=calls;\n            assert(plan.evaluate<int>(scalar,M{},add_scaled)==expected_scalar);\n\
    \            assert(plan.evaluate<M>(matrix,M{},matrix_scale_add)==expected_matrix);\n\
    \            assert(calls-before==(size?2*((size-1)/block):0));\n        }\n \
    \   }\n    auto q=PatersonStockmeyer(3LL,1LL,3,[](auto a,auto b){return a*b;});\n\
    \    auto combine=[](auto& acc,auto c,auto x){acc+=c*x;};\n    const std::vector<int>\
    \ p{1,2,3};\n    assert(q.evaluate<int>(p,0,combine)==34);\n    try { (void)q.evaluate<int>(std::vector<int>(4),0,combine);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)PatersonStockmeyer(3LL,1LL,2,[](auto\
    \ a,auto b){return a*b;},3);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/linear-algebra/PatersonStockmeyer.hpp
  - daily/math/IntegerKthRoot.hpp
  isVerificationFile: false
  path: tests/daily_paterson_stockmeyer.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_paterson_stockmeyer.cpp
layout: document
redirect_from:
- /library/tests/daily_paterson_stockmeyer.cpp
- /library/tests/daily_paterson_stockmeyer.cpp.html
title: tests/daily_paterson_stockmeyer.cpp
---
