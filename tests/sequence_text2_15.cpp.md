---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/string/EditableWordSchedules.hpp
    title: "\u8A9E\u306E\u7BC4\u56F2\u7DE8\u96C6\u30FB\u6BB5\u968E\u7684\u56DE\u6587\
      \u30FB\u8F9E\u66F8\u9806\u6574\u5217"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ out;\n}\n}\n#line 2 \"tests/sequence_text2_15.cpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static int occurrences(const S&w,const S&p){int count=0;for(std::size_t i=0;i+p.size()<=w.size();++i)count+=w.compare(i,p.size(),p)==0;return\
    \ count;}\nstatic int degree(const S&s){if(s.empty())return 0;if(!std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ 0;return 1+degree(s.substr(0,s.size()/2));}\nstatic S rot(S w,std::size_t k){std::rotate(w.begin(),w.begin()+k,w.end());return\
    \ w;}\nstatic void factors(){\n    W patterns;words(\"ab\",2,[&](auto w){if(!w.empty())patterns.push_back(w);});words(\"\
    ab*\",5,[&](auto s){for(auto& a:patterns)for(auto& b:patterns){int best=-99;\n\
    \        for(int m=0;m<(1<<std::count(s.begin(),s.end(),'*'));++m){S w=s;int k=0;for(char&\
    \ c:w)if(c=='*')c=char('a'+((m>>k++)&1));best=std::max(best,occurrences(w,a)-occurrences(w,b));}\n\
    \        assert(best==max_wildcard_occurrence_difference(s,a,b,\"ab\"));++tests;}});\n\
    \    words(\"abc\",6,[&](auto s){for(auto& p:patterns){auto w=s;std::sort(w.begin(),w.end());int\
    \ best=0;do{best=std::max(best,occurrences(w,p));}while(std::next_permutation(w.begin(),w.end()));\n\
    \        auto plan=arrange_for_most_substring_occurrences(s,p);assert(plan.count==std::size_t(best)&&occurrences(plan.arrangement,p)==best);\n\
    \        auto copy=plan.arrangement;std::sort(copy.begin(),copy.end());assert(w==copy);++tests;}\n\
    \        U count=0;std::vector<U> hist(s.size());for(std::size_t j=0;j<s.size();++j)for(std::size_t\
    \ r=j+1;r<=s.size();++r){\n            auto w=s;w.erase(j,r-j);count+=w.empty()||w.find_first_not_of(w[0])==S::npos;\n\
    \            auto d=degree(s.substr(j,r-j));for(int i=0;i<d;++i)++hist[std::size_t(i)];}\n\
    \        assert(count_single_erasure_to_constant(s)==count);assert(palindromic_characteristic_histogram(s)==hist);tests+=2;});\n\
    \    std::mt19937 rng(687);for(int z=0;z<1100;++z){\n        S s;for(unsigned\
    \ i=0,n=rng()%35;i<n;++i)s+=char('a'+rng()%5);S w=s;std::vector<LiveLetterErase>\
    \ ops;\n        for(unsigned j=0;j<10;++j){auto l=rng()%(w.size()+1),r=rng()%(w.size()+1);if(l>r)std::swap(l,r);char\
    \ c=char('a'+rng()%6);\n            ops.push_back({l,r,c});auto t=w.substr(l,r-l);std::erase(t,c);w.replace(l,r-l,t);}\n\
    \        assert(w==erase_letters_in_live_ranges(s,ops));++tests;}\n}\nstatic void\
    \ lex(){\n    std::mt19937 rng(558);for(int z=0;z<5000;++z){\n        unsigned\
    \ n=1+rng()%5;S seed(1+rng()%7,'a');for(char& c:seed)c=char('a'+rng()%3);W w(n);\n\
    \        for(auto& s:w){s=rot(seed,rng()%seed.size());if(rng()%8==0)s[rng()%s.size()]='q';}\n\
    \        std::optional<std::size_t> best;for(std::size_t k=0;k<seed.size();++k){S\
    \ g=rot(w[0],k);std::size_t cost=0;bool ok=true;\n            for(auto& s:w){std::size_t\
    \ h=0;while(h<s.size()&&rot(s,h)!=g)++h;if(h==s.size())ok=false;cost+=h;}if(ok&&(!best||cost<*best))best=cost;}\n\
    \        auto plan=align_by_unit_left_rotations(w);assert(bool(plan)==bool(best));if(plan){assert(plan->cost==*best);for(unsigned\
    \ i=0;i<n;++i)assert(rot(w[i],plan->left_steps[i])==plan->target);}++tests;\n\
    \        W src;std::vector<std::uint32_t> costs;for(unsigned i=0;i<n;++i){S s(rng()%4,'a');for(char&\
    \ c:s)c=char('a'+rng()%3);src.push_back(s);costs.push_back(rng()%8);}\n      \
    \  std::optional<std::size_t> min;for(unsigned m=0;m<(1u<<n);++m){auto a=src;std::size_t\
    \ cost=0;for(unsigned j=0;j<n;++j)if(m>>j&1){std::reverse(a[j].begin(),a[j].end());cost+=costs[j];}\n\
    \            if(std::is_sorted(a.begin(),a.end())&&(!min||cost<*min))min=cost;}\n\
    \        auto p=sort_by_optional_word_reversals(src,costs);assert(bool(p)==bool(min));if(p){auto\
    \ a=src;std::size_t cost=0;for(auto i:p->reversed){std::reverse(a[i].begin(),a[i].end());cost+=costs[i];}\n\
    \            assert(std::is_sorted(a.begin(),a.end())&&p->cost==*min&&cost==*min);}++tests;\n\
    \        auto trims=greatest_suffix_truncations_for_order(src);assert(std::is_sorted(trims.begin(),trims.end()));\n\
    \        std::vector<std::size_t> lens(n);bool finish=false;while(!finish){W x;for(unsigned\
    \ i=0;i<n;++i)x.push_back(src[i].substr(0,lens[i]));\n            if(std::is_sorted(x.begin(),x.end()))for(unsigned\
    \ i=0;i<n;++i)assert(trims[i].starts_with(x[i]));\n            for(unsigned i=0;i<n;++i){if(++lens[i]<=src[i].size())break;lens[i]=0;if(i+1==n)finish=true;}}\n\
    \        ++tests;}\n}\nstatic void profiles(){\n    words(\"abc\",6,[](auto s){for(unsigned\
    \ code=0;code<27;++code){\n        unsigned t=code;std::array<std::size_t,256>\
    \ lim{};for(char c='a';c<='c';++c){lim[std::size_t(c)]=t%3;t/=3;}\n        std::uint32_t\
    \ count=0;std::size_t width=0;std::optional<std::size_t> best;\n        for(unsigned\
    \ m=0;m<(1u<<(s.empty()?0:s.size()-1));++m){std::size_t l=0,w=0,p=0;bool ok=true;for(std::size_t\
    \ j=0;j<s.size();++j)if((m>>j&1)||j+1==s.size()){\n            auto len=j+1-l;for(std::size_t\
    \ k=l;k<=j;++k)if(lim[std::size_t(s[k])]<len)ok=false;l=j+1;w=std::max(w,len);++p;}\n\
    \            if(ok){++count;width=std::max(width,w);if(!best||p<*best)best=p;}}\n\
    \        auto result=segment_by_per_letter_length_cap(s,lim,11);assert(result.min_parts==best&&result.longest==width&&result.count_mod==count%11);++tests;}});\n\
    \    std::mt19937 rng(667);for(int z=0;z<2500;++z){S w;for(int t=0;t<1+int(rng()%9);++t){auto\
    \ j=rng()%(w.size()+1);w.insert(j,\"()\");}\n        auto s=w;std::size_t p=rng()%s.size(),start=p;S\
    \ cmd;for(unsigned i=0;i<20&&!w.empty();++i){\n            auto d=rng()%3;if(d==0&&p){cmd+='L';--p;}else\
    \ if(d==1&&p+1<w.size()){cmd+='R';++p;}else{\n                cmd+='D';std::size_t\
    \ q=p;int bal=0;if(w[p]=='('){do{bal+=w[q++]=='('?1:-1;}while(bal);--q;}\n   \
    \             else{++q;do{bal+=w[--q]==')'?1:-1;}while(bal);}auto l=std::min(p,q),r=std::max(p,q);w.erase(l,r+1-l);if(!w.empty())p=std::min(l,w.size()-1);}}\n\
    \        auto result=edit_parentheses_by_matched_scope(s,start,cmd);assert(result.text==w&&result.cursor==(w.empty()?std::nullopt:std::optional{p}));++tests;}\n\
    }\nint main(){factors();lex();profiles();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  code: "#include \"../daily/string/EditableWordSchedules.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static int occurrences(const S&w,const S&p){int count=0;for(std::size_t i=0;i+p.size()<=w.size();++i)count+=w.compare(i,p.size(),p)==0;return\
    \ count;}\nstatic int degree(const S&s){if(s.empty())return 0;if(!std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ 0;return 1+degree(s.substr(0,s.size()/2));}\nstatic S rot(S w,std::size_t k){std::rotate(w.begin(),w.begin()+k,w.end());return\
    \ w;}\nstatic void factors(){\n    W patterns;words(\"ab\",2,[&](auto w){if(!w.empty())patterns.push_back(w);});words(\"\
    ab*\",5,[&](auto s){for(auto& a:patterns)for(auto& b:patterns){int best=-99;\n\
    \        for(int m=0;m<(1<<std::count(s.begin(),s.end(),'*'));++m){S w=s;int k=0;for(char&\
    \ c:w)if(c=='*')c=char('a'+((m>>k++)&1));best=std::max(best,occurrences(w,a)-occurrences(w,b));}\n\
    \        assert(best==max_wildcard_occurrence_difference(s,a,b,\"ab\"));++tests;}});\n\
    \    words(\"abc\",6,[&](auto s){for(auto& p:patterns){auto w=s;std::sort(w.begin(),w.end());int\
    \ best=0;do{best=std::max(best,occurrences(w,p));}while(std::next_permutation(w.begin(),w.end()));\n\
    \        auto plan=arrange_for_most_substring_occurrences(s,p);assert(plan.count==std::size_t(best)&&occurrences(plan.arrangement,p)==best);\n\
    \        auto copy=plan.arrangement;std::sort(copy.begin(),copy.end());assert(w==copy);++tests;}\n\
    \        U count=0;std::vector<U> hist(s.size());for(std::size_t j=0;j<s.size();++j)for(std::size_t\
    \ r=j+1;r<=s.size();++r){\n            auto w=s;w.erase(j,r-j);count+=w.empty()||w.find_first_not_of(w[0])==S::npos;\n\
    \            auto d=degree(s.substr(j,r-j));for(int i=0;i<d;++i)++hist[std::size_t(i)];}\n\
    \        assert(count_single_erasure_to_constant(s)==count);assert(palindromic_characteristic_histogram(s)==hist);tests+=2;});\n\
    \    std::mt19937 rng(687);for(int z=0;z<1100;++z){\n        S s;for(unsigned\
    \ i=0,n=rng()%35;i<n;++i)s+=char('a'+rng()%5);S w=s;std::vector<LiveLetterErase>\
    \ ops;\n        for(unsigned j=0;j<10;++j){auto l=rng()%(w.size()+1),r=rng()%(w.size()+1);if(l>r)std::swap(l,r);char\
    \ c=char('a'+rng()%6);\n            ops.push_back({l,r,c});auto t=w.substr(l,r-l);std::erase(t,c);w.replace(l,r-l,t);}\n\
    \        assert(w==erase_letters_in_live_ranges(s,ops));++tests;}\n}\nstatic void\
    \ lex(){\n    std::mt19937 rng(558);for(int z=0;z<5000;++z){\n        unsigned\
    \ n=1+rng()%5;S seed(1+rng()%7,'a');for(char& c:seed)c=char('a'+rng()%3);W w(n);\n\
    \        for(auto& s:w){s=rot(seed,rng()%seed.size());if(rng()%8==0)s[rng()%s.size()]='q';}\n\
    \        std::optional<std::size_t> best;for(std::size_t k=0;k<seed.size();++k){S\
    \ g=rot(w[0],k);std::size_t cost=0;bool ok=true;\n            for(auto& s:w){std::size_t\
    \ h=0;while(h<s.size()&&rot(s,h)!=g)++h;if(h==s.size())ok=false;cost+=h;}if(ok&&(!best||cost<*best))best=cost;}\n\
    \        auto plan=align_by_unit_left_rotations(w);assert(bool(plan)==bool(best));if(plan){assert(plan->cost==*best);for(unsigned\
    \ i=0;i<n;++i)assert(rot(w[i],plan->left_steps[i])==plan->target);}++tests;\n\
    \        W src;std::vector<std::uint32_t> costs;for(unsigned i=0;i<n;++i){S s(rng()%4,'a');for(char&\
    \ c:s)c=char('a'+rng()%3);src.push_back(s);costs.push_back(rng()%8);}\n      \
    \  std::optional<std::size_t> min;for(unsigned m=0;m<(1u<<n);++m){auto a=src;std::size_t\
    \ cost=0;for(unsigned j=0;j<n;++j)if(m>>j&1){std::reverse(a[j].begin(),a[j].end());cost+=costs[j];}\n\
    \            if(std::is_sorted(a.begin(),a.end())&&(!min||cost<*min))min=cost;}\n\
    \        auto p=sort_by_optional_word_reversals(src,costs);assert(bool(p)==bool(min));if(p){auto\
    \ a=src;std::size_t cost=0;for(auto i:p->reversed){std::reverse(a[i].begin(),a[i].end());cost+=costs[i];}\n\
    \            assert(std::is_sorted(a.begin(),a.end())&&p->cost==*min&&cost==*min);}++tests;\n\
    \        auto trims=greatest_suffix_truncations_for_order(src);assert(std::is_sorted(trims.begin(),trims.end()));\n\
    \        std::vector<std::size_t> lens(n);bool finish=false;while(!finish){W x;for(unsigned\
    \ i=0;i<n;++i)x.push_back(src[i].substr(0,lens[i]));\n            if(std::is_sorted(x.begin(),x.end()))for(unsigned\
    \ i=0;i<n;++i)assert(trims[i].starts_with(x[i]));\n            for(unsigned i=0;i<n;++i){if(++lens[i]<=src[i].size())break;lens[i]=0;if(i+1==n)finish=true;}}\n\
    \        ++tests;}\n}\nstatic void profiles(){\n    words(\"abc\",6,[](auto s){for(unsigned\
    \ code=0;code<27;++code){\n        unsigned t=code;std::array<std::size_t,256>\
    \ lim{};for(char c='a';c<='c';++c){lim[std::size_t(c)]=t%3;t/=3;}\n        std::uint32_t\
    \ count=0;std::size_t width=0;std::optional<std::size_t> best;\n        for(unsigned\
    \ m=0;m<(1u<<(s.empty()?0:s.size()-1));++m){std::size_t l=0,w=0,p=0;bool ok=true;for(std::size_t\
    \ j=0;j<s.size();++j)if((m>>j&1)||j+1==s.size()){\n            auto len=j+1-l;for(std::size_t\
    \ k=l;k<=j;++k)if(lim[std::size_t(s[k])]<len)ok=false;l=j+1;w=std::max(w,len);++p;}\n\
    \            if(ok){++count;width=std::max(width,w);if(!best||p<*best)best=p;}}\n\
    \        auto result=segment_by_per_letter_length_cap(s,lim,11);assert(result.min_parts==best&&result.longest==width&&result.count_mod==count%11);++tests;}});\n\
    \    std::mt19937 rng(667);for(int z=0;z<2500;++z){S w;for(int t=0;t<1+int(rng()%9);++t){auto\
    \ j=rng()%(w.size()+1);w.insert(j,\"()\");}\n        auto s=w;std::size_t p=rng()%s.size(),start=p;S\
    \ cmd;for(unsigned i=0;i<20&&!w.empty();++i){\n            auto d=rng()%3;if(d==0&&p){cmd+='L';--p;}else\
    \ if(d==1&&p+1<w.size()){cmd+='R';++p;}else{\n                cmd+='D';std::size_t\
    \ q=p;int bal=0;if(w[p]=='('){do{bal+=w[q++]=='('?1:-1;}while(bal);--q;}\n   \
    \             else{++q;do{bal+=w[--q]==')'?1:-1;}while(bal);}auto l=std::min(p,q),r=std::max(p,q);w.erase(l,r+1-l);if(!w.empty())p=std::min(l,w.size()-1);}}\n\
    \        auto result=edit_parentheses_by_matched_scope(s,start,cmd);assert(result.text==w&&result.cursor==(w.empty()?std::nullopt:std::optional{p}));++tests;}\n\
    }\nint main(){factors();lex();profiles();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  dependsOn:
  - daily/string/EditableWordSchedules.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_15.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_15.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_15.cpp
- /library/tests/sequence_text2_15.cpp.html
title: tests/sequence_text2_15.cpp
---
