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
    \ stacks;\n}\n}\n#line 2 \"tests/sequence_text2_50.cpp\"\n#include <cassert>\n\
    #include <deque>\n#include <iostream>\n#include <random>\n#include <regex>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;using\
    \ V=std::vector<S>;static Z checks;\ntemplate<class F>static void words(S a,int\
    \ n,F fn,S w={}){fn(w);if(n)for(char c:a)words(a,n-1,fn,w+c);}\nstatic bool bad(auto\
    \ f){try{f();return false;}catch(const std::exception&){return true;}}\nint main(){std::mt19937\
    \ g(50777);\nfor(int t=0;t<1500;++t){unsigned cnt=0,val=0,gar=0;auto gen=[&](auto\
    \ self,int h)->S{++cnt;val+=h;S v=\"{\";int items=g()%4;for(int i=0;i<items;++i){if(i)v+=',';if(h<4&&g()%3==0)v+=self(self,h+1);else{v+='<';for(int\
    \ j=0,n=g()%8;j<n;++j){if(g()%3==0){v+='!';v+=\"!><{},\"[g()%6];}else{v+=\"<{}ab,\"\
    [g()%6];++gar;}}v+='>';}}return v+\"}\";};auto sample=gen(gen,1);auto s=scan_groups_with_cancelled_garbage(sample);assert(s.depth_score==val&&s.groups==cnt&&s.garbage_bytes==gar);++checks;}\n\
    for(S s:{\"\",\"{,}\",\"{<a>,}\",\"{<a><b>}\",\"{}{}\",\"{<!>}\"})assert(bad([&]{scan_groups_with_cancelled_garbage(s);}));\n\
    struct Packet{int n;std::vector<Packet> c;};auto mk=[&](auto self,int d)->Packet{if(d==4||g()%3)return\
    \ {int(g()%22),{}};Packet p{-1,{}};int l=g()%4;while(l--)p.c.push_back(self(self,d+1));return\
    \ p;};auto stringify=[](auto self,const Packet&p)->S{if(p.n>=0)return std::to_string(p.n);S\
    \ s=\"[\";for(Z i=0;i<p.c.size();++i){if(i)s+=',';s+=self(self,p.c[i]);}return\
    \ s+\"]\";};auto cmp=[](auto self,Packet a,Packet b)->int{if(a.n>=0&&b.n>=0)return\
    \ a.n==b.n?0:(a.n<b.n?-1:1);if(a.n>=0)a=Packet{-1,{a}};if(b.n>=0)b=Packet{-1,{b}};for(Z\
    \ i=0;i<std::min(a.c.size(),b.c.size());++i){int v=self(self,a.c[i],b.c[i]);if(v)return\
    \ v;}return a.c.size()<b.c.size()?-1:a.c.size()>b.c.size();};for(int i=0;i<2500;++i){auto\
    \ a=mk(mk,0),b=mk(mk,0);assert(compare_nested_integer_packets(stringify(stringify,a),stringify(stringify,b))==cmp(cmp,a,b));++checks;}assert(compare_nested_integer_packets(S(70,'9'),S(\"\
    1\")+S(70,'0'))==-1);assert(bad([]{compare_nested_integer_packets(\"[1,]\",\"\
    1\");}));\nfor(int t=0;t<1000;++t){S val,src(1,'\"');for(int i=0,n=g()%12;i<n;++i){int\
    \ k=g()%4;char c=k==0?'\"':(k==1?'\\\\':(k==2?'a':char(g()%256)));val+=c;if(k<2){src+='\\\
    \\';src+=c;}else if(k==2)src+=c;else{src+=\"\\\\x\";auto x=static_cast<unsigned\
    \ char>(c);for(int v:{x/16,x%16})src+=\"0123456789abcdef\"[v];}}src+='\"';auto\
    \ out=measure_and_requote_hex_byte_literal(src);assert(out.decoded==val);assert(measure_and_requote_hex_byte_literal(out.requoted_source).decoded==src);checks+=2;}assert(bad([]{measure_and_requote_hex_byte_literal(R\"\
    (\"\\x0\")\");}));\nfor(int t=0;t<500;++t){auto make=[&](auto self,int d)->std::array<S,3>{std::array<S,3>\
    \ acc;for(int i=0,n=g()%4;i<n;++i){if(d<3&&g()%2){auto x=self(self,d+1);auto m=g()%4;acc[0]+='('+std::to_string(x[0].size())+\"\
    x\"+std::to_string(m)+')'+x[0];for(unsigned j=0;j<m;++j){acc[1]+=x[0];acc[2]+=x[2];}}else\
    \ for(auto&u:acc)u+='Q';}return acc;};auto x=make(make,0);assert(expanded_size_of_source_span_markers(x[0],false)==x[1].size());assert(expanded_size_of_source_span_markers(x[0],true)==x[2].size());checks+=2;}\n\
    S huge=\"(2x18446744073709551615)AB\";assert(!expanded_size_of_source_span_markers(huge,true));assert(expanded_size_of_source_span_markers(\"\
    (\"+std::to_string(huge.size())+\"x0)\"+huge,true)==0);assert(bad([]{expanded_size_of_source_span_markers(\"\
    (2x3)X\",true);}));\nfor(int t=0;t<100;++t){LiteralDirectoryListing l;V pwd;std::set<S>dirs={\"\
    /\"};std::map<S,unsigned> files;auto path=[&](){S p=\"/\";for(auto&w:pwd)p+=w+\"\
    /\";return p;};for(int j=0;j<100;++j){int k=g()%5;if(!k){l.to_root();pwd.clear();}else\
    \ if(k==1){l.up();if(!pwd.empty())pwd.pop_back();}else if(k==2){S key(1,char('a'+g()%3));l.enter(key);pwd.push_back(key);dirs.insert(path());}else{S\
    \ key=\"f\"+std::to_string(g()%4),f=path()+key;auto [it,ok]=files.emplace(f,g()%10000);(void)ok;l.file(key,it->second);}}auto\
    \ totals=l.totals();V names(totals.size());names[0]=\"/\";assert(totals.size()==dirs.size());for(Z\
    \ i=0;i<totals.size();++i){auto&v=totals[i];if(i)names[i]=names[v.parent]+v.name+\"\
    /\";assert(dirs.contains(names[i]));std::uint64_t sum=0;for(auto&[f,n]:files)if(f.starts_with(names[i]))sum+=n;assert(v.bytes==sum);++checks;}}\n\
    for(int mask=0;mask<64;++mask){DigitBrailleCell c={\"..\",\"..\",\"..\"};S dots;for(int\
    \ j=0;j<6;++j)if(mask>>j&1){dots+=char('1'+j);c[j%3][j/3]='*';}V known={\"245\"\
    ,\"1\",\"12\",\"14\",\"145\",\"15\",\"124\",\"1245\",\"125\",\"24\"};auto it=std::find(known.begin(),known.end(),dots);auto\
    \ got=read_decimal_braille_cell(c);if(it==known.end())assert(!got);else{char d=char('0'+(it-known.begin()));assert(got==d&&decimal_braille_cell(d)==c);}++checks;}\n\
    words(\"abc\",8,[&](S s){if(s.size()<3)return;auto ops=make_palindrome_with_inner_endpoint_mirrors(s);auto\
    \ orig=s;assert(ops.size()<=3);for(auto q:ops){assert(q.position>=1&&q.position+1<s.size());auto\
    \ ref=s;if(q.side=='L'){for(Z i=1;i<=q.position;++i)ref.insert(ref.begin(),s[i]);}else\
    \ if(q.side=='R'){for(Z i=s.size()-1;i-->q.position;)ref+=s[i];}else assert(false);s=apply_endpoint_mirror_step(s,q);assert(s==ref);}assert(std::equal(s.begin(),s.end(),s.rbegin())&&s.find(orig)!=S::npos);++checks;});\n\
    for(char op:S(\"+-\")){std::set<S> correct,neighbors;auto expr=[&](int a,int b,int\
    \ c){return std::to_string(a)+op+std::to_string(b)+'='+std::to_string(c);};for(int\
    \ a=0;a<100;++a)for(int b=0;b<100;++b){int c=op=='+'?a+b:a-b;if(c<0||c>99)continue;auto\
    \ eq=expr(a,b,c);if(eq.size()>6)continue;correct.insert(eq);for(Z j=0;j<eq.size();++j)if(eq[j]>='0'&&eq[j]<='9'){S\
    \ cut=eq.substr(0,j)+eq.substr(j+1);for(Z ix=0;ix<=cut.size();++ix)neighbors.insert(cut.substr(0,ix)+eq[j]+cut.substr(ix));}}\n\
    for(int a=0;a<31;++a)for(int b=0;b<31;++b)for(int c=0;c<31;++c){auto eq=expr(a,b,c);if(eq.size()>6)continue;auto\
    \ res=repair_sum_equality_by_one_digit_move(eq);auto status=correct.contains(eq)?DigitMoveEquationStatus::already:neighbors.contains(eq)?DigitMoveEquationStatus::repaired:DigitMoveEquationStatus::impossible;assert(res.status==status);if(status==DigitMoveEquationStatus::repaired)assert(correct.contains(res.equality));++checks;}}\n\
    static const std::regex token(\"mul\\\\(([0-9]{1,3}),([0-9]{1,3})\\\\)|do\\\\\
    (\\\\)|don't\\\\(\\\\)\");for(int t=0;t<800;++t){V parts={\"mul(1,2)\",\"mul(000,999)\"\
    ,\"mul(1234,0)\",\"do()\",\"don't()\",\"mul(\",\"mul[1,2]\",\"xyz\",\"mul(3,5)\"\
    };S s;for(int i=0;i<14;++i)s+=parts[g()%parts.size()];for(bool mode:{false,true}){unsigned\
    \ sum=0;bool on=true;for(std::sregex_iterator it(s.begin(),s.end(),token),end;it!=end;++it){auto\
    \ m=*it;if(m[0]==\"do()\")on=true;else if(m[0]==\"don't()\")on=false;else if(on||!mode)sum+=unsigned(std::stoi(m[1])*std::stoi(m[2]));}assert(sum_embedded_short_multiplications(s,mode)==sum);++checks;}}\n\
    for(int t=0;t<500;++t){V init={\"ab\",\"c\",\"def\"},v=init;std::vector<LabeledStackMove>\
    \ steps;bool pres=g()%2;for(int j=0;j<25;++j){auto a=g()%3,b=g()%3,n=g()%(v[a].size()+1);steps.push_back({n,a,b});if(a==b)continue;std::deque<char>take;for(Z\
    \ k=0;k<n;++k){if(pres)take.push_front(v[a].back());else take.push_back(v[a].back());v[a].pop_back();}for(char\
    \ c:take)v[b]+=c;}assert(replay_labeled_batch_stack_moves(init,steps,pres)==v);++checks;}\n\
    std::cout<<checks<<\" independent checks\\n\";}\n"
  code: '#include "../daily/string/FixedTextParsersAndReplay.hpp"

    #include <cassert>

    #include <deque>

    #include <iostream>

    #include <random>

    #include <regex>

    #include <set>

    using namespace eez::daily;using S=std::string;using Z=std::size_t;using V=std::vector<S>;static
    Z checks;

    template<class F>static void words(S a,int n,F fn,S w={}){fn(w);if(n)for(char
    c:a)words(a,n-1,fn,w+c);}

    static bool bad(auto f){try{f();return false;}catch(const std::exception&){return
    true;}}

    int main(){std::mt19937 g(50777);

    for(int t=0;t<1500;++t){unsigned cnt=0,val=0,gar=0;auto gen=[&](auto self,int
    h)->S{++cnt;val+=h;S v="{";int items=g()%4;for(int i=0;i<items;++i){if(i)v+='','';if(h<4&&g()%3==0)v+=self(self,h+1);else{v+=''<'';for(int
    j=0,n=g()%8;j<n;++j){if(g()%3==0){v+=''!'';v+="!><{},"[g()%6];}else{v+="<{}ab,"[g()%6];++gar;}}v+=''>'';}}return
    v+"}";};auto sample=gen(gen,1);auto s=scan_groups_with_cancelled_garbage(sample);assert(s.depth_score==val&&s.groups==cnt&&s.garbage_bytes==gar);++checks;}

    for(S s:{"","{,}","{<a>,}","{<a><b>}","{}{}","{<!>}"})assert(bad([&]{scan_groups_with_cancelled_garbage(s);}));

    struct Packet{int n;std::vector<Packet> c;};auto mk=[&](auto self,int d)->Packet{if(d==4||g()%3)return
    {int(g()%22),{}};Packet p{-1,{}};int l=g()%4;while(l--)p.c.push_back(self(self,d+1));return
    p;};auto stringify=[](auto self,const Packet&p)->S{if(p.n>=0)return std::to_string(p.n);S
    s="[";for(Z i=0;i<p.c.size();++i){if(i)s+='','';s+=self(self,p.c[i]);}return s+"]";};auto
    cmp=[](auto self,Packet a,Packet b)->int{if(a.n>=0&&b.n>=0)return a.n==b.n?0:(a.n<b.n?-1:1);if(a.n>=0)a=Packet{-1,{a}};if(b.n>=0)b=Packet{-1,{b}};for(Z
    i=0;i<std::min(a.c.size(),b.c.size());++i){int v=self(self,a.c[i],b.c[i]);if(v)return
    v;}return a.c.size()<b.c.size()?-1:a.c.size()>b.c.size();};for(int i=0;i<2500;++i){auto
    a=mk(mk,0),b=mk(mk,0);assert(compare_nested_integer_packets(stringify(stringify,a),stringify(stringify,b))==cmp(cmp,a,b));++checks;}assert(compare_nested_integer_packets(S(70,''9''),S("1")+S(70,''0''))==-1);assert(bad([]{compare_nested_integer_packets("[1,]","1");}));

    for(int t=0;t<1000;++t){S val,src(1,''"'');for(int i=0,n=g()%12;i<n;++i){int k=g()%4;char
    c=k==0?''"'':(k==1?''\\'':(k==2?''a'':char(g()%256)));val+=c;if(k<2){src+=''\\'';src+=c;}else
    if(k==2)src+=c;else{src+="\\x";auto x=static_cast<unsigned char>(c);for(int v:{x/16,x%16})src+="0123456789abcdef"[v];}}src+=''"'';auto
    out=measure_and_requote_hex_byte_literal(src);assert(out.decoded==val);assert(measure_and_requote_hex_byte_literal(out.requoted_source).decoded==src);checks+=2;}assert(bad([]{measure_and_requote_hex_byte_literal(R"("\x0")");}));

    for(int t=0;t<500;++t){auto make=[&](auto self,int d)->std::array<S,3>{std::array<S,3>
    acc;for(int i=0,n=g()%4;i<n;++i){if(d<3&&g()%2){auto x=self(self,d+1);auto m=g()%4;acc[0]+=''(''+std::to_string(x[0].size())+"x"+std::to_string(m)+'')''+x[0];for(unsigned
    j=0;j<m;++j){acc[1]+=x[0];acc[2]+=x[2];}}else for(auto&u:acc)u+=''Q'';}return
    acc;};auto x=make(make,0);assert(expanded_size_of_source_span_markers(x[0],false)==x[1].size());assert(expanded_size_of_source_span_markers(x[0],true)==x[2].size());checks+=2;}

    S huge="(2x18446744073709551615)AB";assert(!expanded_size_of_source_span_markers(huge,true));assert(expanded_size_of_source_span_markers("("+std::to_string(huge.size())+"x0)"+huge,true)==0);assert(bad([]{expanded_size_of_source_span_markers("(2x3)X",true);}));

    for(int t=0;t<100;++t){LiteralDirectoryListing l;V pwd;std::set<S>dirs={"/"};std::map<S,unsigned>
    files;auto path=[&](){S p="/";for(auto&w:pwd)p+=w+"/";return p;};for(int j=0;j<100;++j){int
    k=g()%5;if(!k){l.to_root();pwd.clear();}else if(k==1){l.up();if(!pwd.empty())pwd.pop_back();}else
    if(k==2){S key(1,char(''a''+g()%3));l.enter(key);pwd.push_back(key);dirs.insert(path());}else{S
    key="f"+std::to_string(g()%4),f=path()+key;auto [it,ok]=files.emplace(f,g()%10000);(void)ok;l.file(key,it->second);}}auto
    totals=l.totals();V names(totals.size());names[0]="/";assert(totals.size()==dirs.size());for(Z
    i=0;i<totals.size();++i){auto&v=totals[i];if(i)names[i]=names[v.parent]+v.name+"/";assert(dirs.contains(names[i]));std::uint64_t
    sum=0;for(auto&[f,n]:files)if(f.starts_with(names[i]))sum+=n;assert(v.bytes==sum);++checks;}}

    for(int mask=0;mask<64;++mask){DigitBrailleCell c={"..","..",".."};S dots;for(int
    j=0;j<6;++j)if(mask>>j&1){dots+=char(''1''+j);c[j%3][j/3]=''*'';}V known={"245","1","12","14","145","15","124","1245","125","24"};auto
    it=std::find(known.begin(),known.end(),dots);auto got=read_decimal_braille_cell(c);if(it==known.end())assert(!got);else{char
    d=char(''0''+(it-known.begin()));assert(got==d&&decimal_braille_cell(d)==c);}++checks;}

    words("abc",8,[&](S s){if(s.size()<3)return;auto ops=make_palindrome_with_inner_endpoint_mirrors(s);auto
    orig=s;assert(ops.size()<=3);for(auto q:ops){assert(q.position>=1&&q.position+1<s.size());auto
    ref=s;if(q.side==''L''){for(Z i=1;i<=q.position;++i)ref.insert(ref.begin(),s[i]);}else
    if(q.side==''R''){for(Z i=s.size()-1;i-->q.position;)ref+=s[i];}else assert(false);s=apply_endpoint_mirror_step(s,q);assert(s==ref);}assert(std::equal(s.begin(),s.end(),s.rbegin())&&s.find(orig)!=S::npos);++checks;});

    for(char op:S("+-")){std::set<S> correct,neighbors;auto expr=[&](int a,int b,int
    c){return std::to_string(a)+op+std::to_string(b)+''=''+std::to_string(c);};for(int
    a=0;a<100;++a)for(int b=0;b<100;++b){int c=op==''+''?a+b:a-b;if(c<0||c>99)continue;auto
    eq=expr(a,b,c);if(eq.size()>6)continue;correct.insert(eq);for(Z j=0;j<eq.size();++j)if(eq[j]>=''0''&&eq[j]<=''9''){S
    cut=eq.substr(0,j)+eq.substr(j+1);for(Z ix=0;ix<=cut.size();++ix)neighbors.insert(cut.substr(0,ix)+eq[j]+cut.substr(ix));}}

    for(int a=0;a<31;++a)for(int b=0;b<31;++b)for(int c=0;c<31;++c){auto eq=expr(a,b,c);if(eq.size()>6)continue;auto
    res=repair_sum_equality_by_one_digit_move(eq);auto status=correct.contains(eq)?DigitMoveEquationStatus::already:neighbors.contains(eq)?DigitMoveEquationStatus::repaired:DigitMoveEquationStatus::impossible;assert(res.status==status);if(status==DigitMoveEquationStatus::repaired)assert(correct.contains(res.equality));++checks;}}

    static const std::regex token("mul\\(([0-9]{1,3}),([0-9]{1,3})\\)|do\\(\\)|don''t\\(\\)");for(int
    t=0;t<800;++t){V parts={"mul(1,2)","mul(000,999)","mul(1234,0)","do()","don''t()","mul(","mul[1,2]","xyz","mul(3,5)"};S
    s;for(int i=0;i<14;++i)s+=parts[g()%parts.size()];for(bool mode:{false,true}){unsigned
    sum=0;bool on=true;for(std::sregex_iterator it(s.begin(),s.end(),token),end;it!=end;++it){auto
    m=*it;if(m[0]=="do()")on=true;else if(m[0]=="don''t()")on=false;else if(on||!mode)sum+=unsigned(std::stoi(m[1])*std::stoi(m[2]));}assert(sum_embedded_short_multiplications(s,mode)==sum);++checks;}}

    for(int t=0;t<500;++t){V init={"ab","c","def"},v=init;std::vector<LabeledStackMove>
    steps;bool pres=g()%2;for(int j=0;j<25;++j){auto a=g()%3,b=g()%3,n=g()%(v[a].size()+1);steps.push_back({n,a,b});if(a==b)continue;std::deque<char>take;for(Z
    k=0;k<n;++k){if(pres)take.push_front(v[a].back());else take.push_back(v[a].back());v[a].pop_back();}for(char
    c:take)v[b]+=c;}assert(replay_labeled_batch_stack_moves(init,steps,pres)==v);++checks;}

    std::cout<<checks<<" independent checks\n";}

    '
  dependsOn:
  - daily/string/FixedTextParsersAndReplay.hpp
  isVerificationFile: false
  path: tests/sequence_text2_50.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_50.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_50.cpp
- /library/tests/sequence_text2_50.cpp.html
title: tests/sequence_text2_50.cpp
---
