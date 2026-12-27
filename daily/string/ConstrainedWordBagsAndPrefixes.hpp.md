---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_32.cpp
    title: tests/sequence_text2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_32_samples.cpp
    title: tests/sequence_text2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordBagsAndPrefixes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedWordBagsAndPrefixes.hpp
  bundledCode: "#line 2 \"daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordBagsAndPrefixes.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\
    \n#include <array>\n#line 8 \"daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\
    \n#include <iterator>\n#line 10 \"daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\
    \n#include <optional>\n#include <set>\n#line 13 \"daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\
    \n#include <string>\n#line 17 \"daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\
    \nnamespace eez::daily {\ninline std::optional<std::string> realize_distinct_palindrome_prefix_counts(std::size_t\
    \ n,const std::vector<std::pair<std::size_t,std::size_t>>& checkpoints){\n   \
    \ if(checkpoints.size()>23)throw std::invalid_argument(\"at most 23 checkpoints\"\
    );\n    std::string s=std::string(\"abc\").substr(0,n);std::size_t known=s.size(),previous=0;int\
    \ next=3,filler=0;\n    for(auto [len,want]:checkpoints){if(len<=previous||len>n)throw\
    \ std::invalid_argument(\"strict prefix lengths in 1..n\");previous=len;\n   \
    \     if(len<=3){if(len!=want)return {};continue;}if(want<known||want-known>len-s.size())return\
    \ {};\n        if(want>known)s.append(want-known,char('a'+next++));\n        known=want;while(s.size()<len){s+=char('a'+filler);filler=(filler+1)%3;}}\n\
    \    while(s.size()<n){s+=char('a'+filler);filler=(filler+1)%3;}return s;\n}\n\
    inline std::uint64_t count_binary_factors_covered_by_nonsingle_palindromes(std::string_view\
    \ s,char x='A',char y='B'){\n    if(x==y)throw std::invalid_argument(\"distinct\
    \ letters\");\n    for(char c:s)if(c!=x&&c!=y)throw std::invalid_argument(\"binary\
    \ alphabet\");\n    using U=std::uint64_t;U n=s.size();if(!n)return 0;U a=n,b=n-1;if(n%2)b/=2;else\
    \ a/=2;if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"pair\
    \ count\");\n    U total=a*b,prev=0;for(std::size_t i=0,j;i<s.size();i=j){for(j=i+1;j<s.size()&&s[j]==s[i];++j){}U\
    \ len=j-i;if(prev)total-=prev+len-1;prev=len;}return total;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest_factor_with_strictly_dominant_first_letter(std::string_view s,std::string_view\
    \ alphabet=\"abc\"){\n    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw\
    \ std::invalid_argument(\"three distinct letters\");\n    for(char c:s)if(alphabet.find(c)==s.npos)throw\
    \ std::invalid_argument(\"outside alphabet\");\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ best;\n    for(std::size_t i=0;i<s.size();++i){std::array<int,3> f{};for(std::size_t\
    \ j=0;j<std::min(s.size()-i,std::size_t(7));++j){++f[alphabet.find(s[i+j])];\n\
    \            if(j&&f[0]>std::max(f[1],f[2])&&(!best||j+1<best->second-best->first))best=std::pair{i,i+j+1};}}return\
    \ best;\n}\nstruct TwoLiteralPacking{std::size_t first,second;std::string word;};\n\
    inline TwoLiteralPacking maximize_two_literal_copies_by_bag_reordering(std::string_view\
    \ bag,std::string_view x,std::string_view y){\n    if(x.empty()||y.empty())throw\
    \ std::invalid_argument(\"nonempty words\");\n    using F=std::array<std::size_t,26>;auto\
    \ hist=[](std::string_view w){F f{};for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase\");++f[c-'a'];}return f;};\n    auto a=hist(bag),b=hist(x),c=hist(y);auto\
    \ fit=[](const F& f,const F& p){auto v=std::numeric_limits<std::size_t>::max();for(int\
    \ j=0;j<26;++j)if(p[j])v=std::min(v,f[j]/p[j]);return v;};\n    auto maxx=fit(a,b);std::size_t\
    \ bestx=0,besty=0;for(std::size_t i=0;i<=maxx;++i){auto r=a;for(int j=0;j<26;++j)r[j]-=i*b[j];auto\
    \ t=fit(r,c);if(i+t>bestx+besty){bestx=i;besty=t;}}\n    std::string w;w.reserve(bag.size());for(std::size_t\
    \ i=0;i<bestx;++i)w+=x;for(std::size_t j=0;j<besty;++j)w+=y;for(int j=0;j<26;++j)w.append(a[j]-bestx*b[j]-besty*c[j],char('a'+j));return\
    \ {bestx,besty,w};\n}\nstruct OppositeCasePairPlan{std::size_t pairs;std::vector<std::size_t>\
    \ flip;};\ninline OppositeCasePairPlan maximize_opposite_case_pairs_with_budget(std::string_view\
    \ s,std::size_t budget){\n    std::array<std::vector<std::size_t>,52> p;for(std::size_t\
    \ i=0;i<s.size();++i){auto c=s[i];if(c>='a'&&c<='z')p[c-'a'].push_back(i);else\
    \ if(c>='A'&&c<='Z')p[26+c-'A'].push_back(i);else throw std::invalid_argument(\"\
    ASCII letters\");}\n    OppositeCasePairPlan r{0,{}};for(int c=0;c<26;++c){auto\
    \ a=p[c].size(),b=p[c+26].size();r.pairs+=std::min(a,b);auto& v=a>b?p[c]:p[c+26];auto\
    \ k=std::min(budget,(std::max(a,b)-std::min(a,b))/2);\n        for(std::size_t\
    \ i=0;i<k;++i)r.flip.push_back(v[std::min(a,b)+2*i]);\n        budget-=k;r.pairs+=k;}return\
    \ r;\n}\nstruct LongestRepeatedPrefixStrip{struct Step{std::size_t first,last,copy_at;};std::vector<Step>\
    \ steps;std::size_t remaining_from;};\ninline LongestRepeatedPrefixStrip strip_longest_prefix_occurring_again(std::string_view\
    \ s){\n    SuffixIndex index(s);auto n=s.size();std::vector<std::size_t> length(n),copy(n);std::set<int>\
    \ ranks;\n    for(auto i=n;i-- >0;){auto [it,fresh]=ranks.insert(index.rank(int(i)));(void)fresh;auto\
    \ test=[&](int rank){auto p=index.suffix_array()[rank];auto l=std::size_t(index.lce(int(i),p));if(l>length[i]){length[i]=l;copy[i]=std::size_t(p);}};\n\
    \        if(it!=ranks.begin())test(*std::prev(it));\n        if(std::next(it)!=ranks.end())test(*std::next(it));}\n\
    \    LongestRepeatedPrefixStrip r{{},0};while(r.remaining_from<n&&length[r.remaining_from]){auto\
    \ l=r.remaining_from;r.remaining_from+=length[l];r.steps.push_back({l,r.remaining_from,copy[l]});}return\
    \ r;\n}\ninline std::optional<std::vector<std::string>> allocate_fixed_width_words_minimizing_rank(std::string\
    \ bag,std::size_t n,std::size_t width,std::size_t k){\n    if(!n||!width||!k||k>n)throw\
    \ std::invalid_argument(\"positive sizes and 1-based rank\");\n    if(bag.size()%n||bag.size()/n!=width)return\
    \ {};\n    std::sort(bag.begin(),bag.end(),[](char a,char b){return static_cast<unsigned\
    \ char>(a)<static_cast<unsigned char>(b);});\n    std::vector<std::string> w(n);std::size_t\
    \ at=0,start=0;\n    for(std::size_t col=0;col<width;++col){for(auto i=start;i<k;++i)w[i]+=bag[at++];while(start+1<k&&w[start][col]!=w[k-1][col])++start;}\n\
    \    for(auto& s:w){auto rem=width-s.size();s.append(bag,at,rem);at+=rem;}std::sort(w.begin(),w.end());return\
    \ w;\n}\ninline std::optional<std::vector<std::size_t>> equal_size_complementary_role_split(std::string_view\
    \ a,std::string_view b){\n    auto n=a.size();if(n!=b.size()||n%2)return {};std::array<std::vector<std::size_t>,3>\
    \ h;std::size_t target=0;\n    for(std::size_t i=0;i<n;++i){if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw\
    \ std::invalid_argument(\"two binary roles\");\n        h[(a[i]-'0')+(b[i]-'0')].push_back(i);target+=b[i]=='1';}\n\
    \    for(std::size_t both=0;both<=std::min(h[2].size(),target/2);++both){auto\
    \ one=target-2*both;if(one>h[1].size()||both+one>n/2)continue;auto zero=n/2-both-one;if(zero>h[0].size())continue;\n\
    \        std::array<std::size_t,3> need{zero,one,both};std::vector<std::size_t>\
    \ out;for(int j=0;j<3;++j)out.insert(out.end(),h[j].begin(),h[j].begin()+need[j]);return\
    \ out;}return {};\n}\ninline char minimum_last_survivor_after_mandatory_digit_swap_and_pop(std::string_view\
    \ s){\n    if(s.empty()||s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    nonempty digit word\");\n    return s.size()==2?s[1]:*std::min_element(s.begin(),s.end());\n\
    }\ninline std::optional<std::string> palindrome_after_every_letter_steps_exactly_once(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw\
    \ std::invalid_argument(\"lowercase\");\n    std::string w(s);for(std::size_t\
    \ i=0;i<w.size()/2+w.size()%2;++i){auto j=w.size()-1-i;bool seen=false;\n    \
    \    for(int sign:{-1,1}){int c=s[i]+sign;if(c<'a'||c>'z'||(c-s[j]!=1&&s[j]-c!=1))continue;w[i]=w[j]=char(c);seen=true;break;}if(!seen)return\
    \ {};}return w;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedWordBagsAndPrefixes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordBagsAndPrefixes.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <iterator>\n#include <limits>\n#include\
    \ <optional>\n#include <set>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\nnamespace eez::daily {\n\
    inline std::optional<std::string> realize_distinct_palindrome_prefix_counts(std::size_t\
    \ n,const std::vector<std::pair<std::size_t,std::size_t>>& checkpoints){\n   \
    \ if(checkpoints.size()>23)throw std::invalid_argument(\"at most 23 checkpoints\"\
    );\n    std::string s=std::string(\"abc\").substr(0,n);std::size_t known=s.size(),previous=0;int\
    \ next=3,filler=0;\n    for(auto [len,want]:checkpoints){if(len<=previous||len>n)throw\
    \ std::invalid_argument(\"strict prefix lengths in 1..n\");previous=len;\n   \
    \     if(len<=3){if(len!=want)return {};continue;}if(want<known||want-known>len-s.size())return\
    \ {};\n        if(want>known)s.append(want-known,char('a'+next++));\n        known=want;while(s.size()<len){s+=char('a'+filler);filler=(filler+1)%3;}}\n\
    \    while(s.size()<n){s+=char('a'+filler);filler=(filler+1)%3;}return s;\n}\n\
    inline std::uint64_t count_binary_factors_covered_by_nonsingle_palindromes(std::string_view\
    \ s,char x='A',char y='B'){\n    if(x==y)throw std::invalid_argument(\"distinct\
    \ letters\");\n    for(char c:s)if(c!=x&&c!=y)throw std::invalid_argument(\"binary\
    \ alphabet\");\n    using U=std::uint64_t;U n=s.size();if(!n)return 0;U a=n,b=n-1;if(n%2)b/=2;else\
    \ a/=2;if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error(\"pair\
    \ count\");\n    U total=a*b,prev=0;for(std::size_t i=0,j;i<s.size();i=j){for(j=i+1;j<s.size()&&s[j]==s[i];++j){}U\
    \ len=j-i;if(prev)total-=prev+len-1;prev=len;}return total;\n}\ninline std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest_factor_with_strictly_dominant_first_letter(std::string_view s,std::string_view\
    \ alphabet=\"abc\"){\n    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw\
    \ std::invalid_argument(\"three distinct letters\");\n    for(char c:s)if(alphabet.find(c)==s.npos)throw\
    \ std::invalid_argument(\"outside alphabet\");\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ best;\n    for(std::size_t i=0;i<s.size();++i){std::array<int,3> f{};for(std::size_t\
    \ j=0;j<std::min(s.size()-i,std::size_t(7));++j){++f[alphabet.find(s[i+j])];\n\
    \            if(j&&f[0]>std::max(f[1],f[2])&&(!best||j+1<best->second-best->first))best=std::pair{i,i+j+1};}}return\
    \ best;\n}\nstruct TwoLiteralPacking{std::size_t first,second;std::string word;};\n\
    inline TwoLiteralPacking maximize_two_literal_copies_by_bag_reordering(std::string_view\
    \ bag,std::string_view x,std::string_view y){\n    if(x.empty()||y.empty())throw\
    \ std::invalid_argument(\"nonempty words\");\n    using F=std::array<std::size_t,26>;auto\
    \ hist=[](std::string_view w){F f{};for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase\");++f[c-'a'];}return f;};\n    auto a=hist(bag),b=hist(x),c=hist(y);auto\
    \ fit=[](const F& f,const F& p){auto v=std::numeric_limits<std::size_t>::max();for(int\
    \ j=0;j<26;++j)if(p[j])v=std::min(v,f[j]/p[j]);return v;};\n    auto maxx=fit(a,b);std::size_t\
    \ bestx=0,besty=0;for(std::size_t i=0;i<=maxx;++i){auto r=a;for(int j=0;j<26;++j)r[j]-=i*b[j];auto\
    \ t=fit(r,c);if(i+t>bestx+besty){bestx=i;besty=t;}}\n    std::string w;w.reserve(bag.size());for(std::size_t\
    \ i=0;i<bestx;++i)w+=x;for(std::size_t j=0;j<besty;++j)w+=y;for(int j=0;j<26;++j)w.append(a[j]-bestx*b[j]-besty*c[j],char('a'+j));return\
    \ {bestx,besty,w};\n}\nstruct OppositeCasePairPlan{std::size_t pairs;std::vector<std::size_t>\
    \ flip;};\ninline OppositeCasePairPlan maximize_opposite_case_pairs_with_budget(std::string_view\
    \ s,std::size_t budget){\n    std::array<std::vector<std::size_t>,52> p;for(std::size_t\
    \ i=0;i<s.size();++i){auto c=s[i];if(c>='a'&&c<='z')p[c-'a'].push_back(i);else\
    \ if(c>='A'&&c<='Z')p[26+c-'A'].push_back(i);else throw std::invalid_argument(\"\
    ASCII letters\");}\n    OppositeCasePairPlan r{0,{}};for(int c=0;c<26;++c){auto\
    \ a=p[c].size(),b=p[c+26].size();r.pairs+=std::min(a,b);auto& v=a>b?p[c]:p[c+26];auto\
    \ k=std::min(budget,(std::max(a,b)-std::min(a,b))/2);\n        for(std::size_t\
    \ i=0;i<k;++i)r.flip.push_back(v[std::min(a,b)+2*i]);\n        budget-=k;r.pairs+=k;}return\
    \ r;\n}\nstruct LongestRepeatedPrefixStrip{struct Step{std::size_t first,last,copy_at;};std::vector<Step>\
    \ steps;std::size_t remaining_from;};\ninline LongestRepeatedPrefixStrip strip_longest_prefix_occurring_again(std::string_view\
    \ s){\n    SuffixIndex index(s);auto n=s.size();std::vector<std::size_t> length(n),copy(n);std::set<int>\
    \ ranks;\n    for(auto i=n;i-- >0;){auto [it,fresh]=ranks.insert(index.rank(int(i)));(void)fresh;auto\
    \ test=[&](int rank){auto p=index.suffix_array()[rank];auto l=std::size_t(index.lce(int(i),p));if(l>length[i]){length[i]=l;copy[i]=std::size_t(p);}};\n\
    \        if(it!=ranks.begin())test(*std::prev(it));\n        if(std::next(it)!=ranks.end())test(*std::next(it));}\n\
    \    LongestRepeatedPrefixStrip r{{},0};while(r.remaining_from<n&&length[r.remaining_from]){auto\
    \ l=r.remaining_from;r.remaining_from+=length[l];r.steps.push_back({l,r.remaining_from,copy[l]});}return\
    \ r;\n}\ninline std::optional<std::vector<std::string>> allocate_fixed_width_words_minimizing_rank(std::string\
    \ bag,std::size_t n,std::size_t width,std::size_t k){\n    if(!n||!width||!k||k>n)throw\
    \ std::invalid_argument(\"positive sizes and 1-based rank\");\n    if(bag.size()%n||bag.size()/n!=width)return\
    \ {};\n    std::sort(bag.begin(),bag.end(),[](char a,char b){return static_cast<unsigned\
    \ char>(a)<static_cast<unsigned char>(b);});\n    std::vector<std::string> w(n);std::size_t\
    \ at=0,start=0;\n    for(std::size_t col=0;col<width;++col){for(auto i=start;i<k;++i)w[i]+=bag[at++];while(start+1<k&&w[start][col]!=w[k-1][col])++start;}\n\
    \    for(auto& s:w){auto rem=width-s.size();s.append(bag,at,rem);at+=rem;}std::sort(w.begin(),w.end());return\
    \ w;\n}\ninline std::optional<std::vector<std::size_t>> equal_size_complementary_role_split(std::string_view\
    \ a,std::string_view b){\n    auto n=a.size();if(n!=b.size()||n%2)return {};std::array<std::vector<std::size_t>,3>\
    \ h;std::size_t target=0;\n    for(std::size_t i=0;i<n;++i){if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw\
    \ std::invalid_argument(\"two binary roles\");\n        h[(a[i]-'0')+(b[i]-'0')].push_back(i);target+=b[i]=='1';}\n\
    \    for(std::size_t both=0;both<=std::min(h[2].size(),target/2);++both){auto\
    \ one=target-2*both;if(one>h[1].size()||both+one>n/2)continue;auto zero=n/2-both-one;if(zero>h[0].size())continue;\n\
    \        std::array<std::size_t,3> need{zero,one,both};std::vector<std::size_t>\
    \ out;for(int j=0;j<3;++j)out.insert(out.end(),h[j].begin(),h[j].begin()+need[j]);return\
    \ out;}return {};\n}\ninline char minimum_last_survivor_after_mandatory_digit_swap_and_pop(std::string_view\
    \ s){\n    if(s.empty()||s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    nonempty digit word\");\n    return s.size()==2?s[1]:*std::min_element(s.begin(),s.end());\n\
    }\ninline std::optional<std::string> palindrome_after_every_letter_steps_exactly_once(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw\
    \ std::invalid_argument(\"lowercase\");\n    std::string w(s);for(std::size_t\
    \ i=0;i<w.size()/2+w.size()%2;++i){auto j=w.size()-1-i;bool seen=false;\n    \
    \    for(int sign:{-1,1}){int c=s[i]+sign;if(c<'a'||c>'z'||(c-s[j]!=1&&s[j]-c!=1))continue;w[i]=w[j]=char(c);seen=true;break;}if(!seen)return\
    \ {};}return w;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/ConstrainedWordBagsAndPrefixes.hpp
  requiredBy:
  - tests/sequence_text2_32.cpp
  - tests/sequence_text2_32_samples.cpp
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/ConstrainedWordBagsAndPrefixes.hpp
layout: document
title: "\u56DE\u6587\u63A5\u982D\u8F9E\u306E\u69CB\u6210\u30FB\u6587\u5B57\u306E\u914D\
  \u5206\u30FB\u6D88\u53BB\u3068\u751F\u5B58"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-prescribed-distinct-palindrome-counts-at-prefixes"></a>

## 複数の接頭辞で異なる回文の個数を指定して語を作る

長さと接頭辞長ごとの条件に対し、各指定接頭辞に含まれる相異なる非空回文部分文字列の数が指定値になる英小文字列を構成する。

- **API:** `realize_distinct_palindrome_prefix_counts(n,checkpoints)`。接頭辞長は昇順で1以上、条件数は23以下。
- **根拠:** 1字追加で増える回文は高々1個（最長の新回文接尾辞のより短い回文接尾辞はその接頭辞にも現れる）。長さ3以下の個数は長さ自身。以後、必要な増分だけ未使用字のランを足し、余分な長さはabcを巡回して埋める。新字ランの両脇は異なり、それを両側へまたぐ回文はない。
- **計算量:** $O(N+Q)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-count-binary-factors-with-all-positions-palindromically-covered"></a>

## 各位置が長さ2以上の回文に覆われる二進区間の数を求める

2種類の文字からなる語で、区間内の各位置がその区間に完全に含まれる長さ2以上の回文の一部になっている区間の数を求める。

- **API:** `count_binary_factors_covered_by_nonsingle_palindromes(s,x='A',y='B')`。区間全体が回文である必要はない。長さ2以上の全区間数がuint64に収まる場合。
- **根拠:** 同じ文字が続く位置は長さ2で覆える。内部の単独ランは両隣が同字で覆え、端の単独ランも3ラン以上あれば隣のラン全体をまたいで覆える。従って不適なのは2ランちょうどで片側が1字の場合だけ。各境界の左右ラン長 $a,b$ から $a+b-1$ 個を引く。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-shortest-ternary-factor-with-strict-dominant-designated-letter"></a>

## 指定字が他の各字より多い長さ2以上の最短区間を求める

3文字アルファベットの語で、第1字が残り2種類のそれぞれより厳密に多い長さ2以上の連続区間のうち、最短のものを求める。

- **API:** `shortest_factor_with_strictly_dominant_first_letter(s,alphabet="abc")`。アルファベットの3字は相異なる。最短が複数なら最左。
- **根拠:** 最短な適合区間の両端は指定字a。連続する2個のaだけで勝たないなら各間に同じ敵字が2個以上あるが、aが $p$ 個で全体が勝つなら敵は計 $2(p-1)$ 個以下。よって全ての間がbbまたはccで、両方が現れなければ勝てない。その切れ目に長さ7の解があるので7までの全窓で足りる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-reorder-bag-to-pack-two-fixed-literal-words"></a>

## 並べ替え後に二種類の指定語の非重複コピーを合計最多にする

文字在庫と固定の非空語 $X,Y$ に対し、全在庫を並べ替えて、互いに位置が重ならない $X,Y$ のコピーの個数を合計最大にする。

- **API:** `maximize_two_literal_copies_by_bag_reordering(bag,x,y)`。英小文字。どちらかのコピー数が0でもよい。
- **根拠:** $X$ の個数を固定すれば、残る各文字の在庫を $Y$ での必要数で割った最小が $Y$ の最大個数。全候補を試し、選んだ各コピーを並べてから余りを置けば達成する。
- **計算量:** $X$ の最大コピー数 $H$ に対し $O(N+|X|+|Y|+26H)$ 時間、完成語以外 $O(26)$ 空間。

<a id="text-maximize-opposite-case-pairs-by-case-changes"></a>

## 大文字小文字の変更予算内で対応する文字ペアを最多にする

大小英字列と予算に対し、予算以下の大小変換後に同じ字母の大文字と小文字を重複なく対応づけたペアの最大数を求める。

- **API:** `maximize_opposite_case_pairs_with_budget(s,budget)`。各変換は1位置の大文字小文字を交換する。
- **根拠:** 既存の異ケース同字は全て無料で組める。残りは各字母につき片側のケースだけなので、その2個につき1個のケースを変えるとさらに1ペアになり、それ以上は増えない。各字母の余剰に予算を配る。
- **計算量:** $O(N+26)$ 時間、$O(N+26)$ 空間。

<a id="text-repeatedly-strip-longest-prefix-found-later"></a>

## 後方にも現れる最長接頭辞を繰り返し消す全手順を求める

現在語の先頭と、その後方の任意位置から始まる語で一致する最長の非空部分を先頭から消す。消せなくなるまでの各消去と一致先を求める。

- **API:** `strip_longest_prefix_occurring_again(s)`。後方コピーと消す接頭辞が重なってよい。
- **根拠:** 元の各開始位置を右から処理し、後に始まる接尾辞の順位を集合で管理。辞書順で最も長く接頭辞が一致する候補は直前直後の順位のいずれかで、SuffixIndexで比較できる。その長さだけ開始点を跳ばして手順を復元する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。基盤SuffixIndexの添字範囲に従う。

<a id="text-allocate-equal-width-words-minimizing-order-statistic"></a>

## 文字在庫を等幅の複数語に分け、指定順位の語を最小にする

全ての文字を幅 $L$ の $N$ 語に分配し、完成語を整列した際の第 $K$ 語が辞書順最小になる割当を求める。

- **API:** `allocate_fixed_width_words_minimizing_rank(bag,n,width,k)`。$K$ は1始まり。語数と幅は正。
- **根拠:** 上位K語の最大を最小化すればよい。既に接頭辞が第K語より小さい行の残りは後回しにできる。第K語とまだ同じ接頭辞を持つ行にのみ、各列で未使用の最小字群を昇順に配ると次の第K語の字が最小になり、同点行数も最小になる。残りの枠を埋めて整列する。
- **計算量:** 総文字数 $V=NL$ として $O(V\log V)$ 時間、$O(V+N)$ 空間。

<a id="text-split-two-role-bit-columns-into-complementary-balanced-halves"></a>

## 二つの役割ビット列から、互いに補集合の等人数組で件数をそろえる

2本の同長ビット列で、ちょうど半数の添字を選ぶ。選択側の第1列の1数が非選択側の第2列の1数に等しい選び方を求める。

- **API:** `equal_size_complementary_role_split(a,b)`。各添字を選ぶか否かは両ビット列で共通。元長が奇数なら不可能。
- **根拠:** 条件を移項すると、選択側の2列の1数の和は第2列の全1数に等しい。各位置の重みは0・1・2。選ぶ重み2の個数を試せば重み1・0の個数も決まり、在庫内なら該当添字を取り出せる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-minimize-last-survivor-mandatory-digit-swap-then-pop"></a>

## 必ず異なる2桁を交換して末尾を落とす操作で最後の1桁を最小化する

十進語で、2桁以上ある間は異なる2位置を必ず交換した後に末尾を1桁削除する。最後の1桁として得られる最小値を求める。

- **API:** `minimum_last_survivor_after_mandatory_digit_swap_and_pop(s)`。空語不可。桁値が同じ位置同士の交換は許す。
- **根拠:** 初めから2桁なら強制交換で元の後ろの桁しか残らない。3桁以上なら最小桁を2番目に置き、以降も2番目以外の2位置を交換して守れる。最後の強制交換で最小桁が先頭に来て残る。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-palindrome-via-exact-single-alphabet-step-everywhere"></a>

## 全ての文字をちょうど1段だけ動かして回文を作る

各英小文字をアルファベットで一つ前または一つ後の文字へ必ず変える。全文が回文になる変更があれば一例を求める。

- **API:** `palindrome_after_every_letter_steps_exactly_once(s)`。aとzの端で循環しない。奇数長の中央も必ず変える。
- **根拠:** 鏡位置の2字が同じ値になるにはそれぞれの移動先候補の共通部分が必要十分。各鏡位置対は他の対と独立なので、各対で共通の文字を一つずつ選べばよい。
- **計算量:** $O(N)$ 時間、答えの語以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/ConstrainedWordBagsAndPrefixes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(realize_distinct_palindrome_prefix_counts(4,{std::pair{3u,3u},std::pair{4u,3u}}));
    assert(count_binary_factors_covered_by_nonsingle_palindromes("AABBB")==6);
    assert(shortest_factor_with_strictly_dominant_first_letter("abbacca")->second==7);
    auto p=maximize_two_literal_copies_by_bag_reordering("abbbaaccca","ab","aca");
    assert(p.first+p.second==3);
    assert(maximize_opposite_case_pairs_with_budget("aaBB",1).pairs==1);
    assert(strip_longest_prefix_occurring_again("abcabdc").remaining_from==3);
    assert((*allocate_fixed_width_words_minimizing_rank("abcdef",3,2,2))[1]=="bc");
    assert(equal_size_complementary_role_split("0011","0101"));
    assert(minimum_last_survivor_after_mandatory_digit_swap_and_pop("12")=='2');
    assert(palindrome_after_every_letter_steps_exactly_once("ac")=="bb");
}
~~~
