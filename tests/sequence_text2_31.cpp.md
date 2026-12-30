---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordCompositionAndRailRepairs.hpp
    title: "\u6587\u5B57\u5217\u306E\u9023\u7D50\u30FB\u4E8C\u5217\u4EA4\u63DB\u30FB\
      \u540C\u5B57\u9023\u7D9A\u9577\u306E\u6700\u5927\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordCompositionAndRailRepairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordCompositionAndRailRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nstruct UniformRunGuarantee\
    \ {std::size_t width;std::string word;};\ninline UniformRunGuarantee maximize_smallest_monochromatic_letter_run(std::string\
    \ s,int k){\n    if(k<1||k>18)throw std::invalid_argument(\"1..18 letters\");\n\
    \    for(char c:s)if(c!='?'&&(c<'a'||c>='a'+k))throw std::invalid_argument(\"\
    invalid alphabet\");\n    auto n=s.size();unsigned states=1u<<k;\n    auto trial=[&](std::size_t\
    \ width,bool write){std::vector<std::vector<std::size_t>> end(k,std::vector<std::size_t>(n+1,n+1));\n\
    \        for(int c=0;c<k;++c){std::size_t run=0;for(auto i=n;i-- >0;){run=s[i]=='?'||s[i]==char('a'+c)?run+1:0;end[c][i]=run>=width?i+width:end[c][i+1];}}\n\
    \        std::vector<std::size_t> dp(states,n+1);std::vector<int> last(states,-1);dp[0]=0;\n\
    \        for(unsigned mask=0;mask<states;++mask)if(dp[mask]<=n)for(int c=0;c<k;++c)if(!(mask&(1u<<c))){auto\
    \ t=mask|(1u<<c);auto r=end[c][dp[mask]];if(r<dp[t]){dp[t]=r;last[t]=c;}}\n  \
    \      if(dp.back()>n)return false;\n        if(write){for(unsigned m=states-1;m;){auto\
    \ c=last[m];for(std::size_t i=dp[m]-width;i<dp[m];++i)s[i]=char('a'+c);m^=1u<<c;}}return\
    \ true;};\n    std::size_t lo=0,hi=n/k+1;while(hi-lo>1){auto m=lo+(hi-lo)/2;if(trial(m,false))lo=m;else\
    \ hi=m;}\n    if(lo)trial(lo,true);\n    std::replace(s.begin(),s.end(),'?','a');return\
    \ {lo,s};\n}\ninline std::optional<std::string> equal_rows_by_prefix_suffix_exchange(std::string_view\
    \ a,std::string_view b){\n    if(a.size()!=b.size())return {};\n    std::array<std::array<std::size_t,26>,26>\
    \ h{};for(std::size_t i=0;i<a.size();++i){char x=a[i],y=b[b.size()-1-i];\n   \
    \     if(x<'a'||x>'z'||y<'a'||y>'z')throw std::invalid_argument(\"lowercase\"\
    );\n        if(x>y)std::swap(x,y);\n        ++h[x-'a'][y-'a'];}\n    std::string\
    \ result(a.size(),' ');std::size_t pos=0;bool center=false;\n    for(int x=0;x<26;++x)for(int\
    \ y=x;y<26;++y){auto freq=h[x][y];if(freq%2){if(x!=y||center)return {};center=true;result[a.size()/2]=char('a'+x);}\n\
    \        for(std::size_t j=0;j<freq/2;++j){result[pos]=char('a'+x);result[a.size()-1-pos]=char('a'+y);++pos;}}\n\
    \    return result;\n}\ninline std::optional<std::size_t> order_of_unit_arrow_type(std::string_view\
    \ s){\n    struct Frame{std::size_t left=0,term=0;bool atom=false;};std::vector<Frame>\
    \ frames(1);\n    for(std::size_t i=0;i<s.size();){auto& f=frames.back();if(s[i]=='('&&!f.atom){++i;if(i<s.size()&&s[i]==')'){++i;f.term=0;f.atom=true;}else\
    \ frames.emplace_back();}\n        else if(s[i]==')'&&f.atom&&frames.size()>1){auto\
    \ v=std::max(f.term,f.left);frames.pop_back();frames.back().term=v;frames.back().atom=true;++i;}\n\
    \        else if(s[i]=='-'&&i+1<s.size()&&s[i+1]=='>'&&f.atom){f.left=std::max(f.left,f.term+1);f.atom=false;i+=2;}else\
    \ return {};}\n    if(frames.size()!=1||!frames[0].atom)return {};\n    return\
    \ std::max(frames[0].left,frames[0].term);\n}\ninline std::optional<std::array<std::size_t,25>>\
    \ adjacent_reordering_with_equal_batch_promotions(std::string_view s,std::string_view\
    \ t,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive batch\"\
    );\n    if(s.size()!=t.size())return {};\n    std::array<std::size_t,26>a{},b{};for(char\
    \ c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++a[c-'a'];}\n\
    \    for(char c:t){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");++b[c-'a'];}\n\
    \    std::array<std::size_t,25> plan{};for(int j=0;j<25;++j){if(a[j]<b[j]||(a[j]-b[j])%k)return\
    \ {};auto pass=a[j]-b[j];plan[j]=pass/k;a[j+1]+=pass;}\n    return a[25]==b[25]?std::optional{plan}:std::nullopt;\n\
    }\nstruct WordDequeBuild{std::string word;std::vector<bool> prepend;};\ninline\
    \ WordDequeBuild least_word_by_ordered_whole_piece_end_inserts(const std::vector<std::string>&\
    \ pieces){\n    WordDequeBuild a;for(auto& w:pieces){auto f=w+a.word,b=a.word+w;bool\
    \ use=f<b;a.prepend.push_back(use);a.word=use?std::move(f):std::move(b);}return\
    \ a;\n}\ninline std::optional<std::pair<std::size_t,std::string>> force_equal_nearest_marker_distances(std::string\
    \ s,char mark='s',char other='u'){\n    if(mark==other)throw std::invalid_argument(\"\
    two distinct symbols\");\n    for(char c:s)if(c!=mark&&c!=other)throw std::invalid_argument(\"\
    outside alphabet\");\n    if(s.size()<2)return {};\n    std::size_t mutations=0;auto\
    \ make=[&](std::size_t i){if(s[i]!=mark){++mutations;s[i]=mark;}};make(0);make(s.size()-1);\n\
    \    for(std::size_t i=1;i<s.size();++i)if(s[i-1]==other&&s[i]==other)make(i);\n\
    \    return std::pair{mutations,s};\n}\ninline std::optional<std::string> letter_template_accepting_two_rejecting_third(std::string_view\
    \ a,std::string_view b,std::string_view c){\n    if(a.size()!=b.size()||a.size()!=c.size())return\
    \ {};\n    for(auto s:{a,b,c})if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase\");\n    std::string w;bool\
    \ denied=false;for(std::size_t i=0;i<a.size();++i){if(c[i]!=a[i]&&c[i]!=b[i]){w+=char(c[i]-'a'+'A');denied=true;}\n\
    \        else if(a[i]==b[i])w+=a[i];else{char z='a';while(z==a[i]||z==b[i])++z;w+=char(z-'a'+'A');}}\n\
    \    return denied?std::optional{w}:std::nullopt;\n}\nstruct UniformLiteralExpansionCount{bool\
    \ infinite;std::size_t power_of_two;};\ninline UniformLiteralExpansionCount count_a_replacements_from_uniform_source(std::size_t\
    \ source_length,std::string_view replacement){\n    if(replacement.empty())throw\
    \ std::invalid_argument(\"nonempty replacement\");\n    if(!source_length||replacement==\"\
    a\")return {false,0};\n    return replacement.find('a')==replacement.npos?UniformLiteralExpansionCount{false,source_length}:UniformLiteralExpansionCount{true,0};\n\
    }\ninline std::vector<std::string> fewest_equal_length_palindromes_from_character_bag(std::string_view\
    \ s){\n    if(s.empty())return {};\n    std::array<std::size_t,256> counts{};for(unsigned\
    \ char c:s)++counts[c];std::size_t odd=0;for(auto n:counts)odd+=n%2;\n    std::size_t\
    \ pieces=1;for(;pieces<s.size();++pieces)if(s.size()%pieces==0&&((s.size()/pieces)%2?odd<=pieces:!odd))break;\n\
    \    auto len=s.size()/pieces;std::vector<std::string> p(pieces,std::string(len,'\
    \ '));\n    if(len%2){std::size_t j=0;for(std::size_t c=0;c<256;++c)if(counts[c]%2){p[j++][len/2]=static_cast<char>(c);--counts[c];}\n\
    \        for(std::size_t c=0;c<256&&j<pieces;++c)while(j<pieces&&counts[c]>=2){p[j++][len/2]=static_cast<char>(c);p[j++][len/2]=static_cast<char>(c);counts[c]-=2;}}\n\
    \    std::size_t c=0;for(auto& w:p)for(std::size_t i=0;i<len/2;++i){while(!counts[c])++c;w[i]=w[len-i-1]=static_cast<char>(c);counts[c]-=2;}return\
    \ p;\n}\nstruct EqualBinarySubsequencesPlan{std::vector<std::size_t> rotate_right,first,second;};\n\
    inline std::optional<EqualBinarySubsequencesPlan> rotate_one_subsequence_to_create_binary_twins(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    if(s.size()%2||std::count(s.begin(),s.end(),'1')%2)return {};\n\
    \    EqualBinarySubsequencesPlan p;char take='0';for(std::size_t i=0;i<s.size();i+=2){p.first.push_back(i);p.second.push_back(i+1);if(s[i]!=s[i+1]){p.rotate_right.push_back(s[i]==take?i:i+1);take=take=='0'?'1':'0';}}\n\
    \    return p;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_31.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic Z radius(const S& w,int k){std::array<Z,26>\
    \ best{};for(Z i=0,j;i<w.size();i=j){for(j=i+1;j<w.size()&&w[j]==w[i];++j){}best[w[i]-'a']=std::max(best[w[i]-'a'],j-i);}return\
    \ *std::min_element(best.begin(),best.begin()+k);}\nstatic bool pal(const S& s){return\
    \ std::equal(s.begin(),s.end(),s.rbegin());}\nstatic void a(){words(\"ab?\",5,[](S\
    \ s){Z best=0;auto f=[&](auto&& self,S w)->void{auto p=w.find('?');if(p==w.npos){best=std::max(best,radius(w,2));return;}for(char\
    \ c:{'a','b'}){w[p]=c;self(self,w);}};f(f,s);\n        auto p=maximize_smallest_monochromatic_letter_run(s,2);assert(best==p.width&&radius(p.word,2)==best);for(Z\
    \ i=0;i<s.size();++i)assert(s[i]=='?'||p.word[i]==s[i]);++checks;});\n    for(int\
    \ n=0;n<=4;++n){std::vector<S> all;words(\"ab\",2*n,[&](S s){if(int(s.size())==2*n)all.push_back(s);});std::set<S>\
    \ visited;\n        for(auto& init:all)if(!visited.count(init)){std::vector<S>\
    \ q{init};visited.insert(init);std::set<S> targets;for(Z at=0;at<q.size();++at){auto\
    \ v=q[at];if(v.substr(0,n)==v.substr(n))targets.insert(v.substr(n));\n       \
    \     for(int k=1;k<=n;++k){auto w=v;for(int i=0;i<k;++i)std::swap(w[i],w[2*n-k+i]);if(visited.insert(w).second)q.push_back(w);}}\n\
    \            for(auto& s:q){auto u=equal_rows_by_prefix_suffix_exchange(s.substr(0,n),s.substr(n));assert(bool(u)==!targets.empty()&&(!u||targets.count(*u)));++checks;}}}\n\
    \    std::vector<std::pair<S,Z>> expr{{\"()\",0}};for(int d=0;d<3;++d){auto old=expr;expr.clear();for(auto&\
    \ [x,i]:old){expr.emplace_back(\"(\"+x+\")\",i);for(auto& [y,j]:old)expr.emplace_back(\"\
    (\"+x+\")->(\"+y+\")\",std::max(i+1,j));}}\n    for(auto& [x,v]:expr){assert(order_of_unit_arrow_type(x)==v);++checks;}\n\
    \    for(S bad:{\"\",\"(\",\")\",\"()()\",\"(->)\",\"()->\",\"()-->\",\"(()\"\
    ,\"(()->)\", \"())->()\"})assert(!order_of_unit_arrow_type(bad));\n    for(int\
    \ n=0;n<=4;++n){std::vector<S> v;words(\"abc\",n,[&](S w){if(int(w.size())==n)v.push_back(w);});for(auto&\
    \ s:v)for(int k=1;k<=3;++k){std::set<S> seen{s};std::vector<S> q{s};\n       \
    \ for(Z i=0;i<q.size();++i){auto x=q[i];auto add=[&](S w){if(seen.insert(w).second)q.push_back(w);};for(int\
    \ j=0;j+1<n;++j){auto w=x;std::swap(w[j],w[j+1]);add(w);}for(int l=0;l+k<=n;++l){\n\
    \            if(x[l]=='c')continue;\n            S w=x;bool same=true;for(int\
    \ j=0;j<k;++j){same&=x[l+j]==x[l];++w[l+j];}if(same)add(w);}}\n        for(auto&\
    \ t:v){assert(bool(adjacent_reordering_with_equal_batch_promotions(s,t,k))==bool(seen.count(t)));++checks;}}}\n\
    }\nstatic void b(){std::mt19937 g(3131);for(int z=0;z<1500;++z){std::vector<S>\
    \ a(g()%9);for(auto& w:a){int n=g()%4;while(n--)w+=char('a'+g()%3);}std::optional<S>\
    \ best;for(unsigned m=0;m<(1u<<a.size());++m){S w;for(Z i=0;i<a.size();++i)w=(m&(1u<<i))?a[i]+w:w+a[i];if(!best||w<*best)best=w;}\n\
    \        auto p=least_word_by_ordered_whole_piece_end_inserts(a);S out;for(Z j=0;j<a.size();++j)out=p.prepend[j]?a[j]+out:out+a[j];assert(p.word==*best&&out==*best);++checks;}\n\
    \    words(\"su\",7,[](S s){auto valid=[](const S& w){if(std::count(w.begin(),w.end(),'s')<2)return\
    \ false;for(Z i=0;i<w.size();++i)if(w[i]=='u'){std::vector<Z> d;for(Z j=0;j<w.size();++j)if(w[j]=='s')d.push_back(i>j?i-j:j-i);std::sort(d.begin(),d.end());if(d[0]!=d[1])return\
    \ false;}return true;};\n        std::optional<Z> best;for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w=s;Z d=0;for(Z j=0;j<s.size();++j)if(m&(1u<<j)){d+=w[j]!='s';w[j]='s';}if(valid(w)&&(!best||d<*best))best=d;}\n\
    \        auto p=force_equal_nearest_marker_distances(s);assert(bool(best)==bool(p));if(p)assert(p->first==*best&&valid(p->second));++checks;});\n\
    \    for(int z=0;z<2000;++z){S a,b,c;int n=g()%4;for(int i=0;i<n;++i){a+=char('a'+g()%3);b+=char('a'+g()%3);c+=char('a'+g()%3);}auto\
    \ match=[](const S& s,const S& p){for(Z i=0;i<s.size();++i)if(p[i]>'Z'?s[i]!=p[i]:s[i]==char('a'+p[i]-'A'))return\
    \ false;return true;};\n        bool found=false;words(\"abcABCD\",n,[&](S pat){if(int(pat.size())==n)found|=match(a,pat)&&match(b,pat)&&!match(c,pat);});auto\
    \ p=letter_template_accepting_two_rejecting_third(a,b,c);\n        assert(found==bool(p));if(p)assert(match(a,*p)&&match(b,*p)&&!match(c,*p));++checks;}\n\
    \    for(Z n=0;n<6;++n)for(S r:{\"a\",\"b\",\"bc\",\"ab\",\"caa\"}){std::set<S>\
    \ seen{S(n,'a')},cur=seen;for(int step=0;step<7;++step){std::set<S> next;for(auto&\
    \ w:cur)for(Z j=0;j<w.size();++j)if(w[j]=='a'){\n            auto v=w.substr(0,j)+r+w.substr(j+1);if(seen.insert(v).second)next.insert(v);}\n\
    \        cur=std::move(next);if(seen.size()>20000)break;}\n        auto p=count_a_replacements_from_uniform_source(n,r);if(p.infinite)assert(!cur.empty()&&n&&r.size()>1&&r.find('a')!=r.npos);else\
    \ assert(seen.size()==(Z(1)<<p.power_of_two));++checks;}\n    for(int n=1;n<=8;++n){words(\"\
    abc\",n,[&](S s){if(int(s.size())!=n||!std::is_sorted(s.begin(),s.end()))return;auto\
    \ a=fewest_equal_length_palindromes_from_character_bag(s);S bag;for(auto& x:a){assert(x.size()*a.size()==s.size()&&pal(x));bag+=x;}std::sort(bag.begin(),bag.end());assert(bag==s);\n\
    \        Z best=n;do{for(int k=1;k<=n;++k)if(n%k==0){bool yes=true;for(int i=0;i<n;i+=n/k)yes&=pal(s.substr(i,n/k));if(yes)best=std::min(best,Z(k));}}while(std::next_permutation(s.begin(),s.end()));assert(a.size()==best);++checks;});}\n\
    \    words(\"01\",7,[](S s){auto p=rotate_one_subsequence_to_create_binary_twins(s);bool\
    \ yes=false;if(s.size()%2==0){for(unsigned m=0;m<(1u<<s.size())&&!yes;++m){S w=s;std::vector<Z>\
    \ ind;for(Z i=0;i<w.size();++i)if(m&(1u<<i))ind.push_back(i);\n            for(Z\
    \ i=0;i<ind.size();++i)w[ind[(i+1)%ind.size()]]=s[ind[i]];\n            for(unsigned\
    \ part=0;part<(1u<<w.size());++part){S x,y;for(Z i=0;i<w.size();++i)((part&(1u<<i))?x:y)+=w[i];if(x==y){yes=true;break;}}}}\n\
    \        assert(bool(p)==yes);if(p){S w=s;auto& r=p->rotate_right;for(Z i=0;i<r.size();++i)w.at(r[(i+1)%r.size()])=s.at(r[i]);S\
    \ a,b;for(Z i:p->first)a+=w.at(i);for(Z i:p->second)b+=w.at(i);assert(a==b);}++checks;});\n\
    }\nint main(){a();b();std::cout<<checks<<\" independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordCompositionAndRailRepairs.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic Z radius(const S& w,int k){std::array<Z,26>\
    \ best{};for(Z i=0,j;i<w.size();i=j){for(j=i+1;j<w.size()&&w[j]==w[i];++j){}best[w[i]-'a']=std::max(best[w[i]-'a'],j-i);}return\
    \ *std::min_element(best.begin(),best.begin()+k);}\nstatic bool pal(const S& s){return\
    \ std::equal(s.begin(),s.end(),s.rbegin());}\nstatic void a(){words(\"ab?\",5,[](S\
    \ s){Z best=0;auto f=[&](auto&& self,S w)->void{auto p=w.find('?');if(p==w.npos){best=std::max(best,radius(w,2));return;}for(char\
    \ c:{'a','b'}){w[p]=c;self(self,w);}};f(f,s);\n        auto p=maximize_smallest_monochromatic_letter_run(s,2);assert(best==p.width&&radius(p.word,2)==best);for(Z\
    \ i=0;i<s.size();++i)assert(s[i]=='?'||p.word[i]==s[i]);++checks;});\n    for(int\
    \ n=0;n<=4;++n){std::vector<S> all;words(\"ab\",2*n,[&](S s){if(int(s.size())==2*n)all.push_back(s);});std::set<S>\
    \ visited;\n        for(auto& init:all)if(!visited.count(init)){std::vector<S>\
    \ q{init};visited.insert(init);std::set<S> targets;for(Z at=0;at<q.size();++at){auto\
    \ v=q[at];if(v.substr(0,n)==v.substr(n))targets.insert(v.substr(n));\n       \
    \     for(int k=1;k<=n;++k){auto w=v;for(int i=0;i<k;++i)std::swap(w[i],w[2*n-k+i]);if(visited.insert(w).second)q.push_back(w);}}\n\
    \            for(auto& s:q){auto u=equal_rows_by_prefix_suffix_exchange(s.substr(0,n),s.substr(n));assert(bool(u)==!targets.empty()&&(!u||targets.count(*u)));++checks;}}}\n\
    \    std::vector<std::pair<S,Z>> expr{{\"()\",0}};for(int d=0;d<3;++d){auto old=expr;expr.clear();for(auto&\
    \ [x,i]:old){expr.emplace_back(\"(\"+x+\")\",i);for(auto& [y,j]:old)expr.emplace_back(\"\
    (\"+x+\")->(\"+y+\")\",std::max(i+1,j));}}\n    for(auto& [x,v]:expr){assert(order_of_unit_arrow_type(x)==v);++checks;}\n\
    \    for(S bad:{\"\",\"(\",\")\",\"()()\",\"(->)\",\"()->\",\"()-->\",\"(()\"\
    ,\"(()->)\", \"())->()\"})assert(!order_of_unit_arrow_type(bad));\n    for(int\
    \ n=0;n<=4;++n){std::vector<S> v;words(\"abc\",n,[&](S w){if(int(w.size())==n)v.push_back(w);});for(auto&\
    \ s:v)for(int k=1;k<=3;++k){std::set<S> seen{s};std::vector<S> q{s};\n       \
    \ for(Z i=0;i<q.size();++i){auto x=q[i];auto add=[&](S w){if(seen.insert(w).second)q.push_back(w);};for(int\
    \ j=0;j+1<n;++j){auto w=x;std::swap(w[j],w[j+1]);add(w);}for(int l=0;l+k<=n;++l){\n\
    \            if(x[l]=='c')continue;\n            S w=x;bool same=true;for(int\
    \ j=0;j<k;++j){same&=x[l+j]==x[l];++w[l+j];}if(same)add(w);}}\n        for(auto&\
    \ t:v){assert(bool(adjacent_reordering_with_equal_batch_promotions(s,t,k))==bool(seen.count(t)));++checks;}}}\n\
    }\nstatic void b(){std::mt19937 g(3131);for(int z=0;z<1500;++z){std::vector<S>\
    \ a(g()%9);for(auto& w:a){int n=g()%4;while(n--)w+=char('a'+g()%3);}std::optional<S>\
    \ best;for(unsigned m=0;m<(1u<<a.size());++m){S w;for(Z i=0;i<a.size();++i)w=(m&(1u<<i))?a[i]+w:w+a[i];if(!best||w<*best)best=w;}\n\
    \        auto p=least_word_by_ordered_whole_piece_end_inserts(a);S out;for(Z j=0;j<a.size();++j)out=p.prepend[j]?a[j]+out:out+a[j];assert(p.word==*best&&out==*best);++checks;}\n\
    \    words(\"su\",7,[](S s){auto valid=[](const S& w){if(std::count(w.begin(),w.end(),'s')<2)return\
    \ false;for(Z i=0;i<w.size();++i)if(w[i]=='u'){std::vector<Z> d;for(Z j=0;j<w.size();++j)if(w[j]=='s')d.push_back(i>j?i-j:j-i);std::sort(d.begin(),d.end());if(d[0]!=d[1])return\
    \ false;}return true;};\n        std::optional<Z> best;for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w=s;Z d=0;for(Z j=0;j<s.size();++j)if(m&(1u<<j)){d+=w[j]!='s';w[j]='s';}if(valid(w)&&(!best||d<*best))best=d;}\n\
    \        auto p=force_equal_nearest_marker_distances(s);assert(bool(best)==bool(p));if(p)assert(p->first==*best&&valid(p->second));++checks;});\n\
    \    for(int z=0;z<2000;++z){S a,b,c;int n=g()%4;for(int i=0;i<n;++i){a+=char('a'+g()%3);b+=char('a'+g()%3);c+=char('a'+g()%3);}auto\
    \ match=[](const S& s,const S& p){for(Z i=0;i<s.size();++i)if(p[i]>'Z'?s[i]!=p[i]:s[i]==char('a'+p[i]-'A'))return\
    \ false;return true;};\n        bool found=false;words(\"abcABCD\",n,[&](S pat){if(int(pat.size())==n)found|=match(a,pat)&&match(b,pat)&&!match(c,pat);});auto\
    \ p=letter_template_accepting_two_rejecting_third(a,b,c);\n        assert(found==bool(p));if(p)assert(match(a,*p)&&match(b,*p)&&!match(c,*p));++checks;}\n\
    \    for(Z n=0;n<6;++n)for(S r:{\"a\",\"b\",\"bc\",\"ab\",\"caa\"}){std::set<S>\
    \ seen{S(n,'a')},cur=seen;for(int step=0;step<7;++step){std::set<S> next;for(auto&\
    \ w:cur)for(Z j=0;j<w.size();++j)if(w[j]=='a'){\n            auto v=w.substr(0,j)+r+w.substr(j+1);if(seen.insert(v).second)next.insert(v);}\n\
    \        cur=std::move(next);if(seen.size()>20000)break;}\n        auto p=count_a_replacements_from_uniform_source(n,r);if(p.infinite)assert(!cur.empty()&&n&&r.size()>1&&r.find('a')!=r.npos);else\
    \ assert(seen.size()==(Z(1)<<p.power_of_two));++checks;}\n    for(int n=1;n<=8;++n){words(\"\
    abc\",n,[&](S s){if(int(s.size())!=n||!std::is_sorted(s.begin(),s.end()))return;auto\
    \ a=fewest_equal_length_palindromes_from_character_bag(s);S bag;for(auto& x:a){assert(x.size()*a.size()==s.size()&&pal(x));bag+=x;}std::sort(bag.begin(),bag.end());assert(bag==s);\n\
    \        Z best=n;do{for(int k=1;k<=n;++k)if(n%k==0){bool yes=true;for(int i=0;i<n;i+=n/k)yes&=pal(s.substr(i,n/k));if(yes)best=std::min(best,Z(k));}}while(std::next_permutation(s.begin(),s.end()));assert(a.size()==best);++checks;});}\n\
    \    words(\"01\",7,[](S s){auto p=rotate_one_subsequence_to_create_binary_twins(s);bool\
    \ yes=false;if(s.size()%2==0){for(unsigned m=0;m<(1u<<s.size())&&!yes;++m){S w=s;std::vector<Z>\
    \ ind;for(Z i=0;i<w.size();++i)if(m&(1u<<i))ind.push_back(i);\n            for(Z\
    \ i=0;i<ind.size();++i)w[ind[(i+1)%ind.size()]]=s[ind[i]];\n            for(unsigned\
    \ part=0;part<(1u<<w.size());++part){S x,y;for(Z i=0;i<w.size();++i)((part&(1u<<i))?x:y)+=w[i];if(x==y){yes=true;break;}}}}\n\
    \        assert(bool(p)==yes);if(p){S w=s;auto& r=p->rotate_right;for(Z i=0;i<r.size();++i)w.at(r[(i+1)%r.size()])=s.at(r[i]);S\
    \ a,b;for(Z i:p->first)a+=w.at(i);for(Z i:p->second)b+=w.at(i);assert(a==b);}++checks;});\n\
    }\nint main(){a();b();std::cout<<checks<<\" independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordCompositionAndRailRepairs.hpp
  isVerificationFile: false
  path: tests/sequence_text2_31.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_31.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_31.cpp
- /library/tests/sequence_text2_31.cpp.html
title: tests/sequence_text2_31.cpp
---
