---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/OneWayCopyAndRunGrammar.hpp
    title: "\u5DE6\u96A3\u306E\u540C\u6642\u30B3\u30D4\u30FC\u30FB\u4E8C\u5024\u5217\
      \u7F6E\u63DB\u30FB\u6587\u5B57\u5217\u5727\u7E2E"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    return v;\n}\n}\n#line 2 \"tests/sequence_text2_24_samples.cpp\"\n#include\
    \ <iostream>\nusing namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s;std::size_t n,q,m;std::uint64_t base;\n    if(op==\"\
    CF1320D\"){std::cin>>n>>s>>q;DoubleOneSlideIndex idx(s);while(q--){std::size_t\
    \ l,r;std::cin>>l>>r>>m;std::cout<<(idx.equivalent(l-1,r-1,m)?\"Yes\":\"No\")<<'\\\
    n';}}\n    else if(op==\"CF1003F\"){std::cin>>n;std::vector<std::string> words(n);for(auto&\
    \ w:words)std::cin>>w;std::cout<<minimum_length_with_one_acronym(words).length;}\n\
    \    else if(op==\"CF758D\"){std::cin>>base>>s;std::cout<<minimum_value_of_joined_radix_digits(s,base)->minimum;}\n\
    \    else if(op==\"CF1146B\"){std::cin>>s;auto v=split_at_self_filtered_echo(s);std::cout<<(v?s.substr(0,*v):\"\
    :(\");}\n    else if(op==\"CF746B\"){std::cin>>n>>s;std::cout<<undo_successive_left_median_erasure(s);}\n\
    \    else if(op==\"CF2192A\"){std::cin>>q;while(q--){std::cin>>n>>s;std::cout<<rotations_with_most_equal_runs(s).blocks<<'\\\
    n';}}\n    else if(op==\"CF2276B\"){std::cin>>q;while(q--){std::cin>>s;std::cout<<binary_run_signatures_after_optional_internal_flip(s).size()<<'\\\
    n';}}\n    else return 3;}\n"
  code: "#include \"../daily/string/OneWayCopyAndRunGrammar.hpp\"\n#include <iostream>\n\
    using namespace eez::daily;\nint main(int argc,char**argv){if(argc!=2)return 2;std::string\
    \ op=argv[1],s;std::size_t n,q,m;std::uint64_t base;\n    if(op==\"CF1320D\"){std::cin>>n>>s>>q;DoubleOneSlideIndex\
    \ idx(s);while(q--){std::size_t l,r;std::cin>>l>>r>>m;std::cout<<(idx.equivalent(l-1,r-1,m)?\"\
    Yes\":\"No\")<<'\\n';}}\n    else if(op==\"CF1003F\"){std::cin>>n;std::vector<std::string>\
    \ words(n);for(auto& w:words)std::cin>>w;std::cout<<minimum_length_with_one_acronym(words).length;}\n\
    \    else if(op==\"CF758D\"){std::cin>>base>>s;std::cout<<minimum_value_of_joined_radix_digits(s,base)->minimum;}\n\
    \    else if(op==\"CF1146B\"){std::cin>>s;auto v=split_at_self_filtered_echo(s);std::cout<<(v?s.substr(0,*v):\"\
    :(\");}\n    else if(op==\"CF746B\"){std::cin>>n>>s;std::cout<<undo_successive_left_median_erasure(s);}\n\
    \    else if(op==\"CF2192A\"){std::cin>>q;while(q--){std::cin>>n>>s;std::cout<<rotations_with_most_equal_runs(s).blocks<<'\\\
    n';}}\n    else if(op==\"CF2276B\"){std::cin>>q;while(q--){std::cin>>s;std::cout<<binary_run_signatures_after_optional_internal_flip(s).size()<<'\\\
    n';}}\n    else return 3;}\n"
  dependsOn:
  - daily/string/OneWayCopyAndRunGrammar.hpp
  - daily/string/Manacher.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/sequence_text2_24_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_24_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_24_samples.cpp
- /library/tests/sequence_text2_24_samples.cpp.html
title: tests/sequence_text2_24_samples.cpp
---
