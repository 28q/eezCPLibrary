---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_24.cpp
    title: tests/sequence_text2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_24_samples.cpp
    title: tests/sequence_text2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/OneWayCopyAndRunGrammar.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/OneWayCopyAndRunGrammar.hpp
  bundledCode: "#line 2 \"daily/string/OneWayCopyAndRunGrammar.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/OneWayCopyAndRunGrammar.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/SuffixIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\n\
    #line 5 \"daily/string/SuffixIndex.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 8 \"daily/string/SuffixIndex.hpp\"\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #line 16 \"daily/string/SuffixIndex.hpp\"\n\nnamespace eez::daily {\n\nclass SuffixIndex\
    \ {\n    static constexpr int block=64;\n    std::vector<int> sa_,rank_,lcp_;\n\
    \    std::vector<std::uint64_t> masks;\n    std::vector<std::vector<int>> top;\n\
    \n    static int checked_size(std::size_t n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"suffix index too large\");\n        return\
    \ int(n);\n    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/string/OneWayCopyAndRunGrammar.hpp\"\
    \n#include <array>\n#line 9 \"daily/string/OneWayCopyAndRunGrammar.hpp\"\n#include\
    \ <deque>\n#line 11 \"daily/string/OneWayCopyAndRunGrammar.hpp\"\n#include <map>\n\
    #include <optional>\n#line 14 \"daily/string/OneWayCopyAndRunGrammar.hpp\"\n#include\
    \ <string>\n#line 18 \"daily/string/OneWayCopyAndRunGrammar.hpp\"\nnamespace eez::daily\
    \ {\nstruct ParallelCopyFromLeftPlan {std::size_t rounds;std::vector<std::size_t>\
    \ origin;};\ninline std::optional<ParallelCopyFromLeftPlan> shortest_parallel_left_copy(std::string_view\
    \ s,std::string_view t){\n    if(s.size()!=t.size())return {};\n    auto n=s.size(),j=n;ParallelCopyFromLeftPlan\
    \ plan{0,std::vector<std::size_t>(n)};\n    for(auto i=n;i-- >0;){j=std::min(i,j);while(s[j]!=t[i]){if(!j)return\
    \ {};--j;}plan.origin[i]=j;plan.rounds=std::max(plan.rounds,i-j);}return plan;\n\
    }\ntemplate<class F>inline std::optional<std::size_t> emit_parallel_left_copy_rounds(std::string\
    \ s,std::string_view t,std::size_t limit,F emit){\n    auto p=shortest_parallel_left_copy(s,t);if(!p||p->rounds>limit)return\
    \ {};\n    for(std::size_t left=p->rounds;left>0;--left){auto row=s;for(std::size_t\
    \ i=0;i<t.size();++i){auto j=std::max(p->origin[i],i<std::size_t(left-1)?0:i-(left-1));row[j]=t[i];}\n\
    \        emit(std::as_const(row));s=std::move(row);}return p->rounds;\n}\ninline\
    \ std::optional<std::vector<std::pair<std::size_t,std::size_t>>> minimum_nonpalindromic_partition(std::string_view\
    \ s){\n    using Parts=std::vector<std::pair<std::size_t,std::size_t>>;auto n=s.size();if(!n)return\
    \ Parts{};Manacher m(s);\n    if(!m.is_palindrome(0,n))return Parts{{0,n}};\n\
    \    for(std::size_t i=1;i<n;++i)if(!m.is_palindrome(0,i)&&!m.is_palindrome(i,n))return\
    \ Parts{{0,i},{i,n}};\n    return {};\n}\nclass DoubleOneSlideIndex {\n    std::vector<std::size_t>\
    \ count_;std::optional<SuffixIndex> suffix_;std::size_t split_;\npublic:\n   \
    \ explicit DoubleOneSlideIndex(std::string_view s):count_(s.size()+1){std::string\
    \ p;\n        for(std::size_t i=0;i<s.size();++i){if(s[i]!='0'&&s[i]!='1')throw\
    \ std::invalid_argument(\"binary word\");\n            count_[i+1]=count_[i]+(s[i]=='0');if(s[i]=='0')p+=char('0'+i%2);}\n\
    \        split_=p.size()+1;auto text=p+\"#\";for(char c:p)text+=(c=='0'?'1':'0');suffix_.emplace(std::string_view(text));}\n\
    \    bool equivalent(std::size_t a,std::size_t b,std::size_t len)const{\n    \
    \    auto n=count_.size()-1;if(a>n||b>n||len>n-a||len>n-b)throw std::out_of_range(\"\
    factor\");\n        auto z=count_[a+len]-count_[a];if(z!=count_[b+len]-count_[b])return\
    \ false;\n        return !z||std::size_t(suffix_->lce(int(count_[a]),int(count_[b]+((a%2!=b%2)?split_:0))))>=z;}\n\
    };\ninline std::optional<std::uint64_t> minimum_double_one_slides(std::string_view\
    \ s,std::string_view t){\n    if(s.find_first_not_of(\"01\")!=s.npos||t.find_first_not_of(\"\
    01\")!=t.npos)throw std::invalid_argument(\"binary words\");\n    if(s.size()!=t.size())return\
    \ {};\n    std::uint64_t ans=0;\n    for(auto p=s.find('0'),q=t.find('0');;p=s.find('0',p+1),q=t.find('0',q+1)){\n\
    \        if(p==s.npos||q==t.npos)return p==q?std::optional<std::uint64_t>{ans}:std::nullopt;\n\
    \        if(p%2!=q%2)return {};\n        auto d=(std::max(p,q)-std::min(p,q))/2;if(d>std::numeric_limits<std::uint64_t>::max()-ans)throw\
    \ std::overflow_error(\"slide count\");ans+=d;}\n}\nstruct RepeatedPhraseAbbreviation\
    \ {std::size_t length,word_count;std::vector<std::size_t> starts;};\ninline RepeatedPhraseAbbreviation\
    \ minimum_length_with_one_acronym(const std::vector<std::string>& words){\n  \
    \  auto n=words.size();std::vector<std::size_t> ids(n),pref(n+1);std::map<std::string_view,std::size_t>\
    \ dict;\n    for(std::size_t i=0;i<n;++i){auto& w=words[i];if(w.empty()||w.find('\
    \ ')!=w.npos)throw std::invalid_argument(\"nonempty space-free word\");\n    \
    \    if(w.size()>std::numeric_limits<std::size_t>::max()-pref[i])throw std::overflow_error(\"\
    text length\");\n        pref[i+1]=pref[i]+w.size();ids[i]=dict.try_emplace(w,dict.size()).first->second;}\n\
    \    if(n&&n-1>std::numeric_limits<std::size_t>::max()-pref[n])throw std::overflow_error(\"\
    text length\");\n    auto original=pref[n]+(n?n-1:0);RepeatedPhraseAbbreviation\
    \ best{original,0,{}};\n    if(!n)return best;\n    std::vector<std::vector<std::size_t>>\
    \ lcp(n+1,std::vector<std::size_t>(n+1));\n    for(auto i=n;i-- >0;)for(auto j=n;j--\
    \ >i;)if(ids[i]==ids[j])lcp[i][j]=1+lcp[i+1][j+1];\n    for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ m=1;m<=(n-i)/2;++m){auto saving=pref[i+m]-pref[i]-1;\n        std::vector<std::size_t>\
    \ starts{i};for(auto j=i+m;j<=n-m;){if(lcp[i][j]>=m){starts.push_back(j);j+=m;}else\
    \ ++j;}\n        if(starts.size()>=2&&original-saving*starts.size()<best.length)best={original-saving*starts.size(),m,std::move(starts)};}\n\
    \    return best;\n}\nstruct JoinedRadixValue {std::uint64_t minimum;std::vector<std::uint64_t>\
    \ digits;};\ninline std::optional<JoinedRadixValue> minimum_value_of_joined_radix_digits(std::string_view\
    \ s,std::uint64_t base){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(base<2||s.empty()||s.find_first_not_of(\"\
    0123456789\")!=s.npos)throw std::invalid_argument(\"base or spelling\");\n   \
    \ if(s[0]=='0'&&s.size()!=1)return {};\n    struct State{bool valid=false,over=false;U\
    \ val=0,digit=0;std::size_t prev=0;};std::vector<State> dp(s.size()+1);dp[0].valid=true;\n\
    \    for(std::size_t i=0;i<s.size();++i)if(dp[i].valid){U d=0;for(std::size_t\
    \ j=i;j<s.size();++j){\n        U a=unsigned(s[j]-'0');if((s[i]=='0'&&j>i)||a>=base||d>(base-1-a)/10)break;d=10*d+a;\n\
    \        bool over=dp[i].over||dp[i].val>(lim-d)/base;U v=over?0:dp[i].val*base+d;auto&\
    \ cell=dp[j+1];\n        if(!cell.valid||(!over&&(cell.over||v<cell.val)))cell={true,over,v,d,i};}}\n\
    \    if(!dp.back().valid)return {};\n    if(dp.back().over)throw std::overflow_error(\"\
    minimum radix value\");\n    JoinedRadixValue ans{dp.back().val,{}};for(auto j=s.size();j;j=dp[j].prev)ans.digits.push_back(dp[j].digit);std::reverse(ans.digits.begin(),ans.digits.end());return\
    \ ans;\n}\ninline std::optional<std::size_t> split_at_self_filtered_echo(std::string_view\
    \ word,char omitted='a'){\n    auto kept=word.size()-std::count(word.begin(),word.end(),omitted);if(kept%2)return\
    \ {};auto cut=word.size()-kept/2,j=cut;\n    for(std::size_t i=0;i<cut;++i)if(word[i]!=omitted){if(j==word.size()||word[i]!=word[j++])return\
    \ {};}\n    return j==word.size()?std::optional<std::size_t>{cut}:std::nullopt;\n\
    }\ninline std::string undo_successive_left_median_erasure(std::string_view trace){\n\
    \    std::deque<char> q;for(std::size_t i=0;i<trace.size();++i){if((trace.size()-i)%2==0)q.push_front(trace[i]);else\
    \ q.push_back(trace[i]);}\n    // The left/right placement of the forward trace\
    \ alternates; parity is fixed by the original length.\n    return {q.begin(),q.end()};\n\
    }\nstruct CyclicBlockMaximum {std::size_t blocks;std::vector<std::size_t> starts;};\n\
    inline CyclicBlockMaximum rotations_with_most_equal_runs(std::string_view s){\n\
    \    auto n=s.size();if(!n)return {0,{0}};std::size_t cuts=0;for(std::size_t i=0;i<n;++i)cuts+=s[i]!=s[i?i-1:n-1];CyclicBlockMaximum\
    \ out{0,{}};\n    for(std::size_t i=0;i<n;++i){auto val=1+cuts-(s[i]!=s[i?i-1:n-1]);if(val>out.blocks){out.blocks=val;out.starts.clear();}if(val==out.blocks)out.starts.push_back(i);}return\
    \ out;\n}\ninline std::vector<std::size_t> erase_nested_subsequence_until_none(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"()\")!=s.npos)throw std::invalid_argument(\"\
    brackets\");\n    std::size_t i=0,j=s.size();std::vector<std::size_t> a,b;while(i<j){\n\
    \        while(i<j&&s[i]!= '(')++i;\n        while(i<j&&s[j-1]!=')')--j;\n   \
    \     if(j-i<2)break;\n        a.push_back(i++);b.push_back(--j);}\n    a.insert(a.end(),b.rbegin(),b.rend());return\
    \ a;\n}\ninline std::vector<std::size_t> binary_run_signatures_after_optional_internal_flip(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word\");\n    if(s.empty())return {0};\n    std::size_t runs=1;for(std::size_t\
    \ i=1;i<s.size();++i)runs+=s[i]!=s[i-1];std::vector<std::size_t> v{runs};\n  \
    \  bool lower=false,higher=false;for(std::size_t i=1;i+1<s.size();++i)if(s[i-1]==s[i+1]){if(s[i]==s[i-1])higher=true;else\
    \ lower=true;}\n    if(lower)v.insert(v.begin(),runs-2);\n    if(higher)v.push_back(runs+2);\n\
    \    return v;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OneWayCopyAndRunGrammar.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/OneWayCopyAndRunGrammar.hpp.html\n\
    #include \"Manacher.hpp\"\n#include \"SuffixIndex.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n#include\
    \ <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <string>\n#include <string_view>\n#include <utility>\n#include <vector>\nnamespace\
    \ eez::daily {\nstruct ParallelCopyFromLeftPlan {std::size_t rounds;std::vector<std::size_t>\
    \ origin;};\ninline std::optional<ParallelCopyFromLeftPlan> shortest_parallel_left_copy(std::string_view\
    \ s,std::string_view t){\n    if(s.size()!=t.size())return {};\n    auto n=s.size(),j=n;ParallelCopyFromLeftPlan\
    \ plan{0,std::vector<std::size_t>(n)};\n    for(auto i=n;i-- >0;){j=std::min(i,j);while(s[j]!=t[i]){if(!j)return\
    \ {};--j;}plan.origin[i]=j;plan.rounds=std::max(plan.rounds,i-j);}return plan;\n\
    }\ntemplate<class F>inline std::optional<std::size_t> emit_parallel_left_copy_rounds(std::string\
    \ s,std::string_view t,std::size_t limit,F emit){\n    auto p=shortest_parallel_left_copy(s,t);if(!p||p->rounds>limit)return\
    \ {};\n    for(std::size_t left=p->rounds;left>0;--left){auto row=s;for(std::size_t\
    \ i=0;i<t.size();++i){auto j=std::max(p->origin[i],i<std::size_t(left-1)?0:i-(left-1));row[j]=t[i];}\n\
    \        emit(std::as_const(row));s=std::move(row);}return p->rounds;\n}\ninline\
    \ std::optional<std::vector<std::pair<std::size_t,std::size_t>>> minimum_nonpalindromic_partition(std::string_view\
    \ s){\n    using Parts=std::vector<std::pair<std::size_t,std::size_t>>;auto n=s.size();if(!n)return\
    \ Parts{};Manacher m(s);\n    if(!m.is_palindrome(0,n))return Parts{{0,n}};\n\
    \    for(std::size_t i=1;i<n;++i)if(!m.is_palindrome(0,i)&&!m.is_palindrome(i,n))return\
    \ Parts{{0,i},{i,n}};\n    return {};\n}\nclass DoubleOneSlideIndex {\n    std::vector<std::size_t>\
    \ count_;std::optional<SuffixIndex> suffix_;std::size_t split_;\npublic:\n   \
    \ explicit DoubleOneSlideIndex(std::string_view s):count_(s.size()+1){std::string\
    \ p;\n        for(std::size_t i=0;i<s.size();++i){if(s[i]!='0'&&s[i]!='1')throw\
    \ std::invalid_argument(\"binary word\");\n            count_[i+1]=count_[i]+(s[i]=='0');if(s[i]=='0')p+=char('0'+i%2);}\n\
    \        split_=p.size()+1;auto text=p+\"#\";for(char c:p)text+=(c=='0'?'1':'0');suffix_.emplace(std::string_view(text));}\n\
    \    bool equivalent(std::size_t a,std::size_t b,std::size_t len)const{\n    \
    \    auto n=count_.size()-1;if(a>n||b>n||len>n-a||len>n-b)throw std::out_of_range(\"\
    factor\");\n        auto z=count_[a+len]-count_[a];if(z!=count_[b+len]-count_[b])return\
    \ false;\n        return !z||std::size_t(suffix_->lce(int(count_[a]),int(count_[b]+((a%2!=b%2)?split_:0))))>=z;}\n\
    };\ninline std::optional<std::uint64_t> minimum_double_one_slides(std::string_view\
    \ s,std::string_view t){\n    if(s.find_first_not_of(\"01\")!=s.npos||t.find_first_not_of(\"\
    01\")!=t.npos)throw std::invalid_argument(\"binary words\");\n    if(s.size()!=t.size())return\
    \ {};\n    std::uint64_t ans=0;\n    for(auto p=s.find('0'),q=t.find('0');;p=s.find('0',p+1),q=t.find('0',q+1)){\n\
    \        if(p==s.npos||q==t.npos)return p==q?std::optional<std::uint64_t>{ans}:std::nullopt;\n\
    \        if(p%2!=q%2)return {};\n        auto d=(std::max(p,q)-std::min(p,q))/2;if(d>std::numeric_limits<std::uint64_t>::max()-ans)throw\
    \ std::overflow_error(\"slide count\");ans+=d;}\n}\nstruct RepeatedPhraseAbbreviation\
    \ {std::size_t length,word_count;std::vector<std::size_t> starts;};\ninline RepeatedPhraseAbbreviation\
    \ minimum_length_with_one_acronym(const std::vector<std::string>& words){\n  \
    \  auto n=words.size();std::vector<std::size_t> ids(n),pref(n+1);std::map<std::string_view,std::size_t>\
    \ dict;\n    for(std::size_t i=0;i<n;++i){auto& w=words[i];if(w.empty()||w.find('\
    \ ')!=w.npos)throw std::invalid_argument(\"nonempty space-free word\");\n    \
    \    if(w.size()>std::numeric_limits<std::size_t>::max()-pref[i])throw std::overflow_error(\"\
    text length\");\n        pref[i+1]=pref[i]+w.size();ids[i]=dict.try_emplace(w,dict.size()).first->second;}\n\
    \    if(n&&n-1>std::numeric_limits<std::size_t>::max()-pref[n])throw std::overflow_error(\"\
    text length\");\n    auto original=pref[n]+(n?n-1:0);RepeatedPhraseAbbreviation\
    \ best{original,0,{}};\n    if(!n)return best;\n    std::vector<std::vector<std::size_t>>\
    \ lcp(n+1,std::vector<std::size_t>(n+1));\n    for(auto i=n;i-- >0;)for(auto j=n;j--\
    \ >i;)if(ids[i]==ids[j])lcp[i][j]=1+lcp[i+1][j+1];\n    for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ m=1;m<=(n-i)/2;++m){auto saving=pref[i+m]-pref[i]-1;\n        std::vector<std::size_t>\
    \ starts{i};for(auto j=i+m;j<=n-m;){if(lcp[i][j]>=m){starts.push_back(j);j+=m;}else\
    \ ++j;}\n        if(starts.size()>=2&&original-saving*starts.size()<best.length)best={original-saving*starts.size(),m,std::move(starts)};}\n\
    \    return best;\n}\nstruct JoinedRadixValue {std::uint64_t minimum;std::vector<std::uint64_t>\
    \ digits;};\ninline std::optional<JoinedRadixValue> minimum_value_of_joined_radix_digits(std::string_view\
    \ s,std::uint64_t base){\n    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(base<2||s.empty()||s.find_first_not_of(\"\
    0123456789\")!=s.npos)throw std::invalid_argument(\"base or spelling\");\n   \
    \ if(s[0]=='0'&&s.size()!=1)return {};\n    struct State{bool valid=false,over=false;U\
    \ val=0,digit=0;std::size_t prev=0;};std::vector<State> dp(s.size()+1);dp[0].valid=true;\n\
    \    for(std::size_t i=0;i<s.size();++i)if(dp[i].valid){U d=0;for(std::size_t\
    \ j=i;j<s.size();++j){\n        U a=unsigned(s[j]-'0');if((s[i]=='0'&&j>i)||a>=base||d>(base-1-a)/10)break;d=10*d+a;\n\
    \        bool over=dp[i].over||dp[i].val>(lim-d)/base;U v=over?0:dp[i].val*base+d;auto&\
    \ cell=dp[j+1];\n        if(!cell.valid||(!over&&(cell.over||v<cell.val)))cell={true,over,v,d,i};}}\n\
    \    if(!dp.back().valid)return {};\n    if(dp.back().over)throw std::overflow_error(\"\
    minimum radix value\");\n    JoinedRadixValue ans{dp.back().val,{}};for(auto j=s.size();j;j=dp[j].prev)ans.digits.push_back(dp[j].digit);std::reverse(ans.digits.begin(),ans.digits.end());return\
    \ ans;\n}\ninline std::optional<std::size_t> split_at_self_filtered_echo(std::string_view\
    \ word,char omitted='a'){\n    auto kept=word.size()-std::count(word.begin(),word.end(),omitted);if(kept%2)return\
    \ {};auto cut=word.size()-kept/2,j=cut;\n    for(std::size_t i=0;i<cut;++i)if(word[i]!=omitted){if(j==word.size()||word[i]!=word[j++])return\
    \ {};}\n    return j==word.size()?std::optional<std::size_t>{cut}:std::nullopt;\n\
    }\ninline std::string undo_successive_left_median_erasure(std::string_view trace){\n\
    \    std::deque<char> q;for(std::size_t i=0;i<trace.size();++i){if((trace.size()-i)%2==0)q.push_front(trace[i]);else\
    \ q.push_back(trace[i]);}\n    // The left/right placement of the forward trace\
    \ alternates; parity is fixed by the original length.\n    return {q.begin(),q.end()};\n\
    }\nstruct CyclicBlockMaximum {std::size_t blocks;std::vector<std::size_t> starts;};\n\
    inline CyclicBlockMaximum rotations_with_most_equal_runs(std::string_view s){\n\
    \    auto n=s.size();if(!n)return {0,{0}};std::size_t cuts=0;for(std::size_t i=0;i<n;++i)cuts+=s[i]!=s[i?i-1:n-1];CyclicBlockMaximum\
    \ out{0,{}};\n    for(std::size_t i=0;i<n;++i){auto val=1+cuts-(s[i]!=s[i?i-1:n-1]);if(val>out.blocks){out.blocks=val;out.starts.clear();}if(val==out.blocks)out.starts.push_back(i);}return\
    \ out;\n}\ninline std::vector<std::size_t> erase_nested_subsequence_until_none(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"()\")!=s.npos)throw std::invalid_argument(\"\
    brackets\");\n    std::size_t i=0,j=s.size();std::vector<std::size_t> a,b;while(i<j){\n\
    \        while(i<j&&s[i]!= '(')++i;\n        while(i<j&&s[j-1]!=')')--j;\n   \
    \     if(j-i<2)break;\n        a.push_back(i++);b.push_back(--j);}\n    a.insert(a.end(),b.rbegin(),b.rend());return\
    \ a;\n}\ninline std::vector<std::size_t> binary_run_signatures_after_optional_internal_flip(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word\");\n    if(s.empty())return {0};\n    std::size_t runs=1;for(std::size_t\
    \ i=1;i<s.size();++i)runs+=s[i]!=s[i-1];std::vector<std::size_t> v{runs};\n  \
    \  bool lower=false,higher=false;for(std::size_t i=1;i+1<s.size();++i)if(s[i-1]==s[i+1]){if(s[i]==s[i-1])higher=true;else\
    \ lower=true;}\n    if(lower)v.insert(v.begin(),runs-2);\n    if(higher)v.push_back(runs+2);\n\
    \    return v;\n}\n}\n"
  dependsOn:
  - daily/string/Manacher.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/OneWayCopyAndRunGrammar.hpp
  requiredBy:
  - tests/sequence_text2_24.cpp
  - tests/sequence_text2_24_samples.cpp
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/OneWayCopyAndRunGrammar.hpp
layout: document
title: "\u5DE6\u96A3\u306E\u540C\u6642\u30B3\u30D4\u30FC\u30FB\u4E8C\u5024\u5217\u7F6E\
  \u63DB\u30FB\u6587\u5B57\u5217\u5727\u7E2E"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-parallel-left-neighbor-copy-journey"></a>

## 左隣の直前値の同時コピーによる二列一致の最小操作回数

等長の二文字列に対し、各操作で全位置が独立に自分か左隣の操作直前の文字を選ぶ。一方を他方に変換する最小操作回数と中間列を求める。

- **API:** `shortest_parallel_left_copy(s,t); emit_parallel_left_copy_rounds(s,t,limit,callback)`。回数制限を超える場合または到達不能ならコールバックを呼ばない。
- **根拠:** 文字の出所は非減少で、各文字が進めるのは1ラウンド1位置。右から近い一致字を選ぶと全ての起点が成分ごとに最も右になり、必要最大移動距離が最小になる。残り $d$ ラウンド時点の位置を、起点と $i-d$ の大きい方に定めると、異なる起点の経路はぶつからず下界を達成する。
- **計算量:** 回数と起点は $O(N)$ 時間・空間。全 $D$ ラウンドの出力は $O(ND)$ 時間、出力を蓄積しなければ $O(N)$ 空間。

<a id="text-minimum-all-nonpalindrome-factor-partition"></a>

## 全区間が非回文となる最小連続分割

語に対し、全ての片が非回文となる非空連続片への分割のうち最少片数と切れ目を求める。

- **API:** `minimum_nonpalindromic_partition(s)`。空語は0片。
- **根拠:** 全文が非回文なら1片。非定数の回文では最初の異字までを $A^kB$ とする。ここで切れないなら残りも回文ゆえ全文は周期 $k+1$、従って $(A^kB)^mA^k$ 型。$m=1$ ではBを各片に配れず、$k=1$ では奇数長の交互語を偶数長の非回文だけに分けられない。それ以外は最初の $k+2$ 字で切れば両片非回文。よってManacherで全切れ目を試せば十分。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-double-one-slide-factor-equivalence"></a>

## 011↔110 の置換による最小変換回数と区間到達判定

二進語に対し、011と110の相互置換による最少手数を求める。同じ本文の等長二区間については到達可否を繰り返し照会できる。

- **API:** `minimum_double_one_slides(s,t); DoubleOneSlideIndex(s); equivalent(a,b,len)`。手数はuint64。索引内部は既存SuffixIndexのintサイズ制限。
- **根拠:** 1手は1個の0を他の0を越えず2位置動かす。左から対応させた0の相対添字の偶奇が全て等しいことが必要。各0間の1の個数は偶奇を保ち、余分な1の対を隣の区間へ輸送すれば十分。区切りを通過する必要対数を足すと、対応する0の位置差の絶対値の和の半分。区間版は0位置の偶奇列と反転列を作りLCEで照合する。
- **計算量:** 距離 $O(N)$ 時間・$O(1)$ 空間。索引構築 $O(N\log N)$ 時間、各照会 $O(1)$ 時間。

<a id="text-replace-repeated-word-phrase-by-initials"></a>

## 同じ語句の非交差出現を一種の略語に換えた最短文を求める

空白区切りの語列に対し、一つの語句の互いに重ならない2箇所以上の出現を各語の頭文字だけの略語に置換した後の最短長を求める。

- **API:** `minimum_length_with_one_acronym(words)`。置換なしも選べる。各語は非空で空白を含まない。略語内には空白を入れない。
- **根拠:** 各語に同一性IDを付け、語列の接尾辞間LCP表を作る。候補の最初の出現・長さを固定すれば同じ長さの出現を左から採れるだけ採ると個数最大。同一語句では1回の節約長が一定なので全候補の最良を返す。
- **計算量:** 語数 $N$ で $O(N^3)$ 時間・$O(N^2)$ 空間。別に辞書で語文字列を比較するコストがかかる。

<a id="text-minimum-radix-value-from-joined-decimal-digits"></a>

## 各桁を区切りなしの十進数で書いた基数表記の最小値を求める

基数と十進数字列に対し、各基数桁を先頭0なしの十進数で書いて連結した結果が指定列となる最小の非負整数を求める。

- **API:** `minimum_value_of_joined_radix_digits(s,base)`。基数2以上、全体も桁内も先頭0禁止（単独の0は可）。最小値自身がuint64に収まらなければ例外。
- **根拠:** 各切れ目でその左を表す最小値を持ち、次の正規十進片の値が基数未満なら1桁進める。将来の同じ桁列を連結するとき、それ以前の値が小さいほど有利。桁の計算と基数累積の双方に溢れ判定を入れる。
- **計算量:** 基数の十進桁数 $D\le20$ に対し $O(ND)$ 時間・$O(N)$ 空間。

<a id="text-validate-word-plus-filtered-echo"></a>

## 元語と指定字を除いた元語の連結になっているか判定する

語と除外文字に対し、ある接頭辞と、そこから除外文字を全て消した語の連結として表せるか求める。

- **API:** `split_at_self_filtered_echo(word,omitted)`。既定の除外字はa。空のコピーも許す。
- **根拠:** 除外字以外は全体にちょうど2組現れる。従ってその個数の半分がコピーの長さを一意に決める。候補接頭辞で除外字を飛ばし、それ以外が後半と順に等しいことを確認する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-invert-repeated-left-median-drain"></a>

## 中央左の文字を順に消した記録を元の位置順へ戻す

毎回、残りの語の左寄り中央1字を記録して消した列に対し、元の文字順を求める。

- **API:** `undo_successive_left_median_erasure(trace)`。偶数長では二つの中央の左を選ぶ。
- **根拠:** 取り出す元位置は左中央から始まり、残長の偶奇に応じて、これまで使った位置の左端・右端のすぐ外に交互に来る。記録を先頭から読んでdequeの適切な端へ1字ずつ足す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-rotate-to-maximize-linear-run-count"></a>

## 全巡回シフト後の極大同字連続区間数最大化

語を自由に循環回転した後の、線形な同一文字ランの最大個数と、それを達成する全ての回転開始位置を求める。

- **API:** `rotations_with_most_equal_runs(s)`。空語では最大0、恒等回転の開始添字0のみ。
- **根拠:** 円周上の異字境界の個数は一定。ある辺を切って線形にすると、ラン数は1と、切れ目以外の異字境界の個数の和になる。全ての辺を1回ずつ評価する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-one-nested-erasure-to-remove-all-bracket-pairs"></a>

## 開き括弧 k 個の後に閉じ括弧 k 個を選ぶ部分列削除の最小操作回数

括弧列に対し、開き括弧を $k$ 個選んだ後に閉じ括弧を $k$ 個選んで同時に消す操作を、もう何も消せなくなるまで行う最少手順を求める。

- **API:** `erase_nested_subsequence_until_none(s)`。元語は正しい括弧列でなくてもよい。残りが空である必要もない。
- **根拠:** 最左の残った開きと最右の残った閉じがこの順なら対にし、内側へ進む。選んだ開きは全て選んだ閉じより左にあり、まとめて1手となる。残りには開きより後の閉じがないため追加操作は不可能で、手数は0か1の最小値。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-optional-point-flip-before-run-contraction"></a>

## 内部ビット高々1回反転後の極大同値区間単位の縮約結果列挙

二進語の内部位置を高々1つ反転し、各等文字ランを1文字に縮約して得る相異なる語を求める。

- **API:** `binary_run_signatures_after_optional_internal_flip(s)`。空語の唯一の長さは0。結果語の明示展開は不要。
- **根拠:** 内部の1字を反転して変化するのは両隣との境界だけ。同じ3字の中央なら境界が2増え、両隣が同じで中央だけ違えば2減り、他は不変。先頭字は固定なので縮約長が同じなら結果全体も同じになる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/OneWayCopyAndRunGrammar.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(shortest_parallel_left_copy("abc","aaa")->rounds==2);
    assert(minimum_nonpalindromic_partition("abba")->size()==2);
    assert(minimum_double_one_slides("011","110")==1);
    assert(minimum_length_with_one_acronym({"to","be","or","not","to","be"}).length==12);
    assert(minimum_value_of_joined_radix_digits("11311",16)->minimum==475);
    assert(split_at_self_filtered_echo("ababacacbbcc")==8);
    assert(undo_successive_left_median_erasure("logva")=="volga");
    assert(rotations_with_most_equal_runs("abbc").blocks==4);
    assert(erase_nested_subsequence_until_none("(()())").size()==4);
    assert(binary_run_signatures_after_optional_internal_flip("010").size()==2);
}
~~~
