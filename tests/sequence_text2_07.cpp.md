---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ContestWordGameAndGrowth.hpp
    title: "\u6587\u5B57\u5217\u30B2\u30FC\u30E0\u30FB\u5468\u671F\u53CD\u5FA9\u30FB\
      \u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u88DC\u5B8C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ContestWordGameAndGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ContestWordGameAndGrowth.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::string> restore_embedded_literal(std::string_view\
    \ mask,std::string_view target){\n    for(char c:mask)if(c!='?'&&(c<'a'||c>'z'))throw\
    \ std::invalid_argument(\"lowercase or ? required\");\n    for(char c:target)if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase literal required\");\n    if(target.size()>mask.size())return\
    \ {};\n    std::string blank(mask);std::replace(blank.begin(),blank.end(),'?','a');\n\
    \    if(target.empty())return blank;\n    std::optional<std::string> best;\n \
    \   for(std::size_t l=0;l<=mask.size()-target.size();++l){bool ok=true;for(std::size_t\
    \ j=0;j<target.size();++j)\n            if(mask[l+j]!='?'&&mask[l+j]!=target[j]){ok=false;break;}\n\
    \        if(ok){auto candidate=blank;candidate.replace(l,target.size(),target);if(!best||candidate<*best)best=std::move(candidate);}}\n\
    \    return best;\n}\n\n// A/B wildcard completions with no palindromic fixed-length\
    \ k-window.\ninline std::uint32_t count_fixed_antipalindrome_fills(std::string_view\
    \ mask,std::size_t k,unsigned width_cap=18){\n    constexpr std::uint32_t mod=998244353;\n\
    \    if(!k)throw std::invalid_argument(\"positive window length required\");\n\
    \    std::uint32_t unconstrained=1;\n    for(char c:mask){if(c=='?'){unconstrained+=unconstrained;if(unconstrained>=mod)unconstrained-=mod;}\n\
    \        else if(c!='A'&&c!='B')throw std::invalid_argument(\"A/B/? required\"\
    );}\n    if(k>mask.size())return unconstrained;\n    if(k>width_cap||k>=31)throw\
    \ std::length_error(\"suffix budget exceeded\");\n    auto limit=std::uint32_t(1)<<(k-1);std::vector<bool>\
    \ is_pal(2*limit,true);\n    for(std::uint32_t x=0;x<2*limit;++x)for(unsigned\
    \ i=0;i<k/2;++i)\n        if(((x>>i)^(x>>(k-1-i)))&1u){is_pal[x]=false;break;}\n\
    \    std::vector<std::uint32_t> dp(limit),nx(limit);dp[0]=1;\n    for(std::size_t\
    \ i=0;i<mask.size();++i){std::fill(nx.begin(),nx.end(),0);\n        for(std::uint32_t\
    \ p=0;p<limit;++p)if(dp[p])for(unsigned b=0;b<2;++b){\n            if(mask[i]!='?'&&mask[i]!=char('A'+b))continue;\n\
    \            auto x=2*p+b;if(i+1>=k&&is_pal[x])continue;\n            auto& v=nx[x&(limit-1)];v+=dp[p];if(v>=mod)v-=mod;}\n\
    \        dp.swap(nx);}\n    std::uint32_t sum=0;for(auto v:dp){sum+=v;if(sum>=mod)sum-=mod;}return\
    \ sum;\n}\n\ninline bool seven_digit_turn_game(std::string_view digits,std::string_view\
    \ turns){\n    if(digits.size()!=turns.size())throw std::invalid_argument(\"unequal\
    \ lengths\");\n    std::array<bool,7> after{};after[0]=true;\n    for(auto i=digits.size();i>0;){--i;char\
    \ c=digits[i],who=turns[i];\n        if(c<'0'||c>'9'||(who!='T'&&who!='A'))throw\
    \ std::invalid_argument(\"invalid digits/turns\");\n        std::array<bool,7>\
    \ before{};for(int r=0;r<7;++r){bool x=after[10*r%7],y=after[(10*r+c-'0')%7];before[r]=who=='T'?x||y:x&&y;}\n\
    \        after=before;}\n    return after[0];\n}\n\nstruct MinimumLineWidth {std::uint64_t\
    \ width;std::vector<std::size_t> ends;};\ninline MinimumLineWidth minimum_space_wrap_width(const\
    \ std::vector<std::uint64_t>& lengths,std::size_t max_lines){\n    if(lengths.empty())return\
    \ {0,{}};\n    if(!max_lines||std::find(lengths.begin(),lengths.end(),0)!=lengths.end())throw\
    \ std::invalid_argument(\"positive lengths/line count required\");\n    using\
    \ U=std::uint64_t;constexpr auto max=std::numeric_limits<U>::max();auto lo=*std::max_element(lengths.begin(),lengths.end());U\
    \ hi=0;\n    for(auto w:lengths){if(hi&&hi<max)++hi;hi=hi>max-w?max:hi+w;}\n \
    \   auto wrap=[&](U width,std::vector<std::size_t>* out){std::size_t rows=1;U\
    \ used=lengths[0];\n        for(std::size_t i=1;i<lengths.size();++i){auto w=lengths[i];if(used>=width||w>width-used-1){\n\
    \            if(out)out->push_back(i);\n            used=w;if(++rows>max_lines)return\
    \ false;\n        }else used+=1+w;}\n        if(out)out->push_back(lengths.size());\n\
    \        return true;};\n    if(!wrap(hi,nullptr))throw std::overflow_error(\"\
    minimum width exceeds uint64\");\n    while(lo<hi){auto mid=lo+(hi-lo)/2;if(wrap(mid,nullptr))hi=mid;else\
    \ lo=mid+1;}\n    MinimumLineWidth ans{lo,{}};wrap(lo,&ans.ends);return ans;\n\
    }\n\nnamespace word_growth_detail {\ninline std::uint64_t repeated_length(std::size_t\
    \ n,std::uint64_t m){\n    if(m&&n>std::numeric_limits<std::uint64_t>::max()/m)throw\
    \ std::length_error(\"expanded length exceeds uint64\");\n    return std::uint64_t(n)*m;\n\
    }\n}\n// Max k such that each letter of target, repeated k times in-place, is\
    \ a subsequence\n// of source repeated copies times. This is emphatically NOT\
    \ k copies of target.\ninline std::uint64_t max_symbol_stretch_in_tape(std::string_view\
    \ source,std::uint64_t copies,std::string_view target){\n    if(target.empty())throw\
    \ std::invalid_argument(\"empty target is unbounded\");\n    auto expanded=word_growth_detail::repeated_length(source.size(),copies);\n\
    \    std::array<std::vector<std::size_t>,256> pos;\n    for(std::size_t i=0;i<source.size();++i)pos[static_cast<unsigned\
    \ char>(source[i])].push_back(i);\n    if(!copies)return 0;\n    for(unsigned\
    \ char c:target)if(pos[c].empty())return 0;\n    auto fits=[&](std::uint64_t k){\n\
    \        std::uint64_t period=0;std::size_t start=0;\n        for(unsigned char\
    \ c:target){auto& p=pos[c];auto j=std::size_t(std::lower_bound(p.begin(),p.end(),start)-p.begin());\n\
    \            if(k<=p.size()-j)start=p[j+std::size_t(k-1)]+1;\n            else{auto\
    \ z=k-(p.size()-j)-1,skip=z/p.size()+1;if(skip>=copies-period)return false;\n\
    \                period+=skip;start=p[std::size_t(z%p.size())]+1;}}\n        return\
    \ true;};\n    std::uint64_t lo=0,hi=expanded/target.size();\n    while(lo<hi){auto\
    \ d=hi-lo,mid=lo+d/2+d%2;if(fits(mid))lo=mid;else hi=mid-1;}\n    return lo;\n\
    }\n\nstruct PeriodicRepairWindow {std::uint64_t begin,end;};\n// Earliest longest\
    \ interval with <= changes occurrences of bad in a repeated tape.\ninline PeriodicRepairWindow\
    \ longest_periodic_repair_window(std::string_view word,std::uint64_t copies,std::uint64_t\
    \ changes,char bad='x'){\n    auto length=word_growth_detail::repeated_length(word.size(),copies);\n\
    \    std::vector<std::size_t> positions;for(std::size_t i=0;i<word.size();++i)if(word[i]==bad)positions.push_back(i);\n\
    \    auto count=word_growth_detail::repeated_length(positions.size(),copies);if(changes>=count)return\
    \ {0,length};\n    auto place=[&](std::uint64_t i){return i/positions.size()*word.size()+positions[std::size_t(i%positions.size())];};\n\
    \    PeriodicRepairWindow best{0,0};auto offer=[&](std::uint64_t left_count){\n\
    \        auto l=left_count?place(left_count-1)+1:0, r=(left_count==count-changes)?length:place(left_count+changes);\n\
    \        if(r-l>best.end-best.begin)best={l,r};};\n    offer(0);auto last=count-changes;for(std::uint64_t\
    \ x=1;x<=std::min<std::uint64_t>(positions.size(),last-1);++x)offer(x);\n    offer(last);return\
    \ best;\n}\n\n// Minimum substitutions first; among optimal trajectories, lexicographically\
    \ smallest list of words.\ninline std::vector<std::size_t> lexical_shortest_replacement_order(std::string_view\
    \ s,std::string_view t) {\n    if(s.size()!=t.size())throw std::invalid_argument(\"\
    unequal lengths\");\n    std::vector<std::size_t> out;\n    for(std::size_t i=0;i<s.size();++i)if(static_cast<unsigned\
    \ char>(s[i])>static_cast<unsigned char>(t[i]))out.push_back(i);\n    for(std::size_t\
    \ j=s.size();j>0;){--j;if(static_cast<unsigned char>(s[j])<static_cast<unsigned\
    \ char>(t[j]))out.push_back(j);}\n    return out;\n}\n\n// 'a' is literal; every\
    \ '*' is independently expanded into 0..limit 'b' letters.\n// Rank is among DISTINCT\
    \ expanded words. Return runs, not a potentially enormous string.\ninline std::optional<std::vector<std::pair<char,std::uint64_t>>>\
    \ ranked_star_b_word(std::string_view pattern,std::uint64_t limit,std::uint64_t\
    \ rank){\n    if(!rank)throw std::invalid_argument(\"rank is one-based\");\n \
    \   using U=std::uint64_t;std::vector<std::pair<char,U>> runs;\n    for(char c:pattern){if(c!='a'&&c!='*')throw\
    \ std::invalid_argument(\"a/* required\");\n        if(runs.empty()||runs.back().first!=c)runs.emplace_back(c,1);else\
    \ ++runs.back().second;}\n    auto rem=rank-1;for(auto it=runs.rbegin();it!=runs.rend();++it)if(it->first=='*'){\n\
    \        auto g=it->second;U take=rem;\n        if(limit&&g>rem/limit)rem=0;\n\
    \        else{auto cap=g*limit;if(cap>=rem)rem=0;else{take=rem%(cap+1);rem/=cap+1;}}\n\
    \        *it={'b',take};}\n    if(rem)return {};\n    std::vector<std::pair<char,U>>\
    \ result;\n    for(auto [c,n]:runs)if(n){if(!result.empty()&&result.back().first==c)result.back().second+=n;else\
    \ result.emplace_back(c,n);}\n    return result;\n}\n\ninline std::pair<std::string,std::string>\
    \ minimax_ternary_digit_split(std::string_view s){\n    std::string x,y;bool apart=false;for(char\
    \ c:s){if(c<'0'||c>'2')throw std::invalid_argument(\"ternary digits required\"\
    );\n        char first=apart?'0':(c=='0'?'0':'1');char second=char('0'+(c-first));x+=first;y+=second;apart|=first>second;}\n\
    \    return {std::move(x),std::move(y)};\n}\n\n// Delete as few bytes as possible\
    \ to remove both AAA and AABB (A != B).\ninline std::string erase_three_or_double_double(std::string_view\
    \ s){\n    std::string out;for(char c:s){auto n=out.size();\n        if(n>=2&&out[n-1]==c&&out[n-2]==c)continue;\n\
    \        if(n>=3&&out[n-1]==c&&out[n-2]!=c&&out[n-2]==out[n-3])continue;\n   \
    \     out+=c;}\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_07.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily;using S=std::string;using U=std::uint64_t;static std::size_t\
    \ checks;\ntemplate<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\n// Independent enumeration of all binary completions;\
    \ only a/b can be relevant here.\nstatic void fills(){\n    words(\"ab?\",6,[](const\
    \ S&s){words(\"ab\",3,[&](const S&t){\n        std::optional<S> best;for(unsigned\
    \ m=0;m<(1u<<s.size());++m){S w=s;for(std::size_t i=0;i<w.size();++i)if(w[i]=='?')w[i]=(m>>i&1)?'b':'a';\n\
    \            if(w.find(t)!=w.npos&&(!best||w<*best))best=w;}assert(restore_embedded_literal(s,t)==best);++checks;\n\
    \    });S mask=s;for(auto&c:mask)if(c!='?')c=char(c-'a'+'A');\n        for(unsigned\
    \ k=1;k<=s.size()+2;++k){std::set<S> valid;\n            for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w=mask;for(std::size_t i=0;i<w.size();++i)if(w[i]=='?')w[i]=(m>>i&1)?'B':'A';\n\
    \                bool ok=true;for(std::size_t i=0;i+k<=w.size();++i){auto piece=w.substr(i,k);if(std::equal(piece.begin(),piece.end(),piece.rbegin()))ok=false;}if(ok)valid.insert(w);}\n\
    \            assert(count_fixed_antipalindrome_fills(mask,k)==valid.size());++checks;}\n\
    \    });\n}\nstatic void games(){\n    words(\"017\",6,[](const S&s){for(unsigned\
    \ m=0;m<(1u<<s.size());++m){S t(s.size(),'A');for(std::size_t i=0;i<t.size();++i)if(m>>i&1)t[i]='T';\n\
    \        auto f=[&](auto&& rec,std::size_t i,unsigned num)->bool{if(i==s.size())return\
    \ num%7==0;\n            bool x=rec(rec,i+1,10*num),y=rec(rec,i+1,10*num+(s[i]-'0'));return\
    \ t[i]=='T'?x||y:x&&y;};\n        assert(seven_digit_turn_game(s,t)==f(f,0,0));++checks;}}\n\
    \    );\n    words(\"123\",7,[](const S&s){std::vector<U>a;for(char c:s)a.push_back(c-'0');for(std::size_t\
    \ k=1;k<=a.size()+1;++k){\n        U best=~U(0);for(unsigned m=0;m<(1u<<a.size());++m){std::size_t\
    \ rows=a.empty()?0:1;U line=0,mx=0;\n            for(std::size_t i=0;i<a.size();++i){if(i&&((m>>i)&1)){++rows;mx=std::max(mx,line);line=0;}line+=a[i]+(line!=0);}\n\
    \            if(rows<=k)best=std::min(best,std::max(mx,line));}\n        auto\
    \ got=minimum_space_wrap_width(a,k);assert(got.width==best&&got.ends.size()<=k);std::size_t\
    \ l=0;for(auto r:got.ends){\n            assert(l<r&&r<=a.size());U width=r-l-1;for(auto\
    \ i=l;i<r;++i)width+=a[i];assert(width<=best);l=r;}assert(l==a.size());++checks;}\n\
    \    });\n    assert(minimum_space_wrap_width({~U(0),1},2).width==~U(0));bool\
    \ threw=false;try{(void)minimum_space_wrap_width({~U(0),1},1);}catch(const std::overflow_error&){threw=true;}assert(threw);\n\
    }\nstatic void periodic(){\n    words(\"ab\",5,[](const S&s){for(U copies=0;copies<=5;++copies){S\
    \ tape;for(U i=0;i<copies;++i)tape+=s;\n        words(\"ab\",4,[&](const S&t){if(t.empty())return;U\
    \ best=0;for(U k=1;k<=tape.size()/t.size();++k){S target;for(char c:t)target.append(k,c);\n\
    \            std::size_t p=0;for(char c:tape)if(p<target.size()&&target[p]==c)++p;if(p==target.size())best=k;}\n\
    \            assert(max_symbol_stretch_in_tape(s,copies,t)==best);++checks;});\n\
    \        for(U k=0;k<=tape.size()+1;++k){U l=0,r=0;for(std::size_t i=0;i<tape.size();++i){U\
    \ b=0;for(std::size_t j=i;j<tape.size();++j){\n            b+=tape[j]=='b';if(b<=k&&j+1-i>r-l){l=i;r=j+1;}}}auto\
    \ res=longest_periodic_repair_window(s,copies,k,'b');assert(res.begin==l&&res.end==r);++checks;}\n\
    \    }});\n    assert(max_symbol_stretch_in_tape(\"a\",~U(0),\"a\")==~U(0));assert(longest_periodic_repair_window(\"\
    b\",~U(0),~U(0)-1,'b').end==~U(0)-1);\n}\nstatic void choice(){\n    words(\"\
    ab\",5,[](const S&s){words(\"ab\",int(s.size()),[&](const S&t){if(s.size()!=t.size())return;\n\
    \        std::vector<std::size_t> changes;for(std::size_t p=0;p<s.size();++p)if(s[p]!=t[p])changes.push_back(p);\n\
    \        std::optional<std::vector<S>> best;auto trace=[&](auto v){S x=s;std::vector<S>\
    \ ret;for(auto i:v){x[i]=t[i];ret.push_back(x);}assert(x==t);return ret;};\n \
    \       do{auto path=trace(changes);if(!best||path<*best)best=path;}while(std::next_permutation(changes.begin(),changes.end()));\n\
    \        assert(*best==trace(lexical_shortest_replacement_order(s,t)));++checks;\n\
    \    });});\n    words(\"a*\",6,[](const S&s){for(unsigned lim=0;lim<=2;++lim){std::set<S>\
    \ results;\n        auto f=[&](auto&& rec,std::size_t i,const S&w)->void{if(i==s.size()){results.insert(w);return;}if(s[i]=='a')rec(rec,i+1,w+'a');else\n\
    \            for(unsigned n=0;n<=lim;++n)rec(rec,i+1,w+S(n,'b'));};f(f,0,\"\"\
    );\n        U rank=0;for(auto&t:results){auto got=ranked_star_b_word(s,lim,++rank);assert(got);S\
    \ v;for(auto [c,n]:*got)v.append(n,c);assert(v==t);++checks;}\n        assert(!ranked_star_b_word(s,lim,rank+1));++checks;\n\
    \    }});\n    auto big=ranked_star_b_word(\"**a\",~U(0),~U(0));assert(big&&big->front().second==~U(0)-1);\n\
    \    words(\"012\",6,[](const S&s){std::optional<S> best;words(\"012\",int(s.size()),[&](const\
    \ S&a){if(a.size()!=s.size())return;\n        S b=a;for(std::size_t i=0;i<s.size();++i)b[i]=char('0'+(s[i]-a[i]+3)%3);S\
    \ z=std::max(a,b);if(!best||z<*best)best=z;});\n        auto [a,b]=minimax_ternary_digit_split(s);assert(a.size()==s.size()&&b.size()==s.size());for(std::size_t\
    \ i=0;i<s.size();++i)\n            assert((a[i]-'0'+b[i]-'0')%3==s[i]-'0');\n\
    \        assert(std::max(a,b)==*best);++checks;\n    });\n    words(\"abc\",8,[](const\
    \ S&s){std::size_t best=0;auto valid=[](const S&w){for(std::size_t i=2;i<w.size();++i)if(w[i]==w[i-1]&&w[i]==w[i-2])return\
    \ false;\n        for(std::size_t i=3;i<w.size();++i)if(w[i]==w[i-1]&&w[i-2]==w[i-3])return\
    \ false;\n        return true;};\n        for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];if(valid(w))best=std::max(best,w.size());}\n\
    \        auto got=erase_three_or_double_double(s);std::size_t p=0;for(char c:s)if(p<got.size()&&c==got[p])++p;\n\
    \        assert(got.size()==best&&valid(got)&&p==best);++checks;\n    });\n}\n\
    int main(){fills();games();periodic();choice();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  code: "#include \"../daily/string/ContestWordGameAndGrowth.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily;using\
    \ S=std::string;using U=std::uint64_t;static std::size_t checks;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    // Independent enumeration of all binary completions; only a/b can be relevant\
    \ here.\nstatic void fills(){\n    words(\"ab?\",6,[](const S&s){words(\"ab\"\
    ,3,[&](const S&t){\n        std::optional<S> best;for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w=s;for(std::size_t i=0;i<w.size();++i)if(w[i]=='?')w[i]=(m>>i&1)?'b':'a';\n\
    \            if(w.find(t)!=w.npos&&(!best||w<*best))best=w;}assert(restore_embedded_literal(s,t)==best);++checks;\n\
    \    });S mask=s;for(auto&c:mask)if(c!='?')c=char(c-'a'+'A');\n        for(unsigned\
    \ k=1;k<=s.size()+2;++k){std::set<S> valid;\n            for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w=mask;for(std::size_t i=0;i<w.size();++i)if(w[i]=='?')w[i]=(m>>i&1)?'B':'A';\n\
    \                bool ok=true;for(std::size_t i=0;i+k<=w.size();++i){auto piece=w.substr(i,k);if(std::equal(piece.begin(),piece.end(),piece.rbegin()))ok=false;}if(ok)valid.insert(w);}\n\
    \            assert(count_fixed_antipalindrome_fills(mask,k)==valid.size());++checks;}\n\
    \    });\n}\nstatic void games(){\n    words(\"017\",6,[](const S&s){for(unsigned\
    \ m=0;m<(1u<<s.size());++m){S t(s.size(),'A');for(std::size_t i=0;i<t.size();++i)if(m>>i&1)t[i]='T';\n\
    \        auto f=[&](auto&& rec,std::size_t i,unsigned num)->bool{if(i==s.size())return\
    \ num%7==0;\n            bool x=rec(rec,i+1,10*num),y=rec(rec,i+1,10*num+(s[i]-'0'));return\
    \ t[i]=='T'?x||y:x&&y;};\n        assert(seven_digit_turn_game(s,t)==f(f,0,0));++checks;}}\n\
    \    );\n    words(\"123\",7,[](const S&s){std::vector<U>a;for(char c:s)a.push_back(c-'0');for(std::size_t\
    \ k=1;k<=a.size()+1;++k){\n        U best=~U(0);for(unsigned m=0;m<(1u<<a.size());++m){std::size_t\
    \ rows=a.empty()?0:1;U line=0,mx=0;\n            for(std::size_t i=0;i<a.size();++i){if(i&&((m>>i)&1)){++rows;mx=std::max(mx,line);line=0;}line+=a[i]+(line!=0);}\n\
    \            if(rows<=k)best=std::min(best,std::max(mx,line));}\n        auto\
    \ got=minimum_space_wrap_width(a,k);assert(got.width==best&&got.ends.size()<=k);std::size_t\
    \ l=0;for(auto r:got.ends){\n            assert(l<r&&r<=a.size());U width=r-l-1;for(auto\
    \ i=l;i<r;++i)width+=a[i];assert(width<=best);l=r;}assert(l==a.size());++checks;}\n\
    \    });\n    assert(minimum_space_wrap_width({~U(0),1},2).width==~U(0));bool\
    \ threw=false;try{(void)minimum_space_wrap_width({~U(0),1},1);}catch(const std::overflow_error&){threw=true;}assert(threw);\n\
    }\nstatic void periodic(){\n    words(\"ab\",5,[](const S&s){for(U copies=0;copies<=5;++copies){S\
    \ tape;for(U i=0;i<copies;++i)tape+=s;\n        words(\"ab\",4,[&](const S&t){if(t.empty())return;U\
    \ best=0;for(U k=1;k<=tape.size()/t.size();++k){S target;for(char c:t)target.append(k,c);\n\
    \            std::size_t p=0;for(char c:tape)if(p<target.size()&&target[p]==c)++p;if(p==target.size())best=k;}\n\
    \            assert(max_symbol_stretch_in_tape(s,copies,t)==best);++checks;});\n\
    \        for(U k=0;k<=tape.size()+1;++k){U l=0,r=0;for(std::size_t i=0;i<tape.size();++i){U\
    \ b=0;for(std::size_t j=i;j<tape.size();++j){\n            b+=tape[j]=='b';if(b<=k&&j+1-i>r-l){l=i;r=j+1;}}}auto\
    \ res=longest_periodic_repair_window(s,copies,k,'b');assert(res.begin==l&&res.end==r);++checks;}\n\
    \    }});\n    assert(max_symbol_stretch_in_tape(\"a\",~U(0),\"a\")==~U(0));assert(longest_periodic_repair_window(\"\
    b\",~U(0),~U(0)-1,'b').end==~U(0)-1);\n}\nstatic void choice(){\n    words(\"\
    ab\",5,[](const S&s){words(\"ab\",int(s.size()),[&](const S&t){if(s.size()!=t.size())return;\n\
    \        std::vector<std::size_t> changes;for(std::size_t p=0;p<s.size();++p)if(s[p]!=t[p])changes.push_back(p);\n\
    \        std::optional<std::vector<S>> best;auto trace=[&](auto v){S x=s;std::vector<S>\
    \ ret;for(auto i:v){x[i]=t[i];ret.push_back(x);}assert(x==t);return ret;};\n \
    \       do{auto path=trace(changes);if(!best||path<*best)best=path;}while(std::next_permutation(changes.begin(),changes.end()));\n\
    \        assert(*best==trace(lexical_shortest_replacement_order(s,t)));++checks;\n\
    \    });});\n    words(\"a*\",6,[](const S&s){for(unsigned lim=0;lim<=2;++lim){std::set<S>\
    \ results;\n        auto f=[&](auto&& rec,std::size_t i,const S&w)->void{if(i==s.size()){results.insert(w);return;}if(s[i]=='a')rec(rec,i+1,w+'a');else\n\
    \            for(unsigned n=0;n<=lim;++n)rec(rec,i+1,w+S(n,'b'));};f(f,0,\"\"\
    );\n        U rank=0;for(auto&t:results){auto got=ranked_star_b_word(s,lim,++rank);assert(got);S\
    \ v;for(auto [c,n]:*got)v.append(n,c);assert(v==t);++checks;}\n        assert(!ranked_star_b_word(s,lim,rank+1));++checks;\n\
    \    }});\n    auto big=ranked_star_b_word(\"**a\",~U(0),~U(0));assert(big&&big->front().second==~U(0)-1);\n\
    \    words(\"012\",6,[](const S&s){std::optional<S> best;words(\"012\",int(s.size()),[&](const\
    \ S&a){if(a.size()!=s.size())return;\n        S b=a;for(std::size_t i=0;i<s.size();++i)b[i]=char('0'+(s[i]-a[i]+3)%3);S\
    \ z=std::max(a,b);if(!best||z<*best)best=z;});\n        auto [a,b]=minimax_ternary_digit_split(s);assert(a.size()==s.size()&&b.size()==s.size());for(std::size_t\
    \ i=0;i<s.size();++i)\n            assert((a[i]-'0'+b[i]-'0')%3==s[i]-'0');\n\
    \        assert(std::max(a,b)==*best);++checks;\n    });\n    words(\"abc\",8,[](const\
    \ S&s){std::size_t best=0;auto valid=[](const S&w){for(std::size_t i=2;i<w.size();++i)if(w[i]==w[i-1]&&w[i]==w[i-2])return\
    \ false;\n        for(std::size_t i=3;i<w.size();++i)if(w[i]==w[i-1]&&w[i-2]==w[i-3])return\
    \ false;\n        return true;};\n        for(unsigned m=0;m<(1u<<s.size());++m){S\
    \ w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];if(valid(w))best=std::max(best,w.size());}\n\
    \        auto got=erase_three_or_double_double(s);std::size_t p=0;for(char c:s)if(p<got.size()&&c==got[p])++p;\n\
    \        assert(got.size()==best&&valid(got)&&p==best);++checks;\n    });\n}\n\
    int main(){fills();games();periodic();choice();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  dependsOn:
  - daily/string/ContestWordGameAndGrowth.hpp
  isVerificationFile: false
  path: tests/sequence_text2_07.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_07.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_07.cpp
- /library/tests/sequence_text2_07.cpp.html
title: tests/sequence_text2_07.cpp
---
