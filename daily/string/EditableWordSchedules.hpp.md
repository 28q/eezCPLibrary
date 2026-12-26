---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_15.cpp
    title: tests/sequence_text2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/EditableWordSchedules.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditableWordSchedules.hpp
  bundledCode: "#line 2 \"daily/string/EditableWordSchedules.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EditableWordSchedules.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/string/EditableWordSchedules.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#line 8 \"daily/string/EditableWordSchedules.hpp\"\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <optional>\n#include <set>\n#line\
    \ 14 \"daily/string/EditableWordSchedules.hpp\"\n#include <string>\n#include <string_view>\n\
    #line 18 \"daily/string/EditableWordSchedules.hpp\"\nnamespace eez::daily {\n\
    inline std::int64_t max_wildcard_occurrence_difference(std::string_view s,std::string_view\
    \ gain,std::string_view loss,\n    std::string_view alphabet=\"abcdefghijklmnopqrstuvwxyz\"\
    ,char hole='*',std::size_t state_cap=2'000'000){\n    using I=std::int64_t;using\
    \ T=std::size_t;std::array<int,256> id;id.fill(-1);\n    if(gain.empty()||loss.empty()||alphabet.empty()||s.size()>std::uint64_t(std::numeric_limits<I>::max()/2))throw\
    \ std::invalid_argument(\"invalid input length\");\n    for(T j=0;j<alphabet.size();++j){auto\
    \ c=static_cast<unsigned char>(alphabet[j]);if(id[c]>=0||alphabet[j]==hole)throw\
    \ std::invalid_argument(\"ambiguous alphabet\");id[c]=int(j);}\n    if(gain.size()>state_cap/loss.size()||gain.size()>state_cap/alphabet.size()||loss.size()>state_cap/alphabet.size())throw\
    \ std::length_error(\"automaton capacity\");\n    auto automaton=[&](std::string_view\
    \ pat){\n        auto pi=prefix_function(pat);std::vector<T> tr(pat.size()*alphabet.size());\n\
    \        for(T j=0;j<pat.size();++j)for(T c=0;c<alphabet.size();++c)\n       \
    \     tr[j*alphabet.size()+c]=pat[j]==alphabet[c]?j+1:j?tr[pi[j-1]*alphabet.size()+c]:0;\n\
    \        return std::pair{std::move(tr),pi.back()};\n    };\n    auto [a,af]=automaton(gain);auto\
    \ [b,bf]=automaton(loss);\n    constexpr auto neg=std::numeric_limits<I>::min();std::vector<I>\
    \ dp(gain.size()*loss.size(),neg),nx=dp;dp[0]=0;\n    for(unsigned char c:s){bool\
    \ any=c==static_cast<unsigned char>(hole);if(!any&&id[c]<0)throw std::invalid_argument(\"\
    forbidden word symbol\");\n        T l=any?0:T(id[c]),r=any?alphabet.size():l+1;std::fill(nx.begin(),nx.end(),neg);\n\
    \        for(T j=0;j<dp.size();++j)if(dp[j]!=neg)for(T v=l;v<r;++v){\n       \
    \     auto x=a[(j/loss.size())*alphabet.size()+v],y=b[(j%loss.size())*alphabet.size()+v];bool\
    \ plus=x==gain.size(),minus=y==loss.size();\n            auto dest=(plus?af:x)*loss.size()+(minus?bf:y);nx[dest]=std::max(nx[dest],dp[j]+I(plus)-I(minus));}\n\
    \        dp.swap(nx);\n    }return *std::max_element(dp.begin(),dp.end());\n}\n\
    struct InventoryOccurrences {std::size_t count;std::string arrangement;};\ninline\
    \ InventoryOccurrences arrange_for_most_substring_occurrences(std::string_view\
    \ bag,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    nonempty pattern required\");\n    using F=std::array<std::size_t,256>;F have{},need{},extra{};\n\
    \    for(unsigned char c:bag)++have[c];\n    for(unsigned char c:pattern)++need[c];\n\
    \    for(std::size_t i=0;i<256;++i)if(have[i]<need[i])return {0,std::string(bag)};\n\
    \    auto overlap=prefix_function(pattern).back();auto tail=pattern.substr(overlap);for(unsigned\
    \ char c:tail)++extra[c];\n    std::size_t repeat=bag.size();for(std::size_t i=0;i<256;++i){have[i]-=need[i];if(extra[i])repeat=std::min(repeat,have[i]/extra[i]);}\n\
    \    std::string out(pattern);for(std::size_t j=0;j<repeat;++j)out+=tail;\n  \
    \  for(std::size_t i=0;i<256;++i)out.append(have[i]-repeat*extra[i],static_cast<char>(i));\n\
    \    return {repeat+1,std::move(out)};\n}\ninline std::uint64_t count_single_erasure_to_constant(std::string_view\
    \ s){\n    using U=std::uint64_t;constexpr U top=std::numeric_limits<U>::max();\n\
    \    if(s.empty())return 0;\n    U n=s.size(),a=1,b=1;while(a<n&&s[a]==s[0])++a;\n\
    \    if(a==n){U x=n,y=n/2+1;if(n%2==0){x=n/2;y=n+1;}if(x&&y>top/x)throw std::overflow_error(\"\
    interval count\");return x*y;}\n    while(b<n&&s[n-1-b]==s.back())++b;\n    if(s.front()!=s.back())return\
    \ a+b+1;\n    if(a+1>top/(b+1))throw std::overflow_error(\"interval count\");\n\
    \    return (a+1)*(b+1);\n}\nstruct LiveLetterErase {std::size_t left,right;char\
    \ symbol;};\ninline std::string erase_letters_in_live_ranges(std::string s,const\
    \ std::vector<LiveLetterErase>& edits){\n    using I=std::int64_t;if(s.size()>std::uint64_t(std::numeric_limits<I>::max()))throw\
    \ std::length_error(\"word too long\");\n    auto n=s.size();FenwickTree<I> live(std::vector<I>(n,1));std::array<std::set<std::size_t>,256>\
    \ ids;\n    for(std::size_t i=0;i<n;++i)ids[static_cast<unsigned char>(s[i])].insert(i);\n\
    \    std::vector<bool> gone(n);auto left=n;\n    for(auto [l,r,c]:edits){if(l>r||r>left)throw\
    \ std::out_of_range(\"live interval\");if(l==r)continue;\n        auto a=live.lower_bound(I(l+1)),b=live.lower_bound(I(r));auto&\
    \ positions=ids[static_cast<unsigned char>(c)];\n        for(auto it=positions.lower_bound(a);it!=positions.end()&&*it<=b;){gone[*it]=true;live.add(*it,-1);--left;it=positions.erase(it);}}\n\
    \    std::string out;out.reserve(left);for(std::size_t i=0;i<n;++i)if(!gone[i])out+=s[i];return\
    \ out;\n}\ninline std::vector<std::uint64_t> palindromic_characteristic_histogram(std::string_view\
    \ s,std::size_t cell_cap=30'000'000){\n    auto n=s.size();if(n&&n>cell_cap/n)throw\
    \ std::length_error(\"palindrome table capacity\");\n    std::vector<unsigned\
    \ char> deg(n*n);std::vector<std::uint64_t> at_least(n);\n    for(std::size_t\
    \ w=1;w<=n;++w)for(std::size_t l=0;l+w<=n;++l){\n        if(s[l]!=s[l+w-1]||(w>2&&!deg[(l+1)*n+w-3]))continue;\n\
    \        unsigned char d=1;if(w>=2)d=static_cast<unsigned char>(d+deg[l*n+w/2-1]);deg[l*n+w-1]=d;++at_least[d-1];}\n\
    \    for(std::size_t k=n;k>1;--k)at_least[k-2]+=at_least[k-1];\n    return at_least;\n\
    }\nstruct CommonRotationEdits {std::uint64_t cost;std::string target;std::vector<std::size_t>\
    \ left_steps;};\ninline std::optional<CommonRotationEdits> align_by_unit_left_rotations(const\
    \ std::vector<std::string>& words){\n    using U=std::uint64_t;\n    if(words.empty())return\
    \ CommonRotationEdits{0,{},{}};\n    auto& base=words.front();auto n=base.size();for(auto&\
    \ w:words)if(w.size()!=n)return {};\n    if(!n)return CommonRotationEdits{0,{},std::vector<std::size_t>(words.size())};\n\
    \    if(base.size()>base.max_size()/2)throw std::length_error(\"rotation workspace\"\
    );\n    auto k=n-prefix_function(base).back();auto p=n%k?n:k;\n    if(p>1&&words.size()>std::numeric_limits<U>::max()/(p-1))throw\
    \ std::length_error(\"rotation cost capacity\");\n    auto doubled=base+base;std::vector<std::size_t>\
    \ idx,freq(p);U cost=0;\n    for(auto& w:words){auto hits=kmp_occurrences(doubled,w);if(hits.empty())return\
    \ {};auto h=hits.front()%p;idx.push_back(h);++freq[h];cost+=h?p-h:0;}\n    U best=cost;std::size_t\
    \ t=0;for(std::size_t j=1;j<p;++j){cost-=U(freq[j])*(p-1);cost+=words.size()-freq[j];if(cost<best){best=cost;t=j;}}\n\
    \    for(auto& d:idx)d=t>=d?t-d:p-(d-t);\n    return CommonRotationEdits{best,doubled.substr(t,n),std::move(idx)};\n\
    }\ninline std::vector<std::string> greatest_suffix_truncations_for_order(std::vector<std::string>\
    \ words){\n    for(std::size_t i=words.size();i>1;--i){auto& a=words[i-2];auto&\
    \ b=words[i-1];auto t=std::mismatch(a.begin(),a.end(),b.begin(),b.end());\n  \
    \      if(t.first!=a.end()&&(t.second==b.end()||static_cast<unsigned char>(*t.first)>static_cast<unsigned\
    \ char>(*t.second)))a.resize(std::size_t(t.first-a.begin()));}\n    return words;\n\
    }\nstruct LimitedSegmentProfile {std::uint32_t count_mod;std::size_t longest;std::optional<std::size_t>\
    \ min_parts;};\ninline LimitedSegmentProfile segment_by_per_letter_length_cap(std::string_view\
    \ s,const std::array<std::size_t,256>& cap,\n                                \
    \                             std::uint32_t mod=1'000'000'007){\n    if(!mod)throw\
    \ std::invalid_argument(\"positive modulus\");\n    for(unsigned char c:s)if(!cap[c])return\
    \ {0,0,{}};\n    using U=std::uint64_t;\n    std::deque<std::size_t> q;auto n=s.size();std::vector<std::uint32_t>\
    \ pref(n+2);std::vector<std::size_t> parts(n+1);\n    std::uint32_t ways=1%mod;pref[1]=ways;std::size_t\
    \ l=0,width=0;\n    for(std::size_t i=0;i<n;++i){auto v=cap[static_cast<unsigned\
    \ char>(s[i])];\n        while(!q.empty()&&cap[static_cast<unsigned char>(s[q.back()])]>=v)q.pop_back();\n\
    \        q.push_back(i);while(i-l+1>cap[static_cast<unsigned char>(s[q.front()])]){if(q.front()==l)q.pop_front();++l;}\n\
    \        width=std::max(width,i-l+1);parts[i+1]=parts[l]+1;\n        ways=static_cast<std::uint32_t>((U(pref[i+1])+mod-pref[l])%mod);pref[i+2]=static_cast<std::uint32_t>((U(pref[i+1])+ways)%mod);}\n\
    \    return {ways,width,parts[n]};\n}\nstruct LexicalReversalPlan {std::uint64_t\
    \ cost;std::vector<std::size_t> reversed;};\ninline std::optional<LexicalReversalPlan>\
    \ sort_by_optional_word_reversals(const std::vector<std::string>& words,const\
    \ std::vector<std::uint32_t>& costs){\n    using U=std::uint64_t;auto n=words.size();if(n!=costs.size())throw\
    \ std::invalid_argument(\"cost count mismatch\");\n    if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many words\");\n    if(!n)return LexicalReversalPlan{0,{}};\n\
    \    auto reversed=[](const std::string& s){return std::string(s.rbegin(),s.rend());};\n\
    \    std::array<std::string,2> prev{words[0],reversed(words[0])};std::array<std::optional<U>,2>\
    \ dp{U(0),U(costs[0])};\n    std::vector<std::array<int,2>> from(n);for(std::size_t\
    \ i=1;i<n;++i){\n        std::array<std::string,2> now{words[i],reversed(words[i])};std::array<std::optional<U>,2>\
    \ nx{};\n        for(int j=0;j<2;++j)for(int a=0;a<2;++a)if(dp[a]&&prev[a]<=now[j]){\n\
    \            auto cand=*dp[a]+(j?costs[i]:0);if(!nx[j]||cand<*nx[j]){nx[j]=cand;from[i][j]=a;}}\n\
    \        dp=nx;prev=std::move(now);}\n    if(!dp[0]&&!dp[1])return {};\n    int\
    \ x=!dp[0]||(dp[1]&&*dp[1]<*dp[0]);LexicalReversalPlan plan{*dp[x],{}};\n    for(std::size_t\
    \ i=n;i-- >0;){if(x)plan.reversed.push_back(i);if(i)x=from[i][x];}\n    std::reverse(plan.reversed.begin(),plan.reversed.end());return\
    \ plan;\n}\nstruct MatchedScopeEdit {std::string text;std::optional<std::size_t>\
    \ cursor;};\ninline MatchedScopeEdit edit_parentheses_by_matched_scope(std::string_view\
    \ s,std::size_t cursor,std::string_view commands){\n    auto n=s.size();if((n&&cursor>=n)||(!n&&cursor!=0))throw\
    \ std::out_of_range(\"cursor position\");\n    std::vector<std::size_t> match(n),stack,pre(n),next(n);for(std::size_t\
    \ j=0;j<n;++j){pre[j]=j?j-1:n;next[j]=j+1;\n        if(s[j]=='(')stack.push_back(j);else\
    \ if(s[j]==')'&&!stack.empty()){auto i=stack.back();stack.pop_back();match[i]=j;match[j]=i;}\n\
    \        else throw std::invalid_argument(\"balanced parentheses required\");}\n\
    \    if(!stack.empty())throw std::invalid_argument(\"unbalanced parentheses\"\
    );\n    std::size_t head=n?0:n;for(char op:commands){if(cursor==n)throw std::out_of_range(\"\
    empty editor\");\n        if(op=='L'||op=='R'){cursor=op=='L'?pre[cursor]:next[cursor];if(cursor==n)throw\
    \ std::out_of_range(\"move beyond editor\");}\n        else if(op=='D'){auto [l,r]=std::minmax(cursor,match[cursor]);auto\
    \ a=pre[l],b=next[r];if(a<n)next[a]=b;else head=b;if(b<n)pre[b]=a;cursor=b<n?b:a;}\n\
    \        else throw std::invalid_argument(\"commands must be L, R or D\");}\n\
    \    MatchedScopeEdit out;for(auto j=head;j<n;j=next[j]){if(j==cursor)out.cursor=out.text.size();out.text+=s[j];}return\
    \ out;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditableWordSchedules.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/EditableWordSchedules.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include \"PrefixFunction.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\ninline std::int64_t max_wildcard_occurrence_difference(std::string_view\
    \ s,std::string_view gain,std::string_view loss,\n    std::string_view alphabet=\"\
    abcdefghijklmnopqrstuvwxyz\",char hole='*',std::size_t state_cap=2'000'000){\n\
    \    using I=std::int64_t;using T=std::size_t;std::array<int,256> id;id.fill(-1);\n\
    \    if(gain.empty()||loss.empty()||alphabet.empty()||s.size()>std::uint64_t(std::numeric_limits<I>::max()/2))throw\
    \ std::invalid_argument(\"invalid input length\");\n    for(T j=0;j<alphabet.size();++j){auto\
    \ c=static_cast<unsigned char>(alphabet[j]);if(id[c]>=0||alphabet[j]==hole)throw\
    \ std::invalid_argument(\"ambiguous alphabet\");id[c]=int(j);}\n    if(gain.size()>state_cap/loss.size()||gain.size()>state_cap/alphabet.size()||loss.size()>state_cap/alphabet.size())throw\
    \ std::length_error(\"automaton capacity\");\n    auto automaton=[&](std::string_view\
    \ pat){\n        auto pi=prefix_function(pat);std::vector<T> tr(pat.size()*alphabet.size());\n\
    \        for(T j=0;j<pat.size();++j)for(T c=0;c<alphabet.size();++c)\n       \
    \     tr[j*alphabet.size()+c]=pat[j]==alphabet[c]?j+1:j?tr[pi[j-1]*alphabet.size()+c]:0;\n\
    \        return std::pair{std::move(tr),pi.back()};\n    };\n    auto [a,af]=automaton(gain);auto\
    \ [b,bf]=automaton(loss);\n    constexpr auto neg=std::numeric_limits<I>::min();std::vector<I>\
    \ dp(gain.size()*loss.size(),neg),nx=dp;dp[0]=0;\n    for(unsigned char c:s){bool\
    \ any=c==static_cast<unsigned char>(hole);if(!any&&id[c]<0)throw std::invalid_argument(\"\
    forbidden word symbol\");\n        T l=any?0:T(id[c]),r=any?alphabet.size():l+1;std::fill(nx.begin(),nx.end(),neg);\n\
    \        for(T j=0;j<dp.size();++j)if(dp[j]!=neg)for(T v=l;v<r;++v){\n       \
    \     auto x=a[(j/loss.size())*alphabet.size()+v],y=b[(j%loss.size())*alphabet.size()+v];bool\
    \ plus=x==gain.size(),minus=y==loss.size();\n            auto dest=(plus?af:x)*loss.size()+(minus?bf:y);nx[dest]=std::max(nx[dest],dp[j]+I(plus)-I(minus));}\n\
    \        dp.swap(nx);\n    }return *std::max_element(dp.begin(),dp.end());\n}\n\
    struct InventoryOccurrences {std::size_t count;std::string arrangement;};\ninline\
    \ InventoryOccurrences arrange_for_most_substring_occurrences(std::string_view\
    \ bag,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    nonempty pattern required\");\n    using F=std::array<std::size_t,256>;F have{},need{},extra{};\n\
    \    for(unsigned char c:bag)++have[c];\n    for(unsigned char c:pattern)++need[c];\n\
    \    for(std::size_t i=0;i<256;++i)if(have[i]<need[i])return {0,std::string(bag)};\n\
    \    auto overlap=prefix_function(pattern).back();auto tail=pattern.substr(overlap);for(unsigned\
    \ char c:tail)++extra[c];\n    std::size_t repeat=bag.size();for(std::size_t i=0;i<256;++i){have[i]-=need[i];if(extra[i])repeat=std::min(repeat,have[i]/extra[i]);}\n\
    \    std::string out(pattern);for(std::size_t j=0;j<repeat;++j)out+=tail;\n  \
    \  for(std::size_t i=0;i<256;++i)out.append(have[i]-repeat*extra[i],static_cast<char>(i));\n\
    \    return {repeat+1,std::move(out)};\n}\ninline std::uint64_t count_single_erasure_to_constant(std::string_view\
    \ s){\n    using U=std::uint64_t;constexpr U top=std::numeric_limits<U>::max();\n\
    \    if(s.empty())return 0;\n    U n=s.size(),a=1,b=1;while(a<n&&s[a]==s[0])++a;\n\
    \    if(a==n){U x=n,y=n/2+1;if(n%2==0){x=n/2;y=n+1;}if(x&&y>top/x)throw std::overflow_error(\"\
    interval count\");return x*y;}\n    while(b<n&&s[n-1-b]==s.back())++b;\n    if(s.front()!=s.back())return\
    \ a+b+1;\n    if(a+1>top/(b+1))throw std::overflow_error(\"interval count\");\n\
    \    return (a+1)*(b+1);\n}\nstruct LiveLetterErase {std::size_t left,right;char\
    \ symbol;};\ninline std::string erase_letters_in_live_ranges(std::string s,const\
    \ std::vector<LiveLetterErase>& edits){\n    using I=std::int64_t;if(s.size()>std::uint64_t(std::numeric_limits<I>::max()))throw\
    \ std::length_error(\"word too long\");\n    auto n=s.size();FenwickTree<I> live(std::vector<I>(n,1));std::array<std::set<std::size_t>,256>\
    \ ids;\n    for(std::size_t i=0;i<n;++i)ids[static_cast<unsigned char>(s[i])].insert(i);\n\
    \    std::vector<bool> gone(n);auto left=n;\n    for(auto [l,r,c]:edits){if(l>r||r>left)throw\
    \ std::out_of_range(\"live interval\");if(l==r)continue;\n        auto a=live.lower_bound(I(l+1)),b=live.lower_bound(I(r));auto&\
    \ positions=ids[static_cast<unsigned char>(c)];\n        for(auto it=positions.lower_bound(a);it!=positions.end()&&*it<=b;){gone[*it]=true;live.add(*it,-1);--left;it=positions.erase(it);}}\n\
    \    std::string out;out.reserve(left);for(std::size_t i=0;i<n;++i)if(!gone[i])out+=s[i];return\
    \ out;\n}\ninline std::vector<std::uint64_t> palindromic_characteristic_histogram(std::string_view\
    \ s,std::size_t cell_cap=30'000'000){\n    auto n=s.size();if(n&&n>cell_cap/n)throw\
    \ std::length_error(\"palindrome table capacity\");\n    std::vector<unsigned\
    \ char> deg(n*n);std::vector<std::uint64_t> at_least(n);\n    for(std::size_t\
    \ w=1;w<=n;++w)for(std::size_t l=0;l+w<=n;++l){\n        if(s[l]!=s[l+w-1]||(w>2&&!deg[(l+1)*n+w-3]))continue;\n\
    \        unsigned char d=1;if(w>=2)d=static_cast<unsigned char>(d+deg[l*n+w/2-1]);deg[l*n+w-1]=d;++at_least[d-1];}\n\
    \    for(std::size_t k=n;k>1;--k)at_least[k-2]+=at_least[k-1];\n    return at_least;\n\
    }\nstruct CommonRotationEdits {std::uint64_t cost;std::string target;std::vector<std::size_t>\
    \ left_steps;};\ninline std::optional<CommonRotationEdits> align_by_unit_left_rotations(const\
    \ std::vector<std::string>& words){\n    using U=std::uint64_t;\n    if(words.empty())return\
    \ CommonRotationEdits{0,{},{}};\n    auto& base=words.front();auto n=base.size();for(auto&\
    \ w:words)if(w.size()!=n)return {};\n    if(!n)return CommonRotationEdits{0,{},std::vector<std::size_t>(words.size())};\n\
    \    if(base.size()>base.max_size()/2)throw std::length_error(\"rotation workspace\"\
    );\n    auto k=n-prefix_function(base).back();auto p=n%k?n:k;\n    if(p>1&&words.size()>std::numeric_limits<U>::max()/(p-1))throw\
    \ std::length_error(\"rotation cost capacity\");\n    auto doubled=base+base;std::vector<std::size_t>\
    \ idx,freq(p);U cost=0;\n    for(auto& w:words){auto hits=kmp_occurrences(doubled,w);if(hits.empty())return\
    \ {};auto h=hits.front()%p;idx.push_back(h);++freq[h];cost+=h?p-h:0;}\n    U best=cost;std::size_t\
    \ t=0;for(std::size_t j=1;j<p;++j){cost-=U(freq[j])*(p-1);cost+=words.size()-freq[j];if(cost<best){best=cost;t=j;}}\n\
    \    for(auto& d:idx)d=t>=d?t-d:p-(d-t);\n    return CommonRotationEdits{best,doubled.substr(t,n),std::move(idx)};\n\
    }\ninline std::vector<std::string> greatest_suffix_truncations_for_order(std::vector<std::string>\
    \ words){\n    for(std::size_t i=words.size();i>1;--i){auto& a=words[i-2];auto&\
    \ b=words[i-1];auto t=std::mismatch(a.begin(),a.end(),b.begin(),b.end());\n  \
    \      if(t.first!=a.end()&&(t.second==b.end()||static_cast<unsigned char>(*t.first)>static_cast<unsigned\
    \ char>(*t.second)))a.resize(std::size_t(t.first-a.begin()));}\n    return words;\n\
    }\nstruct LimitedSegmentProfile {std::uint32_t count_mod;std::size_t longest;std::optional<std::size_t>\
    \ min_parts;};\ninline LimitedSegmentProfile segment_by_per_letter_length_cap(std::string_view\
    \ s,const std::array<std::size_t,256>& cap,\n                                \
    \                             std::uint32_t mod=1'000'000'007){\n    if(!mod)throw\
    \ std::invalid_argument(\"positive modulus\");\n    for(unsigned char c:s)if(!cap[c])return\
    \ {0,0,{}};\n    using U=std::uint64_t;\n    std::deque<std::size_t> q;auto n=s.size();std::vector<std::uint32_t>\
    \ pref(n+2);std::vector<std::size_t> parts(n+1);\n    std::uint32_t ways=1%mod;pref[1]=ways;std::size_t\
    \ l=0,width=0;\n    for(std::size_t i=0;i<n;++i){auto v=cap[static_cast<unsigned\
    \ char>(s[i])];\n        while(!q.empty()&&cap[static_cast<unsigned char>(s[q.back()])]>=v)q.pop_back();\n\
    \        q.push_back(i);while(i-l+1>cap[static_cast<unsigned char>(s[q.front()])]){if(q.front()==l)q.pop_front();++l;}\n\
    \        width=std::max(width,i-l+1);parts[i+1]=parts[l]+1;\n        ways=static_cast<std::uint32_t>((U(pref[i+1])+mod-pref[l])%mod);pref[i+2]=static_cast<std::uint32_t>((U(pref[i+1])+ways)%mod);}\n\
    \    return {ways,width,parts[n]};\n}\nstruct LexicalReversalPlan {std::uint64_t\
    \ cost;std::vector<std::size_t> reversed;};\ninline std::optional<LexicalReversalPlan>\
    \ sort_by_optional_word_reversals(const std::vector<std::string>& words,const\
    \ std::vector<std::uint32_t>& costs){\n    using U=std::uint64_t;auto n=words.size();if(n!=costs.size())throw\
    \ std::invalid_argument(\"cost count mismatch\");\n    if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many words\");\n    if(!n)return LexicalReversalPlan{0,{}};\n\
    \    auto reversed=[](const std::string& s){return std::string(s.rbegin(),s.rend());};\n\
    \    std::array<std::string,2> prev{words[0],reversed(words[0])};std::array<std::optional<U>,2>\
    \ dp{U(0),U(costs[0])};\n    std::vector<std::array<int,2>> from(n);for(std::size_t\
    \ i=1;i<n;++i){\n        std::array<std::string,2> now{words[i],reversed(words[i])};std::array<std::optional<U>,2>\
    \ nx{};\n        for(int j=0;j<2;++j)for(int a=0;a<2;++a)if(dp[a]&&prev[a]<=now[j]){\n\
    \            auto cand=*dp[a]+(j?costs[i]:0);if(!nx[j]||cand<*nx[j]){nx[j]=cand;from[i][j]=a;}}\n\
    \        dp=nx;prev=std::move(now);}\n    if(!dp[0]&&!dp[1])return {};\n    int\
    \ x=!dp[0]||(dp[1]&&*dp[1]<*dp[0]);LexicalReversalPlan plan{*dp[x],{}};\n    for(std::size_t\
    \ i=n;i-- >0;){if(x)plan.reversed.push_back(i);if(i)x=from[i][x];}\n    std::reverse(plan.reversed.begin(),plan.reversed.end());return\
    \ plan;\n}\nstruct MatchedScopeEdit {std::string text;std::optional<std::size_t>\
    \ cursor;};\ninline MatchedScopeEdit edit_parentheses_by_matched_scope(std::string_view\
    \ s,std::size_t cursor,std::string_view commands){\n    auto n=s.size();if((n&&cursor>=n)||(!n&&cursor!=0))throw\
    \ std::out_of_range(\"cursor position\");\n    std::vector<std::size_t> match(n),stack,pre(n),next(n);for(std::size_t\
    \ j=0;j<n;++j){pre[j]=j?j-1:n;next[j]=j+1;\n        if(s[j]=='(')stack.push_back(j);else\
    \ if(s[j]==')'&&!stack.empty()){auto i=stack.back();stack.pop_back();match[i]=j;match[j]=i;}\n\
    \        else throw std::invalid_argument(\"balanced parentheses required\");}\n\
    \    if(!stack.empty())throw std::invalid_argument(\"unbalanced parentheses\"\
    );\n    std::size_t head=n?0:n;for(char op:commands){if(cursor==n)throw std::out_of_range(\"\
    empty editor\");\n        if(op=='L'||op=='R'){cursor=op=='L'?pre[cursor]:next[cursor];if(cursor==n)throw\
    \ std::out_of_range(\"move beyond editor\");}\n        else if(op=='D'){auto [l,r]=std::minmax(cursor,match[cursor]);auto\
    \ a=pre[l],b=next[r];if(a<n)next[a]=b;else head=b;if(b<n)pre[b]=a;cursor=b<n?b:a;}\n\
    \        else throw std::invalid_argument(\"commands must be L, R or D\");}\n\
    \    MatchedScopeEdit out;for(auto j=head;j<n;j=next[j]){if(j==cursor)out.cursor=out.text.size();out.text+=s[j];}return\
    \ out;\n}\n}\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/EditableWordSchedules.hpp
  requiredBy:
  - tests/sequence_text2_15.cpp
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/EditableWordSchedules.hpp
layout: document
title: "\u8A9E\u306E\u7BC4\u56F2\u7DE8\u96C6\u30FB\u6BB5\u968E\u7684\u56DE\u6587\u30FB\
  \u8F9E\u66F8\u9806\u6574\u5217"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maximize-two-pattern-score-in-fill"></a>

## 穴を埋めて二つのパターンの出現回数差を最大化する

穴のある語と二つの非空パターンに対し、完成語での第1パターンの出現数から第2パターンの出現数を引いた差の最大値を求める。

- **API:** `max_wildcard_occurrence_difference(s,gain,loss,alphabet,hole,state_cap)`。有限の明示した文字集合から補完する。文字集合外のパターン文字は一致しない。状態表上限を超えれば length_error。
- **根拠:** 両パターンの KMP 接頭辞状態の対ごとに最大得点を持つ。各文字を加えて一致終了時に得点を加減し、最長境界へ戻すので重なる出現も数える。
- **計算量:** パターン長 $G,H$、文字種 $A$ に対し $O(AGH N+A(G+H))$ 時間、$O(GH+A(G+H))$ 空間。

<a id="text-permute-inventory-pattern-occurrences"></a>

## 文字袋を並べ替えて固定パターンの連続出現数を最大化する

文字の多重集合と非空パターンに対し、全文字を並べ替えてパターンの部分文字列としての出現数を最大化する。

- **API:** `arrange_for_most_substring_occurrences(bag,pattern)`。重なっている出現も全て数える。
- **根拠:** 最初の1個を置き、次からは最長の真の境界を重ねた末尾だけを足す。他の重ね方や離れた配置では少なくともこの末尾と同じ文字在庫が必要なので、最短の継ぎ足しの反復が最適。
- **計算量:** $O(N+P)$ 時間、出力と長さ $P$ の境界表を含め $O(N+P)$ 空間。

<a id="text-erase-one-interval-to-monochrome"></a>

## 一区間を消して残りが単色になる切り方を数える

語に対し、空でない連続区間を一度削除して、残りを空または単一種類の文字だけにできる区間数を求める。

- **API:** `count_single_erasure_to_constant(s)`。区間は空不可、全消去は可。同じ結果でも異なる区間は別。64ビットを超えれば overflow_error。
- **根拠:** 非単色なら残せるのは先頭・末尾の同字 run の一部。両端が同字なら残す長さを独立に選べ、異字なら片側だけが非空。もとから単色なら全区間が有効。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-erase-live-interval-literal"></a>

## 削除後の現在位置で区間指定し特定文字だけ消す

語と順序付き編集列に対し、各回の現存語の指定区間にある指定文字を全て消し、最後の語を求める。

- **API:** `erase_letters_in_live_ranges(s,edits)`。各編集は0始まり半開の現在区間と1文字。範囲違反は out_of_range。
- **根拠:** Fenwick 木で生存順位を元の境界に変換し、文字別の添字集合上でその範囲だけを列挙・消去する。各位置が集合から取り除かれるのは1回。
- **計算量:** $Q$ 回に $O((N+Q)\log N)$ 時間、$O(N)$ 空間。

<a id="text-palindromic-recursive-degree-histogram"></a>

## 半分も再帰的に回文となる次数ごとに部分語数を集計する

語に対し、各次数について、その次数以上の回文部分文字列の出現数を求める。非回文は0次、非空回文は左半分の次数に1を足す。

- **API:** `palindromic_characteristic_histogram(s,cell_cap)`。奇数長の中央は左半分に含めない。位置が異なる出現は別。表のセル上限を超えれば length_error。
- **根拠:** 短い区間から、両端と内側の次数で回文判定する。回文なら既知の左半分の次数から現在値が決まる。正確な次数の頻度を後ろから足す。
- **計算量:** $O(N^2)$ 時間・空間。

<a id="text-align-word-list-by-left-steps"></a>

## 複数語を左回転だけで一致させる総費用を最小化する

語の列に対し、各語を左に1文字回す操作によって全語を同一にするための最小総回数を求める。

- **API:** `align_by_unit_left_rotations(words)`。空の語列は0。長さが異なる場合は不可能。
- **根拠:** 基準語の実周期 $p$ と各語がその何文字目の回転かを KMP で計算する。共通位相を1進めると、次の位相にいた語だけ費用が $p-1$ 減り、他は1増える。全位相を線形に比較する。
- **計算量:** 語数 $M$、総長 $T$ に対し $O(T+M)$ 時間、出力を含め $O(N+M)$ 空間（$N$ は1語長）。

<a id="text-truncate-suffixes-for-sorted-words"></a>

## 辞書順になる範囲で各語をできるだけ長く残す

語の列に対し、各語の末尾を削って非減少順にしたとき、各語を成分ごとに最長に残す結果を求める。

- **API:** `greatest_suffix_truncations_for_order(words)`。全消去可。元から整列していれば変更しない。
- **根拠:** 右から順に処理し、次の確定語を超えた最初の不一致の直前でのみ切る。次の語をさらに短くしても制約は緩まないため、この貪欲解が各位置で全解を支配する。
- **計算量:** 総長 $T$、語数 $M$ に対し $O(T+M)$ 時間、出力込み $O(T+M)$ 空間。

<a id="text-per-letter-capped-word-segments"></a>

## 各文字が許す長さ上限に従う語の分割を集計する

語と文字別の長さ上限に対し、各片の長さがその片に含む全ての文字の上限以下である分割の個数・最長の片・最少片数を求める。

- **API:** `segment_by_per_letter_length_cap(s,cap,mod)`。cap は各バイトの値。上限0の字を含む場合は不可能。空語の分割は1通り、0片。
- **根拠:** 各右端で許される左端は連続区間。窓内の上限の最小値を単調キューで保ち、分割数を累積和の差で更新する。末尾を1字落としても実現できるので最少片数は接頭辞に関して非減少、最左の許容開始点が最少片数を与える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-reverse-some-words-for-order"></a>

## 語ごとの反転費用で語列を辞書順にする

語列と語ごとの非負反転費用に対し、選んだ語を逆順にして全体を非減少順にする最小費用を求める。

- **API:** `sort_by_optional_word_reversals(words,costs)`。各語は0回または1回反転。費用は符号なし32ビット。
- **根拠:** 最後の語を反転したかだけを状態にすれば、前の語の二つの向きとの大小比較で遷移が決まる。最小の費用を記録し親をたどって復元する。
- **計算量:** 総長 $T$、語数 $M$ に対し $O(T+M)$ 時間、最長語長 $L$ として $O(M+L)$ 空間。

<a id="text-delete-parenthesis-scope-at-cursor"></a>

## 括弧のカーソルと対応括弧を含む区間を削除する

正しい括弧列、カーソル、左右移動・削除の命令列に対し、削除ではカーソルの括弧からその対応相手までを消した後の最終状態を求める。

- **API:** `edit_parentheses_by_matched_scope(s,cursor,commands)`。L・R・Dの固定命令。削除後は右の生存字、なければ左へ移る。空ならcursorは空。移動先違反は out_of_range。
- **根拠:** 完全な対応区間ごと消すので残る括弧の対応は不変。最初に対をスタックで計算し、両端の外側を双方向リンクでつなぎ替える。
- **計算量:** 命令数 $Q$ に対し $O(N+Q)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/string/EditableWordSchedules.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(max_wildcard_occurrence_difference("a*","aa","bb","ab")==1);
    assert(arrange_for_most_substring_occurrences("aaabb","aba").count==2);
    assert(count_single_erasure_to_constant("abba")==4);
    std::vector<LiveLetterErase> ops{ {0,4,'a'}, {1,2,'c'} };
    assert(erase_letters_in_live_ranges("abac",ops)=="b");
    assert(palindromic_characteristic_histogram("aaa")[1]==3);
    assert(align_by_unit_left_rotations({"abc","bca"})->cost==1);
    assert(greatest_suffix_truncations_for_order({"zo","aa"})[0].empty());
    std::array<std::size_t,256> cap{}; cap.fill(2);
    assert(segment_by_per_letter_length_cap("aaa",cap).count_mod==3);
    assert(sort_by_optional_word_reversals({"ba","ac"},{3,8})->cost==3);
    assert(edit_parentheses_by_matched_scope("(()())",1,"D").text=="(())");
}
~~~
