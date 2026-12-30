---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_33.cpp
    title: tests/sequence_text2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_33_samples.cpp
    title: tests/sequence_text2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/OrderedWordChoiceAndRotationProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderedWordChoiceAndRotationProfiles.hpp
  bundledCode: "#line 2 \"daily/string/OrderedWordChoiceAndRotationProfiles.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/string/OrderedWordChoiceAndRotationProfiles.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/OrderedWordChoiceAndRotationProfiles.hpp\"\
    \n#include <array>\n#line 9 \"daily/string/OrderedWordChoiceAndRotationProfiles.hpp\"\
    \n#include <optional>\n#include <set>\n#line 12 \"daily/string/OrderedWordChoiceAndRotationProfiles.hpp\"\
    \n#include <string>\n#line 16 \"daily/string/OrderedWordChoiceAndRotationProfiles.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::string> least_concatenation_of_exactly_k_word_cards(std::vector<std::string>\
    \ w,std::size_t k){\n    if(k>w.size())return {};\n    std::stable_sort(w.begin(),w.end(),[](const\
    \ auto& a,const auto& b){if(a.empty()!=b.empty())return a.empty();return a+b<b+a;});\n\
    \    std::vector<std::optional<std::string>> dp(k+1);dp[0]=\"\";for(auto i=w.size();i--\
    \ >0;)for(auto j=k;j>0;--j)if(dp[j-1]){auto v=w[i]+*dp[j-1];if(!dp[j]||v<*dp[j])dp[j]=std::move(v);}return\
    \ dp[k];\n}\ninline std::uint64_t count_ordered_rotation_pairs_not_greater(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    equal length\");\n    auto n=a.size();if(!n)return 0;if(n>std::size_t(std::numeric_limits<int>::max()/4))throw\
    \ std::length_error(\"suffix index\");\n    std::string text;text.reserve(4*n);text.append(a).append(a).append(b).append(b);SuffixIndex\
    \ ix(text);std::vector<int> p;for(int j=0;j<int(n);++j){p.push_back(j);p.push_back(2*int(n)+j);}\n\
    \    std::sort(p.begin(),p.end(),[&](int x,int y){return ix.rank(x)<ix.rank(y);});std::uint64_t\
    \ seen=0,out=0;\n    for(std::size_t i=0,j;i<p.size();i=j){j=i+1;while(j<p.size()&&ix.lce(p[i],p[j])>=int(n))++j;std::uint64_t\
    \ bs=0;for(auto h=i;h<j;++h)if(p[h]<int(n))++seen;else ++bs;out+=seen*bs;}return\
    \ out;\n}\nstruct OutsideQuoteRewrite{std::string word;std::vector<std::size_t>\
    \ changed;};\ninline std::optional<OutsideQuoteRewrite> rewrite_delimiters_outside_paired_quotes(std::string\
    \ s,char delimiter=',',char quote='\"',char to='.'){\n    if(delimiter==quote)throw\
    \ std::invalid_argument(\"distinct delimiter and quote\");\n    bool inside=false;std::vector<std::size_t>\
    \ ids;\n    for(std::size_t i=0;i<s.size();++i){if(s[i]==quote)inside=!inside;else\
    \ if(!inside&&s[i]==delimiter){s[i]=to;ids.push_back(i);}}if(inside)return {};return\
    \ OutsideQuoteRewrite{std::move(s),std::move(ids)};\n}\ninline std::vector<std::size_t>\
    \ all_shifts_initial_derangement_lengths(std::string_view s){\n    auto n=s.size();std::vector<std::size_t>\
    \ lengths(n?n-1:0);for(std::size_t d=1;d<n;++d){std::size_t k=0;while(k<n-d&&s[k]!=s[k+d])++k;lengths[d-1]=k;}return\
    \ lengths;\n}\nclass DynamicSortedWordFactorIndex{\n    std::string s_;std::array<std::set<std::size_t>,26>\
    \ pos_;std::set<std::size_t> falls_;\n    static int id(char c){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase\");return c-'a';}\n    void refresh(std::size_t\
    \ i){if(i&&i<s_.size()){if(s_[i-1]>s_[i])falls_.insert(i);else falls_.erase(i);}}\n\
    public:\n    explicit DynamicSortedWordFactorIndex(std::string_view s):s_(s){for(std::size_t\
    \ i=0;i<s_.size();++i){pos_[id(s_[i])].insert(i);refresh(i);}}\n    void assign(std::size_t\
    \ at,char c){int y=id(c);if(at>=s_.size())throw std::out_of_range(\"letter\");int\
    \ x=id(s_[at]);pos_[x].erase(at);pos_[y].insert(at);s_[at]=c;refresh(at);refresh(at+1);}\n\
    \    bool is_sorted_global_factor(std::size_t l,std::size_t r)const{if(l>r||r>s_.size())throw\
    \ std::out_of_range(\"substring\");if(l==r)return true;\n        auto p=falls_.upper_bound(l);if(p!=falls_.end()&&*p<r)return\
    \ false;for(int c=id(s_[l])+1;c<id(s_[r-1]);++c)if(!pos_[c].empty()&&(*pos_[c].begin()<l||*pos_[c].rbegin()>=r))return\
    \ false;return true;}\n};\nstruct RotateAndPalindromize{std::uint64_t cost;std::size_t\
    \ shifts;std::string word;};\ninline RotateAndPalindromize minimize_left_rotation_and_palindrome_replacements(std::string_view\
    \ s,std::uint32_t rotate,std::uint32_t replace){\n    using U=std::uint64_t;auto\
    \ n=s.size();if(!n)return {0,0,\"\"};if(n>std::numeric_limits<std::size_t>::max()/2)throw\
    \ std::length_error(\"index\");constexpr U lim=std::numeric_limits<U>::max();\n\
    \    std::optional<U> best;std::size_t at=0;for(std::size_t d=0;d<n;++d){if(rotate&&d>lim/rotate)break;U\
    \ val=U(d)*rotate;if(best&&val>=*best)break;\n        std::size_t bad=0;for(std::size_t\
    \ i=0;i<n/2;++i)bad+=s[(d+i)%n]!=s[(d+n-i-1)%n];if(replace&&bad>(lim-val)/replace)continue;val+=U(bad)*replace;if(!best||val<*best){best=val;at=d;}}\n\
    \    if(!best)throw std::overflow_error(\"minimum cost\");\n    std::string w(s.substr(at));w+=s.substr(0,at);for(std::size_t\
    \ i=0;i<n/2;++i)w[n-i-1]=w[i];return {*best,at,w};\n}\nstruct OrderedWordBagsPlan{std::vector<std::pair<std::size_t,std::size_t>>\
    \ choices;};\ninline std::optional<OrderedWordBagsPlan> minimum_ordered_bag_word_assembly(std::string_view\
    \ t,const std::vector<std::vector<std::string>>& bags){\n    auto n=t.size(),m=bags.size();std::vector<std::size_t>d(n+1,m+1);d[0]=0;std::vector<std::vector<std::size_t>>\
    \ chosen;chosen.reserve(m);\n    for(auto& bag:bags){auto next=d;chosen.emplace_back(n+1,bag.size());for(std::size_t\
    \ i=0;i<=n;++i)if(d[i]<=m)for(std::size_t j=0;j<bag.size();++j){auto l=bag[j].size();\n\
    \            if(l<=n-i&&d[i]+1<next[i+l]&&t.substr(i,l)==bag[j]){next[i+l]=d[i]+1;chosen.back()[i+l]=j;}}\n\
    \        d.swap(next);}\n    if(d[n]>m)return {};\n    OrderedWordBagsPlan p;for(auto\
    \ i=m;i-- >0;){auto j=chosen[i][n];if(j<bags[i].size()){p.choices.emplace_back(i,j);n-=bags[i][j].size();}}std::reverse(p.choices.begin(),p.choices.end());return\
    \ p;\n}\nclass EarlierWordEndEditIndex{\n    struct Node{std::array<std::size_t,26>\
    \ next{};std::size_t length=std::string::npos,word=0;};std::vector<Node> nodes_{1};std::size_t\
    \ words_=0;\npublic:\n    struct Answer{std::size_t cost;std::optional<std::size_t>\
    \ prior;std::size_t shared;};\n    Answer nearest_then_insert(std::string_view\
    \ s){if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw std::invalid_argument(\"\
    lowercase\");\n        Answer best{s.size(),{},0};std::size_t v=0;for(std::size_t\
    \ i=0;i<s.size();++i){int c=s[i]-'a';auto child=nodes_[v].next[c];if(!child){child=nodes_.size();nodes_[v].next[c]=child;nodes_.emplace_back();}v=child;\n\
    \            auto& node=nodes_[v];if(node.length!=s.npos){auto add=node.length-(i+1),rem=s.size()-(i+1);if(add<=best.cost&&rem<best.cost-add)best={rem+add,node.word,i+1};}\n\
    \            if(s.size()<node.length){node.length=s.size();node.word=words_;}}++words_;return\
    \ best;}\n};\ninline std::uint32_t count_distinct_nonempty_square_subsequence_roots(std::string_view\
    \ s,std::uint32_t mod=998244353){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    using U=std::uint64_t;auto n=s.size();U answer=0;\n\
    \    for(std::size_t p=1;p<n;++p){auto m=n-p;std::vector<std::vector<std::uint32_t>>\
    \ d(p+1,std::vector<std::uint32_t>(m+1,1%mod));std::array<std::size_t,256> earlier{};\n\
    \        for(std::size_t i=1;i<=p;++i){auto c=static_cast<unsigned char>(s[i-1]);std::size_t\
    \ last=0;for(std::size_t j=1;j<=m;++j){\n                if(s[i-1]==s[p+j-1])last=j;\n\
    \                U v=d[i-1][j];if(last){v+=d[i-1][last-1];if(earlier[c])v+=U(mod)-d[earlier[c]-1][last-1];}d[i][j]=std::uint32_t(v%mod);}earlier[c]=i;}\n\
    \        answer=(answer+d[p][m]+mod-d[p-1][m])%mod;}return std::uint32_t(answer);\n\
    }\nstruct ScopeLetterError{std::size_t position;std::optional<std::size_t> previous;};\n\
    inline std::optional<ScopeLetterError> first_scoped_letter_conflict(std::string_view\
    \ s){\n    std::array<std::size_t,26> active;active.fill(s.npos);std::vector<std::vector<int>>\
    \ scopes(1);std::vector<std::size_t> opens;\n    for(std::size_t i=0;i<s.size();++i){char\
    \ c=s[i];if(c=='('){scopes.emplace_back();opens.push_back(i);}else if(c==')'){if(scopes.size()==1)return\
    \ ScopeLetterError{i,{}};for(int x:scopes.back())active[x]=s.npos;scopes.pop_back();opens.pop_back();}\n\
    \        else if(c>='a'&&c<='z'){int x=c-'a';if(active[x]!=s.npos)return ScopeLetterError{i,active[x]};active[x]=i;scopes.back().push_back(x);}else\
    \ return ScopeLetterError{i,{}};}\n    if(!opens.empty())return ScopeLetterError{opens.front(),{}};\n\
    \    return {};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderedWordChoiceAndRotationProfiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/OrderedWordChoiceAndRotationProfiles.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <set>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <utility>\n#include <vector>\nnamespace eez::daily {\ninline std::optional<std::string>\
    \ least_concatenation_of_exactly_k_word_cards(std::vector<std::string> w,std::size_t\
    \ k){\n    if(k>w.size())return {};\n    std::stable_sort(w.begin(),w.end(),[](const\
    \ auto& a,const auto& b){if(a.empty()!=b.empty())return a.empty();return a+b<b+a;});\n\
    \    std::vector<std::optional<std::string>> dp(k+1);dp[0]=\"\";for(auto i=w.size();i--\
    \ >0;)for(auto j=k;j>0;--j)if(dp[j-1]){auto v=w[i]+*dp[j-1];if(!dp[j]||v<*dp[j])dp[j]=std::move(v);}return\
    \ dp[k];\n}\ninline std::uint64_t count_ordered_rotation_pairs_not_greater(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    equal length\");\n    auto n=a.size();if(!n)return 0;if(n>std::size_t(std::numeric_limits<int>::max()/4))throw\
    \ std::length_error(\"suffix index\");\n    std::string text;text.reserve(4*n);text.append(a).append(a).append(b).append(b);SuffixIndex\
    \ ix(text);std::vector<int> p;for(int j=0;j<int(n);++j){p.push_back(j);p.push_back(2*int(n)+j);}\n\
    \    std::sort(p.begin(),p.end(),[&](int x,int y){return ix.rank(x)<ix.rank(y);});std::uint64_t\
    \ seen=0,out=0;\n    for(std::size_t i=0,j;i<p.size();i=j){j=i+1;while(j<p.size()&&ix.lce(p[i],p[j])>=int(n))++j;std::uint64_t\
    \ bs=0;for(auto h=i;h<j;++h)if(p[h]<int(n))++seen;else ++bs;out+=seen*bs;}return\
    \ out;\n}\nstruct OutsideQuoteRewrite{std::string word;std::vector<std::size_t>\
    \ changed;};\ninline std::optional<OutsideQuoteRewrite> rewrite_delimiters_outside_paired_quotes(std::string\
    \ s,char delimiter=',',char quote='\"',char to='.'){\n    if(delimiter==quote)throw\
    \ std::invalid_argument(\"distinct delimiter and quote\");\n    bool inside=false;std::vector<std::size_t>\
    \ ids;\n    for(std::size_t i=0;i<s.size();++i){if(s[i]==quote)inside=!inside;else\
    \ if(!inside&&s[i]==delimiter){s[i]=to;ids.push_back(i);}}if(inside)return {};return\
    \ OutsideQuoteRewrite{std::move(s),std::move(ids)};\n}\ninline std::vector<std::size_t>\
    \ all_shifts_initial_derangement_lengths(std::string_view s){\n    auto n=s.size();std::vector<std::size_t>\
    \ lengths(n?n-1:0);for(std::size_t d=1;d<n;++d){std::size_t k=0;while(k<n-d&&s[k]!=s[k+d])++k;lengths[d-1]=k;}return\
    \ lengths;\n}\nclass DynamicSortedWordFactorIndex{\n    std::string s_;std::array<std::set<std::size_t>,26>\
    \ pos_;std::set<std::size_t> falls_;\n    static int id(char c){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase\");return c-'a';}\n    void refresh(std::size_t\
    \ i){if(i&&i<s_.size()){if(s_[i-1]>s_[i])falls_.insert(i);else falls_.erase(i);}}\n\
    public:\n    explicit DynamicSortedWordFactorIndex(std::string_view s):s_(s){for(std::size_t\
    \ i=0;i<s_.size();++i){pos_[id(s_[i])].insert(i);refresh(i);}}\n    void assign(std::size_t\
    \ at,char c){int y=id(c);if(at>=s_.size())throw std::out_of_range(\"letter\");int\
    \ x=id(s_[at]);pos_[x].erase(at);pos_[y].insert(at);s_[at]=c;refresh(at);refresh(at+1);}\n\
    \    bool is_sorted_global_factor(std::size_t l,std::size_t r)const{if(l>r||r>s_.size())throw\
    \ std::out_of_range(\"substring\");if(l==r)return true;\n        auto p=falls_.upper_bound(l);if(p!=falls_.end()&&*p<r)return\
    \ false;for(int c=id(s_[l])+1;c<id(s_[r-1]);++c)if(!pos_[c].empty()&&(*pos_[c].begin()<l||*pos_[c].rbegin()>=r))return\
    \ false;return true;}\n};\nstruct RotateAndPalindromize{std::uint64_t cost;std::size_t\
    \ shifts;std::string word;};\ninline RotateAndPalindromize minimize_left_rotation_and_palindrome_replacements(std::string_view\
    \ s,std::uint32_t rotate,std::uint32_t replace){\n    using U=std::uint64_t;auto\
    \ n=s.size();if(!n)return {0,0,\"\"};if(n>std::numeric_limits<std::size_t>::max()/2)throw\
    \ std::length_error(\"index\");constexpr U lim=std::numeric_limits<U>::max();\n\
    \    std::optional<U> best;std::size_t at=0;for(std::size_t d=0;d<n;++d){if(rotate&&d>lim/rotate)break;U\
    \ val=U(d)*rotate;if(best&&val>=*best)break;\n        std::size_t bad=0;for(std::size_t\
    \ i=0;i<n/2;++i)bad+=s[(d+i)%n]!=s[(d+n-i-1)%n];if(replace&&bad>(lim-val)/replace)continue;val+=U(bad)*replace;if(!best||val<*best){best=val;at=d;}}\n\
    \    if(!best)throw std::overflow_error(\"minimum cost\");\n    std::string w(s.substr(at));w+=s.substr(0,at);for(std::size_t\
    \ i=0;i<n/2;++i)w[n-i-1]=w[i];return {*best,at,w};\n}\nstruct OrderedWordBagsPlan{std::vector<std::pair<std::size_t,std::size_t>>\
    \ choices;};\ninline std::optional<OrderedWordBagsPlan> minimum_ordered_bag_word_assembly(std::string_view\
    \ t,const std::vector<std::vector<std::string>>& bags){\n    auto n=t.size(),m=bags.size();std::vector<std::size_t>d(n+1,m+1);d[0]=0;std::vector<std::vector<std::size_t>>\
    \ chosen;chosen.reserve(m);\n    for(auto& bag:bags){auto next=d;chosen.emplace_back(n+1,bag.size());for(std::size_t\
    \ i=0;i<=n;++i)if(d[i]<=m)for(std::size_t j=0;j<bag.size();++j){auto l=bag[j].size();\n\
    \            if(l<=n-i&&d[i]+1<next[i+l]&&t.substr(i,l)==bag[j]){next[i+l]=d[i]+1;chosen.back()[i+l]=j;}}\n\
    \        d.swap(next);}\n    if(d[n]>m)return {};\n    OrderedWordBagsPlan p;for(auto\
    \ i=m;i-- >0;){auto j=chosen[i][n];if(j<bags[i].size()){p.choices.emplace_back(i,j);n-=bags[i][j].size();}}std::reverse(p.choices.begin(),p.choices.end());return\
    \ p;\n}\nclass EarlierWordEndEditIndex{\n    struct Node{std::array<std::size_t,26>\
    \ next{};std::size_t length=std::string::npos,word=0;};std::vector<Node> nodes_{1};std::size_t\
    \ words_=0;\npublic:\n    struct Answer{std::size_t cost;std::optional<std::size_t>\
    \ prior;std::size_t shared;};\n    Answer nearest_then_insert(std::string_view\
    \ s){if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw std::invalid_argument(\"\
    lowercase\");\n        Answer best{s.size(),{},0};std::size_t v=0;for(std::size_t\
    \ i=0;i<s.size();++i){int c=s[i]-'a';auto child=nodes_[v].next[c];if(!child){child=nodes_.size();nodes_[v].next[c]=child;nodes_.emplace_back();}v=child;\n\
    \            auto& node=nodes_[v];if(node.length!=s.npos){auto add=node.length-(i+1),rem=s.size()-(i+1);if(add<=best.cost&&rem<best.cost-add)best={rem+add,node.word,i+1};}\n\
    \            if(s.size()<node.length){node.length=s.size();node.word=words_;}}++words_;return\
    \ best;}\n};\ninline std::uint32_t count_distinct_nonempty_square_subsequence_roots(std::string_view\
    \ s,std::uint32_t mod=998244353){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    using U=std::uint64_t;auto n=s.size();U answer=0;\n\
    \    for(std::size_t p=1;p<n;++p){auto m=n-p;std::vector<std::vector<std::uint32_t>>\
    \ d(p+1,std::vector<std::uint32_t>(m+1,1%mod));std::array<std::size_t,256> earlier{};\n\
    \        for(std::size_t i=1;i<=p;++i){auto c=static_cast<unsigned char>(s[i-1]);std::size_t\
    \ last=0;for(std::size_t j=1;j<=m;++j){\n                if(s[i-1]==s[p+j-1])last=j;\n\
    \                U v=d[i-1][j];if(last){v+=d[i-1][last-1];if(earlier[c])v+=U(mod)-d[earlier[c]-1][last-1];}d[i][j]=std::uint32_t(v%mod);}earlier[c]=i;}\n\
    \        answer=(answer+d[p][m]+mod-d[p-1][m])%mod;}return std::uint32_t(answer);\n\
    }\nstruct ScopeLetterError{std::size_t position;std::optional<std::size_t> previous;};\n\
    inline std::optional<ScopeLetterError> first_scoped_letter_conflict(std::string_view\
    \ s){\n    std::array<std::size_t,26> active;active.fill(s.npos);std::vector<std::vector<int>>\
    \ scopes(1);std::vector<std::size_t> opens;\n    for(std::size_t i=0;i<s.size();++i){char\
    \ c=s[i];if(c=='('){scopes.emplace_back();opens.push_back(i);}else if(c==')'){if(scopes.size()==1)return\
    \ ScopeLetterError{i,{}};for(int x:scopes.back())active[x]=s.npos;scopes.pop_back();opens.pop_back();}\n\
    \        else if(c>='a'&&c<='z'){int x=c-'a';if(active[x]!=s.npos)return ScopeLetterError{i,active[x]};active[x]=i;scopes.back().push_back(x);}else\
    \ return ScopeLetterError{i,{}};}\n    if(!opens.empty())return ScopeLetterError{opens.front(),{}};\n\
    \    return {};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/OrderedWordChoiceAndRotationProfiles.hpp
  requiredBy:
  - tests/sequence_text2_33.cpp
  - tests/sequence_text2_33_samples.cpp
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/OrderedWordChoiceAndRotationProfiles.hpp
layout: document
title: "\u6587\u5B57\u5217\u9078\u629E\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u6BD4\u8F03\
  \u30FB\u70B9\u7DE8\u96C6\u4ED8\u304D\u90E8\u5206\u6587\u5B57\u5217\u7167\u5408"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-choose-k-word-cards-for-least-free-concatenation"></a>

## ちょうど K 個の入力文字列の任意順連結による辞書順最小列

複数の文字列のうちちょうど K 個を選び、任意順に連結して得られる辞書順最小文字列を求める。

- **API:** `least_concatenation_of_exactly_k_word_cards(words,k)`。同じ内容の札も別の札。空札も許す。
- **根拠:** どの部分集合も $a+b<b+a$ の順が最適（隣接交換で悪化しない）。全札をこの順に整列して右から処理すれば、残り枚数ごとに現在札を先頭に付ける・見送るの辞書順最小で足りる。
- **計算量:** 札数 $M$・最大札長 $W$・総文字数 $L$ として $O((W+1)M\log M+(L+1)MK)$ 時間、$O(M+L+K(L+1))$ 空間。

<a id="text-count-ordered-cross-word-rotation-inequalities"></a>

## 二語の回転を各々選び前者が後者以下になる組数を求める

等長二語をそれぞれ独立に巡回させる。左回転量を0から長さ未満まで選んだ全ての順序対のうち、回転後の前者が後者以下となる組数を求める。

- **API:** `count_ordered_rotation_pairs_not_greater(a,b)`。長さが等しく、連結長 $4N$ がint添字に収まること。周期が同じでも位置ごとに数える。
- **根拠:** 各語の2周分をつないで接尾辞順位を作る。元の各開始点の先頭N字がその回転であり、N字一致のグループは順位順で連続する。各グループまでの前者の個数×そのグループの後者の個数を合計する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-rewrite-unquoted-delimiter-with-positions"></a>

## 対になった引用符の外側にある区切り文字だけを置換する

文字列の引用符が現れるたび内外を切り替える。外側にある区切り文字を別の文字へ変換し、対象の元位置を求める。

- **API:** `rewrite_delimiters_outside_paired_quotes(s,delimiter,quote,to)`。既定で引用符の外のカンマをピリオドへ。エスケープや複数行CSVの構文解析ではない。
- **根拠:** 読み終えた部分の引用符数の偶奇だけが現在位置の保護状態を決める。元の引用符を変えず、偶数状態にある対象字だけを書き換える。
- **計算量:** $O(N)$ 時間、結果語と位置列以外 $O(1)$ 空間。

<a id="text-initial-all-mismatch-prefix-for-every-shift"></a>

## 各シフト幅での元列とシフト列の連続不一致接頭辞長

文字列とその非空接尾辞を先頭から重ねる。各ずらし幅について、対応する全ての位置の文字が異なる最長の先頭区間長を求める。

- **API:** `all_shifts_initial_derangement_lengths(s)`。普通のLCPの否定ではない。等しい文字対が一つでも出れば、そこで止める。
- **根拠:** 幅ごとに同字対が出るか末尾に達するまで走査する。そこより長い任意の先頭区間も最初の同字対を含むため無効。
- **計算量:** 最悪 $O(N^2)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-dynamic-substring-of-globally-sorted-word"></a>

## 文字列の一点置換とソート結果に指定区間が含まれるかの照会

英小文字列への点置換のたび、指定区間の語が全文を同じ文字在庫で昇順整列した語に連続部分として現れるかを判定する。

- **API:** `DynamicSortedWordFactorIndex(s); assign(i,c); is_sorted_global_factor(l,r)`。半開区間、空語は常に真。
- **根拠:** 区間内が非減少であること、端の2字の間にある各字について全文での全出現が区間内であることが必要十分。降下辺と文字別の位置集合を持てば前者は次の降下、後者は各集合の両端で確認できる。
- **計算量:** 構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(26+\log N)$、空間 $O(N+26)$。

<a id="text-minimum-rotation-and-letter-repair-to-palindrome"></a>

## 巡回左シフトと一点置換による最小回文化費用

語と2種類の料金に対し、左へ1字巡回する操作と1位置を別の文字にする操作を使い、回文になる最少費用を求める。

- **API:** `minimize_left_rotation_and_palindrome_replacements(s,rotate,replace)`。料金は非負uint32。最小費用がuint64を超える場合は例外。
- **根拠:** 置換する位置を回転後に対応させられるので全回転を先に行ってよい。1周以上は不要で、回転を固定すると鏡の不一致対1つにつき置換1回が必要十分。各回転で合計が最小となるものを取る。
- **計算量:** $O(N^2)$ 時間、完成語以外 $O(1)$ 空間。

<a id="text-minimum-one-word-per-ordered-bag-assembly"></a>

## 順序付き文字列集合から各高々1個選ぶ目標文字列構成の最小選択数

順序付き文字列集合の列が与えられる。各集合から何も選ばないか1文字列を選んで末尾へ連結し、ちょうど目標文字列を得るための最小選択数を求める。

- **API:** `minimum_ordered_bag_word_assembly(target,bags)`。同じ袋から複数語は選べない。
- **根拠:** 処理済み袋と完成した接頭辞長を状態とし、袋を見送るか、その位置の目標と一致する袋の語を1個使う。1袋の遷移元は前段だけなので再利用せず、選択記録から復元できる。
- **計算量:** 目標長 $N$・袋数 $M$・全語の総長と語数の和 $V$ として $O((N+1)(M+V))$ 時間、$O((N+1)(M+1))$ 空間。

<a id="text-nearest-earlier-word-under-end-only-edits"></a>

## 既出文字列または空列との末尾追加・削除に関する最近傍距離

語が一つずつ与えられるたび、末尾への1字追加と1字削除で、空語またはそれまでに登録した語のどれかへ変換する最少回数を求める。

- **API:** `EarlierWordEndEditIndex; nearest_then_insert(s)`。英小文字。問合せ後に今回の語自身を登録する。番号は0始まり。
- **根拠:** 2語の距離は共通接頭辞より後ろの両側の文字数和。トライの各接頭辞にそこを通った最短の既出語と長さを記録し、新語の各接頭辞からの候補を比較する。
- **計算量:** 全入力文字数 $L$ に対し全体 $O(26L+M)$ 時間、$O(26L)$ 空間（$M$ 語）。

<a id="text-count-distinct-roots-of-square-subsequences"></a>

## 2回連結すると部分列に現れる異なる非空語の個数を求める

語 $S$ に対し、$TT$ が $S$ の部分列になる相異なる非空語 $T$ の個数を指定法で求める。

- **API:** `count_distinct_nonempty_square_subsequence_roots(s,mod)`。法は正のuint32。空語は除く。
- **根拠:** 最初のTを埋め込み終わる最早位置 $p$ で一意に分類する。前半の末尾字を含めた共通部分列数と、その位置を除いた共通部分列数の差を取る。異なる共通部分列DPでは追加字に対し、もう一方の最後の同字より前に付けられる語数から、前回の同字で既に作れた語数を引く。
- **計算量:** $O(N^3)$ 時間、$O(N^2)$ 空間。

<a id="text-first-conflict-of-letter-declarations-in-parenthesis-scopes"></a>

## 括弧スコープの文字宣言が初めて競合する位置を返す

小文字を現在スコープへの宣言、括弧をスコープの開始と終了として処理する。既に有効な同じ文字をもう一度宣言するか、範囲構文が壊れる最初の箇所を求める。

- **API:** `first_scoped_letter_conflict(s)`。入力末尾まで閉じない場合は、残った最も早い開き括弧の位置。
- **根拠:** 各文字の有効な宣言位置とスコープごとの宣言一覧を保つ。閉じ括弧でそのスコープの宣言だけ消すので、親の有効字を誤って解除しない。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/OrderedWordChoiceAndRotationProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(least_concatenation_of_exactly_k_word_cards({"b","ba","a"},2)=="ab");
    assert(count_ordered_rotation_pairs_not_greater("ab","ab")==3);
    assert(rewrite_delimiters_outside_paired_quotes("a,b,\"c,d\"")->word=="a.b.\"c,d\"");
    assert(all_shifts_initial_derangement_lengths("aba")[1]==0);
    DynamicSortedWordFactorIndex idx("abbdc"); assert(idx.is_sorted_global_factor(0,3));
    assert(minimize_left_rotation_and_palindrome_replacements("aab",2,5).cost==2);
    std::vector<std::vector<std::string>> bags{std::vector<std::string>{"a","ab"},std::vector<std::string>{"c"}};
    assert(minimum_ordered_bag_word_assembly("abc",bags)->choices.size()==2);
    EarlierWordEndEditIndex ix; ix.nearest_then_insert("abcd"); assert(ix.nearest_then_insert("abce").cost==2);
    assert(count_distinct_nonempty_square_subsequence_roots("abab")==3);
    assert(first_scoped_letter_conflict("a(a)")->previous==0);
}
~~~
