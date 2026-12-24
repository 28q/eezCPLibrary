---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BracketEditOperations.hpp
    title: "\u62EC\u5F27\u306E\u633F\u5165\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u6D88\
      \u53BB"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PalindromeEditOperations.hpp
    title: "\u56DE\u6587\u3078\u5909\u63DB\u3059\u308B\u56FA\u5B9A\u64CD\u4F5C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BracketEditOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BracketEditOperations.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct BracketSlides {std::size_t\
    \ swaps=0; std::vector<std::pair<std::size_t,std::size_t>> left_moves;};\n// Pull\
    \ '(' at from to position to via consecutive adjacent swaps. Indices are current.\n\
    inline std::optional<BracketSlides> balance_bracket_slides(std::string_view s)\
    \ {\n    BracketSlides out;std::size_t opens=0;\n    for(std::size_t i=0;i<s.size();++i)\
    \ {\n        if(s[i]==')')continue;\n        if(s[i]!='(')return std::nullopt;\n\
    \        if(opens<s.size()/2 && i>2*opens){\n            auto to=2*opens,d=i-to;\n\
    \            if(d>std::numeric_limits<std::size_t>::max()-out.swaps)throw std::overflow_error(\"\
    bracket swaps\");\n            out.swaps+=d;out.left_moves.emplace_back(i,to);\n\
    \        }\n        ++opens;\n    }\n    if(s.size()%2||opens!=s.size()/2)return\
    \ std::nullopt;\n    return out;\n}\n// Complete a word on (),[],{} with the fewest\
    \ insertions; original bytes remain a subsequence.\ninline std::optional<std::string>\
    \ typed_bracket_insertions(std::string_view s,std::size_t max_n=300) {\n    auto\
    \ open=[](char c){return c=='('||c=='['||c=='{';};\n    auto mate=[](char c){switch(c){case\
    \ '(':return ')';case '[':return ']';case '{':return '}';case ')':return '(';case\
    \ ']':return '[';default:return '{';}};\n    for(auto c:s)if(!open(c)&&c!=')'&&c!=']'&&c!='}')return\
    \ std::nullopt;\n    auto n=s.size();if(n>max_n || n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"typed bracket limit\");\n    std::vector<std::vector<std::size_t>>\
    \ d(n+1,std::vector<std::size_t>(n+1)),k=d;\n    for(std::size_t l=n;l--;)for(auto\
    \ r=l+1;r<=n;++r){\n        d[l][r]=1+d[l+1][r];k[l][r]=r;\n        if(open(s[l]))for(auto\
    \ j=l+1;j<r;++j)if(s[j]==mate(s[l])&&d[l+1][j]+d[j+1][r]<d[l][r]){\n         \
    \   d[l][r]=d[l+1][j]+d[j+1][r];k[l][r]=j;\n        }\n    }\n    std::string\
    \ out;\n    auto emit=[&](auto&& self,std::size_t l,std::size_t r)->void{\n  \
    \      if(l==r)return;\n        auto j=k[l][r];if(j==r){if(open(s[l])){out+=s[l];out+=mate(s[l]);}else{out+=mate(s[l]);out+=s[l];}self(self,l+1,r);}\n\
    \        else{out+=s[l];self(self,l+1,j);out+=s[j];self(self,j+1,r);}\n    };emit(emit,0,n);return\
    \ out;\n}\n// '*' may vanish or become either one bracket. Return actions per\
    \ original byte;\n// '.' denotes an unused wildcard. Minimize the number of nonempty\
    \ wildcard choices.\ninline std::optional<std::string> nullable_bracket_stars(std::string_view\
    \ s) {\n    std::vector<std::size_t> opens,stars;std::string out(s);\n    for(std::size_t\
    \ i=0;i<s.size();++i) {\n        if(s[i]=='(')opens.push_back(i);\n        else\
    \ if(s[i]=='*'){stars.push_back(i);out[i]='.';}\n        else if(s[i]==')'){\n\
    \            if(!opens.empty())opens.pop_back();\n            else if(!stars.empty()){out[stars.back()]='(';stars.pop_back();}\n\
    \            else return std::nullopt;\n        } else return std::nullopt;\n\
    \    }\n    while(!opens.empty()){if(stars.empty()||stars.back()<opens.back())return\
    \ std::nullopt;\n        out[stars.back()]=')';opens.pop_back();stars.pop_back();}\n\
    \    return out;\n}\n// Repeatedly erase an ADJACENT \"()\" from P until reaching\
    \ Q (which need not be balanced).\n// Returns disjoint originally balanced blocks.\
    \ Postorder erasure of each realizes the plan.\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ adjacent_bracket_pair_erases(\n        std::string_view p,std::string_view q,std::size_t\
    \ cell_limit=20'000'000) {\n    if(p.find_first_not_of(\"()\")!=p.npos || q.find_first_not_of(\"\
    ()\")!=q.npos || q.size()>p.size()||(p.size()-q.size())%2)return std::nullopt;\n\
    \    if(p==q)return std::vector<std::pair<std::size_t,std::size_t>>{};\n    const\
    \ auto n=p.size(),m=q.size();\n    if(n==std::numeric_limits<std::size_t>::max()\
    \ || (n+1)>cell_limit/(m+1))throw std::length_error(\"bracket erase cell limit\"\
    );\n    std::vector<std::size_t> st,after(n);\n    for(std::size_t i=0;i<n;++i)if(p[i]=='(')st.push_back(i);else\
    \ if(!st.empty()){after[st.back()]=i+1;st.pop_back();}\n    std::vector<char>\
    \ go((n+1)*(m+1));go[n*(m+1)+m]='.';\n    for(auto i=n;i--;)for(std::size_t j=0;j<=m;++j){\n\
    \        if(j<m&&p[i]==q[j]&&go[(i+1)*(m+1)+j+1])go[i*(m+1)+j]='k';\n        else\
    \ if(after[i]&&go[after[i]*(m+1)+j])go[i*(m+1)+j]='e';\n    }\n    if(!go[0])return\
    \ std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n  \
    \  for(std::size_t i=0,j=0;i<n;)if(go[i*(m+1)+j]=='k'){++i;++j;}else{out.emplace_back(i,after[i]);i=after[i];}\n\
    \    return out;\n}\nstruct BracketInsertion {std::size_t before; char byte; std::size_t\
    \ count;};\n// Each '(' owns a CONSECUTIVE group of k ')' bytes. Insertions restore\
    \ nesting.\n// Runs are inserted before the indicated ORIGINAL index (n means\
    \ append).\ninline std::optional<std::vector<BracketInsertion>> closing_group_insertions(std::string_view\
    \ s,std::size_t k) {\n    if(!k || s.find_first_not_of(\"()\")!=s.npos)return\
    \ std::nullopt;\n    std::vector<BracketInsertion> out;std::size_t depth=0,partial=0;\n\
    \    for(std::size_t i=0;i<s.size();++i) {\n        if(s[i]=='(') {\n        \
    \    if(partial){out.push_back({i,')',k-partial});partial=0;--depth;}\n      \
    \      ++depth;\n        }else{\n            if(!depth){out.push_back({i,'(',1});depth=1;}\n\
    \            if(++partial==k){partial=0;--depth;}\n        }\n    }\n    if(partial){out.push_back({s.size(),')',k-partial});--depth;}\n\
    \    // Split extremely long tails into chunks whose counts fit size_t.\n    const\
    \ auto groups=std::numeric_limits<std::size_t>::max()/k;\n    while(depth){auto\
    \ t=std::min(depth,groups);out.push_back({s.size(),')',t*k});depth-=t;}\n    return\
    \ out;\n}\n} // namespace eez::daily\n#line 2 \"daily/string/PalindromeEditOperations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeEditOperations.hpp.html\n\
    #line 4 \"daily/string/PalindromeEditOperations.hpp\"\n#include <array>\n#line\
    \ 7 \"daily/string/PalindromeEditOperations.hpp\"\n#include <numeric>\n#line 2\
    \ \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #line 4 \"daily/string/Manacher.hpp\"\n#include <cassert>\n#line 8 \"daily/string/Manacher.hpp\"\
    \n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t> odd_,\
    \ even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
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
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 15 \"daily/string/PalindromeEditOperations.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct MonoPalindromeErase { unsigned char byte=0;std::vector<std::size_t>\
    \ erased; };\n// Choose ONE literal byte; only occurrences of that byte may be\
    \ deleted.\ninline std::optional<MonoPalindromeErase> mono_palindrome_erase(std::string_view\
    \ s) {\n    auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;\n\
    \    if(h==n/2)return MonoPalindromeErase{};\n    std::optional<MonoPalindromeErase>\
    \ best;\n    for(unsigned char c:{static_cast<unsigned char>(s[h]),static_cast<unsigned\
    \ char>(s[n-1-h])}){\n        MonoPalindromeErase out{c,{}};std::size_t l=0,r=n;\n\
    \        while(r-l>1) {\n            if(s[l]==s[r-1]){++l;--r;}\n            else\
    \ if(static_cast<unsigned char>(s[l])==c)out.erased.push_back(l++);\n        \
    \    else if(static_cast<unsigned char>(s[r-1])==c)out.erased.push_back(--r);\n\
    \            else break;\n        }\n        if(r-l<=1 && (!best||out.erased.size()<best->erased.size()))best=std::move(out);\n\
    \    }\n    return best;\n}\n// Erase any nonempty contiguous palindrome; count\
    \ the fewest erasures to empty.\ninline std::size_t palindrome_block_erases(std::string_view\
    \ s,std::size_t max_n=400){\n    auto n=s.size();if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"palindrome erase limit\");\n    std::vector<std::vector<std::size_t>>\
    \ d(n+1,std::vector<std::size_t>(n+1));\n    for(auto l=n;l--;)for(auto r=l+1;r<=n;++r){d[l][r]=1+d[l+1][r];\n\
    \        for(auto j=l+1;j<r;++j)if(s[l]==s[j])d[l][r]=std::min(d[l][r],std::max<std::size_t>(1,d[l+1][j])+d[j+1][r]);\n\
    \    }\n    return d[0][n];\n}\nstruct PalindromeParts {std::size_t changes;std::string\
    \ word;std::vector<std::size_t> ends;};\n// Fewest byte substitutions producing\
    \ EXACTLY k nonempty palindromic pieces.\ninline std::optional<PalindromeParts>\
    \ substitute_palindrome_parts(std::string_view s,std::size_t k,std::size_t max_n=360)\
    \ {\n    const auto n=s.size();if(!k||k>n){if(!n&&!k)return PalindromeParts{};return\
    \ std::nullopt;}\n    if(n>max_n||n==std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"palindrome partition limit\");\n    std::vector<std::vector<std::size_t>>\
    \ change(n+1,std::vector<std::size_t>(n+1));\n    for(std::size_t l=n;l--;)for(auto\
    \ r=l+2;r<=n;++r)change[l][r]=change[l+1][r-1]+(s[l]!=s[r-1]);\n    std::vector<std::vector<std::size_t>>\
    \ prev(k+1,std::vector<std::size_t>(n+1));\n    std::vector<std::size_t> d(n+1,n);d[0]=0;\n\
    \    for(std::size_t t=1;t<=k;t++){std::vector<std::size_t> nd(n+1,n);\n     \
    \   for(auto r=t;r<=n;++r)for(auto l=t-1;l<r;++l)if(d[l]<n&&d[l]+change[l][r]<nd[r]){nd[r]=d[l]+change[l][r];prev[t][r]=l;}\n\
    \        d.swap(nd);\n    }\n    PalindromeParts out{d[n],std::string(s),std::vector<std::size_t>(k)};\n\
    \    for(auto r=n,t=k;t;--t){const auto l=prev[t][r];out.ends[t-1]=r;\n      \
    \  for(std::size_t j=0;j<(r-l)/2;j++)out.word[r-1-j]=out.word[l+j];\n        r=l;\n\
    \    }return out;\n}\n// Delete one shortest [l,r) so the others, WITHOUT reordering,\
    \ read as a palindrome.\ninline std::pair<std::size_t,std::size_t> palindrome_gap_erase(std::string_view\
    \ s) {\n    const auto n=s.size();std::size_t h=0;while(h<n/2&&s[h]==s[n-1-h])++h;\n\
    \    if(h==n/2)return {0,0};\n    Manacher pal(s);std::pair<std::size_t,std::size_t>\
    \ best{0,n};\n    auto take=[&](std::size_t l,std::size_t r){if(r-l<best.second-best.first)best={l,r};};\n\
    \    auto check=[&](std::size_t a,std::size_t b){\n        // The untouched inner\
    \ palindrome is [a,b); compare its center against the original center.\n     \
    \   if(a<=n-b && a<=h)take(b,n-a);\n        if(n-b<=a && n-b<=h)take(n-b,a);\n\
    \    };\n    for(std::size_t i=0;i<n;i++){auto u=pal.odd()[i],v=pal.even()[i];check(i-(u-1),i+u);check(i-v,i+v);}\n\
    \    return best;\n}\n// Merge all occurrences of x into y in one move; goal is\
    \ ANY palindrome.\ninline std::vector<std::pair<unsigned char,unsigned char>>\
    \ palindrome_letter_merges(std::string_view s){\n    std::array<unsigned,256>\
    \ par;std::iota(par.begin(),par.end(),0u);\n    auto root=[&](unsigned c){while(par[c]!=c){par[c]=par[par[c]];c=par[c];}return\
    \ c;};\n    std::vector<std::pair<unsigned char,unsigned char>> out;\n    for(std::size_t\
    \ i=0;i<s.size()/2;i++){\n        auto a=root(static_cast<unsigned char>(s[i])),b=root(static_cast<unsigned\
    \ char>(s[s.size()-1-i]));\n        if(a!=b){auto hi=std::max(a,b),lo=std::min(a,b);par[hi]=lo;\n\
    \            out.emplace_back(static_cast<unsigned char>(hi),static_cast<unsigned\
    \ char>(lo));}\n    }return out;\n}\n} // namespace eez::daily\n#line 4 \"tests/fixed_string_operations_03.cpp\"\
    \n#include <iostream>\n#include <map>\n#include <queue>\n#include <set>\nusing\
    \ namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(auto\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nbool sub(const S& a,const S& s){Z j=0;for(char c:s)if(j<a.size()&&a[j]==c)j++;return\
    \ j==a.size();}\nbool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    bool balanced(const S& s){S st;for(auto c:s){if(c=='('||c=='['||c=='{')st+=c;else{\n\
    \    if(st.empty())return false;\n    char a=st.back();st.pop_back();if(!((a=='('&&c==')')||(a=='['&&c==']')||(a=='{'&&c=='}')))return\
    \ false;\n}}return st.empty();}\ntemplate<class Edges> std::map<S,Z> graph(S p,Edges\
    \ edges){std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);\n while(!todo.empty()){auto\
    \ s=todo.front();todo.pop();for(auto t:edges(s))if(d.emplace(t,d[s]+1).second)todo.push(t);}return\
    \ d;}\nint main(){\n Z checks=0;auto par=words(8,\"()\");VS valid;\n for(auto&s:par)if(balanced(s))valid.push_back(s);\n\
    \ for(const auto&p:par){\n    auto d=graph(p,[](S s){VS v;for(Z i=1;i<s.size();i++){S\
    \ t=s;std::swap(t[i-1],t[i]);v.push_back(t);}return v;});\n    auto w=balance_bracket_slides(p);Z\
    \ opt=9999;for(auto&v:valid)if(d.count(v))opt=std::min(opt,d.at(v));\n    assert(bool(w)==(opt!=9999));if(w){S\
    \ t=p;Z sum=0;for(auto [i,j]:w->left_moves){assert(i>j&&t[i]=='(');for(auto h=i;h>j;h--){std::swap(t[h],t[h-1]);++sum;}}\n\
    \        assert(sum==opt&&w->swaps==opt&&balanced(t));}++checks;\n    auto reach=graph(p,[](const\
    \ S&s){VS v;for(Z i=0;i+1<s.size();i++)if(s.substr(i,2)==\"()\"){S t=s;t.erase(i,2);v.push_back(t);}return\
    \ v;});\n    for(auto&q:par){auto x=adjacent_bracket_pair_erases(p,q);assert(bool(x)==reach.count(q));if(x){auto\
    \ t=p;for(auto it=x->rbegin();it!=x->rend();++it){auto [l,r]=*it;assert(balanced(p.substr(l,r-l)));t.erase(l,r-l);}assert(t==q);}++checks;}\n\
    \ }\n VS type;for(auto&s:words(8,\"()[]\"))if(balanced(s))type.push_back(s);\n\
    \ for(auto&p:words(4,\"()[]\")){Z len=999;for(auto&t:type)if(sub(p,t))len=std::min(len,t.size());auto\
    \ w=typed_bracket_insertions(p);assert(w&&w->size()==len&&sub(p,*w)&&balanced(*w));++checks;}\n\
    \ assert(typed_bracket_insertions(\"}\").value()==\"{}\");\n for(auto&p:words(7,\"\
    ()*\")){\n   Z best=999;auto rec=[&](auto&& self,Z i,S t,Z n)->void{if(i==p.size()){if(balanced(t))best=std::min(best,n);return;}\n\
    \       if(p[i]=='*'){self(self,i+1,t,n);self(self,i+1,t+\"(\",n+1);self(self,i+1,t+\"\
    )\",n+1);}else self(self,i+1,t+p[i],n);};rec(rec,0,\"\",0);\n   auto w=nullable_bracket_stars(p);assert(bool(w)==(best!=999));if(w){S\
    \ t;Z n=0;for(Z i=0;i<p.size();i++){if((*w)[i]!='.'){t+=(*w)[i];n+=p[i]=='*';}if(p[i]!='*')assert((*w)[i]==p[i]);}assert(n==best&&balanced(t));}++checks;\n\
    \ }\n // Enumerate all ordinary balanced words with at most six pairs, then expand\
    \ EACH closing token.\n VS shapes;for(auto&s:words(12,\"()\"))if(balanced(s))shapes.push_back(s);\n\
    \ for(Z k=1;k<=3;k++){VS targets;for(auto&s:shapes){S t;for(auto c:s)t.append(c=='('?1:k,c);targets.push_back(t);}\n\
    \    for(auto&p:words(6,\"()\")){Z len=999;for(auto&t:targets)if(sub(p,t))len=std::min(len,t.size());\n\
    \       auto w=closing_group_insertions(p,k);assert(w);S t;Z j=0;for(Z i=0;i<=p.size();++i){while(j<w->size()&&(*w)[j].before==i){t.append((*w)[j].count,(*w)[j].byte);++j;}if(i<p.size())t+=p[i];}\n\
    \       assert(j==w->size()&&t.size()==len&&std::find(targets.begin(),targets.end(),t)!=targets.end());++checks;\n\
    \    }\n }\n for(auto&p:words(7,\"abc\")){\n   Z best=999;for(unsigned m=0;m<(1u<<p.size());++m){S\
    \ rem,erased;for(Z i=0;i<p.size();++i)((m>>i&1)?erased:rem)+=p[i];\n        if(pal(rem)&&(erased.empty()||erased.find_first_not_of(erased[0])==S::npos))best=std::min(best,erased.size());}\n\
    \   auto x=mono_palindrome_erase(p);assert(bool(x)==(best!=999));if(x){S t;std::set<Z>ix(x->erased.begin(),x->erased.end());assert(ix.size()==best);for(Z\
    \ i=0;i<p.size();++i){if(!ix.count(i))t+=p[i];else assert(static_cast<unsigned\
    \ char>(p[i])==x->byte);}assert(pal(t));}++checks;\n   Z gap=p.size();for(Z l=0;l<=p.size();++l)for(Z\
    \ r=l;r<=p.size();++r)if(pal(p.substr(0,l)+p.substr(r)))gap=std::min(gap,r-l);\n\
    \   auto [l,r]=palindrome_gap_erase(p);assert(gap==r-l&&pal(p.substr(0,l)+p.substr(r)));++checks;\n\
    \   auto ds=graph(p,[](S s){VS v;for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r)if(pal(s.substr(l,r-l))){auto\
    \ t=s;t.erase(l,r-l);v.push_back(t);}return v;});assert(palindrome_block_erases(p)==ds.at(\"\
    \"));++checks;\n   if(p.size()<=6){\n       auto d=graph(p,[](const S& s){VS v;for(char\
    \ a='a';a<='c';++a)for(char b='a';b<='c';++b){S t=s;std::replace(t.begin(),t.end(),a,b);v.push_back(t);}return\
    \ v;});Z cost=999;\n       for(auto&[q,num]:d)if(pal(q))cost=std::min(cost,num);\n\
    \       auto w=palindrome_letter_merges(p);auto t=p;for(auto [a,b]:w)std::replace(t.begin(),t.end(),char(a),char(b));assert(pal(t)&&w.size()==cost);++checks;\n\
    \   }\n }\n auto binary=words(6,\"ab\");\n for(auto&p:binary){std::vector<Z> best(p.size()+1,999);\n\
    \   for(auto&q:binary)if(q.size()==p.size()){Z changes=0;for(Z i=0;i<p.size();++i)changes+=p[i]!=q[i];\n\
    \     for(unsigned mask=0;mask<(1u<<q.size());++mask){if(!q.empty()&&!(mask>>(q.size()-1)&1))continue;\n\
    \       bool ok=true;Z start=0,k=0;for(Z i=0;i<q.size();++i)if(mask>>i&1){ok=ok&&pal(q.substr(start,i+1-start));start=i+1;++k;}if(ok)best[k]=std::min(best[k],changes);}\n\
    \   }\n   for(Z k=0;k<=p.size();++k){auto w=substitute_palindrome_parts(p,k);assert(bool(w)==(best[k]!=999));if(w){Z\
    \ cost=0,last=0;for(Z i=0;i<p.size();++i)cost+=p[i]!=w->word[i];\n      assert(cost==best[k]&&w->changes==cost&&w->ends.size()==k);for(auto\
    \ e:w->ends){assert(e>last&&pal(w->word.substr(last,e-last)));last=e;}assert(last==p.size());}++checks;}\n\
    \ }\n assert(!nullable_bracket_stars(\"x\")&&!typed_bracket_insertions(\"x\")&&!closing_group_insertions(\"\
    (\",0));\n assert(!adjacent_bracket_pair_erases(\"X\",\"\"));S giant(100000,'x');giant+='q';assert(palindrome_gap_erase(giant).second==giant.size());\n\
    \ std::cout<<checks<<\" exhaustive comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/BracketEditOperations.hpp\"\n#include \"../daily/string/PalindromeEditOperations.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n\
    #include <set>\nusing namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using\
    \ VS=std::vector<S>;\nVS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS\
    \ next;for(auto&s:cur)for(auto c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nbool sub(const S& a,const S& s){Z j=0;for(char c:s)if(j<a.size()&&a[j]==c)j++;return\
    \ j==a.size();}\nbool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    bool balanced(const S& s){S st;for(auto c:s){if(c=='('||c=='['||c=='{')st+=c;else{\n\
    \    if(st.empty())return false;\n    char a=st.back();st.pop_back();if(!((a=='('&&c==')')||(a=='['&&c==']')||(a=='{'&&c=='}')))return\
    \ false;\n}}return st.empty();}\ntemplate<class Edges> std::map<S,Z> graph(S p,Edges\
    \ edges){std::map<S,Z>d{{p,0}};std::queue<S>todo;todo.push(p);\n while(!todo.empty()){auto\
    \ s=todo.front();todo.pop();for(auto t:edges(s))if(d.emplace(t,d[s]+1).second)todo.push(t);}return\
    \ d;}\nint main(){\n Z checks=0;auto par=words(8,\"()\");VS valid;\n for(auto&s:par)if(balanced(s))valid.push_back(s);\n\
    \ for(const auto&p:par){\n    auto d=graph(p,[](S s){VS v;for(Z i=1;i<s.size();i++){S\
    \ t=s;std::swap(t[i-1],t[i]);v.push_back(t);}return v;});\n    auto w=balance_bracket_slides(p);Z\
    \ opt=9999;for(auto&v:valid)if(d.count(v))opt=std::min(opt,d.at(v));\n    assert(bool(w)==(opt!=9999));if(w){S\
    \ t=p;Z sum=0;for(auto [i,j]:w->left_moves){assert(i>j&&t[i]=='(');for(auto h=i;h>j;h--){std::swap(t[h],t[h-1]);++sum;}}\n\
    \        assert(sum==opt&&w->swaps==opt&&balanced(t));}++checks;\n    auto reach=graph(p,[](const\
    \ S&s){VS v;for(Z i=0;i+1<s.size();i++)if(s.substr(i,2)==\"()\"){S t=s;t.erase(i,2);v.push_back(t);}return\
    \ v;});\n    for(auto&q:par){auto x=adjacent_bracket_pair_erases(p,q);assert(bool(x)==reach.count(q));if(x){auto\
    \ t=p;for(auto it=x->rbegin();it!=x->rend();++it){auto [l,r]=*it;assert(balanced(p.substr(l,r-l)));t.erase(l,r-l);}assert(t==q);}++checks;}\n\
    \ }\n VS type;for(auto&s:words(8,\"()[]\"))if(balanced(s))type.push_back(s);\n\
    \ for(auto&p:words(4,\"()[]\")){Z len=999;for(auto&t:type)if(sub(p,t))len=std::min(len,t.size());auto\
    \ w=typed_bracket_insertions(p);assert(w&&w->size()==len&&sub(p,*w)&&balanced(*w));++checks;}\n\
    \ assert(typed_bracket_insertions(\"}\").value()==\"{}\");\n for(auto&p:words(7,\"\
    ()*\")){\n   Z best=999;auto rec=[&](auto&& self,Z i,S t,Z n)->void{if(i==p.size()){if(balanced(t))best=std::min(best,n);return;}\n\
    \       if(p[i]=='*'){self(self,i+1,t,n);self(self,i+1,t+\"(\",n+1);self(self,i+1,t+\"\
    )\",n+1);}else self(self,i+1,t+p[i],n);};rec(rec,0,\"\",0);\n   auto w=nullable_bracket_stars(p);assert(bool(w)==(best!=999));if(w){S\
    \ t;Z n=0;for(Z i=0;i<p.size();i++){if((*w)[i]!='.'){t+=(*w)[i];n+=p[i]=='*';}if(p[i]!='*')assert((*w)[i]==p[i]);}assert(n==best&&balanced(t));}++checks;\n\
    \ }\n // Enumerate all ordinary balanced words with at most six pairs, then expand\
    \ EACH closing token.\n VS shapes;for(auto&s:words(12,\"()\"))if(balanced(s))shapes.push_back(s);\n\
    \ for(Z k=1;k<=3;k++){VS targets;for(auto&s:shapes){S t;for(auto c:s)t.append(c=='('?1:k,c);targets.push_back(t);}\n\
    \    for(auto&p:words(6,\"()\")){Z len=999;for(auto&t:targets)if(sub(p,t))len=std::min(len,t.size());\n\
    \       auto w=closing_group_insertions(p,k);assert(w);S t;Z j=0;for(Z i=0;i<=p.size();++i){while(j<w->size()&&(*w)[j].before==i){t.append((*w)[j].count,(*w)[j].byte);++j;}if(i<p.size())t+=p[i];}\n\
    \       assert(j==w->size()&&t.size()==len&&std::find(targets.begin(),targets.end(),t)!=targets.end());++checks;\n\
    \    }\n }\n for(auto&p:words(7,\"abc\")){\n   Z best=999;for(unsigned m=0;m<(1u<<p.size());++m){S\
    \ rem,erased;for(Z i=0;i<p.size();++i)((m>>i&1)?erased:rem)+=p[i];\n        if(pal(rem)&&(erased.empty()||erased.find_first_not_of(erased[0])==S::npos))best=std::min(best,erased.size());}\n\
    \   auto x=mono_palindrome_erase(p);assert(bool(x)==(best!=999));if(x){S t;std::set<Z>ix(x->erased.begin(),x->erased.end());assert(ix.size()==best);for(Z\
    \ i=0;i<p.size();++i){if(!ix.count(i))t+=p[i];else assert(static_cast<unsigned\
    \ char>(p[i])==x->byte);}assert(pal(t));}++checks;\n   Z gap=p.size();for(Z l=0;l<=p.size();++l)for(Z\
    \ r=l;r<=p.size();++r)if(pal(p.substr(0,l)+p.substr(r)))gap=std::min(gap,r-l);\n\
    \   auto [l,r]=palindrome_gap_erase(p);assert(gap==r-l&&pal(p.substr(0,l)+p.substr(r)));++checks;\n\
    \   auto ds=graph(p,[](S s){VS v;for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r)if(pal(s.substr(l,r-l))){auto\
    \ t=s;t.erase(l,r-l);v.push_back(t);}return v;});assert(palindrome_block_erases(p)==ds.at(\"\
    \"));++checks;\n   if(p.size()<=6){\n       auto d=graph(p,[](const S& s){VS v;for(char\
    \ a='a';a<='c';++a)for(char b='a';b<='c';++b){S t=s;std::replace(t.begin(),t.end(),a,b);v.push_back(t);}return\
    \ v;});Z cost=999;\n       for(auto&[q,num]:d)if(pal(q))cost=std::min(cost,num);\n\
    \       auto w=palindrome_letter_merges(p);auto t=p;for(auto [a,b]:w)std::replace(t.begin(),t.end(),char(a),char(b));assert(pal(t)&&w.size()==cost);++checks;\n\
    \   }\n }\n auto binary=words(6,\"ab\");\n for(auto&p:binary){std::vector<Z> best(p.size()+1,999);\n\
    \   for(auto&q:binary)if(q.size()==p.size()){Z changes=0;for(Z i=0;i<p.size();++i)changes+=p[i]!=q[i];\n\
    \     for(unsigned mask=0;mask<(1u<<q.size());++mask){if(!q.empty()&&!(mask>>(q.size()-1)&1))continue;\n\
    \       bool ok=true;Z start=0,k=0;for(Z i=0;i<q.size();++i)if(mask>>i&1){ok=ok&&pal(q.substr(start,i+1-start));start=i+1;++k;}if(ok)best[k]=std::min(best[k],changes);}\n\
    \   }\n   for(Z k=0;k<=p.size();++k){auto w=substitute_palindrome_parts(p,k);assert(bool(w)==(best[k]!=999));if(w){Z\
    \ cost=0,last=0;for(Z i=0;i<p.size();++i)cost+=p[i]!=w->word[i];\n      assert(cost==best[k]&&w->changes==cost&&w->ends.size()==k);for(auto\
    \ e:w->ends){assert(e>last&&pal(w->word.substr(last,e-last)));last=e;}assert(last==p.size());}++checks;}\n\
    \ }\n assert(!nullable_bracket_stars(\"x\")&&!typed_bracket_insertions(\"x\")&&!closing_group_insertions(\"\
    (\",0));\n assert(!adjacent_bracket_pair_erases(\"X\",\"\"));S giant(100000,'x');giant+='q';assert(palindrome_gap_erase(giant).second==giant.size());\n\
    \ std::cout<<checks<<\" exhaustive comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/string/BracketEditOperations.hpp
  - daily/string/PalindromeEditOperations.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_03.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:54:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_03.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_03.cpp
- /library/tests/fixed_string_operations_03.cpp.html
title: tests/fixed_string_operations_03.cpp
---
