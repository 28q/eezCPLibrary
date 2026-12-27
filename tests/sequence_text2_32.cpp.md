---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ConstrainedWordBagsAndPrefixes.hpp
    title: "\u56DE\u6587\u63A5\u982D\u8F9E\u306E\u69CB\u6210\u30FB\u6587\u5B57\u306E\
      \u914D\u5206\u30FB\u6D88\u53BB\u3068\u751F\u5B58"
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
    \ {};}return w;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_32.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n\
    using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;\n\
    template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static std::vector<Z> profile(const S& s){std::set<S> seen;std::vector<Z> p;for(Z\
    \ r=1;r<=s.size();++r){for(Z l=0;l<r;++l){auto w=s.substr(l,r-l);if(pal(w))seen.insert(w);}p.push_back(seen.size());}return\
    \ p;}\nstatic void one(){for(Z n=1;n<=6;++n){std::set<std::vector<Z>> profiles;words(\"\
    abcd\",int(n),[&](S s){if(s.size()==n)profiles.insert(profile(s));});\n      \
    \  for(unsigned m=0;m<(1u<<n);++m){std::vector<std::pair<Z,Z>> q;Z last=0;std::vector<Z>\
    \ expected;for(Z i=0;i<n;++i){last+=(m>>i)&1;q.emplace_back(i+1,last);expected.push_back(last);}\n\
    \            auto got=realize_distinct_palindrome_prefix_counts(n,q);assert(bool(got)==bool(profiles.count(expected)));if(got)assert(profile(*got)==expected);++checks;}}\n\
    \    words(\"AB\",8,[](S s){std::uint64_t total=0;for(Z l=0;l<s.size();++l)for(Z\
    \ r=l+1;r<=s.size();++r){std::set<Z> covered;for(Z i=l;i<r;++i)for(Z j=i+2;j<=r;++j)if(pal(s.substr(i,j-i)))for(Z\
    \ k=i;k<j;++k)covered.insert(k);total+=covered.size()==r-l;}\n        assert(count_binary_factors_covered_by_nonsingle_palindromes(s)==total);++checks;});\n\
    \    words(\"abc\",8,[](S s){std::optional<std::pair<Z,Z>> best;for(Z l=0;l<s.size();++l)for(Z\
    \ r=l+2;r<=s.size();++r){auto w=s.substr(l,r-l);auto a=std::count(w.begin(),w.end(),'a');if(a>std::count(w.begin(),w.end(),'b')&&a>std::count(w.begin(),w.end(),'c')&&(!best||r-l<best->second-best->first))best=std::pair{l,r};}\n\
    \        assert(shortest_factor_with_strictly_dominant_first_letter(s)==best);++checks;});\n\
    \    std::mt19937 g(32);for(int z=0;z<500;++z){S bag,x,y;int n=g()%7,l=1+g()%3,k=1+g()%3;while(n--)bag+=char('a'+g()%2);while(l--)x+=char('a'+g()%2);while(k--)y+=char('a'+g()%2);\n\
    \        auto p=maximize_two_literal_copies_by_bag_reordering(bag,x,y);S v=p.word,w=bag;std::sort(v.begin(),v.end());std::sort(w.begin(),w.end());assert(v==w);Z\
    \ best=0;do{std::vector<Z>d(w.size()+1);for(Z i=w.size();i-- >0;){d[i]=d[i+1];for(auto&\
    \ t:{x,y})if(w.compare(i,t.size(),t)==0)d[i]=std::max(d[i],1+d[i+t.size()]);}best=std::max(best,d[0]);}while(std::next_permutation(w.begin(),w.end()));\n\
    \        assert(p.first+p.second==best);++checks;}\n    words(\"abAB\",5,[](S\
    \ s){for(Z k=0;k<=3;++k){auto score=[](const S& w){Z n=0;for(char c:{'a','b'})n+=std::min(std::count(w.begin(),w.end(),c),std::count(w.begin(),w.end(),char(c-'a'+'A')));return\
    \ n;};Z best=0;\n        for(unsigned m=0;m<(1u<<s.size());++m){Z used=0;auto\
    \ w=s;for(Z j=0;j<s.size();++j)if(m&(1u<<j)){++used;w[j]=w[j]>='a'?char(w[j]-'a'+'A'):char(w[j]-'A'+'a');}if(used<=k)best=std::max(best,score(w));}auto\
    \ p=maximize_opposite_case_pairs_with_budget(s,k);auto w=s;for(auto j:p.flip)w[j]=w[j]>='a'?char(w[j]-'a'+'A'):char(w[j]-'A'+'a');assert(p.flip.size()<=k&&p.pairs==best&&score(w)==best);++checks;}});\n\
    }\nstatic void two(){words(\"abc\",7,[](S s){auto p=strip_longest_prefix_occurring_again(s);Z\
    \ at=0,count=0;while(at<s.size()){Z best=0;for(Z j=at+1;j<s.size();++j){Z k=0;while(j+k<s.size()&&s[at+k]==s[j+k])++k;best=std::max(best,k);}if(!best)break;\n\
    \            auto [l,r,j]=p.steps.at(count++);assert(l==at&&r==at+best&&j>at&&s.substr(at,best)==s.substr(j,best));at+=best;}assert(p.remaining_from==at&&p.steps.size()==count);++checks;});\n\
    \    for(Z n=1;n<=4;++n)for(Z w=1;n*w<=8;++w)words(\"abc\",int(n*w),[&](S bag){if(bag.size()!=n*w||!std::is_sorted(bag.begin(),bag.end()))return;std::vector<std::optional<S>>\
    \ best(n);\n        auto copy=bag;do{std::vector<S> part;for(Z i=0;i<n;++i)part.push_back(copy.substr(i*w,w));std::sort(part.begin(),part.end());for(Z\
    \ i=0;i<n;++i)if(!best[i]||part[i]<*best[i])best[i]=part[i];}while(std::next_permutation(copy.begin(),copy.end()));\n\
    \        for(Z k=1;k<=n;++k){auto p=allocate_fixed_width_words_minimizing_rank(bag,n,w,k);auto\
    \ sorted=*p;std::sort(sorted.begin(),sorted.end());S letters;for(auto& v:*p){assert(v.size()==w);letters+=v;}std::sort(letters.begin(),letters.end());assert(*p==sorted&&letters==bag&&(*p)[k-1]==*best[k-1]);++checks;}});\n\
    \    for(int n=0;n<=6;n+=2){words(\"01\",n,[&](S a){if(a.size()!=Z(n))return;words(\"\
    01\",n,[&](S b){if(a.size()!=b.size())return;bool yes=false;for(unsigned m=0;m<(1u<<n);++m){Z\
    \ x=0,y=0,h=0;for(int j=0;j<n;++j)if(m&(1u<<j)){++h;x+=a[j]=='1';}else y+=b[j]=='1';yes|=x==y&&2*h==a.size();}\n\
    \                auto p=equal_size_complementary_role_split(a,b);assert(bool(p)==yes);if(p){std::set<Z>\
    \ which(p->begin(),p->end());Z x=0,y=0;for(int j=0;j<n;++j){if(which.count(j))x+=a[j]=='1';else\
    \ y+=b[j]=='1';}assert(x==y&&which.size()*2==a.size());}++checks;});});}\n   \
    \ std::map<S,char> cache;auto go=[&](auto&& self,S s)->char{if(s.size()==1)return\
    \ s[0];if(cache.count(s))return cache.at(s);char best='9';for(Z i=0;i<s.size();++i)for(Z\
    \ j=i+1;j<s.size();++j){auto w=s;std::swap(w[i],w[j]);w.pop_back();best=std::min(best,self(self,w));}cache[s]=best;return\
    \ best;};\n    words(\"123\",5,[&](S s){if(!s.empty()){assert(go(go,s)==minimum_last_survivor_after_mandatory_digit_swap_and_pop(s));++checks;}});\n\
    \    words(\"abcxyz\",4,[](S s){bool yes=false;auto f=[&](auto&& self,S w,Z i)->void{if(i==w.size()){yes|=pal(w);return;}for(int\
    \ c:{int(s[i])-1,int(s[i])+1})if(c>='a'&&c<='z'){w[i]=char(c);self(self,w,i+1);}};f(f,s,0);\n\
    \        auto p=palindrome_after_every_letter_steps_exactly_once(s);assert(bool(p)==yes);if(p){assert(pal(*p));for(Z\
    \ i=0;i<s.size();++i)assert((*p)[i]-s[i]==1||s[i]-(*p)[i]==1);}++checks;});\n\
    }\nint main(){one();two();std::cout<<checks<<\" independent checks\\n\";}\n"
  code: "#include \"../daily/string/ConstrainedWordBagsAndPrefixes.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using Z=std::size_t;static Z checks;\ntemplate<class\
    \ F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static std::vector<Z> profile(const S& s){std::set<S> seen;std::vector<Z> p;for(Z\
    \ r=1;r<=s.size();++r){for(Z l=0;l<r;++l){auto w=s.substr(l,r-l);if(pal(w))seen.insert(w);}p.push_back(seen.size());}return\
    \ p;}\nstatic void one(){for(Z n=1;n<=6;++n){std::set<std::vector<Z>> profiles;words(\"\
    abcd\",int(n),[&](S s){if(s.size()==n)profiles.insert(profile(s));});\n      \
    \  for(unsigned m=0;m<(1u<<n);++m){std::vector<std::pair<Z,Z>> q;Z last=0;std::vector<Z>\
    \ expected;for(Z i=0;i<n;++i){last+=(m>>i)&1;q.emplace_back(i+1,last);expected.push_back(last);}\n\
    \            auto got=realize_distinct_palindrome_prefix_counts(n,q);assert(bool(got)==bool(profiles.count(expected)));if(got)assert(profile(*got)==expected);++checks;}}\n\
    \    words(\"AB\",8,[](S s){std::uint64_t total=0;for(Z l=0;l<s.size();++l)for(Z\
    \ r=l+1;r<=s.size();++r){std::set<Z> covered;for(Z i=l;i<r;++i)for(Z j=i+2;j<=r;++j)if(pal(s.substr(i,j-i)))for(Z\
    \ k=i;k<j;++k)covered.insert(k);total+=covered.size()==r-l;}\n        assert(count_binary_factors_covered_by_nonsingle_palindromes(s)==total);++checks;});\n\
    \    words(\"abc\",8,[](S s){std::optional<std::pair<Z,Z>> best;for(Z l=0;l<s.size();++l)for(Z\
    \ r=l+2;r<=s.size();++r){auto w=s.substr(l,r-l);auto a=std::count(w.begin(),w.end(),'a');if(a>std::count(w.begin(),w.end(),'b')&&a>std::count(w.begin(),w.end(),'c')&&(!best||r-l<best->second-best->first))best=std::pair{l,r};}\n\
    \        assert(shortest_factor_with_strictly_dominant_first_letter(s)==best);++checks;});\n\
    \    std::mt19937 g(32);for(int z=0;z<500;++z){S bag,x,y;int n=g()%7,l=1+g()%3,k=1+g()%3;while(n--)bag+=char('a'+g()%2);while(l--)x+=char('a'+g()%2);while(k--)y+=char('a'+g()%2);\n\
    \        auto p=maximize_two_literal_copies_by_bag_reordering(bag,x,y);S v=p.word,w=bag;std::sort(v.begin(),v.end());std::sort(w.begin(),w.end());assert(v==w);Z\
    \ best=0;do{std::vector<Z>d(w.size()+1);for(Z i=w.size();i-- >0;){d[i]=d[i+1];for(auto&\
    \ t:{x,y})if(w.compare(i,t.size(),t)==0)d[i]=std::max(d[i],1+d[i+t.size()]);}best=std::max(best,d[0]);}while(std::next_permutation(w.begin(),w.end()));\n\
    \        assert(p.first+p.second==best);++checks;}\n    words(\"abAB\",5,[](S\
    \ s){for(Z k=0;k<=3;++k){auto score=[](const S& w){Z n=0;for(char c:{'a','b'})n+=std::min(std::count(w.begin(),w.end(),c),std::count(w.begin(),w.end(),char(c-'a'+'A')));return\
    \ n;};Z best=0;\n        for(unsigned m=0;m<(1u<<s.size());++m){Z used=0;auto\
    \ w=s;for(Z j=0;j<s.size();++j)if(m&(1u<<j)){++used;w[j]=w[j]>='a'?char(w[j]-'a'+'A'):char(w[j]-'A'+'a');}if(used<=k)best=std::max(best,score(w));}auto\
    \ p=maximize_opposite_case_pairs_with_budget(s,k);auto w=s;for(auto j:p.flip)w[j]=w[j]>='a'?char(w[j]-'a'+'A'):char(w[j]-'A'+'a');assert(p.flip.size()<=k&&p.pairs==best&&score(w)==best);++checks;}});\n\
    }\nstatic void two(){words(\"abc\",7,[](S s){auto p=strip_longest_prefix_occurring_again(s);Z\
    \ at=0,count=0;while(at<s.size()){Z best=0;for(Z j=at+1;j<s.size();++j){Z k=0;while(j+k<s.size()&&s[at+k]==s[j+k])++k;best=std::max(best,k);}if(!best)break;\n\
    \            auto [l,r,j]=p.steps.at(count++);assert(l==at&&r==at+best&&j>at&&s.substr(at,best)==s.substr(j,best));at+=best;}assert(p.remaining_from==at&&p.steps.size()==count);++checks;});\n\
    \    for(Z n=1;n<=4;++n)for(Z w=1;n*w<=8;++w)words(\"abc\",int(n*w),[&](S bag){if(bag.size()!=n*w||!std::is_sorted(bag.begin(),bag.end()))return;std::vector<std::optional<S>>\
    \ best(n);\n        auto copy=bag;do{std::vector<S> part;for(Z i=0;i<n;++i)part.push_back(copy.substr(i*w,w));std::sort(part.begin(),part.end());for(Z\
    \ i=0;i<n;++i)if(!best[i]||part[i]<*best[i])best[i]=part[i];}while(std::next_permutation(copy.begin(),copy.end()));\n\
    \        for(Z k=1;k<=n;++k){auto p=allocate_fixed_width_words_minimizing_rank(bag,n,w,k);auto\
    \ sorted=*p;std::sort(sorted.begin(),sorted.end());S letters;for(auto& v:*p){assert(v.size()==w);letters+=v;}std::sort(letters.begin(),letters.end());assert(*p==sorted&&letters==bag&&(*p)[k-1]==*best[k-1]);++checks;}});\n\
    \    for(int n=0;n<=6;n+=2){words(\"01\",n,[&](S a){if(a.size()!=Z(n))return;words(\"\
    01\",n,[&](S b){if(a.size()!=b.size())return;bool yes=false;for(unsigned m=0;m<(1u<<n);++m){Z\
    \ x=0,y=0,h=0;for(int j=0;j<n;++j)if(m&(1u<<j)){++h;x+=a[j]=='1';}else y+=b[j]=='1';yes|=x==y&&2*h==a.size();}\n\
    \                auto p=equal_size_complementary_role_split(a,b);assert(bool(p)==yes);if(p){std::set<Z>\
    \ which(p->begin(),p->end());Z x=0,y=0;for(int j=0;j<n;++j){if(which.count(j))x+=a[j]=='1';else\
    \ y+=b[j]=='1';}assert(x==y&&which.size()*2==a.size());}++checks;});});}\n   \
    \ std::map<S,char> cache;auto go=[&](auto&& self,S s)->char{if(s.size()==1)return\
    \ s[0];if(cache.count(s))return cache.at(s);char best='9';for(Z i=0;i<s.size();++i)for(Z\
    \ j=i+1;j<s.size();++j){auto w=s;std::swap(w[i],w[j]);w.pop_back();best=std::min(best,self(self,w));}cache[s]=best;return\
    \ best;};\n    words(\"123\",5,[&](S s){if(!s.empty()){assert(go(go,s)==minimum_last_survivor_after_mandatory_digit_swap_and_pop(s));++checks;}});\n\
    \    words(\"abcxyz\",4,[](S s){bool yes=false;auto f=[&](auto&& self,S w,Z i)->void{if(i==w.size()){yes|=pal(w);return;}for(int\
    \ c:{int(s[i])-1,int(s[i])+1})if(c>='a'&&c<='z'){w[i]=char(c);self(self,w,i+1);}};f(f,s,0);\n\
    \        auto p=palindrome_after_every_letter_steps_exactly_once(s);assert(bool(p)==yes);if(p){assert(pal(*p));for(Z\
    \ i=0;i<s.size();++i)assert((*p)[i]-s[i]==1||s[i]-(*p)[i]==1);}++checks;});\n\
    }\nint main(){one();two();std::cout<<checks<<\" independent checks\\n\";}\n"
  dependsOn:
  - daily/string/ConstrainedWordBagsAndPrefixes.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/sequence_text2_32.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_32.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_32.cpp
- /library/tests/sequence_text2_32.cpp.html
title: tests/sequence_text2_32.cpp
---
