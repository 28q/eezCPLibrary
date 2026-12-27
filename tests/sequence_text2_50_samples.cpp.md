---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/FixedTextParsersAndReplay.hpp
    title: "\u56FA\u5B9A\u5F62\u5F0F\u306E\u69CB\u6587\u6728\u30FB\u6587\u5B57\u4F4D\
      \u7F6E\u306E\u79FB\u52D5\u3068\u8A18\u9332\u306E\u518D\u751F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ stacks;\n}\n}\n#line 2 \"tests/sequence_text2_50_samples.cpp\"\n#include <iostream>\n\
    #include <sstream>\nusing namespace eez::daily;using S=std::string;using V=std::vector<S>;using\
    \ Z=std::size_t;\nint main(int argc,char**argv){if(argc!=2)return 1;S s,t,id=argv[1];\n\
    if(id==\"AoC2017D9\"){std::cin>>s;std::cout<<scan_groups_with_cancelled_garbage(s).depth_score;}\n\
    else if(id==\"AoC2022D13\"){Z acc=0,i=0;while(std::cin>>s>>t){++i;if(compare_nested_integer_packets(s,t)<0)acc+=i;}std::cout<<acc;}\n\
    else if(id==\"AoC2015D8\"){Z count=0;while(std::getline(std::cin,s))count+=s.size()-measure_and_requote_hex_byte_literal(s).decoded.size();std::cout<<count;}\n\
    else if(id==\"AoC2016D9\"){std::cin>>s;std::cout<<*expanded_size_of_source_span_markers(s,false);}\n\
    else if(id==\"AoC2022D7\"){LiteralDirectoryListing d;while(std::getline(std::cin,s)){if(s==\"\
    $ cd /\")d.to_root();else if(s==\"$ cd ..\")d.up();else if(s.starts_with(\"$ cd\
    \ \"))d.enter(s.substr(5));else if(s==\"$ ls\")continue;else if(s.starts_with(\"\
    dir \"))d.directory(s.substr(4));else{auto split=s.find(' ');d.file(s.substr(split+1),std::stoull(s));}}std::uint64_t\
    \ ans=0;for(auto&v:d.totals())if(v.bytes<=100000)ans+=v.bytes;std::cout<<ans;}\n\
    else if(id==\"UVa12364\"){Z n;while(std::cin>>n&&n){char mode;std::cin>>mode;std::vector<DigitBrailleCell>\
    \ cells(n);if(mode=='S'){std::cin>>s;for(Z i=0;i<n;++i)cells[i]=decimal_braille_cell(s[i]);for(Z\
    \ j=0;j<3;++j){for(auto&c:cells)std::cout<<c[j]<<' ';std::cout<<'\\n';}}else{for(Z\
    \ j=0;j<3;++j)for(auto&c:cells)std::cin>>c[j];for(auto&c:cells)std::cout<<read_decimal_braille_cell(c).value();std::cout<<'\\\
    n';}}}\nelse if(id==\"CF1421C\"){std::cin>>s;auto r=make_palindrome_with_inner_endpoint_mirrors(s);if(r.size()>30)return\
    \ 2;for(auto q:r){if(!q.position||q.position+1>=s.size())return 3;s=apply_endpoint_mirror_step(s,q);}if(!std::equal(s.begin(),s.end(),s.rbegin())||s.size()>1000000)return\
    \ 4;std::cout<<\"PALINDROME\";}\nelse if(id==\"CF2052E\"){std::cin>>s;auto r=repair_sum_equality_by_one_digit_move(s);if(r.status==DigitMoveEquationStatus::already)std::cout<<\"\
    Correct\";else if(r.status==DigitMoveEquationStatus::impossible)std::cout<<\"\
    Impossible\";else{char c=s.at(r.source);s.erase(r.source,1);s.insert(r.insert_at,1,c);if(s!=r.equality||repair_sum_equality_by_one_digit_move(s).status!=DigitMoveEquationStatus::already)return\
    \ 5;std::cout<<\"REPAIRED\";}}\nelse if(id==\"AoC2024D3\"){std::getline(std::cin,s);std::cout<<sum_embedded_short_multiplications(s);}\n\
    else if(id==\"AoC2022D5\"){V rows;while(std::getline(std::cin,s)&&!s.empty())rows.push_back(s);if(rows.empty())return\
    \ 2;int n=0;std::istringstream rank(rows.back());while(rank>>n){}rows.pop_back();V\
    \ stacks(n);for(auto it=rows.rbegin();it!=rows.rend();++it)for(Z j=0;j<stacks.size();++j){auto\
    \ x=4*j+1;if(x<it->size()&&(*it)[x]!=' ')stacks[j]+=(*it)[x];}std::vector<LabeledStackMove>\
    \ moves;Z k,x,y;while(std::cin>>s>>k>>s>>x>>s>>y)moves.push_back({k,x-1,y-1});for(auto&w:replay_labeled_batch_stack_moves(stacks,moves,false))std::cout<<w.back();}\n\
    else {return 1;}std::cout<<'\\n';}\n"
  code: '#include "../daily/string/FixedTextParsersAndReplay.hpp"

    #include <iostream>

    #include <sstream>

    using namespace eez::daily;using S=std::string;using V=std::vector<S>;using Z=std::size_t;

    int main(int argc,char**argv){if(argc!=2)return 1;S s,t,id=argv[1];

    if(id=="AoC2017D9"){std::cin>>s;std::cout<<scan_groups_with_cancelled_garbage(s).depth_score;}

    else if(id=="AoC2022D13"){Z acc=0,i=0;while(std::cin>>s>>t){++i;if(compare_nested_integer_packets(s,t)<0)acc+=i;}std::cout<<acc;}

    else if(id=="AoC2015D8"){Z count=0;while(std::getline(std::cin,s))count+=s.size()-measure_and_requote_hex_byte_literal(s).decoded.size();std::cout<<count;}

    else if(id=="AoC2016D9"){std::cin>>s;std::cout<<*expanded_size_of_source_span_markers(s,false);}

    else if(id=="AoC2022D7"){LiteralDirectoryListing d;while(std::getline(std::cin,s)){if(s=="$
    cd /")d.to_root();else if(s=="$ cd ..")d.up();else if(s.starts_with("$ cd "))d.enter(s.substr(5));else
    if(s=="$ ls")continue;else if(s.starts_with("dir "))d.directory(s.substr(4));else{auto
    split=s.find('' '');d.file(s.substr(split+1),std::stoull(s));}}std::uint64_t ans=0;for(auto&v:d.totals())if(v.bytes<=100000)ans+=v.bytes;std::cout<<ans;}

    else if(id=="UVa12364"){Z n;while(std::cin>>n&&n){char mode;std::cin>>mode;std::vector<DigitBrailleCell>
    cells(n);if(mode==''S''){std::cin>>s;for(Z i=0;i<n;++i)cells[i]=decimal_braille_cell(s[i]);for(Z
    j=0;j<3;++j){for(auto&c:cells)std::cout<<c[j]<<'' '';std::cout<<''\n'';}}else{for(Z
    j=0;j<3;++j)for(auto&c:cells)std::cin>>c[j];for(auto&c:cells)std::cout<<read_decimal_braille_cell(c).value();std::cout<<''\n'';}}}

    else if(id=="CF1421C"){std::cin>>s;auto r=make_palindrome_with_inner_endpoint_mirrors(s);if(r.size()>30)return
    2;for(auto q:r){if(!q.position||q.position+1>=s.size())return 3;s=apply_endpoint_mirror_step(s,q);}if(!std::equal(s.begin(),s.end(),s.rbegin())||s.size()>1000000)return
    4;std::cout<<"PALINDROME";}

    else if(id=="CF2052E"){std::cin>>s;auto r=repair_sum_equality_by_one_digit_move(s);if(r.status==DigitMoveEquationStatus::already)std::cout<<"Correct";else
    if(r.status==DigitMoveEquationStatus::impossible)std::cout<<"Impossible";else{char
    c=s.at(r.source);s.erase(r.source,1);s.insert(r.insert_at,1,c);if(s!=r.equality||repair_sum_equality_by_one_digit_move(s).status!=DigitMoveEquationStatus::already)return
    5;std::cout<<"REPAIRED";}}

    else if(id=="AoC2024D3"){std::getline(std::cin,s);std::cout<<sum_embedded_short_multiplications(s);}

    else if(id=="AoC2022D5"){V rows;while(std::getline(std::cin,s)&&!s.empty())rows.push_back(s);if(rows.empty())return
    2;int n=0;std::istringstream rank(rows.back());while(rank>>n){}rows.pop_back();V
    stacks(n);for(auto it=rows.rbegin();it!=rows.rend();++it)for(Z j=0;j<stacks.size();++j){auto
    x=4*j+1;if(x<it->size()&&(*it)[x]!='' '')stacks[j]+=(*it)[x];}std::vector<LabeledStackMove>
    moves;Z k,x,y;while(std::cin>>s>>k>>s>>x>>s>>y)moves.push_back({k,x-1,y-1});for(auto&w:replay_labeled_batch_stack_moves(stacks,moves,false))std::cout<<w.back();}

    else {return 1;}std::cout<<''\n'';}

    '
  dependsOn:
  - daily/string/FixedTextParsersAndReplay.hpp
  isVerificationFile: false
  path: tests/sequence_text2_50_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_50_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_50_samples.cpp
- /library/tests/sequence_text2_50_samples.cpp.html
title: tests/sequence_text2_50_samples.cpp
---
