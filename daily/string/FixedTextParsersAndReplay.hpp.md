---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_50.cpp
    title: tests/sequence_text2_50.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_50_samples.cpp
    title: tests/sequence_text2_50_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/FixedTextParsersAndReplay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/FixedTextParsersAndReplay.hpp
  bundledCode: "#line 2 \"daily/string/FixedTextParsersAndReplay.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/FixedTextParsersAndReplay.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    namespace eez::daily {\nstruct GroupGarbageCounts { std::uint64_t groups,depth_score,garbage_bytes;\
    \ };\ninline GroupGarbageCounts scan_groups_with_cancelled_garbage(std::string_view\
    \ s){\n    if(s.empty()||s.front()!='{')throw std::invalid_argument(\"root group\"\
    );\n    if(s.size()>1000000000u)throw std::length_error(\"group count\");\n  \
    \  GroupGarbageCounts out{};std::vector<unsigned char> stack;bool garbage=false;\n\
    \    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(garbage){if(c=='!'){if(++i==s.size())throw\
    \ std::invalid_argument(\"cancelled end\");}else if(c=='>')garbage=false;else\
    \ ++out.garbage_bytes;continue;}\n        if(c=='{'||c=='<'){if(stack.empty()){if(i||c=='<')throw\
    \ std::invalid_argument(\"extra root\");}else{if(stack.back()==2)throw std::invalid_argument(\"\
    missing comma\");stack.back()=2;}if(c=='{'){stack.push_back(0);++out.groups;out.depth_score+=stack.size();}else\
    \ garbage=true;}\n        else if(c=='}'){if(stack.empty()||stack.back()==1)throw\
    \ std::invalid_argument(\"unmatched close\");stack.pop_back();}\n        else\
    \ if(c==','){if(stack.empty()||stack.back()!=2)throw std::invalid_argument(\"\
    empty item\");stack.back()=1;}\n        else throw std::invalid_argument(\"unexpected\
    \ group symbol\");\n    }if(garbage||!stack.empty())throw std::invalid_argument(\"\
    unfinished group\");return out;\n}\ninline int compare_nested_integer_packets(std::string_view\
    \ a,std::string_view b){\n    using Z=std::size_t;struct Node {std::string_view\
    \ digits;std::vector<Z> child;};\n    auto parse=[](std::string_view s){std::vector<Node>\
    \ tree;Z p=0;auto expr=[&](auto self,unsigned depth)->Z{\n        if(depth>256||p==s.size()){throw\
    \ std::invalid_argument(\"depth limit or missing packet\");}Z id=tree.size();tree.emplace_back();\n\
    \        if(s[p]=='['){++p;if(p<s.size()&&s[p]==']'){++p;return id;}for(;;){auto\
    \ v=self(self,depth+1);tree[id].child.push_back(v);if(p==s.size())throw std::invalid_argument(\"\
    unterminated list\");char c=s[p++];if(c==']')break;if(c!=',')throw std::invalid_argument(\"\
    list separator\");}}\n        else{Z start=p;while(p<s.size()&&s[p]>='0'&&s[p]<='9')++p;if(p==start)throw\
    \ std::invalid_argument(\"integer expected\");while(start+1<p&&s[start]=='0')++start;tree[id].digits=s.substr(start,p-start);}return\
    \ id;};\n        expr(expr,0);if(p!=s.size())throw std::invalid_argument(\"trailing\
    \ packet bytes\");return tree;};\n    auto x=parse(a),y=parse(b);auto cmp=[&](auto\
    \ self,Z i,Z j)->int{const auto&A=x[i];const auto&B=y[j];bool ia=!A.digits.empty(),ib=!B.digits.empty();if(ia&&ib){if(A.digits.size()!=B.digits.size())return\
    \ A.digits.size()<B.digits.size()?-1:1;return A.digits<B.digits?-1:(A.digits>B.digits);}\n\
    \        Z n=ia?1:A.child.size(),m=ib?1:B.child.size();for(Z k=0;k<std::min(m,n);++k){int\
    \ c=self(self,ia?i:A.child[k],ib?j:B.child[k]);if(c)return c;}return n<m?-1:n>m;};return\
    \ cmp(cmp,0,0);\n}\nstruct LiteralByteRepresentations {std::string decoded,requoted_source;};\n\
    inline LiteralByteRepresentations measure_and_requote_hex_byte_literal(std::string_view\
    \ s){\n    if(s.size()<2||s.front()!='\"'||s.back()!='\"')throw std::invalid_argument(\"\
    quoted literal\");\n    LiteralByteRepresentations out;auto hex=[](char c)->int{if(c>='0'&&c<='9')return\
    \ c-'0';if(c>='A'&&c<='F')return c-'A'+10;if(c>='a'&&c<='f')return c-'a'+10;throw\
    \ std::invalid_argument(\"hex digit\");};\n    for(std::size_t i=1;i+1<s.size();++i){char\
    \ c=s[i];if(c=='\"')throw std::invalid_argument(\"unescaped quote\");if(c=='\\\
    \\'){if(++i+1>=s.size())throw std::invalid_argument(\"trailing escape\");c=s[i];if(c=='x'){if(s.size()-i<4)throw\
    \ std::invalid_argument(\"truncated byte\");int upper=hex(s[i+1]),lower=hex(s[i+2]);c=static_cast<char>(upper*16+lower);i+=2;}else\
    \ if(c!='\"'&&c!='\\\\')throw std::invalid_argument(\"unknown escape\");}out.decoded+=c;}\n\
    \    out.requoted_source+='\"';for(char c:s){if(c=='\"'||c=='\\\\')out.requoted_source+='\\\
    \\';out.requoted_source+=c;}out.requoted_source+='\"';return out;\n}\ninline std::optional<std::uint64_t>\
    \ expanded_size_of_source_span_markers(std::string_view input,bool recursive){\n\
    \    using U=std::uint64_t;using Z=std::size_t;struct Bound{U v;bool over;};constexpr\
    \ U max=std::numeric_limits<U>::max();auto add=[](Bound a,Bound b){return a.over||b.over||b.v>max-a.v?Bound{0,true}:Bound{a.v+b.v,false};};auto\
    \ mul=[](Bound a,U b){if(!b)return Bound{0,false};return a.over||a.v>max/b?Bound{0,true}:Bound{a.v*b,false};};\n\
    \    std::string s;for(char c:input)if(c!=' '&&c!='\\t'&&c!='\\n'&&c!='\\r')s+=c;struct\
    \ Frame{Z end;U times;Bound length;};std::vector<Frame> st{{s.size(),1,{0,false}}};Z\
    \ i=0;\n    while(!st.empty()){if(i==st.back().end){auto f=st.back();st.pop_back();auto\
    \ length=mul(f.length,f.times);if(st.empty()){if(length.over)return std::nullopt;return\
    \ length.v;}st.back().length=add(st.back().length,length);continue;}\n       \
    \ if(s[i]!='('){++i;st.back().length=add(st.back().length,{1,false});continue;}\n\
    \        ++i;auto num=[&](char term){U v=0;const char* end=s.data()+st.back().end;auto\
    \ [p,e]=std::from_chars(s.data()+i,end,v);if(e!=std::errc()||p==end||*p!=term)throw\
    \ std::invalid_argument(\"span marker\");i=Z(p-s.data())+1;return v;};\n     \
    \   auto span=num('x'),times=num(')');if(span>st.back().end-i)throw std::invalid_argument(\"\
    source span exceeds its frame\");\n        if(recursive)st.push_back({i+Z(span),times,{0,false}});else{st.back().length=add(st.back().length,mul({span,false},times));i+=Z(span);}\n\
    \    }throw std::logic_error(\"root marker\");\n}\nstruct ListingDirectoryTotal\
    \ {std::size_t parent;std::string name;std::uint64_t bytes;};\nclass LiteralDirectoryListing\
    \ {\n    using Z=std::size_t;using U=std::uint64_t;using Key=std::pair<Z,std::string>;\n\
    \    std::vector<ListingDirectoryTotal> d_{{0,\"/\",0}};std::map<Key,Z> dirs_;std::map<Key,U>\
    \ files_;Z here_=0;\n    Key key(std::string_view name)const{if(name.empty()||name==\"\
    .\"||name==\"..\"||name.find('/')!=name.npos)throw std::invalid_argument(\"single\
    \ path component\");return {here_,std::string(name)};}\npublic:\n    void to_root(){here_=0;}\
    \ void up(){here_=d_[here_].parent;}\n    Z directory(std::string_view name){auto\
    \ k=key(name);if(files_.contains(k))throw std::invalid_argument(\"file exists\"\
    );auto[it,ok]=dirs_.emplace(k,d_.size());if(ok)d_.push_back({here_,k.second,0});return\
    \ it->second;}\n    void enter(std::string_view name){here_=directory(name);}\n\
    \    void file(std::string_view name,U bytes){auto k=key(name);if(dirs_.contains(k))throw\
    \ std::invalid_argument(\"directory exists\");auto[it,ok]=files_.emplace(k,bytes);if(!ok){if(it->second!=bytes)throw\
    \ std::invalid_argument(\"inconsistent repeat listing\");return;}if(bytes>std::numeric_limits<U>::max()-d_[here_].bytes){files_.erase(it);throw\
    \ std::overflow_error(\"local size\");}d_[here_].bytes+=bytes;}\n    std::vector<ListingDirectoryTotal>\
    \ totals()const{auto d=d_;for(Z i=d.size();--i>0;){auto&p=d[d[i].parent].bytes;if(d[i].bytes>std::numeric_limits<U>::max()-p)throw\
    \ std::overflow_error(\"subtree size\");p+=d[i].bytes;}return d;}\n};\nusing DigitBrailleCell=std::array<std::string,3>;\n\
    inline DigitBrailleCell decimal_braille_cell(char c){\n    constexpr std::array<std::string_view,10>\
    \ t={\".***\",\"*...\",\"*.*.\",\"**..\",\"**.*\",\"*..*\",\"***.\",\"****\",\"\
    *.**\",\".**.\"};if(c<'0'||c>'9')throw std::invalid_argument(\"digit\");auto v=t[c-'0'];return\
    \ {std::string(v.substr(0,2)),std::string(v.substr(2)),\"..\"};\n}\ninline std::optional<char>\
    \ read_decimal_braille_cell(const DigitBrailleCell& cell){for(char c='0';c<='9';++c)if(decimal_braille_cell(c)==cell)return\
    \ c;return std::nullopt;}\nstruct MirrorEndpointStep { char side;std::size_t position;\
    \ };\ninline std::string apply_endpoint_mirror_step(const std::string&s,MirrorEndpointStep\
    \ step){\n    auto j=step.position;if(s.size()<3||!j||j>=s.size()-1)throw std::invalid_argument(\"\
    mirror position\");if(step.side=='L'&&j){auto t=s.substr(1,j);std::reverse(t.begin(),t.end());return\
    \ t+s;}if(step.side=='R'&&j+1<s.size()){auto t=s.substr(j,s.size()-1-j);std::reverse(t.begin(),t.end());return\
    \ s+t;}throw std::invalid_argument(\"mirror side or endpoint\");\n}\ninline std::vector<MirrorEndpointStep>\
    \ make_palindrome_with_inner_endpoint_mirrors(std::string_view s){if(s.size()<3)throw\
    \ std::invalid_argument(\"at least three bytes\");if(std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ {};auto n=s.size();return {{'R',n-2},{'L',n-1},{'L',1}};}\nenum class DigitMoveEquationStatus{already,repaired,impossible};\n\
    struct DigitMoveEquation {DigitMoveEquationStatus status;std::string equality;std::size_t\
    \ source,insert_at;};\ninline DigitMoveEquation repair_sum_equality_by_one_digit_move(std::string_view\
    \ line){\n    if(line.size()>100)throw std::length_error(\"equation length 100\"\
    );\n    auto eval=[](std::string_view e)->std::optional<std::int64_t>{std::int64_t\
    \ total=0;int sign=1;std::size_t i=0;for(;;){auto l=i;std::int64_t v=0;while(i<e.size()&&e[i]>='0'&&e[i]<='9'){if(i-l==10)return\
    \ std::nullopt;v=10*v+(e[i++]-'0');}if(i==l||(i-l>1&&e[l]=='0'))return std::nullopt;total+=v*sign;if(i==e.size())return\
    \ total;char c=e[i++];if(c!='+'&&c!='-')return std::nullopt;sign=c=='+'?1:-1;}};\n\
    \    auto equal=[&](std::string_view s)->std::optional<bool>{auto ix=s.find('=');if(ix==s.npos)return\
    \ std::nullopt;auto a=eval(s.substr(0,ix)),b=eval(s.substr(ix+1));if(!a||!b)return\
    \ std::nullopt;return *a==*b;};auto original=equal(line);if(!original)throw std::invalid_argument(\"\
    invalid input equality\");if(*original)return {DigitMoveEquationStatus::already,std::string(line),0,0};\n\
    \    for(std::size_t i=0;i<line.size();++i){char c=line[i];if(c<'0'||c>'9')continue;std::string\
    \ cut(line);cut.erase(i,1);for(std::size_t j=0;j<=cut.size();++j){if(i==j)continue;auto\
    \ s=cut;s.insert(j,1,c);if(equal(s).value_or(false))return {DigitMoveEquationStatus::repaired,std::move(s),i,j};}}\n\
    \    return {DigitMoveEquationStatus::impossible,\"\",0,0};\n}\ninline std::uint64_t\
    \ sum_embedded_short_multiplications(std::string_view s,bool honor_switches=false){\n\
    \    bool enabled=true;std::uint64_t out=0;for(std::size_t i=0;i<s.size();){auto\
    \ rest=s.substr(i);if(honor_switches&&rest.starts_with(\"do()\")){enabled=true;i+=4;continue;}if(honor_switches&&rest.starts_with(\"\
    don't()\")){enabled=false;i+=7;continue;}\n        if(!rest.starts_with(\"mul(\"\
    )){++i;continue;}std::size_t p=4;auto num=[&](char term)->std::optional<unsigned>{auto\
    \ start=p;unsigned v=0;while(p<rest.size()&&p-start<3&&rest[p]>='0'&&rest[p]<='9'){v=v*10+unsigned(rest[p++]-'0');}if(start==p||p==rest.size()||rest[p++]!=term)return\
    \ std::nullopt;return v;};auto a=num(',');if(!a){++i;continue;}auto b=num(')');if(!b){++i;continue;}auto\
    \ val=(*a) * (*b);if(enabled){if(val>std::numeric_limits<std::uint64_t>::max()-out)throw\
    \ std::overflow_error(\"sum\");out+=val;}i+=p;}return out;\n}\nstruct LabeledStackMove{std::size_t\
    \ count,from,to;};\ninline std::vector<std::string> replay_labeled_batch_stack_moves(std::vector<std::string>\
    \ stacks,const std::vector<LabeledStackMove>& moves,bool preserve_order){\n  \
    \  for(auto [n,i,j]:moves){if(i>=stacks.size()||j>=stacks.size()||n>stacks[i].size())throw\
    \ std::invalid_argument(\"invalid labeled stack move\");if(i==j||!n)continue;auto\
    \ p=stacks[i].size()-n;if(preserve_order)stacks[j].append(stacks[i],p,n);else\
    \ stacks[j].append(stacks[i].rbegin(),stacks[i].rbegin()+static_cast<std::ptrdiff_t>(n));stacks[i].resize(p);}return\
    \ stacks;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FixedTextParsersAndReplay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/FixedTextParsersAndReplay.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <charconv>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    namespace eez::daily {\nstruct GroupGarbageCounts { std::uint64_t groups,depth_score,garbage_bytes;\
    \ };\ninline GroupGarbageCounts scan_groups_with_cancelled_garbage(std::string_view\
    \ s){\n    if(s.empty()||s.front()!='{')throw std::invalid_argument(\"root group\"\
    );\n    if(s.size()>1000000000u)throw std::length_error(\"group count\");\n  \
    \  GroupGarbageCounts out{};std::vector<unsigned char> stack;bool garbage=false;\n\
    \    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(garbage){if(c=='!'){if(++i==s.size())throw\
    \ std::invalid_argument(\"cancelled end\");}else if(c=='>')garbage=false;else\
    \ ++out.garbage_bytes;continue;}\n        if(c=='{'||c=='<'){if(stack.empty()){if(i||c=='<')throw\
    \ std::invalid_argument(\"extra root\");}else{if(stack.back()==2)throw std::invalid_argument(\"\
    missing comma\");stack.back()=2;}if(c=='{'){stack.push_back(0);++out.groups;out.depth_score+=stack.size();}else\
    \ garbage=true;}\n        else if(c=='}'){if(stack.empty()||stack.back()==1)throw\
    \ std::invalid_argument(\"unmatched close\");stack.pop_back();}\n        else\
    \ if(c==','){if(stack.empty()||stack.back()!=2)throw std::invalid_argument(\"\
    empty item\");stack.back()=1;}\n        else throw std::invalid_argument(\"unexpected\
    \ group symbol\");\n    }if(garbage||!stack.empty())throw std::invalid_argument(\"\
    unfinished group\");return out;\n}\ninline int compare_nested_integer_packets(std::string_view\
    \ a,std::string_view b){\n    using Z=std::size_t;struct Node {std::string_view\
    \ digits;std::vector<Z> child;};\n    auto parse=[](std::string_view s){std::vector<Node>\
    \ tree;Z p=0;auto expr=[&](auto self,unsigned depth)->Z{\n        if(depth>256||p==s.size()){throw\
    \ std::invalid_argument(\"depth limit or missing packet\");}Z id=tree.size();tree.emplace_back();\n\
    \        if(s[p]=='['){++p;if(p<s.size()&&s[p]==']'){++p;return id;}for(;;){auto\
    \ v=self(self,depth+1);tree[id].child.push_back(v);if(p==s.size())throw std::invalid_argument(\"\
    unterminated list\");char c=s[p++];if(c==']')break;if(c!=',')throw std::invalid_argument(\"\
    list separator\");}}\n        else{Z start=p;while(p<s.size()&&s[p]>='0'&&s[p]<='9')++p;if(p==start)throw\
    \ std::invalid_argument(\"integer expected\");while(start+1<p&&s[start]=='0')++start;tree[id].digits=s.substr(start,p-start);}return\
    \ id;};\n        expr(expr,0);if(p!=s.size())throw std::invalid_argument(\"trailing\
    \ packet bytes\");return tree;};\n    auto x=parse(a),y=parse(b);auto cmp=[&](auto\
    \ self,Z i,Z j)->int{const auto&A=x[i];const auto&B=y[j];bool ia=!A.digits.empty(),ib=!B.digits.empty();if(ia&&ib){if(A.digits.size()!=B.digits.size())return\
    \ A.digits.size()<B.digits.size()?-1:1;return A.digits<B.digits?-1:(A.digits>B.digits);}\n\
    \        Z n=ia?1:A.child.size(),m=ib?1:B.child.size();for(Z k=0;k<std::min(m,n);++k){int\
    \ c=self(self,ia?i:A.child[k],ib?j:B.child[k]);if(c)return c;}return n<m?-1:n>m;};return\
    \ cmp(cmp,0,0);\n}\nstruct LiteralByteRepresentations {std::string decoded,requoted_source;};\n\
    inline LiteralByteRepresentations measure_and_requote_hex_byte_literal(std::string_view\
    \ s){\n    if(s.size()<2||s.front()!='\"'||s.back()!='\"')throw std::invalid_argument(\"\
    quoted literal\");\n    LiteralByteRepresentations out;auto hex=[](char c)->int{if(c>='0'&&c<='9')return\
    \ c-'0';if(c>='A'&&c<='F')return c-'A'+10;if(c>='a'&&c<='f')return c-'a'+10;throw\
    \ std::invalid_argument(\"hex digit\");};\n    for(std::size_t i=1;i+1<s.size();++i){char\
    \ c=s[i];if(c=='\"')throw std::invalid_argument(\"unescaped quote\");if(c=='\\\
    \\'){if(++i+1>=s.size())throw std::invalid_argument(\"trailing escape\");c=s[i];if(c=='x'){if(s.size()-i<4)throw\
    \ std::invalid_argument(\"truncated byte\");int upper=hex(s[i+1]),lower=hex(s[i+2]);c=static_cast<char>(upper*16+lower);i+=2;}else\
    \ if(c!='\"'&&c!='\\\\')throw std::invalid_argument(\"unknown escape\");}out.decoded+=c;}\n\
    \    out.requoted_source+='\"';for(char c:s){if(c=='\"'||c=='\\\\')out.requoted_source+='\\\
    \\';out.requoted_source+=c;}out.requoted_source+='\"';return out;\n}\ninline std::optional<std::uint64_t>\
    \ expanded_size_of_source_span_markers(std::string_view input,bool recursive){\n\
    \    using U=std::uint64_t;using Z=std::size_t;struct Bound{U v;bool over;};constexpr\
    \ U max=std::numeric_limits<U>::max();auto add=[](Bound a,Bound b){return a.over||b.over||b.v>max-a.v?Bound{0,true}:Bound{a.v+b.v,false};};auto\
    \ mul=[](Bound a,U b){if(!b)return Bound{0,false};return a.over||a.v>max/b?Bound{0,true}:Bound{a.v*b,false};};\n\
    \    std::string s;for(char c:input)if(c!=' '&&c!='\\t'&&c!='\\n'&&c!='\\r')s+=c;struct\
    \ Frame{Z end;U times;Bound length;};std::vector<Frame> st{{s.size(),1,{0,false}}};Z\
    \ i=0;\n    while(!st.empty()){if(i==st.back().end){auto f=st.back();st.pop_back();auto\
    \ length=mul(f.length,f.times);if(st.empty()){if(length.over)return std::nullopt;return\
    \ length.v;}st.back().length=add(st.back().length,length);continue;}\n       \
    \ if(s[i]!='('){++i;st.back().length=add(st.back().length,{1,false});continue;}\n\
    \        ++i;auto num=[&](char term){U v=0;const char* end=s.data()+st.back().end;auto\
    \ [p,e]=std::from_chars(s.data()+i,end,v);if(e!=std::errc()||p==end||*p!=term)throw\
    \ std::invalid_argument(\"span marker\");i=Z(p-s.data())+1;return v;};\n     \
    \   auto span=num('x'),times=num(')');if(span>st.back().end-i)throw std::invalid_argument(\"\
    source span exceeds its frame\");\n        if(recursive)st.push_back({i+Z(span),times,{0,false}});else{st.back().length=add(st.back().length,mul({span,false},times));i+=Z(span);}\n\
    \    }throw std::logic_error(\"root marker\");\n}\nstruct ListingDirectoryTotal\
    \ {std::size_t parent;std::string name;std::uint64_t bytes;};\nclass LiteralDirectoryListing\
    \ {\n    using Z=std::size_t;using U=std::uint64_t;using Key=std::pair<Z,std::string>;\n\
    \    std::vector<ListingDirectoryTotal> d_{{0,\"/\",0}};std::map<Key,Z> dirs_;std::map<Key,U>\
    \ files_;Z here_=0;\n    Key key(std::string_view name)const{if(name.empty()||name==\"\
    .\"||name==\"..\"||name.find('/')!=name.npos)throw std::invalid_argument(\"single\
    \ path component\");return {here_,std::string(name)};}\npublic:\n    void to_root(){here_=0;}\
    \ void up(){here_=d_[here_].parent;}\n    Z directory(std::string_view name){auto\
    \ k=key(name);if(files_.contains(k))throw std::invalid_argument(\"file exists\"\
    );auto[it,ok]=dirs_.emplace(k,d_.size());if(ok)d_.push_back({here_,k.second,0});return\
    \ it->second;}\n    void enter(std::string_view name){here_=directory(name);}\n\
    \    void file(std::string_view name,U bytes){auto k=key(name);if(dirs_.contains(k))throw\
    \ std::invalid_argument(\"directory exists\");auto[it,ok]=files_.emplace(k,bytes);if(!ok){if(it->second!=bytes)throw\
    \ std::invalid_argument(\"inconsistent repeat listing\");return;}if(bytes>std::numeric_limits<U>::max()-d_[here_].bytes){files_.erase(it);throw\
    \ std::overflow_error(\"local size\");}d_[here_].bytes+=bytes;}\n    std::vector<ListingDirectoryTotal>\
    \ totals()const{auto d=d_;for(Z i=d.size();--i>0;){auto&p=d[d[i].parent].bytes;if(d[i].bytes>std::numeric_limits<U>::max()-p)throw\
    \ std::overflow_error(\"subtree size\");p+=d[i].bytes;}return d;}\n};\nusing DigitBrailleCell=std::array<std::string,3>;\n\
    inline DigitBrailleCell decimal_braille_cell(char c){\n    constexpr std::array<std::string_view,10>\
    \ t={\".***\",\"*...\",\"*.*.\",\"**..\",\"**.*\",\"*..*\",\"***.\",\"****\",\"\
    *.**\",\".**.\"};if(c<'0'||c>'9')throw std::invalid_argument(\"digit\");auto v=t[c-'0'];return\
    \ {std::string(v.substr(0,2)),std::string(v.substr(2)),\"..\"};\n}\ninline std::optional<char>\
    \ read_decimal_braille_cell(const DigitBrailleCell& cell){for(char c='0';c<='9';++c)if(decimal_braille_cell(c)==cell)return\
    \ c;return std::nullopt;}\nstruct MirrorEndpointStep { char side;std::size_t position;\
    \ };\ninline std::string apply_endpoint_mirror_step(const std::string&s,MirrorEndpointStep\
    \ step){\n    auto j=step.position;if(s.size()<3||!j||j>=s.size()-1)throw std::invalid_argument(\"\
    mirror position\");if(step.side=='L'&&j){auto t=s.substr(1,j);std::reverse(t.begin(),t.end());return\
    \ t+s;}if(step.side=='R'&&j+1<s.size()){auto t=s.substr(j,s.size()-1-j);std::reverse(t.begin(),t.end());return\
    \ s+t;}throw std::invalid_argument(\"mirror side or endpoint\");\n}\ninline std::vector<MirrorEndpointStep>\
    \ make_palindrome_with_inner_endpoint_mirrors(std::string_view s){if(s.size()<3)throw\
    \ std::invalid_argument(\"at least three bytes\");if(std::equal(s.begin(),s.end(),s.rbegin()))return\
    \ {};auto n=s.size();return {{'R',n-2},{'L',n-1},{'L',1}};}\nenum class DigitMoveEquationStatus{already,repaired,impossible};\n\
    struct DigitMoveEquation {DigitMoveEquationStatus status;std::string equality;std::size_t\
    \ source,insert_at;};\ninline DigitMoveEquation repair_sum_equality_by_one_digit_move(std::string_view\
    \ line){\n    if(line.size()>100)throw std::length_error(\"equation length 100\"\
    );\n    auto eval=[](std::string_view e)->std::optional<std::int64_t>{std::int64_t\
    \ total=0;int sign=1;std::size_t i=0;for(;;){auto l=i;std::int64_t v=0;while(i<e.size()&&e[i]>='0'&&e[i]<='9'){if(i-l==10)return\
    \ std::nullopt;v=10*v+(e[i++]-'0');}if(i==l||(i-l>1&&e[l]=='0'))return std::nullopt;total+=v*sign;if(i==e.size())return\
    \ total;char c=e[i++];if(c!='+'&&c!='-')return std::nullopt;sign=c=='+'?1:-1;}};\n\
    \    auto equal=[&](std::string_view s)->std::optional<bool>{auto ix=s.find('=');if(ix==s.npos)return\
    \ std::nullopt;auto a=eval(s.substr(0,ix)),b=eval(s.substr(ix+1));if(!a||!b)return\
    \ std::nullopt;return *a==*b;};auto original=equal(line);if(!original)throw std::invalid_argument(\"\
    invalid input equality\");if(*original)return {DigitMoveEquationStatus::already,std::string(line),0,0};\n\
    \    for(std::size_t i=0;i<line.size();++i){char c=line[i];if(c<'0'||c>'9')continue;std::string\
    \ cut(line);cut.erase(i,1);for(std::size_t j=0;j<=cut.size();++j){if(i==j)continue;auto\
    \ s=cut;s.insert(j,1,c);if(equal(s).value_or(false))return {DigitMoveEquationStatus::repaired,std::move(s),i,j};}}\n\
    \    return {DigitMoveEquationStatus::impossible,\"\",0,0};\n}\ninline std::uint64_t\
    \ sum_embedded_short_multiplications(std::string_view s,bool honor_switches=false){\n\
    \    bool enabled=true;std::uint64_t out=0;for(std::size_t i=0;i<s.size();){auto\
    \ rest=s.substr(i);if(honor_switches&&rest.starts_with(\"do()\")){enabled=true;i+=4;continue;}if(honor_switches&&rest.starts_with(\"\
    don't()\")){enabled=false;i+=7;continue;}\n        if(!rest.starts_with(\"mul(\"\
    )){++i;continue;}std::size_t p=4;auto num=[&](char term)->std::optional<unsigned>{auto\
    \ start=p;unsigned v=0;while(p<rest.size()&&p-start<3&&rest[p]>='0'&&rest[p]<='9'){v=v*10+unsigned(rest[p++]-'0');}if(start==p||p==rest.size()||rest[p++]!=term)return\
    \ std::nullopt;return v;};auto a=num(',');if(!a){++i;continue;}auto b=num(')');if(!b){++i;continue;}auto\
    \ val=(*a) * (*b);if(enabled){if(val>std::numeric_limits<std::uint64_t>::max()-out)throw\
    \ std::overflow_error(\"sum\");out+=val;}i+=p;}return out;\n}\nstruct LabeledStackMove{std::size_t\
    \ count,from,to;};\ninline std::vector<std::string> replay_labeled_batch_stack_moves(std::vector<std::string>\
    \ stacks,const std::vector<LabeledStackMove>& moves,bool preserve_order){\n  \
    \  for(auto [n,i,j]:moves){if(i>=stacks.size()||j>=stacks.size()||n>stacks[i].size())throw\
    \ std::invalid_argument(\"invalid labeled stack move\");if(i==j||!n)continue;auto\
    \ p=stacks[i].size()-n;if(preserve_order)stacks[j].append(stacks[i],p,n);else\
    \ stacks[j].append(stacks[i].rbegin(),stacks[i].rbegin()+static_cast<std::ptrdiff_t>(n));stacks[i].resize(p);}return\
    \ stacks;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/FixedTextParsersAndReplay.hpp
  requiredBy:
  - tests/sequence_text2_50.cpp
  - tests/sequence_text2_50_samples.cpp
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/FixedTextParsersAndReplay.hpp
layout: document
title: "\u56FA\u5B9A\u5F62\u5F0F\u306E\u69CB\u6587\u6728\u30FB\u6587\u5B57\u4F4D\u7F6E\
  \u306E\u79FB\u52D5\u3068\u8A18\u9332\u306E\u518D\u751F"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-scan-nested-groups-with-cancellable-garbage-runs"></a>

## 取消し付きの雑音を含む入れ子グループを数える

波括弧のグループはコンマ区切りの子グループまたは山括弧の雑音を含む。雑音中の感嘆符は次の一字を無効にする。グループ総数・深さの和・実際の雑音文字数を求める。

- **API:** `scan_groups_with_cancelled_garbage(s)`。単独の根グループを要求。空の項目・不整合な区切りは例外。長さ10億以下。
- **根拠:** 雑音の内側と外側で括弧の役割を切り替え、取消しは必ず次の一字だけ消費する。外側のスタックには次に子を置けるかを保持し、開く度にその深さを加える。
- **計算量:** $O(N)$ 時間、深さDで $O(D)$ 空間。

<a id="text-compare-nested-integer-packets-with-singleton-promotion"></a>

## 整数を一要素リストに昇格させる規則で入れ子列を比較する

非負整数またはそれらの入れ子リスト二つを与える。整数同士は数値順、リスト同士は辞書順、型が異なるとき整数を一要素リストとして昇格した比較結果を求める。

- **API:** `compare_nested_integer_packets(a,b)`。空白なし、深さ256以下。整数の桁数に固定幅制限はない。
- **根拠:** 構文を木に読み、一方の整数が他方のリストと比較される間だけ仮想一要素列と見る。最初の非等価な子が全体を決め、全て共通なら長さの大小で決まる。
- **計算量:** 両入力の総長Nで $O(N)$ 時間・空間。

<a id="text-decode-and-requote-literal-hexadecimal-byte-escapes"></a>

## 引用符付きバイト列を復元し元のソース自体を再引用する

二重引用符の内部で、引用符・逆斜線のエスケープと2桁16進エスケープだけを許す。実際のバイト列と、元ソース全体を値として表す新たなソースを求める。

- **API:** `measure_and_requote_hex_byte_literal(s)`。不完全な16進数や未対応エスケープは例外。NULもデータとして返す。
- **根拠:** 各通常字または完全なエスケープは一つのバイトに対応し、前から一意に消費できる。再引用は元表記の引用符と逆斜線を一字ずつ保護して外側の引用符を足す。
- **計算量:** $O(N)$ 時間・出力空間。

<a id="text-measure-expansion-of-length-delimited-source-markers"></a>

## 元の文字数を指定する繰り返し印の展開長を展開せず求める

入力中の(AxB)は次のA個の元文字をB回繰り返す。対象区間をそのまま使う形式と、その中も解釈する再帰形式の展開長を求める。

- **API:** `expanded_size_of_source_span_markers(input,recursive)`。空白を除いたソース文字数が幅。A,Bは非負64ビット。幅が親区間を越えれば例外。
- **根拠:** 再帰形式では元文字の終了位置ごとにフレームを積み、子区間の展開長に倍率を掛けて親へ戻す。区間が指数長に展開しても内容は一度だけ走査し、0倍の中の長さ超過は外に伝えない。
- **計算量:** $O(N)$ 時間、空白を除いた入力とスタックに $O(N)$ 空間。

<a id="text-aggregate-directory-sizes-from-repeated-textual-listings"></a>

## 同じファイルを重複計上せず一覧記録からディレクトリ容量を集計する

現在位置の移動と、ファイル・ディレクトリの一覧記録を与える。同じ内容の再掲を一度だけ数え、各部分木のファイル容量合計を求める。

- **API:** `LiteralDirectoryListing l; l.to_root(); l.up(); l.enter(name); l.directory(name); l.file(name,bytes); l.totals()`。実ファイルにはアクセスしない。親と名前で識別し、同一ファイルの矛盾したサイズ・同名衝突・総量超過は例外。
- **根拠:** 親ごとに名前の表を持ち、既存項目を再加算しない。子の登録番号は親より後なので、逆順に直接容量を親へ加えれば子孫を一度ずつ集約する。
- **計算量:** 記録数Q、登録数V、最大名長Lで入力操作 $O(QL\log(V+1))$、集約 $O(V)$ と名称の複写。

<a id="text-translate-decimal-digits-to-and-from-braille-cells"></a>

## 十進数字と3行2列の点字セルを相互変換する

十進数字の標準的な数字セル一つ、または隆起点の配置を与える。対応する3行2列の点字または十進数字を求める。

- **API:** `decimal_braille_cell(c); read_decimal_braille_cell(cell)`。競技問題の数字セルのみ。数符や文章の点訳は対象外。
- **根拠:** 十種の異なるセルと数字を一対一に表で対応付け、逆向きは配置全体の一致を検査する。
- **計算量:** 1セル $O(1)$ 時間・空間。

<a id="text-make-palindrome-by-mirroring-interior-end-segments"></a>

## 端の一字を除いた鏡写し追記で任意の語を三手以内で回文にする

長さ3以上の語に対し、内部位置を一つ選び、左端または右端そのものを含めず選択位置までの部分を逆順でその側に足せる。三手以内で回文にする位置と側を求める。

- **API:** `make_palindrome_with_inner_endpoint_mirrors(s); apply_endpoint_mirror_step(s,step)`。各手の添字はその時点の0始まりで両端そのものは選べない。最少手数とは限らない。
- **根拠:** すでに回文なら空手順。その他は1始まりでR(N−1),L(N),L(2)を順に使う。元語をa・U・z・bと書けば最初にzが末尾に加わり、次にb・z・rev(U)が先頭に、最後にzが先頭に加わるので中央aの両側が逆順で一致する。
- **計算量:** 手順決定 $O(N)$ 時間・$O(1)$ 補助空間、3手の再生と出力も $O(N)$。

<a id="text-repair-decimal-sum-equality-by-relocating-one-digit"></a>

## 加減算の等式を数字一字の移動で修復する

非負十進整数を加減算した二辺を等号で結んだ式を与える。既に成立するか、数字一字を別の位置に移して正しい構文と等値を得られるかを求める。

- **API:** `repair_sum_equality_by_one_digit_move(line)`。全長100以下、各整数1..10桁、0以外の先頭0禁止、単項符号や括弧はない。
- **根拠:** 各数字の削除元を選び、取り除いた後の全ての隙間に戻すと許された各移動を網羅する。左右を正確に読み直し、不完全な式・先頭0・桁数超過を棄却してから和を比較する。
- **計算量:** $O(N^3)$ 時間、$O(N)$ 補助空間。

<a id="text-sum-well-formed-short-multiply-tokens-in-noise"></a>

## 雑音文字列から短い乗算トークンだけを拾い合計する

任意の文字列から、二つの1..3桁の十進数を持つ完全一致のmul命令だけを読み、積の総和を求める。任意で有効・無効を切る二つの固定目印を使う。

- **API:** `sum_embedded_short_multiplications(s,honor_switches=false)`。空白や括弧不足を補完しない。切替はdo()とdon't()。任意コードは実行しない。
- **根拠:** 各開始位置から固定文法だけを照合する。失敗時は一字だけ進むので途中から現れる正規トークンを落とさず、成功時の内部には新たな開始語がない。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。超過は例外。

<a id="text-replay-ordered-batch-moves-of-labeled-text-stacks"></a>

## 文字ラベルの山を個別または一括で動かす記録を再生する

底から上の順の文字列で表した複数の山と、指定元から指定先へ上のK個を移す記録を与える。1個ずつ動かす場合と順序を保って一括移動する場合の最終状態を求める。

- **API:** `replay_labeled_batch_stack_moves(stacks,moves,preserve_order)`。指示は事前に与えられ、計画探索はしない。同じ山への移動は無変化、個数が足りなければ例外。
- **根拠:** 元の末尾K字が動く項目そのもの。一括ならそのまま、単品なら逆順に先の末尾へ付け、元を短くする。各手でラベルの順序を正確に保つ。
- **計算量:** 入力ラベル数L・記録数Q・動いた個数の和Tで償却 $O(L+Q+T)$ 時間、状態と出力 $O(L)$ 空間。

## 使用例

~~~cpp
#include "daily/string/FixedTextParsersAndReplay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(compare_nested_integer_packets("[[2]]","2")==0);
    assert(expanded_size_of_source_span_markers("X(8x2)(3x3)ABCY",true)==20);
    const auto r=repair_sum_equality_by_one_digit_move("24=55-13");
    assert(r.status==DigitMoveEquationStatus::repaired);
}
~~~
