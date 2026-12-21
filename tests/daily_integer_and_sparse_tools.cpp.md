---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CombinationGrayWalk.hpp
    title: "\u56FA\u5B9A\u500B\u6570\u306E\u7D44\u5408\u305B\u306EGray\u9806\u5217\
      \u6319"
  - icon: ':warning:'
    path: daily/fps/SparsePolynomial.hpp
    title: "\u5DE8\u5927\u6307\u6570\u3092\u542B\u3080\u758E\u591A\u9805\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/PackedBitMatrixProduct.hpp
    title: "\u30D3\u30C3\u30C8\u8A70\u3081\u3057\u305F\u4E8C\u5143\u884C\u5217\u306E\
      \u7A4D"
  - icon: ':heavy_check_mark:'
    path: daily/math/BinomialPrefixQueries.hpp
    title: "\u4E8C\u9805\u4FC2\u6570\u306E\u524D\u65B9\u548C\u30AF\u30A8\u30EA"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/PackedBitMatrixProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PackedBitMatrixProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Dense F_2 matrix with a portable\
    \ block-table product.\nclass PackedBitMatrix {\n    using U=std::uint64_t;\n\
    \    std::size_t rows_,cols_,words_;\n    std::vector<U> data_;\n    void check(std::size_t\
    \ i,std::size_t j) const {\n        if(i>=rows_||j>=cols_)throw std::out_of_range(\"\
    bit matrix coordinate\");\n    }\npublic:\n    PackedBitMatrix(std::size_t rows,std::size_t\
    \ cols)\n        :rows_(rows),cols_(cols),words_(cols/64+(cols%64!=0)) {\n   \
    \     if(words_&&rows>data_.max_size()/words_)throw std::length_error(\"bit matrix\
    \ is too large\");\n        data_.resize(rows*words_);\n    }\n    std::size_t\
    \ rows() const{return rows_;}\n    std::size_t cols() const{return cols_;}\n \
    \   bool get(std::size_t i,std::size_t j) const{\n        check(i,j);return (data_[i*words_+j/64]>>(j%64))&1;\n\
    \    }\n    void set(std::size_t i,std::size_t j,bool value=true) {\n        check(i,j);\n\
    \        auto& w=data_[i*words_+j/64];\n        const U b=U{1}<<(j%64);\n    \
    \    if(value)w|=b;else w&=~b;\n    }\n    PackedBitMatrix multiply(const PackedBitMatrix&\
    \ b,unsigned block_bits=8) const {\n        if(cols_!=b.rows_)throw std::invalid_argument(\"\
    bit matrix product dimensions\");\n        if(!block_bits||block_bits>10)throw\
    \ std::invalid_argument(\"block_bits must be in [1,10]\");\n        PackedBitMatrix\
    \ c(rows_,b.cols_);\n        if(!rows_||!cols_||!c.words_)return c;\n        std::vector<U>\
    \ table;\n        const auto k=std::size_t{1}<<std::min<std::size_t>(block_bits,cols_);\n\
    \        if(c.words_>table.max_size()/k)throw std::length_error(\"bit product\
    \ work table too large\");\n        table.resize(k*c.words_);\n        for(std::size_t\
    \ first=0;first<cols_;){\n            const auto bits=std::min<std::size_t>(block_bits,cols_-first);\n\
    \            const auto masks=U{1}<<bits;\n            for(std::size_t j=0;j<bits;++j){\n\
    \                const auto power=std::size_t{1}<<j;\n                const auto*\
    \ row=b.data_.data()+(first+j)*c.words_;\n                for(std::size_t h=0;h<power;++h){\n\
    \                    const auto* from=table.data()+h*c.words_;\n             \
    \       auto* to=table.data()+(h+power)*c.words_;\n                    for(std::size_t\
    \ w=0;w<c.words_;++w)to[w]=from[w]^row[w];\n                }\n            }\n\
    \            const auto shift=first%64;\n            const auto w=first/64;\n\
    \            for(std::size_t i=0;i<rows_;++i){\n                U mask=data_[i*words_+w]>>shift;\n\
    \                if(shift+bits>64)mask|=data_[i*words_+w+1]<<(64-shift);\n   \
    \             mask&=masks-1;\n                if(!mask)continue;\n           \
    \     auto* to=c.data_.data()+i*c.words_;\n                const auto* from=table.data()+mask*c.words_;\n\
    \                for(std::size_t j=0;j<c.words_;++j)to[j]^=from[j];\n        \
    \    }\n            first+=bits;\n        }\n        return c;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"daily/math/BinomialPrefixQueries.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BinomialPrefixQueries.hpp.html\n\
    #line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#line 9 \"daily/math/PrimeCombinatorics.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass PrimeCombinatorics {\n    using U = std::uint32_t;\n \
    \   using W = std::uint64_t;\n\n    U p_;\n    static bool is_prime(U p) {\n \
    \       if (p < 2) return false;\n        for (U d = 2; d <= p / d; ++d) if (p\
    \ % d == 0) return false;\n        return true;\n    }\n\n    U mul(U a, U b)\
    \ const { return W(a) * b % p_; }\n    U power(U a, U e) const {\n        U r\
    \ = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r = mul(r, a);\n\
    \        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\npublic:\n\
    \    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p) || n >=\
    \ p) throw std::invalid_argument(\"need prime p and limit below p\");\n      \
    \  if (n >= fact_.max_size()) throw std::length_error(\"factorial table too large\"\
    );\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
    \        fact_[0] = 1;\n        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i\
    \ - 1], i);\n        inv_fact_[n] = power(fact_[n], p_ - 2);\n        for (U i\
    \ = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);\n    }\n\n    U modulus()\
    \ const { return p_; }\n    U limit() const { return static_cast<U>(fact_.size()\
    \ - 1); }\n    U factorial(U n) const {\n        assert(n <= limit());\n     \
    \   return fact_[n];\n    }\n    U inv_factorial(U n) const {\n        assert(n\
    \ <= limit());\n        return inv_fact_[n];\n    }\n    U inverse(U n) const\
    \ {\n        assert(n > 0 && n <= limit());\n        return mul(inv_fact_[n],\
    \ fact_[n - 1]);\n    }\n    U choose(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) :\
    \ 0;\n    }\n    U permute(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;\n    }\n    U multi_choose(U\
    \ n, U k) const {\n        if (k == 0) return 1;\n        if (n == 0) return 0;\n\
    \        assert(W(n) + k - 1 <= limit());\n        return choose(static_cast<U>(W(n)\
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 5 \"daily/math/BinomialPrefixQueries.hpp\"\
    \n#include <cmath>\n#line 8 \"daily/math/BinomialPrefixQueries.hpp\"\n#include\
    \ <span>\n#include <utility>\n#line 11 \"daily/math/BinomialPrefixQueries.hpp\"\
    \n\nnamespace eez::daily {\n\n// For each (n,k) compute sum_{j=0}^{min(n,k)} C(n,j)\
    \ mod prime.\ninline std::vector<std::uint32_t> binomial_prefix_queries(\n   \
    \ std::span<const std::pair<std::uint32_t,std::uint32_t>> queries,std::uint32_t\
    \ prime) {\n    using U=std::uint32_t;\n    using W=std::uint64_t;\n    struct\
    \ Query{U n,k;std::size_t index;W block;};\n    U limit=0;\n    for(auto [n,k]:queries){(void)k;limit=std::max(limit,n);}\n\
    \    const PrimeCombinatorics fact(prime,limit);\n    const auto sq=std::max<std::size_t>(1,std::size_t(std::sqrt(static_cast<long\
    \ double>(queries.size()))));\n    const W width=std::max<W>(1,(W(limit)+1)/sq);\n\
    \    std::vector<Query> order;\n    order.reserve(queries.size());\n    for(std::size_t\
    \ i=0;i<queries.size();++i){\n        auto [n,k]=queries[i];k=std::min(n,k);\n\
    \        order.push_back({n,k,i,k/width});\n    }\n    std::sort(order.begin(),order.end(),[](const\
    \ Query& a,const Query& b){\n        if(a.block!=b.block)return a.block<b.block;\n\
    \        if(a.n!=b.n)return a.n<b.n;\n        return a.k<b.k;\n    });\n    const\
    \ auto add=[&](U a,U b){const W s=W(a)+b;return U(s>=prime?s-prime:s);};\n   \
    \ const auto sub=[&](U a,U b){return a>=b?a-b:a+(prime-b);};\n    W block=~W{0};\n\
    \    U n=0,k=0,s=1;\n    std::vector<U> ans(queries.size());\n    for(const auto&\
    \ q:order){\n        if(q.block!=block){block=q.block;n=k=0;s=1;}\n        //\
    \ Traverse n only upwards inside a block; no inverse of 2 is required.\n     \
    \   while(n<q.n){s=sub(add(s,s),fact.choose(n,k));++n;}\n        while(k<q.k){++k;s=add(s,fact.choose(n,k));}\n\
    \        while(k>q.k){s=sub(s,fact.choose(n,k));--k;}\n        ans[q.index]=s;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/SignedDecimalInteger.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
    #include <compare>\n#line 6 \"daily/math/SignedDecimalInteger.hpp\"\n#include\
    \ <limits>\n#line 8 \"daily/math/SignedDecimalInteger.hpp\"\n#include <string>\n\
    #include <string_view>\n#line 12 \"daily/math/SignedDecimalInteger.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Signed decimal I/O and ordinary integer arithmetic. Multiplication\
    \ is schoolbook.\nclass SignedDecimalInteger {\n    using U=std::uint32_t;\n \
    \   using W=std::uint64_t;\n    static constexpr U base=1'000'000'000;\n    std::vector<U>\
    \ limbs_;\n    bool negative_=false;\n    void normalize() {\n        while(!limbs_.empty()&&!limbs_.back())limbs_.pop_back();\n\
    \        if(limbs_.empty())negative_=false;\n    }\n    static std::strong_ordering\
    \ compare_abs(const SignedDecimalInteger& a,const SignedDecimalInteger& b) {\n\
    \        if(a.limbs_.size()!=b.limbs_.size())return a.limbs_.size()<=>b.limbs_.size();\n\
    \        for(auto i=a.limbs_.size();i-- >0;)if(a.limbs_[i]!=b.limbs_[i])return\
    \ a.limbs_[i]<=>b.limbs_[i];\n        return std::strong_ordering::equal;\n  \
    \  }\n    static void sub_abs(std::vector<U>& a,const std::vector<U>& b) {\n \
    \       U carry=0;\n        for(std::size_t i=0;i<a.size();++i){\n           \
    \ const U v=(i<b.size()?b[i]:0)+carry;\n            carry=a[i]<v;\n          \
    \  a[i]=a[i]+(carry?base:0)-v;\n        }\n    }\npublic:\n    SignedDecimalInteger()=default;\n\
    \    explicit SignedDecimalInteger(std::string_view s) {\n        std::size_t\
    \ begin=0;\n        if(!s.empty()&&(s[0]=='-'||s[0]=='+')){negative_=s[0]=='-';++begin;}\n\
    \        if(begin==s.size())throw std::invalid_argument(\"missing integer digits\"\
    );\n        for(auto end=s.size();end>begin;){\n            const auto first=end-begin>9?end-9:begin;\n\
    \            U v=0;\n            for(auto i=first;i<end;++i){\n              \
    \  if(s[i]<'0'||s[i]>'9')throw std::invalid_argument(\"invalid decimal digit\"\
    );\n                v=10*v+U(s[i]-'0');\n            }\n            limbs_.push_back(v);\n\
    \            end=first;\n        }\n        normalize();\n    }\n    std::string\
    \ str() const {\n        if(limbs_.empty())return \"0\";\n        std::string\
    \ out=negative_?\"-\":\"\";\n        out+=std::to_string(limbs_.back());\n   \
    \     for(auto i=limbs_.size()-1;i-- >0;){\n            const auto s=std::to_string(limbs_[i]);\n\
    \            out.append(9-s.size(),'0');out+=s;\n        }\n        return out;\n\
    \    }\n    friend bool operator==(const SignedDecimalInteger&,const SignedDecimalInteger&)=default;\n\
    \    friend std::strong_ordering operator<=>(const SignedDecimalInteger& a,const\
    \ SignedDecimalInteger& b){\n        if(a.negative_!=b.negative_)return a.negative_?std::strong_ordering::less:std::strong_ordering::greater;\n\
    \        const auto r=compare_abs(a,b);\n        return a.negative_?0<=>r:r;\n\
    \    }\n    SignedDecimalInteger operator-() const {\n        auto out=*this;\n\
    \        if(!limbs_.empty())out.negative_=!negative_;\n        return out;\n \
    \   }\n    friend SignedDecimalInteger operator+(SignedDecimalInteger a,SignedDecimalInteger\
    \ b){\n        if(a.negative_!=b.negative_){\n            if(compare_abs(a,b)<0)std::swap(a,b);\n\
    \            sub_abs(a.limbs_,b.limbs_);a.normalize();\n            return a;\n\
    \        }\n        if(a.limbs_.size()<b.limbs_.size())std::swap(a,b);\n     \
    \   U carry=0;\n        for(std::size_t i=0;i<a.limbs_.size();++i){\n        \
    \    const U x=a.limbs_[i]+(i<b.limbs_.size()?b.limbs_[i]:0)+carry;\n        \
    \    carry=x>=base;a.limbs_[i]=x-(carry?base:0);\n        }\n        if(carry)a.limbs_.push_back(carry);\n\
    \        return a;\n    }\n    friend SignedDecimalInteger operator-(const SignedDecimalInteger&\
    \ a,const SignedDecimalInteger& b){return a+(-b);}\n    friend SignedDecimalInteger\
    \ operator*(const SignedDecimalInteger& a,const SignedDecimalInteger& b){\n  \
    \      SignedDecimalInteger c;\n        if(a.limbs_.empty()||b.limbs_.empty())return\
    \ c;\n        if(a.limbs_.size()>c.limbs_.max_size()-b.limbs_.size())\n      \
    \      throw std::length_error(\"decimal product length overflow\");\n       \
    \ c.limbs_.resize(a.limbs_.size()+b.limbs_.size());\n        c.negative_=a.negative_!=b.negative_;\n\
    \        for(std::size_t i=0;i<a.limbs_.size();++i){\n            W carry=0;\n\
    \            for(std::size_t j=0;j<b.limbs_.size();++j){\n                const\
    \ W v=W(a.limbs_[i])*b.limbs_[j]+c.limbs_[i+j]+carry;\n                c.limbs_[i+j]=U(v%base);carry=v/base;\n\
    \            }\n            c.limbs_[i+b.limbs_.size()]=U(carry);\n        }\n\
    \        c.normalize();\n        return c;\n    }\n    std::pair<SignedDecimalInteger,std::int64_t>\
    \ divmod(U d) const {\n        if(!d)throw std::invalid_argument(\"integer division\
    \ by zero\");\n        auto a=*this;\n        W r=0;\n        for(auto i=a.limbs_.size();i--\
    \ >0;){\n            const W v=r*base+a.limbs_[i];\n            a.limbs_[i]=U(v/d);r=v%d;\n\
    \        }\n        a.normalize();\n        const auto signed_r=std::int64_t(r);\n\
    \        return {std::move(a),negative_?-signed_r:signed_r};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/fps/SparsePolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SparsePolynomial.hpp.html\n\
    #line 7 \"daily/fps/SparsePolynomial.hpp\"\n#include <optional>\n#include <queue>\n\
    #line 12 \"daily/fps/SparsePolynomial.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass SparsePolynomial {\npublic:\n    using U=std::uint64_t;\n    using\
    \ Term=std::pair<U,T>;\nprivate:\n    T zero_,one_;\n    std::vector<Term> terms_;\n\
    \    T pow(T x,U e) const {\n        T q=one_;\n        while(e){\n          \
    \  if(e&1)q=q*x;\n            e>>=1;\n            if(e)x=x*x;\n        }\n   \
    \     return q;\n    }\npublic:\n    SparsePolynomial(std::vector<Term> terms,const\
    \ T& zero,const T& one)\n        :zero_(zero),one_(one) {\n        std::sort(terms.begin(),terms.end(),[](const\
    \ Term& a,const Term& b){return a.first<b.first;});\n        for(std::size_t i=0;i<terms.size();){\n\
    \            const U degree=terms[i].first;\n            T sum=std::move(terms[i].second);\n\
    \            for(++i;i<terms.size()&&terms[i].first==degree;++i)sum=sum+terms[i].second;\n\
    \            if(!(sum==zero_))terms_.emplace_back(degree,std::move(sum));\n  \
    \      }\n    }\n    const std::vector<Term>& terms() const{return terms_;}\n\
    \    T evaluate(const T& x) const {\n        if(terms_.empty())return zero_;\n\
    \        T a=terms_.back().second;\n        for(auto i=terms_.size()-1;i-- >0;)\n\
    \            a=a*pow(x,terms_[i+1].first-terms_[i].first)+terms_[i].second;\n\
    \        return a*pow(x,terms_[0].first);\n    }\n    SparsePolynomial multiply(const\
    \ SparsePolynomial& b,std::optional<U> max_degree={}) const {\n        SparsePolynomial\
    \ out({},zero_,one_);\n        if(terms_.empty()||b.terms_.empty())return out;\n\
    \        const auto& small=terms_.size()<=b.terms_.size()?terms_:b.terms_;\n \
    \       const auto& large=terms_.size()<=b.terms_.size()?b.terms_:terms_;\n  \
    \      const U cap=max_degree.value_or(std::numeric_limits<U>::max());\n     \
    \   if(!max_degree&&small.back().first>cap-large.back().first)\n            throw\
    \ std::overflow_error(\"sparse polynomial degree overflow\");\n        struct\
    \ Cursor{U degree;std::size_t i,j;};\n        const auto later=[](const Cursor&\
    \ a,const Cursor& b){return a.degree>b.degree;};\n        std::priority_queue<Cursor,std::vector<Cursor>,decltype(later)>\
    \ q(later);\n        // Each row i contributes the increasing stream deg(small[i])+deg(large[j]).\n\
    \        const auto enter=[&](std::size_t i,std::size_t j){\n            if(j<large.size()&&small[i].first<=cap&&large[j].first<=cap-small[i].first)\n\
    \                q.push({small[i].first+large[j].first,i,j});\n        };\n  \
    \      for(std::size_t i=0;i<small.size();++i)enter(i,0);\n        while(!q.empty()){\n\
    \            const U e=q.top().degree;\n            T sum=zero_;\n           \
    \ do{\n                const auto r=q.top();q.pop();\n                sum=sum+small[r.i].second*large[r.j].second;\n\
    \                enter(r.i,r.j+1);\n            }while(!q.empty()&&q.top().degree==e);\n\
    \            if(!(sum==zero_))out.terms_.emplace_back(e,std::move(sum));\n   \
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/CombinationGrayWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationGrayWalk.hpp.html\n\
    #include <bit>\n#line 6 \"daily/algorithm/CombinationGrayWalk.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct CombinationGrayStep {\n    std::uint64_t mask;\n    unsigned\
    \ removed,added; // Both equal n on the first combination.\n};\n\n// Consecutive\
    \ k-subsets differ by exactly one removal and one insertion.\n// Return false\
    \ from visit to stop early.\ntemplate<class Visit>\nbool combination_gray_walk(unsigned\
    \ n,unsigned k,Visit visit) {\n    if(n>64||k>n)throw std::invalid_argument(\"\
    combination Gray walk dimensions\");\n    using U=std::uint64_t;\n    U previous=0;\n\
    \    bool first=true;\n    const auto dfs=[&](auto&& self,unsigned left,unsigned\
    \ need,U prefix,bool reverse)->bool {\n        if(!need||need==left){\n      \
    \      const U low=left==64?~U{0}:(U{1}<<left)-1;\n            const U mask=need?prefix|low:prefix;\n\
    \            const bool keep=first ? visit(CombinationGrayStep{mask,n,n}) :\n\
    \                visit(CombinationGrayStep{mask,unsigned(std::countr_zero(previous&~mask)),\n\
    \                                                unsigned(std::countr_zero(mask&~previous))});\n\
    \            previous=mask;first=false;\n            return keep;\n        }\n\
    \        const U top=U{1}<<(left-1);\n        if(reverse)\n            return\
    \ self(self,left-1,need-1,prefix|top,false)&&self(self,left-1,need,prefix,true);\n\
    \        return self(self,left-1,need,prefix,false)&&self(self,left-1,need-1,prefix|top,true);\n\
    \    };\n    return dfs(dfs,n,k,U{0},false);\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 12 \"tests/daily_integer_and_sparse_tools.cpp\"\
    \n#include <random>\n#line 15 \"tests/daily_integer_and_sparse_tools.cpp\"\n\n\
    using namespace eez::daily;\nusing U=std::uint64_t;\nusing I=std::int64_t;\n\n\
    void bit_matrix(std::mt19937_64& rng){\n    for(unsigned t=0;t<500;++t){\n   \
    \     const unsigned n=rng()%20,m=rng()%143,k=rng()%93;\n        std::vector<bool>\
    \ av(n*m),bv(m*k);\n        PackedBitMatrix a(n,m),b(m,k);\n        for(unsigned\
    \ i=0;i<n;++i)for(unsigned j=0;j<m;++j)\n            a.set(i,j,av[i*m+j]=rng()&1);\n\
    \        for(unsigned i=0;i<m;++i)for(unsigned j=0;j<k;++j)\n            b.set(i,j,bv[i*k+j]=rng()&1);\n\
    \        auto c=a.multiply(b,1+t%10);\n        assert(c.rows()==n&&c.cols()==k);\n\
    \        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<k;++j){\n            bool\
    \ e=false;\n            for(unsigned h=0;h<m;++h)e^=av[i*m+h]&&bv[h*k+j];\n  \
    \          assert(c.get(i,j)==e);\n        }\n    }\n}\nvoid binomial(std::mt19937_64&\
    \ rng){\n    using Z=std::uint32_t;\n    for(Z p:{2u,3u,101u,65537u,4294967291u}){\n\
    \        const Z n=std::min(Z{140},p-1);\n        std::vector<std::vector<Z>>\
    \ pref(n+1);\n        std::vector<Z> row(n+1);\n        row[0]=1;\n        for(Z\
    \ i=0;i<=n;++i){\n            for(Z j=i;j>0;--j)row[j]=Z((U(row[j])+row[j-1])%p);\n\
    \            U s=0;\n            for(Z j=0;j<=i;++j){s=(s+row[j])%p;pref[i].push_back(Z(s));}\n\
    \        }\n        std::vector<std::pair<Z,Z>> queries;\n        for(Z i=0;i<=n;++i)for(Z\
    \ j=0;j<=n+4;++j)queries.emplace_back(i,j);\n        std::shuffle(queries.begin(),queries.end(),rng);\n\
    \        const auto ans=binomial_prefix_queries(queries,p);\n        for(std::size_t\
    \ q=0;q<queries.size();++q){\n            const auto [a,b]=queries[q];\n     \
    \       assert(ans[q]==pref[a][std::min(a,b)]);\n        }\n    }\n}\nU mod_decimal(const\
    \ std::string& s,U p){\n    U z=0;\n    for(char c:s)if(c!='-')z=(z*10+(c-'0'))%p;\n\
    \    return s[0]=='-'&&z?p-z:z;\n}\nvoid decimal(std::mt19937_64& rng){\n    using\
    \ B=SignedDecimalInteger;\n    for(unsigned t=0;t<14000;++t){\n        const I\
    \ a=I(rng()%2000000001)-1000000000,b=I(rng()%2000000001)-1000000000;\n       \
    \ const B p(std::to_string(a)),q(std::to_string(b));\n        assert((p<=>q)==(a<=>b));\n\
    \        assert((p+q).str()==std::to_string(a+b));\n        assert((p-q).str()==std::to_string(a-b));\n\
    \        assert((p*q).str()==std::to_string(a*b));\n        const auto d=(t%2)?std::uint32_t(rng()%4294967295ULL+1):std::uint32_t(1+rng()%1000);\n\
    \        const auto [r,s]=p.divmod(d);\n        assert(r.str()==std::to_string(a/d)&&s==a%d);\n\
    \    }\n    assert(B(\"-000\")==B(\"0\")&&B(\"+000123\").str()==\"123\");\n  \
    \  const unsigned n=1400;\n    const B a(std::string(n,'9'));\n    const std::string\
    \ squared=std::string(n-1,'9')+\"8\"+std::string(n-1,'0')+\"1\";\n    assert((a*a).str()==squared);\n\
    \    assert((a+B(\"1\")).str()==\"1\"+std::string(n,'0'));\n    auto gen=[&]{\n\
    \        std::string s=rng()&1?\"-\":\"\";\n        s.push_back(char('1'+rng()%9));\n\
    \        const auto n0=rng()%1000;\n        for(std::size_t i=0;i<n0;++i)s.push_back(char('0'+rng()%10));\n\
    \        return s;\n    };\n    for(unsigned t=0;t<260;++t){\n        auto x=gen(),y=gen();\n\
    \        const B p(x),q(y);\n        const auto r=(p*q).str();\n        for(U\
    \ m:{65537,999983,1000000007})\n            assert(mod_decimal(r,m)==mod_decimal(x,m)*mod_decimal(y,m)%m);\n\
    \        assert((p+q)-q==p);\n    }\n}\nvoid sparse(std::mt19937_64& rng){\n \
    \   using F=ModInt<5>;\n    using S=SparsePolynomial<F>;\n    for(unsigned t=0;t<2100;++t){\n\
    \        std::vector<S::Term> a,b;\n        std::vector<F> da(100),db(100);\n\
    \        for(unsigned i=0;i<t%40;++i){\n            U d=rng()%100;F x=rng()%5;\n\
    \            da[d]+=x;a.emplace_back(d,x);\n            d=rng()%100;x=rng()%5;\n\
    \            db[d]+=x;b.emplace_back(d,x);\n        }\n        const S p(a,0,1),q(b,0,1);\n\
    \        const U cap=t%2?rng()%200:199;\n        const auto r=p.multiply(q,cap);\n\
    \        std::vector<F> ref(200);\n        for(unsigned i=0;i<100;++i)\n     \
    \       for(unsigned j=0;j<100&&i+j<=cap;++j)ref[i+j]+=da[i]*db[j];\n        std::vector<S::Term>\
    \ ans;\n        for(unsigned i=0;i<ref.size();++i)if(ref[i]!=F{0})ans.emplace_back(i,ref[i]);\n\
    \        assert(r.terms()==ans);\n        for(F x:{0,1,2,3,4}){\n            F\
    \ y=0;\n            for(auto j=da.size();j-- >0;)y=y*x+da[j];\n            assert(y==p.evaluate(x));\n\
    \        }\n    }\n    const U hi=std::numeric_limits<U>::max();\n    std::vector<S::Term>\
    \ a;\n    a.emplace_back(hi,F{1});\n    const S p(a,0,1);\n    assert(p.evaluate(F{2})==F{2}.pow(hi));\n\
    \    assert(p.multiply(p,hi).terms().empty());\n    bool caught=false;\n    try{p.multiply(p);}catch(const\
    \ std::overflow_error&){caught=true;}\n    assert(caught);\n}\nvoid gray() {\n\
    \    for(unsigned n=0;n<=15;++n)\n        for(unsigned k=0;k<=n;++k){\n      \
    \      std::vector<bool> seen(U{1}<<n);\n            U prev=0,count=0;\n     \
    \       const bool completed=combination_gray_walk(n,k,[&](CombinationGrayStep\
    \ step){\n                const U mask=step.mask;\n                assert(mask<seen.size()&&!seen[mask]&&std::popcount(mask)==int(k));\n\
    \                seen[mask]=true;\n                if(!count)assert(step.removed==n&&step.added==n);\n\
    \                else {\n                    assert(step.removed<n&&step.added<n);\n\
    \                    assert((prev&~mask)==(U{1}<<step.removed));\n           \
    \         assert((mask&~prev)==(U{1}<<step.added));\n                }\n     \
    \           prev=mask;++count;return true;\n            });\n            assert(completed);\n\
    \            for(U v=0;v<seen.size();++v)assert(seen[v]==(std::popcount(v)==int(k)));\n\
    \        }\n    unsigned count=0;\n    assert(!combination_gray_walk(64,32,[&](auto\
    \ s){\n        assert(std::popcount(s.mask)==32);\n        return ++count<10000;\n\
    \    })&&count==10000);\n    assert(combination_gray_walk(64,64,[&](auto s){\n\
    \        assert(s.mask==std::numeric_limits<U>::max());\n        return true;\n\
    \    }));\n}\nint main(){\n    std::mt19937_64 rng(500031);\n    bit_matrix(rng);binomial(rng);decimal(rng);sparse(rng);gray();\n\
    }\n"
  code: "#include \"../daily/linear-algebra/PackedBitMatrixProduct.hpp\"\n#include\
    \ \"../daily/math/BinomialPrefixQueries.hpp\"\n#include \"../daily/math/SignedDecimalInteger.hpp\"\
    \n#include \"../daily/fps/SparsePolynomial.hpp\"\n#include \"../daily/algorithm/CombinationGrayWalk.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <bit>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <string>\n#include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using I=std::int64_t;\n\nvoid bit_matrix(std::mt19937_64& rng){\n    for(unsigned\
    \ t=0;t<500;++t){\n        const unsigned n=rng()%20,m=rng()%143,k=rng()%93;\n\
    \        std::vector<bool> av(n*m),bv(m*k);\n        PackedBitMatrix a(n,m),b(m,k);\n\
    \        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<m;++j)\n            a.set(i,j,av[i*m+j]=rng()&1);\n\
    \        for(unsigned i=0;i<m;++i)for(unsigned j=0;j<k;++j)\n            b.set(i,j,bv[i*k+j]=rng()&1);\n\
    \        auto c=a.multiply(b,1+t%10);\n        assert(c.rows()==n&&c.cols()==k);\n\
    \        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<k;++j){\n            bool\
    \ e=false;\n            for(unsigned h=0;h<m;++h)e^=av[i*m+h]&&bv[h*k+j];\n  \
    \          assert(c.get(i,j)==e);\n        }\n    }\n}\nvoid binomial(std::mt19937_64&\
    \ rng){\n    using Z=std::uint32_t;\n    for(Z p:{2u,3u,101u,65537u,4294967291u}){\n\
    \        const Z n=std::min(Z{140},p-1);\n        std::vector<std::vector<Z>>\
    \ pref(n+1);\n        std::vector<Z> row(n+1);\n        row[0]=1;\n        for(Z\
    \ i=0;i<=n;++i){\n            for(Z j=i;j>0;--j)row[j]=Z((U(row[j])+row[j-1])%p);\n\
    \            U s=0;\n            for(Z j=0;j<=i;++j){s=(s+row[j])%p;pref[i].push_back(Z(s));}\n\
    \        }\n        std::vector<std::pair<Z,Z>> queries;\n        for(Z i=0;i<=n;++i)for(Z\
    \ j=0;j<=n+4;++j)queries.emplace_back(i,j);\n        std::shuffle(queries.begin(),queries.end(),rng);\n\
    \        const auto ans=binomial_prefix_queries(queries,p);\n        for(std::size_t\
    \ q=0;q<queries.size();++q){\n            const auto [a,b]=queries[q];\n     \
    \       assert(ans[q]==pref[a][std::min(a,b)]);\n        }\n    }\n}\nU mod_decimal(const\
    \ std::string& s,U p){\n    U z=0;\n    for(char c:s)if(c!='-')z=(z*10+(c-'0'))%p;\n\
    \    return s[0]=='-'&&z?p-z:z;\n}\nvoid decimal(std::mt19937_64& rng){\n    using\
    \ B=SignedDecimalInteger;\n    for(unsigned t=0;t<14000;++t){\n        const I\
    \ a=I(rng()%2000000001)-1000000000,b=I(rng()%2000000001)-1000000000;\n       \
    \ const B p(std::to_string(a)),q(std::to_string(b));\n        assert((p<=>q)==(a<=>b));\n\
    \        assert((p+q).str()==std::to_string(a+b));\n        assert((p-q).str()==std::to_string(a-b));\n\
    \        assert((p*q).str()==std::to_string(a*b));\n        const auto d=(t%2)?std::uint32_t(rng()%4294967295ULL+1):std::uint32_t(1+rng()%1000);\n\
    \        const auto [r,s]=p.divmod(d);\n        assert(r.str()==std::to_string(a/d)&&s==a%d);\n\
    \    }\n    assert(B(\"-000\")==B(\"0\")&&B(\"+000123\").str()==\"123\");\n  \
    \  const unsigned n=1400;\n    const B a(std::string(n,'9'));\n    const std::string\
    \ squared=std::string(n-1,'9')+\"8\"+std::string(n-1,'0')+\"1\";\n    assert((a*a).str()==squared);\n\
    \    assert((a+B(\"1\")).str()==\"1\"+std::string(n,'0'));\n    auto gen=[&]{\n\
    \        std::string s=rng()&1?\"-\":\"\";\n        s.push_back(char('1'+rng()%9));\n\
    \        const auto n0=rng()%1000;\n        for(std::size_t i=0;i<n0;++i)s.push_back(char('0'+rng()%10));\n\
    \        return s;\n    };\n    for(unsigned t=0;t<260;++t){\n        auto x=gen(),y=gen();\n\
    \        const B p(x),q(y);\n        const auto r=(p*q).str();\n        for(U\
    \ m:{65537,999983,1000000007})\n            assert(mod_decimal(r,m)==mod_decimal(x,m)*mod_decimal(y,m)%m);\n\
    \        assert((p+q)-q==p);\n    }\n}\nvoid sparse(std::mt19937_64& rng){\n \
    \   using F=ModInt<5>;\n    using S=SparsePolynomial<F>;\n    for(unsigned t=0;t<2100;++t){\n\
    \        std::vector<S::Term> a,b;\n        std::vector<F> da(100),db(100);\n\
    \        for(unsigned i=0;i<t%40;++i){\n            U d=rng()%100;F x=rng()%5;\n\
    \            da[d]+=x;a.emplace_back(d,x);\n            d=rng()%100;x=rng()%5;\n\
    \            db[d]+=x;b.emplace_back(d,x);\n        }\n        const S p(a,0,1),q(b,0,1);\n\
    \        const U cap=t%2?rng()%200:199;\n        const auto r=p.multiply(q,cap);\n\
    \        std::vector<F> ref(200);\n        for(unsigned i=0;i<100;++i)\n     \
    \       for(unsigned j=0;j<100&&i+j<=cap;++j)ref[i+j]+=da[i]*db[j];\n        std::vector<S::Term>\
    \ ans;\n        for(unsigned i=0;i<ref.size();++i)if(ref[i]!=F{0})ans.emplace_back(i,ref[i]);\n\
    \        assert(r.terms()==ans);\n        for(F x:{0,1,2,3,4}){\n            F\
    \ y=0;\n            for(auto j=da.size();j-- >0;)y=y*x+da[j];\n            assert(y==p.evaluate(x));\n\
    \        }\n    }\n    const U hi=std::numeric_limits<U>::max();\n    std::vector<S::Term>\
    \ a;\n    a.emplace_back(hi,F{1});\n    const S p(a,0,1);\n    assert(p.evaluate(F{2})==F{2}.pow(hi));\n\
    \    assert(p.multiply(p,hi).terms().empty());\n    bool caught=false;\n    try{p.multiply(p);}catch(const\
    \ std::overflow_error&){caught=true;}\n    assert(caught);\n}\nvoid gray() {\n\
    \    for(unsigned n=0;n<=15;++n)\n        for(unsigned k=0;k<=n;++k){\n      \
    \      std::vector<bool> seen(U{1}<<n);\n            U prev=0,count=0;\n     \
    \       const bool completed=combination_gray_walk(n,k,[&](CombinationGrayStep\
    \ step){\n                const U mask=step.mask;\n                assert(mask<seen.size()&&!seen[mask]&&std::popcount(mask)==int(k));\n\
    \                seen[mask]=true;\n                if(!count)assert(step.removed==n&&step.added==n);\n\
    \                else {\n                    assert(step.removed<n&&step.added<n);\n\
    \                    assert((prev&~mask)==(U{1}<<step.removed));\n           \
    \         assert((mask&~prev)==(U{1}<<step.added));\n                }\n     \
    \           prev=mask;++count;return true;\n            });\n            assert(completed);\n\
    \            for(U v=0;v<seen.size();++v)assert(seen[v]==(std::popcount(v)==int(k)));\n\
    \        }\n    unsigned count=0;\n    assert(!combination_gray_walk(64,32,[&](auto\
    \ s){\n        assert(std::popcount(s.mask)==32);\n        return ++count<10000;\n\
    \    })&&count==10000);\n    assert(combination_gray_walk(64,64,[&](auto s){\n\
    \        assert(s.mask==std::numeric_limits<U>::max());\n        return true;\n\
    \    }));\n}\nint main(){\n    std::mt19937_64 rng(500031);\n    bit_matrix(rng);binomial(rng);decimal(rng);sparse(rng);gray();\n\
    }\n"
  dependsOn:
  - daily/linear-algebra/PackedBitMatrixProduct.hpp
  - daily/math/BinomialPrefixQueries.hpp
  - daily/math/PrimeCombinatorics.hpp
  - daily/math/SignedDecimalInteger.hpp
  - daily/fps/SparsePolynomial.hpp
  - daily/algorithm/CombinationGrayWalk.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_integer_and_sparse_tools.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_integer_and_sparse_tools.cpp
layout: document
redirect_from:
- /library/tests/daily_integer_and_sparse_tools.cpp
- /library/tests/daily_integer_and_sparse_tools.cpp.html
title: tests/daily_integer_and_sparse_tools.cpp
---
