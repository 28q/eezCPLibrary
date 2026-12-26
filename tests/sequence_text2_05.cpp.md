---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/WordSelectionAndBrackets.hpp
    title: "\u62EC\u5F27\u30FB\u8A9E\u306E\u9078\u629E\u30FB\u8F9E\u66F8\u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordSelectionAndBrackets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSelectionAndBrackets.hpp.html\n\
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
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/WordSelectionAndBrackets.hpp\"\
    \n#include <array>\n#include <bit>\n#line 8 \"daily/string/WordSelectionAndBrackets.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#line 17 \"daily/string/WordSelectionAndBrackets.hpp\"\
    \n\nnamespace eez::daily {\n// One fixed-length word at distance <=1 from every\
    \ supplied byte word.\ninline std::optional<std::string> one_mismatch_consensus(const\
    \ std::vector<std::string>& a) {\n    if(a.empty())return std::string();\n   \
    \ for(const auto& w:a)if(w.size()!=a[0].size())throw std::invalid_argument(\"\
    unequal lengths\");\n    auto valid=[&](const std::string& x){for(const auto&\
    \ w:a){\n        int d=0;for(std::size_t i=0;i<x.size();++i)if(w[i]!=x[i]&&++d>1)return\
    \ false;}return true;};\n    for(const auto& w:a){std::vector<std::size_t> bad;\n\
    \        for(std::size_t i=0;i<w.size();++i)if(w[i]!=a[0][i]){if(bad.size()==2)return\
    \ {};bad.push_back(i);}\n        if(bad.size()==2){for(auto p:bad){auto x=a[0];x[p]=w[p];if(valid(x))return\
    \ x;}return {};}\n    }\n    return a[0];\n}\n\n// Shortest balanced parentheses\
    \ word containing both inputs as subsequences.\n// Compact predecessor flags make\
    \ memory proportional to visited-state capacity.\ninline std::string shortest_balanced_common_superword(std::string_view\
    \ a,std::string_view b,\n                                                    \
    \   std::size_t state_cap=32000000) {\n    auto check=[](std::string_view w){for(char\
    \ c:w)if(c!='('&&c!=')')throw std::invalid_argument(\"parenthesis required\");};\n\
    \    check(a);check(b);\n    auto max=std::numeric_limits<std::uint32_t>::max();\n\
    \    if(a.size()>=max||b.size()>=max-a.size())throw std::length_error(\"state\
    \ dimensions\");\n    auto height=a.size()+b.size()+1, cols=b.size()+1,rows=a.size()+1;\n\
    \    state_cap=std::min<std::size_t>(state_cap,max);\n    if(cols>state_cap/height||rows>state_cap/(cols*height))throw\
    \ std::length_error(\"state budget exceeded\");\n    auto index=[&](auto i,auto\
    \ j,auto h){return std::uint32_t((i*cols+j)*height+h);};\n    auto src=index(0,0,0),end=index(a.size(),b.size(),0);\n\
    \    std::vector<unsigned char> parent(rows*cols*height,255);parent[src]=0;\n\
    \    std::vector<std::uint32_t> q{src};\n    for(std::size_t it=0;parent[end]==255&&it<q.size();++it){\n\
    \        auto at=q[it];std::size_t i=(at/height)/cols,j=(at/height)%cols,h=at%height;\n\
    \        for(int open=0;open<=1;++open){\n            if((open&&h+1==height)||(!open&&!h))continue;\n\
    \            char c=open?'(':')';bool x=i<a.size()&&a[i]==c,y=j<b.size()&&b[j]==c;\n\
    \            auto next=index(i+x,j+y,open?h+1:h-1);\n            if(parent[next]!=255)continue;\n\
    \            parent[next]=static_cast<unsigned char>(open+2*x+4*y);q.push_back(next);\n\
    \        }\n    }\n    std::string out;std::size_t i=a.size(),j=b.size(),h=0;\n\
    \    while(i||j||h){auto f=parent[index(i,j,h)];bool open=f&1;\n        out+=open?'(':')';i-=bool(f&2);j-=bool(f&4);h=open?h-1:h+1;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n\n// a^k b^m a^k subsequence,\
    \ allowing either exponent to be zero.\ninline std::size_t longest_three_block_mirror(std::string_view\
    \ s) {\n    std::array<std::vector<std::size_t>,256> pos;std::array<std::size_t,256>\
    \ total{};\n    for(std::size_t i=0;i<s.size();++i){auto c=static_cast<unsigned\
    \ char>(s[i]);pos[c].push_back(i);++total[c];}\n    auto best=*std::max_element(total.begin(),total.end());\n\
    \    for(const auto& p:pos)if(p.size()>=2){\n        auto count=total;std::size_t\
    \ l=0,r=s.size();\n        for(std::size_t k=1;k<=p.size()/2;++k){\n         \
    \   while(l<=p[k-1])--count[static_cast<unsigned char>(s[l++])];\n           \
    \ while(r>p[p.size()-k])--count[static_cast<unsigned char>(s[--r])];\n       \
    \     best=std::max(best,2*k+*std::max_element(count.begin(),count.end()));\n\
    \        }\n    }\n    return best;\n}\n\n// Colour matched pairs so each colour\
    \ is balanced and maximum depth is minimum.\ninline std::vector<std::size_t> balanced_depth_groups(std::string_view\
    \ s,std::size_t groups) {\n    if(!groups)throw std::invalid_argument(\"zero groups\"\
    );\n    std::size_t depth=0;std::vector<std::size_t> ans;ans.reserve(s.size());\n\
    \    for(char c:s){if(c=='('){ans.push_back(depth%groups);++depth;}\n        else\
    \ if(c==')'&&depth){--depth;ans.push_back(depth%groups);}\n        else throw\
    \ std::invalid_argument(\"not balanced\");}\n    if(depth)throw std::invalid_argument(\"\
    unclosed parentheses\");\n    return ans;\n}\n\n// May exchange any two letters\
    \ in the collection, including within a word.\ninline std::size_t max_palindromes_after_word_swaps(const\
    \ std::vector<std::string>& words) {\n    std::array<bool,256> odd{};std::size_t\
    \ pairs=0;std::vector<std::size_t> cost;\n    for(const auto& w:words){cost.push_back(w.size()/2);for(unsigned\
    \ char c:w){pairs+=odd[c];odd[c]=!odd[c];}}\n    std::sort(cost.begin(),cost.end());std::size_t\
    \ k=0;\n    for(auto c:cost){if(c>pairs)break;pairs-=c;++k;}return k;\n}\n\nclass\
    \ CaseVowelDictionary {\n    std::map<std::string,std::string> exact_,lower_,vowels_;\n\
    \    static std::pair<std::string,std::string> keys(std::string_view w){\n   \
    \     std::string l(w);for(auto& c:l){if('A'<=c&&c<='Z')c=char(c-'A'+'a');\n \
    \           else if(!(c>='a'&&c<='z'))throw std::invalid_argument(\"ASCII letters\
    \ required\");}\n        auto v=l;for(auto& c:v)if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u')c='*';\n\
    \        return {std::move(l),std::move(v)};\n    }\npublic:\n    explicit CaseVowelDictionary(const\
    \ std::vector<std::string>& words) {\n        for(auto& w:words){auto [l,v]=keys(w);exact_.try_emplace(w,w);lower_.try_emplace(l,w);vowels_.try_emplace(v,w);}\n\
    \    }\n    std::optional<std::string> lookup(std::string_view w) const {\n  \
    \      auto [l,v]=keys(w);\n        if(auto it=exact_.find(std::string(w));it!=exact_.end())return\
    \ it->second;\n        if(auto it=lower_.find(l);it!=lower_.end())return it->second;\n\
    \        if(auto it=vowels_.find(v);it!=vowels_.end())return it->second;\n   \
    \     return {};\n    }\n};\n\n// Fixed contest grammar: // to the end of line;\
    \ /* until */ ; no quoted strings,\n// escaping, or nested block comments. Join\
    \ across block comments, omit empty lines.\ninline std::vector<std::string> erase_literal_comment_lines(const\
    \ std::vector<std::string>& lines) {\n    std::vector<std::string> out;std::string\
    \ pending;bool block=false;\n    for(const auto& s:lines){\n        if(s.find('\\\
    n')!=s.npos)throw std::invalid_argument(\"one source line per element\");\n  \
    \      for(std::size_t i=0;i<s.size();++i){char c=s[i],n=i+1<s.size()?s[i+1]:'\\\
    0';\n            if(block){if(c=='*'&&n=='/'){block=false;++i;}}\n           \
    \ else if(c=='/'&&n=='/')break;\n            else if(c=='/'&&n=='*'){block=true;++i;}\n\
    \            else pending+=c;\n        }\n        if(!block&&!pending.empty()){out.push_back(std::move(pending));pending.clear();}\n\
    \    }\n    if(block)throw std::invalid_argument(\"unclosed block comment\");\n\
    \    return out;\n}\n\ninline std::vector<std::pair<std::size_t,std::size_t>>\n\
    pack_long_palindromic_spans(std::string_view s,std::size_t k) {\n    if(!k)throw\
    \ std::invalid_argument(\"positive minimum length required\");\n    if(k>s.size())return\
    \ {};\n    Manacher m(s);std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t\
    \ start=0;\n    for(std::size_t r=k;r<=s.size();++r){\n        if(r-start>=k&&m.is_palindrome(r-k,r)){out.emplace_back(r-k,r);start=r;}\n\
    \        else if(r-start>k&&m.is_palindrome(r-k-1,r)){out.emplace_back(r-k-1,r);start=r;}\n\
    \    }\n    return out;\n}\n\ninline std::size_t max_disjoint_letter_word_concat(const\
    \ std::vector<std::string>& words,std::size_t cap=22) {\n    std::vector<std::uint32_t>\
    \ allowed;\n    for(const auto& w:words){std::uint32_t mask=0;bool good=true;\n\
    \        for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ letters required\");\n            auto bit=std::uint32_t(1)<<(c-'a');good&=!(mask&bit);mask|=bit;}\n\
    \        if(good&&mask)allowed.push_back(mask);}\n    std::sort(allowed.begin(),allowed.end());allowed.erase(std::unique(allowed.begin(),allowed.end()),allowed.end());\n\
    \    if(allowed.size()>cap)throw std::length_error(\"subset budget exceeded\"\
    );\n    auto solve=[&](auto&& self,std::size_t i,std::uint32_t mask)->int{\n \
    \       int best=std::popcount(mask);\n        // Any successful recursion takes\
    \ at least one new letter: depth <= 26.\n        for(;i<allowed.size();++i)if(!(mask&allowed[i]))best=std::max(best,self(self,i+1,mask|allowed[i]));\n\
    \        return best;};\n    return std::size_t(solve(solve,0,0));\n}\n\n// Minimum\
    \ length-k word obtainable by repeatedly dropping the last character or\n// doubling\
    \ a nonempty word. Keep the extremal periodic prefix while scanning once.\ninline\
    \ std::string minimum_doubled_truncated_word(std::string_view s,std::size_t k)\
    \ {\n    if(!k)return {};\n    if(s.empty())throw std::invalid_argument(\"nonempty\
    \ seed required\");\n    std::size_t best=1;\n    // Once [0,i) is fixed, a smaller\
    \ next byte beats the incumbent periodic\n    // extension; a larger one disqualifies\
    \ ALL longer prefixes. An equal one\n    // never makes this prefix better than\
    \ the incumbent (whose primitive root\n    // is lexicographically maximal among\
    \ its own nontrivial rotations).\n    for(std::size_t i=1;i<std::min(s.size(),k);++i){\n\
    \        auto x=static_cast<unsigned char>(s[i]),y=static_cast<unsigned char>(s[i%best]);\n\
    \        if(x<y)best=i+1;else if(x>y)break;\n    }\n    std::string out(k,' ');for(std::size_t\
    \ i=0;i<k;++i)out[i]=s[i%best];return out;\n}\n} // namespace eez::daily\n#line\
    \ 3 \"tests/sequence_text2_05.cpp\"\n#include <iostream>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using Words=std::vector<S>;static std::size_t\
    \ checks;\nstatic bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic int depth(const S&s){int d=0,m=0;for(char c:s){d+=c=='('?1:-1;if(d<0)return\
    \ -1;m=std::max(d,m);}return d?-1:m;}\nstatic bool sub(const S&s,const S&t){std::size_t\
    \ i=0;for(char c:s)if(i<t.size()&&c==t[i])++i;return i==t.size();}\nstatic void\
    \ consensus(){\n    for(int n=0;n<=4;++n){Words w;words(\"ab\",n,[&](const S&s){if(int(s.size())==n)w.push_back(s);});\n\
    \        for(const auto&x:w)for(const auto&y:w)for(const auto&z:w){auto ok=[&](const\
    \ S&t){for(auto&v:{x,y,z}){int d=0;for(std::size_t i=0;i<v.size();++i)d+=t[i]!=v[i];if(d>1)return\
    \ false;}return true;};\n            auto got=one_mismatch_consensus({x,y,z});assert(bool(got)==std::any_of(w.begin(),w.end(),ok));if(got)assert(ok(*got));++checks;}}\n\
    \    Words balanced;words(\"()\",12,[&](const S&s){if(depth(s)!=-1)balanced.push_back(s);});\n\
    \    std::sort(balanced.begin(),balanced.end(),[](const S&a,const S&b){return\
    \ a.size()<b.size();});\n    words(\"()\",3,[&](const S&a){words(\"()\",3,[&](const\
    \ S&b){auto got=shortest_balanced_common_superword(a,b);auto it=std::find_if(balanced.begin(),balanced.end(),[&](const\
    \ S&s){return sub(s,a)&&sub(s,b);});\n        assert(it!=balanced.end()&&it->size()==got.size()&&depth(got)!=-1&&sub(got,a)&&sub(got,b));++checks;});});\n\
    \    for(auto& s:balanced)if(s.size()<=10)for(int k:{1,2,3}){auto labels=balanced_depth_groups(s,k);assert(labels.size()==s.size());\n\
    \        auto cost=[&](const auto& lab){Words v(k);for(std::size_t i=0;i<s.size();++i)v.at(lab[i])+=s[i];int\
    \ ans=0;for(auto&t:v){int x=depth(t);if(x<0)return 1000;ans=std::max(x,ans);}return\
    \ ans;};\n        int best=1000;std::vector<int> brute(s.size());auto f=[&](auto&&\
    \ rec,std::size_t i)->void{if(i==s.size()){best=std::min(best,cost(brute));return;}\n\
    \            for(int g=0;g<k;++g){brute[i]=g;rec(rec,i+1);}};f(f,0);assert(best==cost(labels));++checks;}\n\
    }\nstatic void mirrors(){\n    words(\"abc\",8,[](const S&s){std::size_t best=0;\n\
    \        for(unsigned m=0;m<(1u<<s.size());++m){S t;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)t+=s[i];\n\
    \            if(pal(t)){std::size_t runs=0;for(std::size_t i=0;i<t.size();++i)runs+=!i||t[i-1]!=t[i];if(runs<=3)best=std::max(best,t.size());}}\n\
    \        assert(longest_three_block_mirror(s)==best);++checks;\n        for(std::size_t\
    \ k=1;k<=s.size()+1;++k){std::vector<std::size_t> dp(s.size()+1);\n          \
    \  for(std::size_t r=1;r<=s.size();++r){dp[r]=dp[r-1];for(std::size_t l=0;l+k<=r;++l)if(pal(s.substr(l,r-l)))dp[r]=std::max(dp[r],dp[l]+1);}\n\
    \            auto got=pack_long_palindromic_spans(s,k);assert(got.size()==dp.back());std::size_t\
    \ prev=0;\n            for(auto [l,r]:got){assert(prev<=l&&r<=s.size()&&r-l>=k&&pal(s.substr(l,r-l)));prev=r;}++checks;}\n\
    \    });\n    words(\"ab\",7,[](const S&s){for(std::size_t i=0;i<=s.size();++i)for(std::size_t\
    \ j=i;j<=s.size();++j){\n        S t=s;std::sort(t.begin(),t.end());int best=0;\n\
    \        do{best=std::max(best,int(pal(t.substr(0,i)))+pal(t.substr(i,j-i))+pal(t.substr(j)));}while(std::next_permutation(t.begin(),t.end()));\n\
    \        assert(max_palindromes_after_word_swaps({s.substr(0,i),s.substr(i,j-i),s.substr(j)})==std::size_t(best));++checks;\n\
    \    }});\n}\nstatic void dicts(){\n    Words options{\"\",\"ba\",\"ab\",\"cc\"\
    ,\"abc\",\"Cd\",\"baE\",\"Boi\",\"c\"};\n    auto lower=[](S s){for(auto &c:s)if('A'<=c&&c<='Z')c+=32;return\
    \ s;};\n    auto classify=[&](const S& x,const S&y){if(x==y)return 0;if(x.size()!=y.size())return\
    \ 3;auto a=lower(x),b=lower(y);if(a==b)return 1;\n        for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]&&(S(\"\
    aeiou\").find(a[i])==S::npos||S(\"aeiou\").find(b[i])==S::npos))return 3;\n  \
    \      return 2;};\n    for(auto& a:options)for(auto& b:options)for(auto& c:options){Words\
    \ w{a,b,c};CaseVowelDictionary dict(w);\n        for(auto& q:Words{\"\",\"c\"\
    ,\"cd\",\"BA\",\"Bee\",\"bIE\",\"Bb\",\"boZ\",\"Boi\"}){std::optional<S> want;int\
    \ best=3;\n            for(auto& p:w){int n=classify(p,q);if(n<best){want=p;best=n;}}assert(dict.lookup(q)==want);++checks;}\n\
    \        w={lower(a),lower(b),lower(c)};std::size_t best=0;for(unsigned m=0;m<8;++m){S\
    \ s;for(int i=0;i<3;++i)if(m>>i&1)s+=w[i];\n            if(std::set<char>(s.begin(),s.end()).size()==s.size())best=std::max(best,s.size());}assert(best==max_disjoint_letter_word_concat(w));++checks;\n\
    \    }\n    words(\"/*ax\\n\",6,[](const S&s){Words lines{\"\"};for(char c:s){if(c=='\\\
    n')lines.emplace_back();else lines.back()+=c;}\n        S ref=s;bool ok=true;std::size_t\
    \ i=0;while(i<ref.size()){\n            auto line=ref.find(\"//\",i),block=ref.find(\"\
    /*\",i);if(line==S::npos&&block==S::npos)break;\n            if(line<block){auto\
    \ e=ref.find('\\n',line);ref.erase(line,e==S::npos?S::npos:e-line);i=line;}\n\
    \            else{auto e=ref.find(\"*/\",block+2);if(e==S::npos){ok=false;break;}ref.erase(block,e+2-block);i=block;}\n\
    \        }\n        Words expected;S acc;for(char c:ref+\"\\n\"){if(c=='\\n'){if(!acc.empty())expected.push_back(acc);acc.clear();}else\
    \ acc+=c;}\n        try{auto got=erase_literal_comment_lines(lines);assert(ok&&got==expected);}catch(const\
    \ std::invalid_argument&){assert(!ok);}++checks;\n    });\n}\nstatic void doubling(){\n\
    \    words(\"abc\",8,[](const S&s){if(s.empty())return;\n        for(unsigned\
    \ k=0;k<=14;++k){std::optional<S> best;for(std::size_t p=1;p<=s.size();++p){S\
    \ t;while(t.size()<k)t+=s.substr(0,p);t.resize(k);if(!best||t<*best)best=t;}\n\
    \            assert(minimum_doubled_truncated_word(s,k)==*best);++checks;}\n \
    \       if(s.size()<=4){Words frontier{s};std::set<S> seen{s};\n            for(std::size_t\
    \ i=0;i<frontier.size();++i){auto t=frontier[i];if(t.empty())continue;\n     \
    \           for(auto u:{t.substr(0,t.size()-1),t+t})if(u.size()<=12&&seen.insert(u).second)frontier.push_back(u);}\n\
    \            for(unsigned k=0;k<=6;++k){auto it=std::find_if(seen.begin(),seen.end(),[&](const\
    \ S&t){return t.size()==k;});assert(it!=seen.end()&&*it==minimum_doubled_truncated_word(s,k));++checks;}}\n\
    \    });\n}\nint main(){consensus();mirrors();dicts();doubling();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordSelectionAndBrackets.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <set>\nusing namespace eez::daily;using S=std::string;using\
    \ Words=std::vector<S>;static std::size_t checks;\nstatic bool pal(const S&s){return\
    \ std::equal(s.begin(),s.end(),s.rbegin());}\ntemplate<class F>static void words(const\
    \ S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic int\
    \ depth(const S&s){int d=0,m=0;for(char c:s){d+=c=='('?1:-1;if(d<0)return -1;m=std::max(d,m);}return\
    \ d?-1:m;}\nstatic bool sub(const S&s,const S&t){std::size_t i=0;for(char c:s)if(i<t.size()&&c==t[i])++i;return\
    \ i==t.size();}\nstatic void consensus(){\n    for(int n=0;n<=4;++n){Words w;words(\"\
    ab\",n,[&](const S&s){if(int(s.size())==n)w.push_back(s);});\n        for(const\
    \ auto&x:w)for(const auto&y:w)for(const auto&z:w){auto ok=[&](const S&t){for(auto&v:{x,y,z}){int\
    \ d=0;for(std::size_t i=0;i<v.size();++i)d+=t[i]!=v[i];if(d>1)return false;}return\
    \ true;};\n            auto got=one_mismatch_consensus({x,y,z});assert(bool(got)==std::any_of(w.begin(),w.end(),ok));if(got)assert(ok(*got));++checks;}}\n\
    \    Words balanced;words(\"()\",12,[&](const S&s){if(depth(s)!=-1)balanced.push_back(s);});\n\
    \    std::sort(balanced.begin(),balanced.end(),[](const S&a,const S&b){return\
    \ a.size()<b.size();});\n    words(\"()\",3,[&](const S&a){words(\"()\",3,[&](const\
    \ S&b){auto got=shortest_balanced_common_superword(a,b);auto it=std::find_if(balanced.begin(),balanced.end(),[&](const\
    \ S&s){return sub(s,a)&&sub(s,b);});\n        assert(it!=balanced.end()&&it->size()==got.size()&&depth(got)!=-1&&sub(got,a)&&sub(got,b));++checks;});});\n\
    \    for(auto& s:balanced)if(s.size()<=10)for(int k:{1,2,3}){auto labels=balanced_depth_groups(s,k);assert(labels.size()==s.size());\n\
    \        auto cost=[&](const auto& lab){Words v(k);for(std::size_t i=0;i<s.size();++i)v.at(lab[i])+=s[i];int\
    \ ans=0;for(auto&t:v){int x=depth(t);if(x<0)return 1000;ans=std::max(x,ans);}return\
    \ ans;};\n        int best=1000;std::vector<int> brute(s.size());auto f=[&](auto&&\
    \ rec,std::size_t i)->void{if(i==s.size()){best=std::min(best,cost(brute));return;}\n\
    \            for(int g=0;g<k;++g){brute[i]=g;rec(rec,i+1);}};f(f,0);assert(best==cost(labels));++checks;}\n\
    }\nstatic void mirrors(){\n    words(\"abc\",8,[](const S&s){std::size_t best=0;\n\
    \        for(unsigned m=0;m<(1u<<s.size());++m){S t;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)t+=s[i];\n\
    \            if(pal(t)){std::size_t runs=0;for(std::size_t i=0;i<t.size();++i)runs+=!i||t[i-1]!=t[i];if(runs<=3)best=std::max(best,t.size());}}\n\
    \        assert(longest_three_block_mirror(s)==best);++checks;\n        for(std::size_t\
    \ k=1;k<=s.size()+1;++k){std::vector<std::size_t> dp(s.size()+1);\n          \
    \  for(std::size_t r=1;r<=s.size();++r){dp[r]=dp[r-1];for(std::size_t l=0;l+k<=r;++l)if(pal(s.substr(l,r-l)))dp[r]=std::max(dp[r],dp[l]+1);}\n\
    \            auto got=pack_long_palindromic_spans(s,k);assert(got.size()==dp.back());std::size_t\
    \ prev=0;\n            for(auto [l,r]:got){assert(prev<=l&&r<=s.size()&&r-l>=k&&pal(s.substr(l,r-l)));prev=r;}++checks;}\n\
    \    });\n    words(\"ab\",7,[](const S&s){for(std::size_t i=0;i<=s.size();++i)for(std::size_t\
    \ j=i;j<=s.size();++j){\n        S t=s;std::sort(t.begin(),t.end());int best=0;\n\
    \        do{best=std::max(best,int(pal(t.substr(0,i)))+pal(t.substr(i,j-i))+pal(t.substr(j)));}while(std::next_permutation(t.begin(),t.end()));\n\
    \        assert(max_palindromes_after_word_swaps({s.substr(0,i),s.substr(i,j-i),s.substr(j)})==std::size_t(best));++checks;\n\
    \    }});\n}\nstatic void dicts(){\n    Words options{\"\",\"ba\",\"ab\",\"cc\"\
    ,\"abc\",\"Cd\",\"baE\",\"Boi\",\"c\"};\n    auto lower=[](S s){for(auto &c:s)if('A'<=c&&c<='Z')c+=32;return\
    \ s;};\n    auto classify=[&](const S& x,const S&y){if(x==y)return 0;if(x.size()!=y.size())return\
    \ 3;auto a=lower(x),b=lower(y);if(a==b)return 1;\n        for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]&&(S(\"\
    aeiou\").find(a[i])==S::npos||S(\"aeiou\").find(b[i])==S::npos))return 3;\n  \
    \      return 2;};\n    for(auto& a:options)for(auto& b:options)for(auto& c:options){Words\
    \ w{a,b,c};CaseVowelDictionary dict(w);\n        for(auto& q:Words{\"\",\"c\"\
    ,\"cd\",\"BA\",\"Bee\",\"bIE\",\"Bb\",\"boZ\",\"Boi\"}){std::optional<S> want;int\
    \ best=3;\n            for(auto& p:w){int n=classify(p,q);if(n<best){want=p;best=n;}}assert(dict.lookup(q)==want);++checks;}\n\
    \        w={lower(a),lower(b),lower(c)};std::size_t best=0;for(unsigned m=0;m<8;++m){S\
    \ s;for(int i=0;i<3;++i)if(m>>i&1)s+=w[i];\n            if(std::set<char>(s.begin(),s.end()).size()==s.size())best=std::max(best,s.size());}assert(best==max_disjoint_letter_word_concat(w));++checks;\n\
    \    }\n    words(\"/*ax\\n\",6,[](const S&s){Words lines{\"\"};for(char c:s){if(c=='\\\
    n')lines.emplace_back();else lines.back()+=c;}\n        S ref=s;bool ok=true;std::size_t\
    \ i=0;while(i<ref.size()){\n            auto line=ref.find(\"//\",i),block=ref.find(\"\
    /*\",i);if(line==S::npos&&block==S::npos)break;\n            if(line<block){auto\
    \ e=ref.find('\\n',line);ref.erase(line,e==S::npos?S::npos:e-line);i=line;}\n\
    \            else{auto e=ref.find(\"*/\",block+2);if(e==S::npos){ok=false;break;}ref.erase(block,e+2-block);i=block;}\n\
    \        }\n        Words expected;S acc;for(char c:ref+\"\\n\"){if(c=='\\n'){if(!acc.empty())expected.push_back(acc);acc.clear();}else\
    \ acc+=c;}\n        try{auto got=erase_literal_comment_lines(lines);assert(ok&&got==expected);}catch(const\
    \ std::invalid_argument&){assert(!ok);}++checks;\n    });\n}\nstatic void doubling(){\n\
    \    words(\"abc\",8,[](const S&s){if(s.empty())return;\n        for(unsigned\
    \ k=0;k<=14;++k){std::optional<S> best;for(std::size_t p=1;p<=s.size();++p){S\
    \ t;while(t.size()<k)t+=s.substr(0,p);t.resize(k);if(!best||t<*best)best=t;}\n\
    \            assert(minimum_doubled_truncated_word(s,k)==*best);++checks;}\n \
    \       if(s.size()<=4){Words frontier{s};std::set<S> seen{s};\n            for(std::size_t\
    \ i=0;i<frontier.size();++i){auto t=frontier[i];if(t.empty())continue;\n     \
    \           for(auto u:{t.substr(0,t.size()-1),t+t})if(u.size()<=12&&seen.insert(u).second)frontier.push_back(u);}\n\
    \            for(unsigned k=0;k<=6;++k){auto it=std::find_if(seen.begin(),seen.end(),[&](const\
    \ S&t){return t.size()==k;});assert(it!=seen.end()&&*it==minimum_doubled_truncated_word(s,k));++checks;}}\n\
    \    });\n}\nint main(){consensus();mirrors();dicts();doubling();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordSelectionAndBrackets.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/sequence_text2_05.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_05.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_05.cpp
- /library/tests/sequence_text2_05.cpp.html
title: tests/sequence_text2_05.cpp
---
