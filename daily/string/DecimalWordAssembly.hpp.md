---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  - icon: ':warning:'
    path: daily/string/LexicographicSubsequence.hpp
    title: "\u9577\u3055\u6307\u5B9A\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\
      \u5927\u90E8\u5206\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_07.cpp
    title: tests/fixed_string_operations_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DecimalWordAssembly.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalWordAssembly.hpp
  bundledCode: "#line 2 \"daily/string/DecimalWordAssembly.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DecimalWordAssembly.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n#line 2 \"daily/string/LexicographicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 11 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <span>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\n\
    #include <type_traits>\n#line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class ExtremumTie { earliest, latest };\n\n\
    template<class T, class Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\n\
    class RangeExtremumIndex {\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ a byte type instead of vector<bool>\");\n    static constexpr int block = 64;\n\
    \    std::vector<T> values_;\n    [[no_unique_address]] Compare compare_;\n  \
    \  std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>> top_;\n\
    \n    // If equivalent, wins from the first/second range give the requested stable\
    \ tie,\n    // even when two sparse intervals overlap: the common part selects\
    \ identically.\n    int pick(int a, int b) const {\n        if constexpr (Tie\
    \ == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 9 \"daily/string/LexicographicSubsequence.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq, class Less = std::less<>>\n\
    std::optional<std::vector<std::size_t>> lexicographic_subsequence_indices(\n \
    \   const Seq& s, std::size_t k, Less less = {}) {\n    const std::size_t n =\
    \ s.size();\n    if (k > n) return std::nullopt;\n    std::vector<std::size_t>\
    \ chosen;\n    chosen.reserve(k);\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        while (!chosen.empty() && k - chosen.size() < n - i && less(s[i], s[chosen.back()]))\n\
    \            chosen.pop_back();\n        if (chosen.size() < k) chosen.push_back(i);\n\
    \    }\n    return chosen;\n}\n\ntemplate<class T, class Less = std::less<T>>\n\
    class LexicographicSubsequenceIndex {\n    RangeExtremumIndex<T, Less> extrema_;\n\
    \npublic:\n    explicit LexicographicSubsequenceIndex(std::vector<T> s, Less less\
    \ = {})\n        : extrema_(std::move(s), std::move(less)) {}\n\n    int size()\
    \ const { return extrema_.size(); }\n\n    std::optional<std::vector<int>> choose(int\
    \ l, int r, int k) const {\n        if (l < 0 || l > r || r > size() || k < 0\
    \ || k > r - l) return std::nullopt;\n        std::vector<int> out;\n        out.reserve(k);\n\
    \        for (; k > 0; --k) {\n            const int pos = *extrema_.arg_extremum(l,\
    \ r - k + 1);\n            out.push_back(pos);\n            l = pos + 1;\n   \
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
    #include <compare>\n#line 12 \"daily/math/SignedDecimalInteger.hpp\"\n\nnamespace\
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
    \ namespace eez::daily\n#line 18 \"daily/string/DecimalWordAssembly.hpp\"\n\n\
    namespace eez::daily {\n\n// Split a digit word into positive canonical decimal\
    \ integers in nondecreasing order.\ninline std::uint64_t nondecreasing_decimal_splits(std::string_view\
    \ p,std::uint64_t mod,std::size_t max_n=1400){\n    if(!mod||p.find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"digits or modulus\");\n  \
    \  const auto n=p.size(),lim=std::numeric_limits<std::size_t>::max();if(!n)return\
    \ 1%mod;\n    if(n>max_n||n==lim||n+1>lim/(n+1))throw std::length_error(\"partition\
    \ table cap\");\n    const auto w=n+1;std::vector<std::size_t>lcp(w*w);std::vector<std::uint64_t>\
    \ pref(w*w);\n    for(auto i=n;i--;)for(auto j=n;j--;)if(p[i]==p[j])lcp[i*w+j]=1+lcp[(i+1)*w+j+1];\n\
    \    for(std::size_t r=1;r<=n;r++)for(std::size_t len=1;len<=r;len++){\n     \
    \   std::size_t l=r-len;std::uint64_t v=0;\n        if(p[l]!='0'){if(!l)v=1%mod;else{std::size_t\
    \ cap=std::min(l,len-1);\n            if(l>=len){auto same=std::min(len,lcp[(l-len)*w+l]);if(same==len||p[l-len+same]<p[l+same])cap=len;}\n\
    \            v=pref[l*w+cap];}}\n        auto prev=pref[r*w+len-1];pref[r*w+len]=prev>=mod-v?prev-(mod-v):prev+v;\n\
    \    }\n    return pref[n*w+n];\n}\n// Extend each positive canonical decimal\
    \ by appending digits so the list is strictly increasing.\ninline std::vector<std::string>\
    \ increasing_append_sort(const std::vector<std::string_view>& words){\n    std::vector<std::string>\
    \ out;\n    for(auto p:words){\n        if(p.empty()||p[0]=='0'||p.find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"non-positive or padded input\"\
    );\n        std::string s(p);\n        if(!out.empty()&&s.size()<=out.back().size()){\n\
    \            const auto& prev=out.back();auto n=prev.size();const auto cmp=s.compare(0,s.size(),prev,0,s.size());\n\
    \            if(cmp>0)s.append(n-s.size(),'0');\n            else if(cmp<0)s.append(n-s.size()+1,'0');\n\
    \            else {auto j=n;while(j>p.size()&&prev[j-1]=='9')--j;\n          \
    \      if(j==p.size())s.append(n-p.size()+1,'0');\n                else {s=prev;++s[j-1];std::fill(s.begin()+j,s.end(),'0');}}\n\
    \        }\n        out.push_back(std::move(s));\n    }return out;\n}\n// Pick\
    \ a total of k digits from P and Q, preserving each order, then stably interleave.\n\
    inline std::optional<std::string> maximum_two_source_number(std::string_view p,std::string_view\
    \ q,std::size_t k){\n    if(p.find_first_not_of(\"0123456789\")!=p.npos||q.find_first_not_of(\"\
    0123456789\")!=q.npos)throw std::invalid_argument(\"not digits\");\n    const\
    \ auto low=k>q.size()?k-q.size():0,high=std::min(k,p.size());if(low>high)return\
    \ std::nullopt;\n    auto take=[](std::string_view s,std::size_t n){auto ix=lexicographic_subsequence_indices(s,n,std::greater<char>());std::string\
    \ t;for(auto i:*ix)t+=s[i];return t;};\n    std::string best;\n    for(auto n=low;;++n){auto\
    \ a=take(p,n),b=take(q,k-n);std::string_view u=a,v=b;std::string merged;\n   \
    \     while(!u.empty()||!v.empty()){auto& w=(v.empty()||(!u.empty()&&u>v))?u:v;merged+=w.front();w.remove_prefix(1);}\n\
    \        best=std::max(best,merged);if(n==high)break;\n    }return best;\n}\n\
    // Insert separators so every term after the first two is their sum. No padded\
    \ terms.\ninline std::optional<std::vector<std::size_t>> additive_decimal_split(std::string_view\
    \ s,std::size_t max_n=400){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"not digits\");\n    const auto n=s.size();if(n>max_n)throw\
    \ std::length_error(\"additive split length limit\");\n    for(std::size_t l=1;l<n;++l){if(l>1&&s[0]=='0')break;\n\
    \        for(std::size_t r=l+1;r<n;++r){if(r>l+1&&s[l]=='0')break;\n         \
    \   SignedDecimalInteger a(s.substr(0,l)),b(s.substr(l,r-l));std::vector<std::size_t>\
    \ ends{l,r};auto pos=r;\n            while(pos<n){auto c=a+b;auto term=c.str();if(!s.substr(pos).starts_with(term))break;pos+=term.size();ends.push_back(pos);a=std::move(b);b=std::move(c);}\n\
    \            if(pos==n&&ends.size()>=3)return ends;\n        }\n    }return std::nullopt;\n\
    }\n// Perform t rounds of simultaneous decimal adjacent addition; return the output\
    \ digit at i.\nclass DecimalSumTriangle {\n    std::string s_;\n    static unsigned\
    \ binom5(std::size_t n,std::size_t k){constexpr unsigned c[5][5]={{1,0,0,0,0},{1,1,0,0,0},{1,2,1,0,0},{1,3,3,1,0},{1,4,1,4,1}};\n\
    \        unsigned a=1;while(n||k){auto l=n%5,r=k%5;if(l<r)return 0;a=a*c[l][r]%5;n/=5;k/=5;}return\
    \ a;}\npublic:\n    explicit DecimalSumTriangle(std::string_view s):s_(s){if(s.find_first_not_of(\"\
    0123456789\")!=s.npos)throw std::invalid_argument(\"not digits\");}\n    std::optional<unsigned>\
    \ at(std::size_t rounds,std::size_t i)const{\n        if(rounds>=s_.size()||i>=s_.size()-rounds)return\
    \ std::nullopt;\n        unsigned sum=0;for(std::size_t j=0;j<=rounds;++j){\n\
    \            unsigned v=binom5(rounds,j),parity=(j&~rounds)==0;\n            if((v&1)!=parity)v+=5;\n\
    \            sum=(sum+v*unsigned(s_[i+j]-'0'))%10;\n        }return sum;\n   \
    \ }\n}\n;\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalWordAssembly.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DecimalWordAssembly.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n#include \"LexicographicSubsequence.hpp\"\n#include \"../math/SignedDecimalInteger.hpp\"\
    \n\nnamespace eez::daily {\n\n// Split a digit word into positive canonical decimal\
    \ integers in nondecreasing order.\ninline std::uint64_t nondecreasing_decimal_splits(std::string_view\
    \ p,std::uint64_t mod,std::size_t max_n=1400){\n    if(!mod||p.find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"digits or modulus\");\n  \
    \  const auto n=p.size(),lim=std::numeric_limits<std::size_t>::max();if(!n)return\
    \ 1%mod;\n    if(n>max_n||n==lim||n+1>lim/(n+1))throw std::length_error(\"partition\
    \ table cap\");\n    const auto w=n+1;std::vector<std::size_t>lcp(w*w);std::vector<std::uint64_t>\
    \ pref(w*w);\n    for(auto i=n;i--;)for(auto j=n;j--;)if(p[i]==p[j])lcp[i*w+j]=1+lcp[(i+1)*w+j+1];\n\
    \    for(std::size_t r=1;r<=n;r++)for(std::size_t len=1;len<=r;len++){\n     \
    \   std::size_t l=r-len;std::uint64_t v=0;\n        if(p[l]!='0'){if(!l)v=1%mod;else{std::size_t\
    \ cap=std::min(l,len-1);\n            if(l>=len){auto same=std::min(len,lcp[(l-len)*w+l]);if(same==len||p[l-len+same]<p[l+same])cap=len;}\n\
    \            v=pref[l*w+cap];}}\n        auto prev=pref[r*w+len-1];pref[r*w+len]=prev>=mod-v?prev-(mod-v):prev+v;\n\
    \    }\n    return pref[n*w+n];\n}\n// Extend each positive canonical decimal\
    \ by appending digits so the list is strictly increasing.\ninline std::vector<std::string>\
    \ increasing_append_sort(const std::vector<std::string_view>& words){\n    std::vector<std::string>\
    \ out;\n    for(auto p:words){\n        if(p.empty()||p[0]=='0'||p.find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"non-positive or padded input\"\
    );\n        std::string s(p);\n        if(!out.empty()&&s.size()<=out.back().size()){\n\
    \            const auto& prev=out.back();auto n=prev.size();const auto cmp=s.compare(0,s.size(),prev,0,s.size());\n\
    \            if(cmp>0)s.append(n-s.size(),'0');\n            else if(cmp<0)s.append(n-s.size()+1,'0');\n\
    \            else {auto j=n;while(j>p.size()&&prev[j-1]=='9')--j;\n          \
    \      if(j==p.size())s.append(n-p.size()+1,'0');\n                else {s=prev;++s[j-1];std::fill(s.begin()+j,s.end(),'0');}}\n\
    \        }\n        out.push_back(std::move(s));\n    }return out;\n}\n// Pick\
    \ a total of k digits from P and Q, preserving each order, then stably interleave.\n\
    inline std::optional<std::string> maximum_two_source_number(std::string_view p,std::string_view\
    \ q,std::size_t k){\n    if(p.find_first_not_of(\"0123456789\")!=p.npos||q.find_first_not_of(\"\
    0123456789\")!=q.npos)throw std::invalid_argument(\"not digits\");\n    const\
    \ auto low=k>q.size()?k-q.size():0,high=std::min(k,p.size());if(low>high)return\
    \ std::nullopt;\n    auto take=[](std::string_view s,std::size_t n){auto ix=lexicographic_subsequence_indices(s,n,std::greater<char>());std::string\
    \ t;for(auto i:*ix)t+=s[i];return t;};\n    std::string best;\n    for(auto n=low;;++n){auto\
    \ a=take(p,n),b=take(q,k-n);std::string_view u=a,v=b;std::string merged;\n   \
    \     while(!u.empty()||!v.empty()){auto& w=(v.empty()||(!u.empty()&&u>v))?u:v;merged+=w.front();w.remove_prefix(1);}\n\
    \        best=std::max(best,merged);if(n==high)break;\n    }return best;\n}\n\
    // Insert separators so every term after the first two is their sum. No padded\
    \ terms.\ninline std::optional<std::vector<std::size_t>> additive_decimal_split(std::string_view\
    \ s,std::size_t max_n=400){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"not digits\");\n    const auto n=s.size();if(n>max_n)throw\
    \ std::length_error(\"additive split length limit\");\n    for(std::size_t l=1;l<n;++l){if(l>1&&s[0]=='0')break;\n\
    \        for(std::size_t r=l+1;r<n;++r){if(r>l+1&&s[l]=='0')break;\n         \
    \   SignedDecimalInteger a(s.substr(0,l)),b(s.substr(l,r-l));std::vector<std::size_t>\
    \ ends{l,r};auto pos=r;\n            while(pos<n){auto c=a+b;auto term=c.str();if(!s.substr(pos).starts_with(term))break;pos+=term.size();ends.push_back(pos);a=std::move(b);b=std::move(c);}\n\
    \            if(pos==n&&ends.size()>=3)return ends;\n        }\n    }return std::nullopt;\n\
    }\n// Perform t rounds of simultaneous decimal adjacent addition; return the output\
    \ digit at i.\nclass DecimalSumTriangle {\n    std::string s_;\n    static unsigned\
    \ binom5(std::size_t n,std::size_t k){constexpr unsigned c[5][5]={{1,0,0,0,0},{1,1,0,0,0},{1,2,1,0,0},{1,3,3,1,0},{1,4,1,4,1}};\n\
    \        unsigned a=1;while(n||k){auto l=n%5,r=k%5;if(l<r)return 0;a=a*c[l][r]%5;n/=5;k/=5;}return\
    \ a;}\npublic:\n    explicit DecimalSumTriangle(std::string_view s):s_(s){if(s.find_first_not_of(\"\
    0123456789\")!=s.npos)throw std::invalid_argument(\"not digits\");}\n    std::optional<unsigned>\
    \ at(std::size_t rounds,std::size_t i)const{\n        if(rounds>=s_.size()||i>=s_.size()-rounds)return\
    \ std::nullopt;\n        unsigned sum=0;for(std::size_t j=0;j<=rounds;++j){\n\
    \            unsigned v=binom5(rounds,j),parity=(j&~rounds)==0;\n            if((v&1)!=parity)v+=5;\n\
    \            sum=(sum+v*unsigned(s_[i+j]-'0'))%10;\n        }return sum;\n   \
    \ }\n}\n;\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/LexicographicSubsequence.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/string/DecimalWordAssembly.hpp
  requiredBy:
  - tests/fixed_string_operations_07.cpp
  timestamp: '2026-12-25 02:17:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DecimalWordAssembly.hpp
layout: document
title: "\u5341\u9032\u8868\u8A18\u306E\u5206\u5272\u30FB\u4F75\u5408\u30FB\u96A3\u63A5\
  \u548C"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="split-nondecreasing-decimal-numbers"></a>

## 桁列を非減少な正整数の列に区切る

十進列 P に区切りを加える。各項が先頭ゼロなしの正整数で、非減少になる区切り方の数を求める。

- **API:** `nondecreasing_decimal_splits(P,mod,max_n=1400)`。空列は空の分割1通り。法0・非数字は invalid_argument。長さ上限超過は length_error。
- **根拠:** 直前の項が短ければ必ず条件を満たす。同桁数なら接尾辞間の最長共通接頭辞表で比較する。直前の長さ以下の通り数を累積して各候補を定数時間で処理する。
- **計算量:** 時間・領域 $O(N^2)$。

<a id="append-sort-decimal-prefixes"></a>

## 各数の末尾に桁を足して狭義増加にする

正整数の十進表記列の各項に数字を追記し、与えられた順で狭義増加にする。総追記桁数を最小化する。

- **API:** `increasing_append_sort(words)`。空語・0始まり・負数・非数字は invalid_argument。固定幅整数への変換は不要。
- **根拠:** 各項は、直前の確定値を超える候補のうち最小のものにする。接頭辞が等しい場合だけ直前値の接尾辞を繰り上げ、桁を増やさずに済むか調べる。小さい確定値は将来の制約を強くしない。
- **計算量:** 総出力長を S として時間・領域 $O(S)$。

<a id="maximum-two-source-interleaved-number"></a>

## 2つの数字列から順序を保って最大数を作る

P,Q のそれぞれから部分列を選び、各列内の順を保ちながら交ぜる。全 K 桁の辞書順最大の結果を求める。

- **API:** `maximum_two_source_number(P,Q,K)`。先頭0可。桁不足は nullopt、非数字は invalid_argument。
- **根拠:** P から取る個数を固定すると、両方で辞書順最大の部分列を取ればよい。併合時は残りの接尾辞が大きい側から取り、同じ先頭文字の先での大小も比較する。
- **計算量:** 分配候補数 B として時間 $O(B(N+M+K^2))$、領域 $O(K)$。

<a id="split-additive-decimal-word"></a>

## 十進列を加法列に分割する

P を3項以上の非負整数へ区切り、第3項以降が直前2項の和になるかを判定する。

- **API:** `additive_decimal_split(P,max_n=400)`。先頭0は単独の0のみ許す。不能は nullopt、上限超過は length_error。既存の SignedDecimalInteger で多倍長和を扱う。
- **根拠:** 最初の2つの終端が決まると残りの表記は全て一意。各終端を試し、必要な十進和と次の部分が一致する限り進める。
- **計算量:** 時間 $O(N^3)$、領域 $O(N)$。

<a id="adjacent-decimal-sum-triangle"></a>

## 隣接2桁の和 mod 10 の同時縮約後の指定桁照会

P の各隣接対を同時に和の一の位へ置換して1桁短くする。指定した回数後の位置 i の桁を求める。

- **API:** `DecimalSumTriangle(P).at(rounds,i)`。0始まり。範囲外は nullopt、数字以外は invalid_argument。
- **根拠:** t 段後は二項係数による重み付き和。係数を2と5で求め、法5の値またはそこに5を足した値のうち正しい偶奇のものを選ぶ。法5では5進各桁の小二項係数の積を用いる。
- **計算量:** 1照会 $O(t\log(t+2))$、照会補助領域 $O(1)$。元列の保存 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/DecimalWordAssembly.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::nondecreasing_decimal_splits("327",101)==2); }
    { auto w=eez::daily::increasing_append_sort({"100","7","10"}); assert(w[1]=="700" && w[2]=="1000"); }
    { assert(eez::daily::maximum_two_source_number("39","85",3).value()=="985"); }
    { auto w=eez::daily::additive_decimal_split("112358"); assert(w && w->size()==6); }
    { eez::daily::DecimalSumTriangle p("1234"); assert(p.at(2,0)==8); }
}
~~~
