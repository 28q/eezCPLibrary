---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_16.cpp
    title: tests/sequence_text2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PlacedPatternsAndDyckChoices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PlacedPatternsAndDyckChoices.hpp
  bundledCode: "#line 2 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PlacedPatternsAndDyckChoices.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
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
    #line 5 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <algorithm>\n\
    #line 8 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <cstdint>\n\
    #line 10 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include <optional>\n\
    #include <set>\n#line 13 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\n#include\
    \ <string>\n#line 17 \"daily/string/PlacedPatternsAndDyckChoices.hpp\"\nnamespace\
    \ eez::daily {\nstruct RequiredWordPlacement {std::size_t position,word_id;};\n\
    inline std::optional<std::string> least_word_with_placed_patterns(std::size_t\
    \ n,const std::vector<std::string>& words,\n                                 \
    \                                  std::vector<RequiredWordPlacement> places){\n\
    \    AhoCorasick ac(words);std::vector<int> terminal;for(auto& w:words){int v=0;for(char\
    \ c:w)v=ac.advance(v,c);terminal.push_back(v);}\n    for(auto [p,id]:places)if(id>=words.size()||p>n||words[id].size()>n-p)throw\
    \ std::out_of_range(\"word placement\");\n    std::sort(places.begin(),places.end(),[](auto\
    \ a,auto b){return a.position<b.position;});\n    std::string out(n,'a');std::size_t\
    \ fixed=0;\n    for(auto [p,id]:places){auto& w=words[id];auto r=p+w.size();for(auto\
    \ i=std::max(p,fixed);i<r;++i)out[i]=w[i-p];fixed=std::max(fixed,r);}\n    std::vector<std::vector<int>>\
    \ child(ac.states());for(int i=1;i<ac.states();++i)child[ac.failure(i)].push_back(i);\n\
    \    std::vector<int> in(ac.states()),end(ac.states());int time=0;std::vector<std::pair<int,bool>>\
    \ stack{ {0,false} };\n    while(!stack.empty()){auto [v,close]=stack.back();stack.pop_back();if(close)end[v]=time;\n\
    \        else{in[v]=time++;stack.emplace_back(v,true);for(int t:child[v])stack.emplace_back(t,false);}}\n\
    \    std::vector<int> state(n+1);for(std::size_t i=0;i<n;++i)state[i+1]=ac.advance(state[i],out[i]);\n\
    \    for(auto [p,id]:places){int t=terminal[id],v=state[p+words[id].size()];if(in[v]<in[t]||in[v]>=end[t])return\
    \ {};}\n    return out;\n}\ninline std::vector<std::uint32_t> balanced_word_placements_by_start(std::size_t\
    \ n,std::string_view block,\n                                                \
    \                    std::uint32_t mod=1'000'000'007,std::size_t cell_cap=10'000'000){\n\
    \    if(!mod||block.find_first_not_of(\"()\")!=block.npos)throw std::invalid_argument(\"\
    bracket block and positive modulus required\");\n    if(block.size()>n)return\
    \ {};\n    std::size_t gap=n-block.size();if(gap==std::numeric_limits<std::size_t>::max()||gap+1>cell_cap/(gap+1))throw\
    \ std::length_error(\"walk table capacity\");\n    std::size_t need=0,open=0;for(char\
    \ c:block){if(c=='(')++open;else if(open)--open;else ++need;}\n    auto width=gap+1;std::vector<std::uint32_t>\
    \ walk(width*width),out(width);walk[0]=1%mod;\n    for(std::size_t t=1;t<=gap;++t)for(std::size_t\
    \ h=0;h<=t;++h){\n        std::uint64_t x=h?walk[(t-1)*width+h-1]:0;if(h<gap)x+=walk[(t-1)*width+h+1];walk[t*width+h]=static_cast<std::uint32_t>(x%mod);}\n\
    \    for(std::size_t l=0;l<=gap;++l)for(std::size_t h=need;h<=l;++h){\n      \
    \  auto r=gap-l;if(open>r||h-need>r-open)continue;auto end=h-need+open;\n    \
    \    out[l]=static_cast<std::uint32_t>((std::uint64_t(walk[l*width+h])*walk[r*width+end]+out[l])%mod);}\n\
    \    return out;\n}\ninline std::vector<std::string> possible_unequal_suffix_chunks(std::string_view\
    \ s,std::size_t skip=5){\n    auto n=s.size();if(skip>n)return {};std::vector<std::array<bool,2>>\
    \ good(n+1);std::set<std::string> ans;\n    for(auto i=n;i-- >skip;)for(std::size_t\
    \ v=0;v<2;++v){auto w=v+2;if(w>n-i)continue;auto j=i+w;\n        bool ok=j==n;for(std::size_t\
    \ u=0;u<2;++u)if(good[j][u]&&(u!=v||s.substr(i,w)!=s.substr(j,w)))ok=true;\n \
    \       if(ok){good[i][v]=true;ans.emplace(s.substr(i,w));}}\n    return {ans.begin(),ans.end()};\n\
    }\nstruct AppendTandem {std::size_t start,half;};\ninline AppendTandem max_tandem_after_appending(std::string_view\
    \ s,std::size_t k){\n    if(k>std::numeric_limits<std::size_t>::max()-s.size())throw\
    \ std::length_error(\"extension length\");\n    auto n=s.size()+k;if(n/2>=s.size())return\
    \ {0,n/2};\n    for(auto half=n/2;half;--half){std::size_t match=0;for(std::size_t\
    \ i=0;i<n-half;++i){\n        if(i+half>=s.size()||s[i]==s[i+half])++match;else\
    \ match=0;\n        if(match==half)return {i+1-half,half};\n    }}return {0,0};\n\
    }\ninline std::uint64_t maximum_prefix_diversity_in_binary_interval(std::string_view\
    \ lo,std::string_view hi,std::uint64_t k){\n    if(lo.size()!=hi.size()||lo>hi||lo.find_first_not_of(\"\
    01\")!=lo.npos||hi.find_first_not_of(\"01\")!=hi.npos)throw std::invalid_argument(\"\
    ordered equal-width binary bounds required\");\n    if(!k)return 0;\n    using\
    \ U=std::uint64_t;U ans=0,cnt=1;for(std::size_t i=0;i<lo.size();++i){\n      \
    \  // At depth i+1 there are 2*(cnt-1)+1+(hi_bit-lo_bit) prefixes.\n        //\
    \ Once the true count reaches k it cannot fall below k again.\n        if(cnt<k){U\
    \ d=cnt-1;U extra=1+U(hi[i]-'0')-U(lo[i]-'0');\n            if(extra>=k||d>(k-extra)/2)cnt=k;else\
    \ cnt=2*d+extra;\n        }\n        if(ans>std::numeric_limits<U>::max()-cnt)throw\
    \ std::overflow_error(\"prefix diversity\");\n        ans+=cnt;\n    }return ans;\n\
    }\nstruct PatternErasureOptimum {std::size_t minimum;std::uint32_t ways;};\ninline\
    \ PatternErasureOptimum erase_all_occurrences_by_disjoint_marks(std::string_view\
    \ s,std::string_view p,std::uint32_t mod=1'000'000'007){\n    if(p.empty()||!mod)throw\
    \ std::invalid_argument(\"nonempty pattern and positive modulus required\");\n\
    \    auto a=kmp_occurrences(s,p);auto n=a.size();if(!n)return {0,1%mod};\n   \
    \ using Node=PatternErasureOptimum;Node none{n+1,0};auto merge=[&](Node x,Node\
    \ y){if(x.minimum!=y.minimum)return x.minimum<y.minimum?x:y;\n        return Node{x.minimum,static_cast<std::uint32_t>((std::uint64_t(x.ways)+y.ways)%mod)};};\n\
    \    std::size_t sz=1;while(sz<n)sz*=2;std::vector<Node> tree(2*sz,none),dp(n+1,none);dp[n]={0,1%mod};\n\
    \    auto set=[&](std::size_t i,Node x){tree[i+=sz]=x;while(i>1){i/=2;tree[i]=merge(tree[2*i],tree[2*i+1]);}};\n\
    \    auto get=[&](std::size_t l,std::size_t r){Node best=none;for(l+=sz,r+=sz;l<r;l/=2,r/=2){if(l%2)best=merge(best,tree[l++]);if(r%2)best=merge(best,tree[--r]);}return\
    \ best;};\n    for(std::size_t i=n;i-- >0;){auto j=static_cast<std::size_t>(std::lower_bound(a.begin()+i,a.end(),a[i]+p.size())-a.begin());\n\
    \        set(i,dp[j]);dp[i]=get(i,j);++dp[i].minimum;}\n    return dp.front();\n\
    }\nstruct BracketChoiceExamples {std::optional<std::string> first,second;};\n\
    inline BracketChoiceExamples distinguish_balanced_wildcard_completions(std::string\
    \ s){\n    if(s.find_first_not_of(\"()?\")!=s.npos)throw std::invalid_argument(\"\
    bracket wildcard word required\");\n    auto n=s.size();if(n%2)return {};auto\
    \ opens=std::size_t(std::count(s.begin(),s.end(),'('));\n    if(opens>n/2||std::size_t(std::count(s.begin(),s.end(),')'))>n/2)return\
    \ {};\n    auto need=n/2-opens;std::size_t l=n,r=n;for(std::size_t i=0;i<n;++i)if(s[i]=='?'){if(need){s[i]='(';l=i;--need;}else{s[i]=')';if(r==n)r=i;}}\n\
    \    auto ok=[](const std::string& w){std::size_t h=0;for(char c:w){if(c=='(')++h;else\
    \ if(!h)return false;else --h;}return !h;};\n    if(!ok(s))return {};\n    BracketChoiceExamples\
    \ out{s,{}};if(l<n&&r<n){std::swap(s[l],s[r]);if(ok(s))out.second=std::move(s);}\n\
    \    return out;\n}\ninline std::string maximum_after_one_decimal_neighbor_sum(std::string_view\
    \ s){\n    if(s.size()<2||s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    at least two decimal digits required\");\n    std::size_t j=0;for(std::size_t\
    \ i=1;i<s.size();++i)if((s[i]-'0')+(s[i-1]-'0')>=10)j=i-1;\n    std::string out(s.substr(0,j));out+=std::to_string((s[j]-'0')+(s[j+1]-'0'));out+=s.substr(j+2);return\
    \ out;\n}\ninline std::string least_prefix_and_its_mirror(std::string_view s){\n\
    \    if(s.empty())throw std::invalid_argument(\"nonempty word required\");\n \
    \   std::size_t n=1;if(s.size()>1&&static_cast<unsigned char>(s[1])<static_cast<unsigned\
    \ char>(s[0])){\n        while(n<s.size()&&static_cast<unsigned char>(s[n])<=static_cast<unsigned\
    \ char>(s[n-1]))++n;}\n    std::string out(s.substr(0,n));if(n>out.max_size()/2)throw\
    \ std::length_error(\"prefix reflection length\");\n    for(std::size_t i=n;i--\
    \ >0;)out+=s[i];\n    return out;\n}\nstruct PredecessorErasure {std::size_t rounds;std::string\
    \ remaining;};\ninline PredecessorErasure parallel_erase_before_special(std::string_view\
    \ s,char special){\n    // A special with a special to its right may itself disappear,\
    \ but its left-going wave continues.\n    auto n=s.size();std::size_t gap=0,last=0;bool\
    \ seen=false;for(std::size_t i=0;i<n;++i)if(s[i]==special){\n        gap=std::max(gap,seen?i-last:i);last=i;seen=true;}\n\
    \    return {gap,std::string(s.substr(seen?last:0))};\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PlacedPatternsAndDyckChoices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PlacedPatternsAndDyckChoices.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include \"PrefixFunction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\nnamespace eez::daily\
    \ {\nstruct RequiredWordPlacement {std::size_t position,word_id;};\ninline std::optional<std::string>\
    \ least_word_with_placed_patterns(std::size_t n,const std::vector<std::string>&\
    \ words,\n                                                                   std::vector<RequiredWordPlacement>\
    \ places){\n    AhoCorasick ac(words);std::vector<int> terminal;for(auto& w:words){int\
    \ v=0;for(char c:w)v=ac.advance(v,c);terminal.push_back(v);}\n    for(auto [p,id]:places)if(id>=words.size()||p>n||words[id].size()>n-p)throw\
    \ std::out_of_range(\"word placement\");\n    std::sort(places.begin(),places.end(),[](auto\
    \ a,auto b){return a.position<b.position;});\n    std::string out(n,'a');std::size_t\
    \ fixed=0;\n    for(auto [p,id]:places){auto& w=words[id];auto r=p+w.size();for(auto\
    \ i=std::max(p,fixed);i<r;++i)out[i]=w[i-p];fixed=std::max(fixed,r);}\n    std::vector<std::vector<int>>\
    \ child(ac.states());for(int i=1;i<ac.states();++i)child[ac.failure(i)].push_back(i);\n\
    \    std::vector<int> in(ac.states()),end(ac.states());int time=0;std::vector<std::pair<int,bool>>\
    \ stack{ {0,false} };\n    while(!stack.empty()){auto [v,close]=stack.back();stack.pop_back();if(close)end[v]=time;\n\
    \        else{in[v]=time++;stack.emplace_back(v,true);for(int t:child[v])stack.emplace_back(t,false);}}\n\
    \    std::vector<int> state(n+1);for(std::size_t i=0;i<n;++i)state[i+1]=ac.advance(state[i],out[i]);\n\
    \    for(auto [p,id]:places){int t=terminal[id],v=state[p+words[id].size()];if(in[v]<in[t]||in[v]>=end[t])return\
    \ {};}\n    return out;\n}\ninline std::vector<std::uint32_t> balanced_word_placements_by_start(std::size_t\
    \ n,std::string_view block,\n                                                \
    \                    std::uint32_t mod=1'000'000'007,std::size_t cell_cap=10'000'000){\n\
    \    if(!mod||block.find_first_not_of(\"()\")!=block.npos)throw std::invalid_argument(\"\
    bracket block and positive modulus required\");\n    if(block.size()>n)return\
    \ {};\n    std::size_t gap=n-block.size();if(gap==std::numeric_limits<std::size_t>::max()||gap+1>cell_cap/(gap+1))throw\
    \ std::length_error(\"walk table capacity\");\n    std::size_t need=0,open=0;for(char\
    \ c:block){if(c=='(')++open;else if(open)--open;else ++need;}\n    auto width=gap+1;std::vector<std::uint32_t>\
    \ walk(width*width),out(width);walk[0]=1%mod;\n    for(std::size_t t=1;t<=gap;++t)for(std::size_t\
    \ h=0;h<=t;++h){\n        std::uint64_t x=h?walk[(t-1)*width+h-1]:0;if(h<gap)x+=walk[(t-1)*width+h+1];walk[t*width+h]=static_cast<std::uint32_t>(x%mod);}\n\
    \    for(std::size_t l=0;l<=gap;++l)for(std::size_t h=need;h<=l;++h){\n      \
    \  auto r=gap-l;if(open>r||h-need>r-open)continue;auto end=h-need+open;\n    \
    \    out[l]=static_cast<std::uint32_t>((std::uint64_t(walk[l*width+h])*walk[r*width+end]+out[l])%mod);}\n\
    \    return out;\n}\ninline std::vector<std::string> possible_unequal_suffix_chunks(std::string_view\
    \ s,std::size_t skip=5){\n    auto n=s.size();if(skip>n)return {};std::vector<std::array<bool,2>>\
    \ good(n+1);std::set<std::string> ans;\n    for(auto i=n;i-- >skip;)for(std::size_t\
    \ v=0;v<2;++v){auto w=v+2;if(w>n-i)continue;auto j=i+w;\n        bool ok=j==n;for(std::size_t\
    \ u=0;u<2;++u)if(good[j][u]&&(u!=v||s.substr(i,w)!=s.substr(j,w)))ok=true;\n \
    \       if(ok){good[i][v]=true;ans.emplace(s.substr(i,w));}}\n    return {ans.begin(),ans.end()};\n\
    }\nstruct AppendTandem {std::size_t start,half;};\ninline AppendTandem max_tandem_after_appending(std::string_view\
    \ s,std::size_t k){\n    if(k>std::numeric_limits<std::size_t>::max()-s.size())throw\
    \ std::length_error(\"extension length\");\n    auto n=s.size()+k;if(n/2>=s.size())return\
    \ {0,n/2};\n    for(auto half=n/2;half;--half){std::size_t match=0;for(std::size_t\
    \ i=0;i<n-half;++i){\n        if(i+half>=s.size()||s[i]==s[i+half])++match;else\
    \ match=0;\n        if(match==half)return {i+1-half,half};\n    }}return {0,0};\n\
    }\ninline std::uint64_t maximum_prefix_diversity_in_binary_interval(std::string_view\
    \ lo,std::string_view hi,std::uint64_t k){\n    if(lo.size()!=hi.size()||lo>hi||lo.find_first_not_of(\"\
    01\")!=lo.npos||hi.find_first_not_of(\"01\")!=hi.npos)throw std::invalid_argument(\"\
    ordered equal-width binary bounds required\");\n    if(!k)return 0;\n    using\
    \ U=std::uint64_t;U ans=0,cnt=1;for(std::size_t i=0;i<lo.size();++i){\n      \
    \  // At depth i+1 there are 2*(cnt-1)+1+(hi_bit-lo_bit) prefixes.\n        //\
    \ Once the true count reaches k it cannot fall below k again.\n        if(cnt<k){U\
    \ d=cnt-1;U extra=1+U(hi[i]-'0')-U(lo[i]-'0');\n            if(extra>=k||d>(k-extra)/2)cnt=k;else\
    \ cnt=2*d+extra;\n        }\n        if(ans>std::numeric_limits<U>::max()-cnt)throw\
    \ std::overflow_error(\"prefix diversity\");\n        ans+=cnt;\n    }return ans;\n\
    }\nstruct PatternErasureOptimum {std::size_t minimum;std::uint32_t ways;};\ninline\
    \ PatternErasureOptimum erase_all_occurrences_by_disjoint_marks(std::string_view\
    \ s,std::string_view p,std::uint32_t mod=1'000'000'007){\n    if(p.empty()||!mod)throw\
    \ std::invalid_argument(\"nonempty pattern and positive modulus required\");\n\
    \    auto a=kmp_occurrences(s,p);auto n=a.size();if(!n)return {0,1%mod};\n   \
    \ using Node=PatternErasureOptimum;Node none{n+1,0};auto merge=[&](Node x,Node\
    \ y){if(x.minimum!=y.minimum)return x.minimum<y.minimum?x:y;\n        return Node{x.minimum,static_cast<std::uint32_t>((std::uint64_t(x.ways)+y.ways)%mod)};};\n\
    \    std::size_t sz=1;while(sz<n)sz*=2;std::vector<Node> tree(2*sz,none),dp(n+1,none);dp[n]={0,1%mod};\n\
    \    auto set=[&](std::size_t i,Node x){tree[i+=sz]=x;while(i>1){i/=2;tree[i]=merge(tree[2*i],tree[2*i+1]);}};\n\
    \    auto get=[&](std::size_t l,std::size_t r){Node best=none;for(l+=sz,r+=sz;l<r;l/=2,r/=2){if(l%2)best=merge(best,tree[l++]);if(r%2)best=merge(best,tree[--r]);}return\
    \ best;};\n    for(std::size_t i=n;i-- >0;){auto j=static_cast<std::size_t>(std::lower_bound(a.begin()+i,a.end(),a[i]+p.size())-a.begin());\n\
    \        set(i,dp[j]);dp[i]=get(i,j);++dp[i].minimum;}\n    return dp.front();\n\
    }\nstruct BracketChoiceExamples {std::optional<std::string> first,second;};\n\
    inline BracketChoiceExamples distinguish_balanced_wildcard_completions(std::string\
    \ s){\n    if(s.find_first_not_of(\"()?\")!=s.npos)throw std::invalid_argument(\"\
    bracket wildcard word required\");\n    auto n=s.size();if(n%2)return {};auto\
    \ opens=std::size_t(std::count(s.begin(),s.end(),'('));\n    if(opens>n/2||std::size_t(std::count(s.begin(),s.end(),')'))>n/2)return\
    \ {};\n    auto need=n/2-opens;std::size_t l=n,r=n;for(std::size_t i=0;i<n;++i)if(s[i]=='?'){if(need){s[i]='(';l=i;--need;}else{s[i]=')';if(r==n)r=i;}}\n\
    \    auto ok=[](const std::string& w){std::size_t h=0;for(char c:w){if(c=='(')++h;else\
    \ if(!h)return false;else --h;}return !h;};\n    if(!ok(s))return {};\n    BracketChoiceExamples\
    \ out{s,{}};if(l<n&&r<n){std::swap(s[l],s[r]);if(ok(s))out.second=std::move(s);}\n\
    \    return out;\n}\ninline std::string maximum_after_one_decimal_neighbor_sum(std::string_view\
    \ s){\n    if(s.size()<2||s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    at least two decimal digits required\");\n    std::size_t j=0;for(std::size_t\
    \ i=1;i<s.size();++i)if((s[i]-'0')+(s[i-1]-'0')>=10)j=i-1;\n    std::string out(s.substr(0,j));out+=std::to_string((s[j]-'0')+(s[j+1]-'0'));out+=s.substr(j+2);return\
    \ out;\n}\ninline std::string least_prefix_and_its_mirror(std::string_view s){\n\
    \    if(s.empty())throw std::invalid_argument(\"nonempty word required\");\n \
    \   std::size_t n=1;if(s.size()>1&&static_cast<unsigned char>(s[1])<static_cast<unsigned\
    \ char>(s[0])){\n        while(n<s.size()&&static_cast<unsigned char>(s[n])<=static_cast<unsigned\
    \ char>(s[n-1]))++n;}\n    std::string out(s.substr(0,n));if(n>out.max_size()/2)throw\
    \ std::length_error(\"prefix reflection length\");\n    for(std::size_t i=n;i--\
    \ >0;)out+=s[i];\n    return out;\n}\nstruct PredecessorErasure {std::size_t rounds;std::string\
    \ remaining;};\ninline PredecessorErasure parallel_erase_before_special(std::string_view\
    \ s,char special){\n    // A special with a special to its right may itself disappear,\
    \ but its left-going wave continues.\n    auto n=s.size();std::size_t gap=0,last=0;bool\
    \ seen=false;for(std::size_t i=0;i<n;++i)if(s[i]==special){\n        gap=std::max(gap,seen?i-last:i);last=i;seen=true;}\n\
    \    return {gap,std::string(s.substr(seen?last:0))};\n}\n}\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/PlacedPatternsAndDyckChoices.hpp
  requiredBy:
  - tests/sequence_text2_16.cpp
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PlacedPatternsAndDyckChoices.hpp
layout: document
title: "\u6307\u5B9A\u30D1\u30BF\u30FC\u30F3\u306E\u914D\u7F6E\u30FB\u51FA\u73FE\u7834\
  \u58CA\u30FB\u6B63\u5247\u62EC\u5F27\u5217\u88DC\u5B8C"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-enforce-literal-placement-list"></a>

## 指定位置に辞書文字列を出現させる辞書順最小文字列

長さと英小文字辞書および配置指定に対し、全ての指定開始位置に指定語が現れる辞書順最小の語を求める。

- **API:** `least_word_with_placed_patterns(n,words,places)`。重複位置・空の指定語可。範囲違反は out_of_range。
- **根拠:** 指定を開始点順に見て未記入の部分だけを描き、残りを a にする。食い違いは Aho–Corasick の失敗木で検出する。各指定の末尾における状態が対応する終了ノードの子孫であることが、指定語一致の必要十分条件。
- **計算量:** 配置数 $K$、辞書総長 $T$、語数 $D$ に対し $O(N+K\log K+26T+D)$ 時間、$O(N+K+26T+D)$ 空間。

<a id="text-dyck-word-with-marked-literal-block"></a>

## 固定の括弧部分語を指定位置に含む正しい列を数える

長さと固定の括弧列に対し、その括弧列を各開始位置に置いたときに前後を補って作れる正しい括弧列の個数を求める。

- **API:** `balanced_word_placements_by_start(n,block,mod,cell_cap)`。空ブロック可。ブロックが長過ぎれば空配列。一つの完成語が複数位置を満たせば位置ごとに数える。
- **根拠:** 前半の長さと未閉括弧数の歩道数を表にする。ブロックの途中で高さが負にならない始点に限り、高さの変化を足して後半の必要開始高を求める。後半の逆向きかつ括弧反転した歩道数との積を足す。
- **計算量:** 自由位置数 $F=N-\lvert P\rvert$、固定語長 $P$ として $O(F^2+\lvert P\rvert)$ 時間、$O(F^2)$ 空間。

<a id="text-suffix-dictionary-unequal-two-three"></a>

## 長さ2・3の相異なる隣接片で読める接尾辞の語彙を列挙する

語と保留する先頭長に対し、それ以降から始まる接尾辞を長さ2または3の片に切り隣接片を異ならせたとき、使える全ての異なる片を求める。

- **API:** `possible_unequal_suffix_chunks(s,skip)`。保留長の既定値は5。どの表現でも切れない片は返さない。
- **根拠:** 右から各位置の2通りの先頭片長について、その後ろに異なる有効片を置けるかを調べる。許可範囲内の全開始点を走査するため、途中のどの片も自身を先頭片として列挙できる。
- **計算量:** 異なる出力片数 $D$ に対して $O(N\log(D+2))$ 時間、$O(N+D)$ 空間。

<a id="text-extend-tail-for-largest-tandem"></a>

## 末尾への文字挿入でタンデム反復を含む最大長部分文字列

語と追加文字数に対し、その数の任意文字を末尾に加えた後で、同じ語を2回続けた部分文字列の長さを最大化する。

- **API:** `max_tandem_after_appending(s,k)`。同じ長さなら最も左の候補。正の長さがなければ半長0。
- **根拠:** 片側長 $h$ ごとに距離 $h$ の対を走査する。右が新しい位置なら必ず整合でき、そうでなければ両字が一致する必要がある。整合した対が $h$ 個連続することと二乗語の構成可能性は同値。
- **計算量:** 総長 $L=N+k$ に対し最悪 $O(L^2)$ 時間、$O(1)$ 空間。$\lfloor L/2\rfloor\ge N$ なら $O(1)$。

<a id="text-max-prefixes-selected-from-lexical-interval"></a>

## 辞書順区間から語を選んで異なる接頭辞数を最大化する

等長の二進語の辞書順区間と個数上限に対し、区間内から上限個までの語を選んだときの異なる非空接頭辞数の最大値を求める。

- **API:** `maximum_prefix_diversity_in_binary_interval(lo,hi,k)`。全て同じ長さ、0と1で表記する。64ビットに答えが収まらなければ overflow_error。
- **根拠:** 深さごとの可能な接頭辞は二進数として連続区間になる。個数が $k$ に達する直前までは全親を選び、初めて達した深さで全親を覆う異なる $k$ 子を選んでから各々延長すれば、各深さで可能個数と $k$ の小さい方に同時に達する。個数は $k$ で飽和させて更新する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-erase-pattern-occurrences-independently"></a>

## 非交差なパターン出現選択で全出現に交差する最小選択数

語と非空パターンに対し、まだ壊れていない出現を一つ選んでその区間を全て印に変え、全出現を壊す最少選択数と最適な位置集合数を求める。

- **API:** `erase_all_occurrences_by_disjoint_marks(s,p,mod)`。印はどのパターン文字とも一致しない。選択順だけが異なる場合は同じ集合。
- **根拠:** 最左の未処理出現と交わる出現を一つ選ぶ。次の未処理位置は、選んだ区間の右端以上で最初の開始点。各最適位置集合を左から一度だけ数えるこの遷移の最小値と同点の和を範囲集計する。
- **計算量:** 出現数 $K$、パターン長 $P$ に対し $O(N+P+K\log K)$ 時間、$O(P+K)$ 空間。

<a id="text-certify-bracket-completion-multiplicity"></a>

## 正則括弧列補完の不可能・一意・複数判定と構成

開括弧・閉括弧・穴からなる語に対し、正しい括弧列への補完を0・1・2通り以上に分類する。

- **API:** `distinguish_balanced_wildcard_completions(s)`。空語は1通り。2例目以降の総数は求めない。
- **根拠:** 最初の穴から必要数を開きにすれば全位置で残高が最大の候補になる。別解はその開きの一つを後ろの閉じと交換する。最も遅い穴の開きと最も早い穴の閉じの交換が残高を最小範囲でしか下げず、これが無効ならどの別解も存在しない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-maximize-after-one-digit-pair-sum"></a>

## 隣接する十進2桁を和で置換して最大表記を作る

長さ2以上の十進列に対し、隣り合う2桁をその和の十進表記にちょうど一度置き換えた結果のうち、長さ優先・同長なら辞書順で最大のものを求める。

- **API:** `maximum_after_one_decimal_neighbor_sum(s)`。先頭0なしなら長さ優先順は通常の整数順と同じ。
- **根拠:** 繰上がる位置なら長さを維持でき、そこで生じる先頭1は元の桁以下なので右端を優先する（元も1なら続く桁が下がる）。繰上がりがない場合は左端で足すと最初の桁を最大限早く増やせる。
- **計算量:** $O(N)$ 時間、出力を除き $O(1)$ 空間。

<a id="text-least-mirrored-prefix-word"></a>

## 接頭辞とその逆順を連結した最小語を選ぶ

非空語に対し、一つの非空接頭辞とその反転を連結して得る辞書順最小の語を求める。

- **API:** `least_prefix_and_its_mirror(s)`。符号なしバイト順。
- **根拠:** 2字目が先頭以上なら長さ1の接頭辞が最適。小さければ減少開始後の非増加区間を延長する。この範囲では折返しより小さい字を先に出せ、等字が続くときも、折り返せばやがて前のより大きい字が先に出る。最初の上昇を含めると折返した方が小さい。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-parallel-erase-before-special-letter"></a>

## 特殊文字の直前を同時消去して停止までの回数を求める

語と特殊文字に対し、各ラウンドで全ての特殊文字の直前の現存文字を同時に消すとき、変化が終わるまでのラウンド数と残る語を求める。

- **API:** `parallel_erase_before_special(s,special)`。特殊文字も消去対象。操作できない最終ラウンドは数えない。
- **根拠:** 初めの特殊文字の前の文字群と、隣接する特殊文字間の区間（左の特殊文字を含む）は、それぞれ毎回右端から1字失う。右側の特殊文字が消えても、その消去元の特殊文字に役割が引き継がれる。最大の区間長が答えで、最後の特殊文字以後は残る。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/PlacedPatternsAndDyckChoices.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<RequiredWordPlacement> places{ {0,0}, {1,1} };
    assert(least_word_with_placed_patterns(4,{"ab","bc"},places)=="abca");
    assert(balanced_word_placements_by_start(4,"()")[0]==1);
    assert(possible_unequal_suffix_chunks("abcab",0).size()>0);
    assert(max_tandem_after_appending("abc",3).half==3);
    assert(maximum_prefix_diversity_in_binary_interval("00","11",2)==4);
    assert(erase_all_occurrences_by_disjoint_marks("aaaa","aa").minimum==1);
    assert(distinguish_balanced_wildcard_completions("????").second);
    assert(maximum_after_one_decimal_neighbor_sum("1499")=="1418");
    assert(least_prefix_and_its_mirror("cba")=="cbaabc");
    assert(parallel_erase_before_special("xxaxxa",'a').rounds==3);
}
~~~
