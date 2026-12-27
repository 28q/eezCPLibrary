---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BracketWalksAndLiteralAssembly.hpp
    title: "\u62EC\u5F27\u4E0A\u306E\u6B69\u884C\u30FB\u56DE\u8EE2\u4FEE\u5FA9\u3068\
      \u8907\u6570\u8A9E\u304B\u3089\u306E\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BracketWalksAndLiteralAssembly.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BracketWalksAndLiteralAssembly.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\nclass DynamicDyckWalkOnWord{\n    std::string\
    \ s_;std::set<std::size_t> same_;\n    void refresh(std::size_t i){if(i>=s_.size()||i+1==s_.size())return;if(s_[i]==s_[i+1])same_.insert(i);else\
    \ same_.erase(i);}\npublic:\n    explicit DynamicDyckWalkOnWord(std::string s):s_(std::move(s)){for(std::size_t\
    \ i=0;i<s_.size();++i){if(s_[i]!='('&&s_[i]!=')')throw std::invalid_argument(\"\
    expected brackets\");refresh(i);}}\n    bool possible()const{return !s_.empty()&&s_.size()%2==0&&s_.front()=='('&&s_.back()==')'&&(same_.empty()||(s_[*same_.begin()]=='('&&s_[*same_.rbegin()]==')'));}\n\
    \    bool flip(std::size_t i){if(i>=s_.size())throw std::out_of_range(\"bracket\"\
    );s_[i]=s_[i]=='('?')':'(';if(i)refresh(i-1);refresh(i);return possible();}\n\
    };\ninline std::int64_t sum_balancing_costs_by_rotations_or_insertions(std::string_view\
    \ s){\n    if(s.size()>1000000)throw std::length_error(\"exact sum length limit\"\
    );\n    int n=int(s.size()),h=0;std::vector<std::int64_t> freq(2*n+1);std::vector<std::pair<int,int>>\
    \ stack;\n    std::int64_t mins=0,tail=0;auto accept=[&](int v){++freq[v+n];int\
    \ count=1;while(!stack.empty()&&stack.back().first>=v){auto [u,k]=stack.back();stack.pop_back();tail-=std::int64_t(u)*k;count+=k;}stack.emplace_back(v,count);tail+=std::int64_t(v)*count;mins+=tail-v;};\n\
    \    accept(0);for(char c:s){if(c!='('&&c!=')')throw std::invalid_argument(\"\
    expected brackets\");h+=c=='('?1:-1;accept(h);}\n    std::int64_t maxima=0,less=0;for(int\
    \ v=-n;v<=n;++v){auto f=freq[v+n];maxima+=v*(less*f+f*(f-1)/2);less+=f;}return\
    \ maxima-mins;\n}\nstruct SourceWordPiece{std::size_t row,start,length;};\ninline\
    \ std::optional<std::vector<SourceWordPiece>> spell_by_multiword_factors_of_length_at_least_two(std::span<const\
    \ std::string> words,std::string_view target){\n    std::map<std::string_view,SourceWordPiece>\
    \ dict;for(std::size_t row=0;row<words.size();++row){std::string_view w=words[row];for(std::size_t\
    \ i=0;i<w.size();++i)for(unsigned k:{2,3})if(w.size()-i>=k)dict.try_emplace(w.substr(i,k),row,i,k);}\n\
    \    std::vector<std::optional<SourceWordPiece>> prev(target.size()+1);prev[0]=SourceWordPiece{};for(std::size_t\
    \ i=0;i<target.size();++i)if(prev[i]){\n        for(unsigned k:{2,3})if(target.size()-i>=k){auto\
    \ it=dict.find(target.substr(i,k));if(it!=dict.end())prev[i+k]=it->second;}\n\
    \    }\n    if(!prev.back())return {};\n    std::vector<SourceWordPiece> out;for(auto\
    \ i=target.size();i;){auto v=*prev[i];out.push_back(v);i-=v.length;}std::reverse(out.begin(),out.end());return\
    \ out;\n}\ninline std::optional<std::string> relabel_word_into_lexicographic_interval(std::string_view\
    \ s,std::string_view lo,std::string_view hi,int alphabet){\n    if(s.size()!=lo.size()||lo.size()!=hi.size()||alphabet<0||alphabet>26)throw\
    \ std::invalid_argument(\"invalid bounds\");\n    for(auto w:{s,lo,hi})for(char\
    \ c:w)if(c<'a'||c>='a'+alphabet)throw std::invalid_argument(\"letter outside alphabet\"\
    );\n    if(lo>hi)return {};\n    using A=std::array<int,26>;A map;map.fill(-1);std::array<bool,26>\
    \ used{};std::optional<A> pivot;bool exact=true;\n    for(std::size_t i=0;i<s.size();++i){int\
    \ c=s[i]-'a',v=lo[i]-'a';if(map[c]>=0){if(map[c]==v)continue;if(map[c]>v)pivot=map;exact=false;break;}\n\
    \        for(int d=v+1;d<alphabet;++d)if(!used[d]){pivot=map;(*pivot)[c]=d;break;}\n\
    \        if(used[v]){exact=false;break;}used[v]=true;map[c]=v;\n    }\n    if(!exact){if(!pivot)return\
    \ {};map=*pivot;}used.fill(false);for(auto v:map)if(v>=0)used[v]=true;int next=0;\n\
    \    auto fill=[&](int c){if(map[c]<0){while(used[next])++next;map[c]=next;used[next]=true;}};\n\
    \    std::string image;image.reserve(s.size());for(char c:s){fill(c-'a');image+=char('a'+map[c-'a']);}\n\
    \    if(image>hi)return {};\n    std::string key(alphabet,'a');for(int j=0;j<alphabet;++j){fill(j);key[j]=char('a'+map[j]);}return\
    \ key;\n}\nstruct EqualPairRepaintPlan{std::size_t length;std::vector<std::pair<std::size_t,char>>\
    \ steps;};\ninline EqualPairRepaintPlan shortest_by_equal_pair_repaint_merge(std::string_view\
    \ s,char final_letter='a'){\n    auto eq=std::adjacent_find(s.begin(),s.end());if(eq==s.end())return\
    \ {s.size(),{}};\n    auto i=std::size_t(eq-s.begin()),right=i+2;EqualPairRepaintPlan\
    \ out{1,{}};out.steps.reserve(s.size()-1);\n    for(;;){char c=i?s[i-1]:(right<s.size()?s[right]:final_letter);out.steps.emplace_back(i,c);if(i)--i;else\
    \ if(right<s.size())++right;else break;}return out;\n}\ninline std::string least_word_after_exact_reversals_or_mirror_appends(std::string_view\
    \ w,std::uint64_t moves){\n    if(!moves)return std::string(w);\n    std::string\
    \ s(w),r(w.rbegin(),w.rend());auto& base=moves%2?r:s;auto& other=moves%2?s:r;\n\
    \    auto candidate=other+base;return std::min(base,candidate);\n}\nstruct TypingInsertion{std::size_t\
    \ index;char letter;std::uint64_t score;};\ninline std::optional<TypingInsertion>\
    \ maximize_typing_transitions_by_one_insertion(std::string_view s,std::string_view\
    \ allowed=\"abcdefghijklmnopqrstuvwxyz\"){\n    if(allowed.empty())return {};\n\
    \    std::uint64_t base=s.empty()?0:2;for(std::size_t i=1;i<s.size();++i)base+=1+(s[i]!=s[i-1]);std::optional<TypingInsertion>\
    \ best;\n    for(std::size_t i=0;i<=s.size();++i){for(char c:allowed){int add;if(s.empty())add=2;else\
    \ if(i==0)add=1+(c!=s[0]);else if(i==s.size())add=1+(c!=s.back());else add=1+(c!=s[i-1])+(c!=s[i])-(s[i-1]!=s[i]);\n\
    \        auto val=base+std::uint64_t(add);if(!best||val>best->score)best=TypingInsertion{i,c,val};\n\
    \    }}\n    return best;\n}\nstruct NestedWordLevel{std::size_t words=0,longest=0;};\n\
    inline std::vector<NestedWordLevel> word_runs_by_parenthesis_depth(std::string_view\
    \ s){\n    std::vector<NestedWordLevel> prof(1);std::size_t d=0;auto letter=[](char\
    \ c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z');};for(std::size_t i=0;i<s.size();){\n\
    \        if(letter(s[i])){auto j=i+1;while(j<s.size()&&letter(s[j]))++j;++prof[d].words;prof[d].longest=std::max(prof[d].longest,j-i);i=j;continue;}\n\
    \        auto c=s[i++];if(c=='('){if(++d==prof.size())prof.emplace_back();}else\
    \ if(c==')'){if(!d)throw std::invalid_argument(\"extra closing parenthesis\");--d;}else\
    \ if(c!='_')throw std::invalid_argument(\"invalid separator\");\n    }if(d)throw\
    \ std::invalid_argument(\"unclosed parenthesis\");return prof;\n}\ninline std::int64_t\
    \ even_odd_factor_take_game_margin(std::string_view s){\n    auto value=[](char\
    \ c){if(c<'a'||c>'z')throw std::invalid_argument(\"expected lowercase\");return\
    \ c-'a'+1;};if(s.size()>std::uint64_t(std::numeric_limits<std::int64_t>::max())/26)throw\
    \ std::length_error(\"game score\");\n    std::int64_t total=0;for(auto c:s)total+=value(c);return\
    \ s.size()%2?total-2*std::min(value(s.front()),value(s.back())):total;\n}\ninline\
    \ std::optional<std::vector<std::size_t>> erase_chosen_letters_first_occurrences(std::string_view\
    \ s,std::string_view target){\n    std::array<std::size_t,256> left{},need{};for(unsigned\
    \ char c:s)++left[c];for(unsigned char c:target)++need[c];for(int c=0;c<256;++c){if(need[c]>left[c])return\
    \ {};left[c]-=need[c];}\n    std::vector<std::size_t> removed;std::size_t j=0;for(std::size_t\
    \ i=0;i<s.size();++i){auto c=static_cast<unsigned char>(s[i]);if(left[c]){--left[c];removed.push_back(i);}else\
    \ if(j==target.size()||s[i]!=target[j++])return {};}return removed;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"tests/sequence_text2_45_samples.cpp\"\n#include <iostream>\n\
    using namespace eez::daily;using S=std::string;using Z=std::size_t;\nint main(int\
    \ argc,char**argv){if(argc!=2)return 2;S op=argv[1],s,t,lo,hi;int n,m,k,q,T=1;if(op!=\"\
    CF1838D\"&&op!=\"CF723B\")std::cin>>T;while(T--){\nif(op==\"CF1838D\"){std::cin>>n>>q>>s;DynamicDyckWalkOnWord\
    \ ix(s);while(q--){std::cin>>k;std::cout<<(ix.flip(k-1)?\"YES\":\"NO\")<<' ';}}\n\
    else if(op==\"CF1750E\"){std::cin>>n>>s;std::cout<<sum_balancing_costs_by_rotations_or_insertions(s);}\n\
    else if(op==\"CF1624E\"){std::cin>>n>>m;std::vector<S> w(n);for(auto& a:w)std::cin>>a;std::cin>>t;auto\
    \ p=spell_by_multiword_factors_of_length_at_least_two(w,t);if(p){S r;for(auto\
    \ [i,l,k0]:*p){if(i>=w.size()||l+k0>w[i].size()||k0<2)return 4;r+=w[i].substr(l,k0);}if(r!=t)return\
    \ 4;}std::cout<<(p?\"YES\":\"NO\");}\nelse if(op==\"CF1085E\"){std::cin>>k>>s>>lo>>hi;auto\
    \ key=relabel_word_into_lexicographic_interval(s,lo,hi,k);if(key){S a=*key;std::sort(a.begin(),a.end());for(int\
    \ j=0;j<k;++j)if(a[j]!='a'+j)return 4;S r;for(char c:s)r+=(*key)[c-'a'];if(r<lo||r>hi)return\
    \ 4;}std::cout<<(key?\"YES\":\"NO\");}\nelse if(op==\"CF2065B\"){std::cin>>s;std::cout<<shortest_by_equal_pair_repaint_merge(s).length;}\n\
    else if(op==\"CF1935A\"){std::uint64_t count;std::cin>>count>>s;std::cout<<least_word_after_exact_reversals_or_mirror_appends(s,count);}\n\
    else if(op==\"CF1997A\"){std::cin>>s;auto p=*maximize_typing_transitions_by_one_insertion(s);s.insert(p.index,1,p.letter);int\
    \ score=2;for(Z i=1;i<s.size();++i)score+=1+(s[i-1]!=s[i]);if(p.score!=std::uint64_t(score))return\
    \ 4;std::cout<<score;}\nelse if(op==\"CF723B\"){std::cin>>n>>s;auto levels=word_runs_by_parenthesis_depth(s);std::cout<<levels[0].longest<<'\
    \ '<<(levels.size()>1?levels[1].words:0);}\nelse if(op==\"CF1673A\"){std::cin>>s;auto\
    \ x=even_odd_factor_take_game_margin(s);std::cout<<(x>0?\"Alice\":\"Bob\")<<'\
    \ '<<std::abs(x);}\nelse if(op==\"CF1666D\"){std::cin>>s>>t;std::cout<<(erase_chosen_letters_first_occurrences(s,t)?\"\
    YES\":\"NO\");}\nelse return 3;\nstd::cout<<' ';}}\n"
  code: '#include "../daily/string/BracketWalksAndLiteralAssembly.hpp"

    #include <iostream>

    using namespace eez::daily;using S=std::string;using Z=std::size_t;

    int main(int argc,char**argv){if(argc!=2)return 2;S op=argv[1],s,t,lo,hi;int n,m,k,q,T=1;if(op!="CF1838D"&&op!="CF723B")std::cin>>T;while(T--){

    if(op=="CF1838D"){std::cin>>n>>q>>s;DynamicDyckWalkOnWord ix(s);while(q--){std::cin>>k;std::cout<<(ix.flip(k-1)?"YES":"NO")<<''
    '';}}

    else if(op=="CF1750E"){std::cin>>n>>s;std::cout<<sum_balancing_costs_by_rotations_or_insertions(s);}

    else if(op=="CF1624E"){std::cin>>n>>m;std::vector<S> w(n);for(auto& a:w)std::cin>>a;std::cin>>t;auto
    p=spell_by_multiword_factors_of_length_at_least_two(w,t);if(p){S r;for(auto [i,l,k0]:*p){if(i>=w.size()||l+k0>w[i].size()||k0<2)return
    4;r+=w[i].substr(l,k0);}if(r!=t)return 4;}std::cout<<(p?"YES":"NO");}

    else if(op=="CF1085E"){std::cin>>k>>s>>lo>>hi;auto key=relabel_word_into_lexicographic_interval(s,lo,hi,k);if(key){S
    a=*key;std::sort(a.begin(),a.end());for(int j=0;j<k;++j)if(a[j]!=''a''+j)return
    4;S r;for(char c:s)r+=(*key)[c-''a''];if(r<lo||r>hi)return 4;}std::cout<<(key?"YES":"NO");}

    else if(op=="CF2065B"){std::cin>>s;std::cout<<shortest_by_equal_pair_repaint_merge(s).length;}

    else if(op=="CF1935A"){std::uint64_t count;std::cin>>count>>s;std::cout<<least_word_after_exact_reversals_or_mirror_appends(s,count);}

    else if(op=="CF1997A"){std::cin>>s;auto p=*maximize_typing_transitions_by_one_insertion(s);s.insert(p.index,1,p.letter);int
    score=2;for(Z i=1;i<s.size();++i)score+=1+(s[i-1]!=s[i]);if(p.score!=std::uint64_t(score))return
    4;std::cout<<score;}

    else if(op=="CF723B"){std::cin>>n>>s;auto levels=word_runs_by_parenthesis_depth(s);std::cout<<levels[0].longest<<''
    ''<<(levels.size()>1?levels[1].words:0);}

    else if(op=="CF1673A"){std::cin>>s;auto x=even_odd_factor_take_game_margin(s);std::cout<<(x>0?"Alice":"Bob")<<''
    ''<<std::abs(x);}

    else if(op=="CF1666D"){std::cin>>s>>t;std::cout<<(erase_chosen_letters_first_occurrences(s,t)?"YES":"NO");}

    else return 3;

    std::cout<<'' '';}}

    '
  dependsOn:
  - daily/string/BracketWalksAndLiteralAssembly.hpp
  isVerificationFile: false
  path: tests/sequence_text2_45_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_45_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_45_samples.cpp
- /library/tests/sequence_text2_45_samples.cpp.html
title: tests/sequence_text2_45_samples.cpp
---
