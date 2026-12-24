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
    path: daily/string/DecimalDigitEdits.hpp
    title: "\u5341\u9032\u306E\u6841\u3092\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u7C21\
      \u7D04\u3059\u308B\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/string/DecimalWordAssembly.hpp
    title: "\u5341\u9032\u8868\u8A18\u306E\u5206\u5272\u30FB\u4F75\u5408\u30FB\u96A3\
      \u63A5\u548C"
  - icon: ':warning:'
    path: daily/string/LexicographicSubsequence.hpp
    title: "\u9577\u3055\u6307\u5B9A\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\
      \u5927\u90E8\u5206\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DecimalDigitEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DecimalDigitEdits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    #line 2 \"daily/string/LexicographicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 6 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <bit>\n#line 8 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <functional>\n#line 11 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include\
    \ <span>\n#line 13 \"daily/data-structure/RangeExtremumIndex.hpp\"\n#include <type_traits>\n\
    #line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class ExtremumTie { earliest, latest };\n\ntemplate<class T, class\
    \ Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex\
    \ {\n    static_assert(!std::is_same_v<T, bool>, \"use a byte type instead of\
    \ vector<bool>\");\n    static constexpr int block = 64;\n    std::vector<T> values_;\n\
    \    [[no_unique_address]] Compare compare_;\n    std::vector<std::uint64_t> masks_;\n\
    \    std::vector<std::vector<int>> top_;\n\n    // If equivalent, wins from the\
    \ first/second range give the requested stable tie,\n    // even when two sparse\
    \ intervals overlap: the common part selects identically.\n    int pick(int a,\
    \ int b) const {\n        if constexpr (Tie == ExtremumTie::earliest)\n      \
    \      return compare_(values_[b],values_[a]) ? b : a;\n        else\n       \
    \     return compare_(values_[a],values_[b]) ? a : b;\n    }\n    int partial(int\
    \ l, int r) const {\n        const auto mask = masks_[r] & (~std::uint64_t(0)\
    \ << (l % block));\n        return r-r%block+std::countr_zero(mask);\n    }\n\n\
    public:\n    explicit RangeExtremumIndex(std::vector<T> values = {}, Compare compare\
    \ = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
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
    \     }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 16\
    \ \"daily/string/DecimalDigitEdits.hpp\"\n\nnamespace eez::daily {\n\n// Keep\
    \ a canonical nonnegative decimal subsequence (zero must be just \"0\").\ninline\
    \ std::optional<std::size_t> erase_digits_to_multiple(std::string_view p,unsigned\
    \ m,std::size_t work=50'000'000){\n    if(!m||p.find_first_not_of(\"0123456789\"\
    )!=p.npos)throw std::invalid_argument(\"digits or modulus\");\n    if(m>1'000'000||p.size()>work/m)throw\
    \ std::length_error(\"remainder DP cap\");\n    std::vector<std::size_t>d(m);bool\
    \ zero=false;\n    for(char c:p){unsigned x=c-'0';auto nx=d;if(x)nx[x%m]=std::max<std::size_t>(1,nx[x%m]);else\
    \ zero=true;\n        for(unsigned r=0;r<m;r++){if(d[r]){auto t=(10*r+x)%m;nx[t]=std::max(nx[t],d[r]+1);}}\
    \ d.swap(nx);}\n    auto best=std::max(d[0],std::size_t(zero));if(!best)return\
    \ std::nullopt;return p.size()-best;\n}\n// Apply the supplied single digit map\
    \ to every byte of at most ONE contiguous interval.\nstruct DigitPatch {std::string\
    \ value;std::size_t begin,end;};\ninline DigitPatch maximize_digit_mapping_patch(std::string_view\
    \ p,std::string_view map){\n    if(map.size()!=10||map.find_first_not_of(\"0123456789\"\
    )!=map.npos||p.find_first_not_of(\"0123456789\")!=p.npos)throw std::invalid_argument(\"\
    digit map\");\n    DigitPatch out{std::string(p),0,0};std::size_t i=0;while(i<p.size()&&map[p[i]-'0']<=p[i])++i;\n\
    \    if(i==p.size())return out;\n    out.begin=i;while(i<p.size()&&map[p[i]-'0']>=p[i]){out.value[i]=map[p[i]-'0'];++i;}out.end=i;return\
    \ out;\n}\n// Insert one decimal digit into a canonical positive/negative text\
    \ to maximize its numerical value.\n// Zero padding is allowed in THE RESULT;\
    \ sign is kept. Return the maximizing literal text.\ninline std::string maximize_signed_digit_insert(std::string_view\
    \ p,char digit){\n    const bool neg=!p.empty()&&p[0]=='-';auto start=std::size_t(neg);\n\
    \    if(digit<'0'||digit>'9'||p.size()==start||p.substr(start).find_first_not_of(\"\
    0123456789\")!=p.npos)throw std::invalid_argument(\"signed decimal text\");\n\
    \    std::size_t i=start;while(i<p.size()&&(neg?p[i]<=digit:p[i]>=digit))++i;\n\
    \    std::string out(p);out.insert(i,1,digit);return out;\n}\n// Phases 0..9 cyclically,\
    \ replace each adjacent d,(d+1)%10 by (d+2)%10,\n// exhausting that digit before\
    \ advancing. Stop when a whole cycle does nothing.\ninline std::string silly_digit_substitutions(std::string_view\
    \ p){\n    if(p.find_first_not_of(\"0123456789\")!=p.npos)throw std::invalid_argument(\"\
    not digits\");\n    auto n=p.size();std::string s(p);std::vector<std::size_t>\
    \ before(n),after(n);std::array<std::vector<std::size_t>,10>b;\n    for(std::size_t\
    \ i=0;i<n;++i){before[i]=i?i-1:n;after[i]=i+1;}\n    auto notify=[&](std::size_t\
    \ i){if(i<n&&s[i]!='#'&&after[i]<n){auto c=s[i]-'0';if(s[after[i]]-'0'==(c+1)%10)b[c].push_back(i);}};\n\
    \    for(std::size_t i=0;i<n;i++)notify(i);\n    bool changed=true;while(changed){changed=false;for(int\
    \ c=0;c<10;c++)while(!b[c].empty()){\n        auto i=b[c].back();b[c].pop_back();auto\
    \ j=after[i];if(s[i]-'0'!=c||j==n||s[j]-'0'!=(c+1)%10)continue;\n        s[i]=char('0'+(c+2)%10);s[j]='#';after[i]=after[j];if(after[i]<n)before[after[i]]=i;\n\
    \        notify(before[i]);notify(i);changed=true;\n    }}\n    std::string ans;for(std::size_t\
    \ i=0;i<n;i=after[i])ans+=s[i];return ans;\n}\n// Lexicographically smallest shortest\
    \ allowed-digit suffix making the whole text divisible.\ninline std::optional<std::string>\
    \ append_digits_to_multiple(std::string_view p,unsigned m,std::string_view allowed){\n\
    \    if(!m||p.empty()||p.find_first_not_of(\"0123456789\")!=p.npos||allowed.find_first_not_of(\"\
    0123456789\")!=allowed.npos)throw std::invalid_argument(\"digits/modulus\");\n\
    \    if(m>1'000'000)throw std::length_error(\"remainder BFS cap\");\n    std::array<bool,10>\
    \ has{};for(char c:allowed)has[c-'0']=true;unsigned start=0;for(char c:p)start=(10*start+unsigned(c-'0'))%m;\n\
    \    std::vector<int> prev(m,-1);std::vector<char> by(m);std::queue<unsigned>\
    \ work;prev[start]=int(start);work.push(start);\n    while(prev[0]<0&&!work.empty()){auto\
    \ r=work.front();work.pop();for(unsigned x=0;x<=9;x++)if(has[x]){auto t=(10*r+x)%m;\n\
    \        if(prev[t]<0){prev[t]=int(r);by[t]=char('0'+x);work.push(t);}}}\n   \
    \ if(prev[0]<0)return std::nullopt;\n    std::string suffix;for(auto r=0u;r!=start;r=unsigned(prev[r]))suffix.push_back(by[r]);std::reverse(suffix.begin(),suffix.end());return\
    \ suffix;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/DecimalWordAssembly.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/DecimalWordAssembly.hpp.html\n\
    #line 2 \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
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
    \ }\n}\n;\n} // namespace eez::daily\n#line 3 \"tests/fixed_string_operations_07.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(char\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nint main(){\n Z checks=0;std::mt19937 rng(68227);\n for(auto&p:words(6,\"\
    012\")){\n   for(unsigned m=1;m<=11;++m){Z best=99;for(unsigned mask=1;mask<(1u<<p.size());++mask){S\
    \ t;for(Z i=0;i<p.size();++i)if(mask>>i&1)t+=p[i];\n        if(!(t.size()>1&&t.front()=='0')&&std::stoul(t)%m==0)best=std::min(best,p.size()-t.size());}\n\
    \      auto w=erase_digits_to_multiple(p,m);assert((best==99&&!w)||(w&&*w==best));++checks;}\n\
    \   if(!p.empty())for(char c:S(\"0123\"))for(bool neg:{false,true}){S a=(neg?\"\
    -\":\"\")+p;long best=-10000000;\n      for(Z i=Z(neg);i<=a.size();i++){auto b=a;b.insert(i,1,c);best=std::max(best,std::stol(b));}\n\
    \      assert(std::stol(maximize_signed_digit_insert(a,c))==best);++checks;}\n\
    \   Z count=0;bool additive=false;\n   for(unsigned mask=0;mask<(1u<<p.size());mask++){if(!p.empty()&&!(mask>>(p.size()-1)&1))continue;std::vector<unsigned>\
    \ terms;Z l=0;bool valid=true,positive=true;\n      for(Z i=0;i<p.size();i++)if(mask>>i&1){auto\
    \ num=p.substr(l,i+1-l);if(num.size()>1&&num.front()=='0')valid=false;auto x=unsigned(std::stoul(num));if(!x)positive=false;terms.push_back(x);l=i+1;}\n\
    \      if(!valid)continue;\n      if(positive&&std::is_sorted(terms.begin(),terms.end()))++count;\n\
    \      if(terms.size()>=3){bool ok=true;for(Z j=2;j<terms.size();j++)ok=ok&&terms[j-2]+terms[j-1]==terms[j];additive=additive||ok;}\n\
    \   }\n   assert(nondecreasing_decimal_splits(p,UINT64_MAX)==count);assert(nondecreasing_decimal_splits(p,7)==count%7);checks+=2;\n\
    \   auto w=additive_decimal_split(p);assert(bool(w)==additive);if(w){std::vector<unsigned>\
    \ xs;Z l=0;for(auto r:*w){assert(r>l);auto t=p.substr(l,r-l);assert(t==\"0\"||t.front()!='0');xs.push_back(unsigned(std::stoul(t)));l=r;}assert(l==p.size()&&xs.size()>=3);for(Z\
    \ j=2;j<xs.size();j++)assert(xs[j-2]+xs[j-1]==xs[j]);}++checks;\n }\n for(unsigned\
    \ rep=0;rep<4000;rep++){S p,m;for(unsigned i=0;i<rng()%12;i++)p+=char('0'+rng()%10);for(int\
    \ i=0;i<10;i++)m+=char('0'+rng()%10);S best=p;\n    for(Z l=0;l<=p.size();++l)for(Z\
    \ r=l;r<=p.size();++r){auto t=p;for(Z j=l;j<r;j++)t[j]=m[t[j]-'0'];best=std::max(best,t);}\n\
    \    auto w=maximize_digit_mapping_patch(p,m);auto t=p;for(Z j=w.begin;j<w.end;j++)t[j]=m[t[j]-'0'];assert(t==best&&w.value==best);++checks;\n\
    \    auto brute=p;bool changed=true;while(changed){changed=false;for(int d=0;d<10;d++){auto\
    \ pair=S(1,char('0'+d))+char('0'+(d+1)%10);for(;;){auto i=brute.find(pair);if(i==S::npos)break;brute.replace(i,2,1,char('0'+(d+2)%10));changed=true;}}}\n\
    \    assert(silly_digit_substitutions(p)==brute);++checks;\n    DecimalSumTriangle\
    \ tri(p);brute=p;for(Z n=0;!brute.empty();++n){for(Z i=0;i<brute.size();++i){assert(tri.at(n,i)==unsigned(brute[i]-'0'));++checks;}\n\
    \        S t;for(Z i=1;i<brute.size();++i)t+=char('0'+(brute[i]+brute[i-1]-2*'0')%10);brute=t;}\n\
    \ }\n for(unsigned m=1;m<=7;m++)for(auto& p:VS{\"0\",\"2\",\"11\",\"123\"})for(auto&a:VS{\"\
    \",\"0\",\"1\",\"12\",\"321\"}){\n    VS all;S chars=a;std::sort(chars.begin(),chars.end());all=words(m,chars);\n\
    \    std::optional<S> expect;for(auto&s:all){unsigned r=0;for(char c:p+s)r=(r*10+unsigned(c-'0'))%m;if(!r){expect=s;break;}}\n\
    \    assert(append_digits_to_multiple(p,m,a)==expect);++checks;\n }\n VS src=words(3,\"\
    19\");\n for(auto&a:src)for(auto&b:src){std::vector<std::optional<S>> best(a.size()+b.size()+1);auto\
    \ go=[&](auto&& self,Z i,Z j,S x)->void{\n      if(!best[x.size()]||x>*best[x.size()])best[x.size()]=x;\n\
    \      for(Z k=i;k<a.size();++k)self(self,k+1,j,x+a[k]);\n      for(Z k=j;k<b.size();++k)self(self,i,k+1,x+b[k]);\n\
    \    };go(go,0,0,\"\");for(Z k=0;k<best.size();++k){assert(maximum_two_source_number(a,b,k)==best[k]);++checks;}\n\
    \ }\n for(int rep=0;rep<450;rep++){VS p;for(int i=0;i<6;i++)p.push_back(std::to_string(1+rng()%80));std::vector<std::string_view>\
    \ v(p.begin(),p.end());auto w=increasing_append_sort(v);\n    unsigned long last=0;for(Z\
    \ i=0;i<p.size();++i){auto val=std::stoul(p[i]),lo=val,hi=val;\n      while(hi<=last){lo*=10;hi=10*hi+9;}auto\
    \ optimal=std::max(lo,last+1);assert(std::stoul(w[i])==optimal&&w[i].starts_with(p[i]));last=optimal;++checks;}\n\
    \ }\n S all9(30,'9');auto big=additive_decimal_split(all9+\"1\"+\"1\"+S(30,'0'));assert(big);\n\
    \ assert(!maximum_two_source_number(\"1\",\"2\",3));assert(!erase_digits_to_multiple(\"\
    \",1));assert(!DecimalSumTriangle(\"\").at(0,0));\n std::cout<<checks<<\" independent\
    \ comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/DecimalDigitEdits.hpp\"\n#include \"../daily/string/DecimalWordAssembly.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(char\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nint main(){\n Z checks=0;std::mt19937 rng(68227);\n for(auto&p:words(6,\"\
    012\")){\n   for(unsigned m=1;m<=11;++m){Z best=99;for(unsigned mask=1;mask<(1u<<p.size());++mask){S\
    \ t;for(Z i=0;i<p.size();++i)if(mask>>i&1)t+=p[i];\n        if(!(t.size()>1&&t.front()=='0')&&std::stoul(t)%m==0)best=std::min(best,p.size()-t.size());}\n\
    \      auto w=erase_digits_to_multiple(p,m);assert((best==99&&!w)||(w&&*w==best));++checks;}\n\
    \   if(!p.empty())for(char c:S(\"0123\"))for(bool neg:{false,true}){S a=(neg?\"\
    -\":\"\")+p;long best=-10000000;\n      for(Z i=Z(neg);i<=a.size();i++){auto b=a;b.insert(i,1,c);best=std::max(best,std::stol(b));}\n\
    \      assert(std::stol(maximize_signed_digit_insert(a,c))==best);++checks;}\n\
    \   Z count=0;bool additive=false;\n   for(unsigned mask=0;mask<(1u<<p.size());mask++){if(!p.empty()&&!(mask>>(p.size()-1)&1))continue;std::vector<unsigned>\
    \ terms;Z l=0;bool valid=true,positive=true;\n      for(Z i=0;i<p.size();i++)if(mask>>i&1){auto\
    \ num=p.substr(l,i+1-l);if(num.size()>1&&num.front()=='0')valid=false;auto x=unsigned(std::stoul(num));if(!x)positive=false;terms.push_back(x);l=i+1;}\n\
    \      if(!valid)continue;\n      if(positive&&std::is_sorted(terms.begin(),terms.end()))++count;\n\
    \      if(terms.size()>=3){bool ok=true;for(Z j=2;j<terms.size();j++)ok=ok&&terms[j-2]+terms[j-1]==terms[j];additive=additive||ok;}\n\
    \   }\n   assert(nondecreasing_decimal_splits(p,UINT64_MAX)==count);assert(nondecreasing_decimal_splits(p,7)==count%7);checks+=2;\n\
    \   auto w=additive_decimal_split(p);assert(bool(w)==additive);if(w){std::vector<unsigned>\
    \ xs;Z l=0;for(auto r:*w){assert(r>l);auto t=p.substr(l,r-l);assert(t==\"0\"||t.front()!='0');xs.push_back(unsigned(std::stoul(t)));l=r;}assert(l==p.size()&&xs.size()>=3);for(Z\
    \ j=2;j<xs.size();j++)assert(xs[j-2]+xs[j-1]==xs[j]);}++checks;\n }\n for(unsigned\
    \ rep=0;rep<4000;rep++){S p,m;for(unsigned i=0;i<rng()%12;i++)p+=char('0'+rng()%10);for(int\
    \ i=0;i<10;i++)m+=char('0'+rng()%10);S best=p;\n    for(Z l=0;l<=p.size();++l)for(Z\
    \ r=l;r<=p.size();++r){auto t=p;for(Z j=l;j<r;j++)t[j]=m[t[j]-'0'];best=std::max(best,t);}\n\
    \    auto w=maximize_digit_mapping_patch(p,m);auto t=p;for(Z j=w.begin;j<w.end;j++)t[j]=m[t[j]-'0'];assert(t==best&&w.value==best);++checks;\n\
    \    auto brute=p;bool changed=true;while(changed){changed=false;for(int d=0;d<10;d++){auto\
    \ pair=S(1,char('0'+d))+char('0'+(d+1)%10);for(;;){auto i=brute.find(pair);if(i==S::npos)break;brute.replace(i,2,1,char('0'+(d+2)%10));changed=true;}}}\n\
    \    assert(silly_digit_substitutions(p)==brute);++checks;\n    DecimalSumTriangle\
    \ tri(p);brute=p;for(Z n=0;!brute.empty();++n){for(Z i=0;i<brute.size();++i){assert(tri.at(n,i)==unsigned(brute[i]-'0'));++checks;}\n\
    \        S t;for(Z i=1;i<brute.size();++i)t+=char('0'+(brute[i]+brute[i-1]-2*'0')%10);brute=t;}\n\
    \ }\n for(unsigned m=1;m<=7;m++)for(auto& p:VS{\"0\",\"2\",\"11\",\"123\"})for(auto&a:VS{\"\
    \",\"0\",\"1\",\"12\",\"321\"}){\n    VS all;S chars=a;std::sort(chars.begin(),chars.end());all=words(m,chars);\n\
    \    std::optional<S> expect;for(auto&s:all){unsigned r=0;for(char c:p+s)r=(r*10+unsigned(c-'0'))%m;if(!r){expect=s;break;}}\n\
    \    assert(append_digits_to_multiple(p,m,a)==expect);++checks;\n }\n VS src=words(3,\"\
    19\");\n for(auto&a:src)for(auto&b:src){std::vector<std::optional<S>> best(a.size()+b.size()+1);auto\
    \ go=[&](auto&& self,Z i,Z j,S x)->void{\n      if(!best[x.size()]||x>*best[x.size()])best[x.size()]=x;\n\
    \      for(Z k=i;k<a.size();++k)self(self,k+1,j,x+a[k]);\n      for(Z k=j;k<b.size();++k)self(self,i,k+1,x+b[k]);\n\
    \    };go(go,0,0,\"\");for(Z k=0;k<best.size();++k){assert(maximum_two_source_number(a,b,k)==best[k]);++checks;}\n\
    \ }\n for(int rep=0;rep<450;rep++){VS p;for(int i=0;i<6;i++)p.push_back(std::to_string(1+rng()%80));std::vector<std::string_view>\
    \ v(p.begin(),p.end());auto w=increasing_append_sort(v);\n    unsigned long last=0;for(Z\
    \ i=0;i<p.size();++i){auto val=std::stoul(p[i]),lo=val,hi=val;\n      while(hi<=last){lo*=10;hi=10*hi+9;}auto\
    \ optimal=std::max(lo,last+1);assert(std::stoul(w[i])==optimal&&w[i].starts_with(p[i]));last=optimal;++checks;}\n\
    \ }\n S all9(30,'9');auto big=additive_decimal_split(all9+\"1\"+\"1\"+S(30,'0'));assert(big);\n\
    \ assert(!maximum_two_source_number(\"1\",\"2\",3));assert(!erase_digits_to_multiple(\"\
    \",1));assert(!DecimalSumTriangle(\"\").at(0,0));\n std::cout<<checks<<\" independent\
    \ comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/string/DecimalDigitEdits.hpp
  - daily/string/LexicographicSubsequence.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  - daily/string/DecimalWordAssembly.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_07.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:17:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_07.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_07.cpp
- /library/tests/fixed_string_operations_07.cpp.html
title: tests/fixed_string_operations_07.cpp
---
