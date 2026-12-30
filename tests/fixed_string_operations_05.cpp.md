---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/EditorHistoryOperations.hpp
    title: "\u6587\u5B57\u5217\u306E\u5C65\u6B74\u30FB\u633F\u5165\u4F4D\u7F6E\u30FB\
      \u53CD\u8EE2\u30FB\u8F9E\u66F8\u51FA\u529B"
  - icon: ':warning:'
    path: daily/string/KeypadDisplayOperations.hpp
    title: "\u30AD\u30FC\u914D\u5217\u30FB\u30ED\u30C3\u30AF\u30FB\u4E03\u30BB\u30B0\
      \u306E\u56FA\u5B9A\u5165\u529B\u64CD\u4F5C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/EditorHistoryOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EditorHistoryOperations.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <list>\n#include <map>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct EndEditBudget\
    \ {std::size_t drop,append,neutral_pairs,empty_backspaces;};\n// Optional empty-buffer\
    \ backspace; neutral pairs append a byte and immediately erase it.\ninline std::optional<EndEditBudget>\
    \ exact_end_edit_budget(std::string_view p,std::string_view q,\n        std::size_t\
    \ k,bool empty_backspace=true){\n    std::size_t h=0;while(h<p.size()&&h<q.size()&&p[h]==q[h])++h;\n\
    \    const auto d=p.size()-h,a=q.size()-h;\n    if(d>k||a>k-d)return std::nullopt;\n\
    \    auto left=k-d-a;\n    if(!(left%2))return EndEditBudget{d,a,left/2,0};\n\
    \    if(!empty_backspace||p.size()>k||q.size()>k-p.size())return std::nullopt;\n\
    \    return EndEditBudget{p.size(),q.size(),0,k-p.size()-q.size()};\n}\nclass\
    \ CopyAppendHistory {\n    struct Step{std::uint64_t end,source;bool reversed;};\n\
    \    std::string base_;std::vector<Step> steps_;\npublic:\n    explicit CopyAppendHistory(std::string_view\
    \ base):base_(base){}\n    std::uint64_t size()const{return steps_.empty()?base_.size():steps_.back().end;}\n\
    \    // Append a snapshot of current [l,r). Existing positions never change.\n\
    \    void append(std::uint64_t l,std::uint64_t r,bool reverse=false){\n      \
    \  if(l>r||r>size())throw std::out_of_range(\"copy interval\");\n        if(l==r)return;\n\
    \        auto n=size(),len=r-l;\n        if(len>std::numeric_limits<std::uint64_t>::max()-n)throw\
    \ std::overflow_error(\"copy log length\");\n        steps_.push_back({n+len,l,reverse});\n\
    \    }\n    std::optional<std::size_t> origin(std::uint64_t i)const{\n       \
    \ if(i>=size())return std::nullopt;\n        while(i>=base_.size()){\n       \
    \     auto it=std::upper_bound(steps_.begin(),steps_.end(),i,[](auto x,const Step&\
    \ s){return x<s.end;});\n            const auto before=it==steps_.begin()?std::uint64_t(base_.size()):(it-1)->end;\n\
    \            const auto off=it->reversed?it->end-i-1:i-before;\n            i=it->source+off;\n\
    \        }return std::size_t(i);\n    }\n    std::optional<char> at(std::uint64_t\
    \ i)const{auto p=origin(i);if(!p)return std::nullopt;return base_[*p];}\n};\n\
    class UndoCommandEditor {\n    struct Node{char c=0;std::size_t depth=0;std::vector<std::size_t>\
    \ up;};\n    std::vector<Node> nodes_{Node{}};std::vector<std::size_t> versions_{0};\n\
    public:\n    std::size_t commands()const{return versions_.size()-1;}\n    std::size_t\
    \ size()const{return nodes_[versions_.back()].depth;}\n    void type(char c){\n\
    \        const auto u=versions_.back(),v=nodes_.size();\n        Node x{c,nodes_[u].depth+1,{u}};\n\
    \        for(int j=1;j<std::bit_width(x.depth);++j)x.up.push_back(nodes_[x.up.back()].up[j-1]);\n\
    \        nodes_.push_back(std::move(x));versions_.push_back(v);\n    }\n    //\
    \ Undo the last t commands, counting BOTH type and prior undo commands. This itself\
    \ is a command.\n    void undo(std::size_t t){if(t>commands())throw std::out_of_range(\"\
    undo count\");const auto u=versions_[commands()-t];versions_.push_back(u);}\n\
    \    std::optional<char> at(std::size_t i)const{\n        if(i>=size())return\
    \ std::nullopt;\n        auto u=versions_.back(),delta=size()-i-1;for(unsigned\
    \ j=0;delta;++j,delta>>=1)if(delta&1)u=nodes_[u].up[j];\n        return nodes_[u].c;\n\
    \    }\n};\nstruct PrinterKey {char op,byte;}; // '+' types byte; '-' removes\
    \ the last byte; '!' prints.\ninline std::vector<PrinterKey> print_all_words(const\
    \ std::vector<std::string_view>& words){\n    struct Node{std::map<unsigned char,std::size_t>\
    \ kids;std::size_t prints=0;bool last=false;};\n    std::vector<Node> trie(1);std::string_view\
    \ deepest;\n    for(auto s:words){if(s.size()>deepest.size())deepest=s;std::size_t\
    \ u=0;\n        for(unsigned char c:s){auto it=trie[u].kids.find(c);if(it!=trie[u].kids.end())u=it->second;\n\
    \            else{auto v=trie.size();trie[u].kids.emplace(c,v);trie.emplace_back();u=v;}}++trie[u].prints;}\n\
    \    std::size_t u=0;trie[u].last=true;for(unsigned char c:deepest){u=trie[u].kids.at(c);trie[u].last=true;}\n\
    \    struct Event{std::size_t node;char c;bool exit;};std::vector<Event> work{{0,0,false}};std::vector<PrinterKey>\
    \ out;\n    while(!work.empty()){auto e=work.back();work.pop_back();const auto&\
    \ node=trie[e.node];\n        if(e.exit){out.push_back({'-',0});continue;}\n \
    \       if(e.node)out.push_back({'+',e.c});\n        for(std::size_t j=0;j<node.prints;++j)out.push_back({'!',0});\n\
    \        if(e.node&&!node.last)work.push_back({e.node,0,true});\n        for(auto\
    \ [c,v]:node.kids)if(trie[v].last)work.push_back({v,static_cast<char>(c),false});\n\
    \        for(auto it=node.kids.rbegin();it!=node.kids.rend();++it)if(!trie[it->second].last)work.push_back({it->second,static_cast<char>(it->first),false});\n\
    \    }return out;\n}\ninline std::string home_end_editor(std::string_view keys,char\
    \ home='[',char end=']') {\n    if(home==end)throw std::invalid_argument(\"equal\
    \ controls\");\n    std::list<char> text;auto cursor=text.end();\n    for(char\
    \ c:keys)if(c==home)cursor=text.begin();else if(c==end)cursor=text.end();else\
    \ text.insert(cursor,c);\n    return {text.begin(),text.end()};\n}\ninline std::string\
    \ reversal_key_editor(std::string_view keys,char reverse_key='i'){\n    bool flipped=false;std::deque<char>\
    \ s;for(char c:keys)if(c==reverse_key)flipped=!flipped;else if(flipped)s.push_front(c);else\
    \ s.push_back(c);\n    if(flipped)return {s.rbegin(),s.rend()};\n    return {s.begin(),s.end()};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/string/KeypadDisplayOperations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/KeypadDisplayOperations.hpp.html\n\
    #line 4 \"daily/string/KeypadDisplayOperations.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/string/KeypadDisplayOperations.hpp\"\n#include <numeric>\n#line 11\
    \ \"daily/string/KeypadDisplayOperations.hpp\"\n#include <span>\n#line 16 \"daily/string/KeypadDisplayOperations.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct CapsTyping {std::uint64_t cost=0;std::vector<bool>\
    \ toggled;};\n// Each byte: optionally toggle Caps Lock first, then press its\
    \ letter with or without Shift.\ninline std::optional<CapsTyping> caps_shift_typing(std::string_view\
    \ s,std::uint64_t plain,std::uint64_t shift,std::uint64_t toggle){\n    using\
    \ U=std::uint64_t;using O=std::optional<U>;\n    auto plus=[](O a,U b)->O{if(!a||b>std::numeric_limits<U>::max()-*a)return\
    \ {};return *a+b;};\n    std::array<O,2>d{0,std::nullopt};std::vector<std::array<unsigned,2>>\
    \ parent(s.size());\n    for(std::size_t i=0;i<s.size();++i){char c=s[i];bool\
    \ upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))return std::nullopt;\n      \
    \  std::array<O,2>nd{};\n        for(unsigned v=0;v<2;v++)for(unsigned old=0;old<2;old++){\n\
    \            auto cost=plus(plus(d[old],v==old?0:toggle),v==unsigned(upper)?plain:shift);\n\
    \            if(cost&&(!nd[v]||*nd[v]>*cost)){nd[v]=cost;parent[i][v]=old;}\n\
    \        }\n        d=nd;\n    }\n    if(!d[0]&&!d[1])throw std::overflow_error(\"\
    caps cost\");\n    unsigned v=!d[0]||(d[1]&&*d[1]<*d[0]);\n    CapsTyping out{*d[v],std::vector<bool>(s.size())};\n\
    \    for(auto i=s.size();i--;){auto old=parent[i][v];out.toggled[i]=v!=old;v=old;}return\
    \ out;\n}\nstruct TapBinding {unsigned char byte;std::size_t key,taps;};\nstruct\
    \ TapLayout {std::size_t presses=0;std::vector<TapBinding> bindings;};\n// Any\
    \ distinct byte may occupy one slot on one of k symmetric keys. Slot d costs d\
    \ taps.\ninline std::optional<TapLayout> best_multitap_layout(std::string_view\
    \ s,std::size_t k){\n    if(!k&&!s.empty())return std::nullopt;\n    std::array<std::size_t,256>\
    \ count{};for(unsigned char c:s)++count[c];\n    std::array<unsigned,256> idx;std::iota(idx.begin(),idx.end(),0u);\n\
    \    std::sort(idx.begin(),idx.end(),[&](unsigned a,unsigned b){return count[a]!=count[b]?count[a]>count[b]:a<b;});\n\
    \    TapLayout out;for(std::size_t i=0;i<256&&count[idx[i]];i++){auto depth=i/k+1;\n\
    \        if(count[idx[i]]>(std::numeric_limits<std::size_t>::max()-out.presses)/depth)throw\
    \ std::overflow_error(\"tap count\");\n        out.bindings.push_back({static_cast<unsigned\
    \ char>(idx[i]),i%k,depth});out.presses+=count[idx[i]]*depth;\n    }return out;\n\
    }\n// Interpret raw 2..9 key presses under classic phone layouts, without pause\
    \ marks.\n// Every maximal identical-key run may be split into legal character\
    \ groups.\ninline std::optional<std::uint64_t> multitap_message_count(std::string_view\
    \ keys,std::uint64_t mod){\n    if(!mod)throw std::invalid_argument(\"zero modulus\"\
    );\n    std::array<std::uint64_t,5>d{};d[0]=1%mod;\n    for(std::size_t i=0;i<keys.size();++i){auto\
    \ c=keys[i];if(c<'2'||c>'9')return std::nullopt;\n        unsigned cap=(c=='7'||c=='9')?4:3;std::uint64_t\
    \ v=0;\n        for(unsigned l=1;l<=cap && l<=i+1 && keys[i+1-l]==c;++l){auto\
    \ b=d[(i+1-l)%5];v=(v>=mod-b)?v-(mod-b):v+b;}\n        d[(i+1)%5]=v;\n    }return\
    \ d[keys.size()%5];\n}\n// Bit order: a,b,c,d,e,f,g = top, upper-right, lower-right,\
    \ bottom, lower-left,\n// upper-left, middle, at bits 0..6 respectively. Only\
    \ OFF -> ON is allowed.\ninline std::optional<std::string> brighten_seven_segments(std::span<const\
    \ std::uint8_t> masks,std::size_t k,std::size_t cells=20'000'000){\n    constexpr\
    \ std::array<unsigned,10> digit{63,6,91,79,102,109,125,7,127,111};\n    auto n=masks.size(),lim=std::numeric_limits<std::size_t>::max();for(auto\
    \ v:masks)if(v>127)return std::nullopt;\n    if(k/7>n || (k/7==n&&k%7))return\
    \ std::nullopt;\n    if(k==lim||n==lim||(n+1)>cells/(k+1))throw std::length_error(\"\
    seven segment DP limit\");\n    std::vector<signed char> pick((n+1)*(k+1),-1);pick[n*(k+1)]=0;\n\
    \    for(auto i=n;i--;)for(int d=0;d<=9;d++){\n        const auto v=digit[std::size_t(d)];if(masks[i]&~v)continue;\n\
    \        auto cost=unsigned(std::popcount(v^masks[i]));\n        for(auto j=std::size_t(cost);j<=k;++j)if(pick[(i+1)*(k+1)+j-cost]>=0)pick[i*(k+1)+j]=static_cast<signed\
    \ char>(d);\n    }\n    if(pick[k]<0)return std::nullopt;\n    std::string out;\n\
    \    const auto stride=k+1;for(std::size_t i=0;i<n;i++){auto d=unsigned(pick[i*stride+k]);out+=char('0'+d);k-=std::popcount(digit[d]^masks[i]);}return\
    \ out;\n}\n} // namespace eez::daily\n#line 3 \"tests/fixed_string_operations_05.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(auto\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nint main(){\n Z checks=0;std::mt19937 rng(494828);\n auto bin=words(3,\"\
    ab\");\n for(auto&p:bin)for(bool empty:{false,true}){\n   std::set<S> level{p};\n\
    \   for(Z k=0;k<=7;++k){for(auto&q:bin){auto w=exact_end_edit_budget(p,q,k,empty);assert(bool(w)==level.count(q));\n\
    \       if(w){S s=p.substr(0,p.size()-w->drop);if(w->empty_backspaces)assert(empty&&s.empty());s+=q.substr(q.size()-w->append);\n\
    \           assert(s==q&&w->drop+w->append+2*w->neutral_pairs+w->empty_backspaces==k);}++checks;}\n\
    \       std::set<S>next;for(auto&s:level){next.insert(s+\"a\");next.insert(s+\"\
    b\");if(!s.empty())next.insert(s.substr(0,s.size()-1));else if(empty)next.insert(s);}\n\
    \       level=std::move(next);\n   }\n }\n for(int rep=0;rep<120;++rep){CopyAppendHistory\
    \ e(\"abcd\");S s=\"abcd\";std::vector<Z> origins{0,1,2,3};\n   for(int st=0;st<35;++st){Z\
    \ l=rng()%s.size(),len=rng()%(std::min<Z>(s.size()-l,15)+1);bool rev=rng()%2;\n\
    \      auto t=s.substr(l,len);std::vector<Z>a(origins.begin()+l,origins.begin()+l+len);if(rev){std::reverse(t.begin(),t.end());std::reverse(a.begin(),a.end());}\n\
    \      e.append(l,l+len,rev);s+=t;origins.insert(origins.end(),a.begin(),a.end());assert(e.size()==s.size());for(Z\
    \ i=0;i<s.size();++i){assert(e.at(i)==s[i]&&e.origin(i)==origins[i]);++checks;}\n\
    \   }assert(!e.at(s.size()));\n }\n CopyAppendHistory wide(\"a\");for(unsigned\
    \ j=0;j<63;++j)wide.append(0,wide.size());assert(wide.size()==(UINT64_C(1)<<63));\n\
    \ bool bad=false;try{wide.append(0,wide.size());}catch(const std::overflow_error&){bad=true;}assert(bad);\n\
    \ for(int rep=0;rep<150;++rep){UndoCommandEditor e;VS versions{\"\"};\n   for(int\
    \ st=0;st<120;++st){if(rng()%3){char c=char('a'+rng()%3);e.type(c);versions.push_back(versions.back()+c);}\n\
    \      else{auto t=rng()%versions.size();auto val=versions[versions.size()-1-t];e.undo(t);versions.push_back(val);}\n\
    \      const auto&s=versions.back();assert(e.commands()+1==versions.size()&&e.size()==s.size()&&!e.at(s.size()));for(Z\
    \ i=0;i<s.size();i++){assert(e.at(i)==s[i]);++checks;}\n   }\n }\n const VS pool{\"\
    \",\"a\",\"b\",\"aa\",\"ab\",\"ba\",\"bbb\"};\n for(unsigned mask=0;mask<(1u<<pool.size());mask++){\n\
    \    std::vector<std::string_view> chosen;for(unsigned i=0;i<pool.size();i++)if(mask>>i&1)chosen.push_back(pool[i]);\n\
    \    if(!chosen.empty())chosen.push_back(chosen[0]);\n    std::sort(chosen.begin(),chosen.end());auto\
    \ want=chosen;auto w=print_all_words(chosen);\n    S s;VS printed;for(auto o:w)if(o.op=='+')s+=o.byte;else\
    \ if(o.op=='-'){assert(!s.empty());s.pop_back();}else printed.push_back(s);\n\
    \    std::sort(printed.begin(),printed.end());assert(printed.size()==want.size()&&std::equal(printed.begin(),printed.end(),want.begin()));\n\
    \    Z best=999;do{Z steps=0;std::string_view last;for(auto x:chosen){Z h=0;while(h<last.size()&&h<x.size()&&x[h]==last[h])++h;steps+=last.size()-h+x.size()-h+1;last=x;}best=std::min(best,steps);}while(std::next_permutation(chosen.begin(),chosen.end()));\n\
    \    assert(w.size()==best);++checks;\n }\n for(auto&keys:words(7,\"ab[]\")){S\
    \ s;Z at=0;for(char c:keys)if(c=='[')at=0;else if(c==']')at=s.size();else{s.insert(at,1,c);++at;}assert(home_end_editor(keys)==s);++checks;}\n\
    \ for(auto&keys:words(9,\"abi\")){S s;for(char c:keys)if(c=='i')std::reverse(s.begin(),s.end());else\
    \ s+=c;assert(reversal_key_editor(keys)==s);++checks;}\n for(auto&p:words(6,\"\
    aA\"))for(unsigned x=0;x<=3;x++)for(unsigned y=0;y<=3;y++)for(unsigned z=0;z<=3;z++){\n\
    \   Z best=999;for(unsigned mask=0;mask<(1u<<p.size());++mask){bool caps=false;Z\
    \ cost=0;for(Z i=0;i<p.size();i++){if(mask>>i&1){cost+=z;caps=!caps;}cost+=(caps==(p[i]=='A'))?x:y;}best=std::min(best,cost);}\n\
    \   auto w=caps_shift_typing(p,x,y,z);assert(w&&w->cost==best);bool caps=false;Z\
    \ replay=0;for(Z i=0;i<p.size();i++){if(w->toggled[i]){caps=!caps;replay+=z;}replay+=(caps==(p[i]=='A'))?x:y;}assert(replay==best);++checks;\n\
    \ }\n assert(caps_shift_typing(\"a\",UINT64_MAX,UINT64_MAX,UINT64_MAX)->cost==UINT64_MAX);\n\
    \ for(auto&p:words(5,\"abc\"))for(unsigned k=1;k<=3;k++){\n    std::array<char,3>\
    \ ord{'a','b','c'};Z best=999;do{Z sum=0;for(char c:p){auto j=std::find(ord.begin(),ord.end(),c)-ord.begin();sum+=Z(j)/k+1;}best=std::min(best,sum);}while(std::next_permutation(ord.begin(),ord.end()));\n\
    \    auto w=best_multitap_layout(p,k);assert(w&&w->presses==best);std::set<std::pair<Z,Z>>used;Z\
    \ val=0;\n    for(auto a:w->bindings){assert(used.emplace(a.key,a.taps).second);val+=a.taps*Z(std::count(p.begin(),p.end(),char(a.byte)));}assert(val==best);++checks;\n\
    \ }\n for(auto&p:words(8,\"27\")){Z ways=0;for(unsigned mask=0;mask<(1u<<p.size());mask++){\n\
    \      if(!p.empty()&&!(mask>>(p.size()-1)&1))continue;\n      bool valid=true;Z\
    \ j=0;for(Z i=0;i<p.size();++i)if(mask>>i&1){auto len=i-j+1;valid=valid&&len<=unsigned(p[i]=='7'?4:3)&&p.substr(j,len)==S(len,p[i]);j=i+1;}ways+=valid;\n\
    \    }for(auto m:{UINT64_C(1),UINT64_C(7),UINT64_MAX}){assert(multitap_message_count(p,m)==ways%m);++checks;}\n\
    \ }\n // Independent enumeration spells the digits via named lit segments (no\
    \ shared mask table).\n const VS names{\"abcdef\",\"bc\",\"abdeg\",\"abcdg\",\"\
    bcfg\",\"acdfg\",\"acdefg\",\"abc\",\"abcdefg\",\"abcdfg\"};std::array<unsigned,10>\
    \ masks{};\n for(Z d=0;d<10;d++)for(char c:names[d])masks[d]|=1u<<(c-'a');\n for(int\
    \ rep=0;rep<550;rep++){unsigned n=unsigned(rep%4);std::vector<std::uint8_t> a(n);for(auto&\
    \ v:a)v=std::uint8_t(rng()%128);\n    std::vector<std::optional<S>> best(7*n+1);auto\
    \ dfs=[&](auto&& self,Z i,unsigned cost,S s)->void{if(i==n){if(!best[cost]||s>*best[cost])best[cost]=s;return;}\n\
    \         for(unsigned d=0;d<10;d++)if((a[i]&masks[d])==a[i])self(self,i+1,cost+std::popcount(a[i]^masks[d]),s+char('0'+d));};dfs(dfs,0,0,\"\
    \");\n    for(unsigned k=0;k<=7*n;++k){assert(brighten_seven_segments(a,k)==best[k]);++checks;}\n\
    \ }\n assert(!best_multitap_layout(\"x\",0)&&!multitap_message_count(\"0\",2)&&!caps_shift_typing(\"\
    2\",1,1,1));\n std::cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  code: "#include \"../daily/string/EditorHistoryOperations.hpp\"\n#include \"../daily/string/KeypadDisplayOperations.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(auto\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nint main(){\n Z checks=0;std::mt19937 rng(494828);\n auto bin=words(3,\"\
    ab\");\n for(auto&p:bin)for(bool empty:{false,true}){\n   std::set<S> level{p};\n\
    \   for(Z k=0;k<=7;++k){for(auto&q:bin){auto w=exact_end_edit_budget(p,q,k,empty);assert(bool(w)==level.count(q));\n\
    \       if(w){S s=p.substr(0,p.size()-w->drop);if(w->empty_backspaces)assert(empty&&s.empty());s+=q.substr(q.size()-w->append);\n\
    \           assert(s==q&&w->drop+w->append+2*w->neutral_pairs+w->empty_backspaces==k);}++checks;}\n\
    \       std::set<S>next;for(auto&s:level){next.insert(s+\"a\");next.insert(s+\"\
    b\");if(!s.empty())next.insert(s.substr(0,s.size()-1));else if(empty)next.insert(s);}\n\
    \       level=std::move(next);\n   }\n }\n for(int rep=0;rep<120;++rep){CopyAppendHistory\
    \ e(\"abcd\");S s=\"abcd\";std::vector<Z> origins{0,1,2,3};\n   for(int st=0;st<35;++st){Z\
    \ l=rng()%s.size(),len=rng()%(std::min<Z>(s.size()-l,15)+1);bool rev=rng()%2;\n\
    \      auto t=s.substr(l,len);std::vector<Z>a(origins.begin()+l,origins.begin()+l+len);if(rev){std::reverse(t.begin(),t.end());std::reverse(a.begin(),a.end());}\n\
    \      e.append(l,l+len,rev);s+=t;origins.insert(origins.end(),a.begin(),a.end());assert(e.size()==s.size());for(Z\
    \ i=0;i<s.size();++i){assert(e.at(i)==s[i]&&e.origin(i)==origins[i]);++checks;}\n\
    \   }assert(!e.at(s.size()));\n }\n CopyAppendHistory wide(\"a\");for(unsigned\
    \ j=0;j<63;++j)wide.append(0,wide.size());assert(wide.size()==(UINT64_C(1)<<63));\n\
    \ bool bad=false;try{wide.append(0,wide.size());}catch(const std::overflow_error&){bad=true;}assert(bad);\n\
    \ for(int rep=0;rep<150;++rep){UndoCommandEditor e;VS versions{\"\"};\n   for(int\
    \ st=0;st<120;++st){if(rng()%3){char c=char('a'+rng()%3);e.type(c);versions.push_back(versions.back()+c);}\n\
    \      else{auto t=rng()%versions.size();auto val=versions[versions.size()-1-t];e.undo(t);versions.push_back(val);}\n\
    \      const auto&s=versions.back();assert(e.commands()+1==versions.size()&&e.size()==s.size()&&!e.at(s.size()));for(Z\
    \ i=0;i<s.size();i++){assert(e.at(i)==s[i]);++checks;}\n   }\n }\n const VS pool{\"\
    \",\"a\",\"b\",\"aa\",\"ab\",\"ba\",\"bbb\"};\n for(unsigned mask=0;mask<(1u<<pool.size());mask++){\n\
    \    std::vector<std::string_view> chosen;for(unsigned i=0;i<pool.size();i++)if(mask>>i&1)chosen.push_back(pool[i]);\n\
    \    if(!chosen.empty())chosen.push_back(chosen[0]);\n    std::sort(chosen.begin(),chosen.end());auto\
    \ want=chosen;auto w=print_all_words(chosen);\n    S s;VS printed;for(auto o:w)if(o.op=='+')s+=o.byte;else\
    \ if(o.op=='-'){assert(!s.empty());s.pop_back();}else printed.push_back(s);\n\
    \    std::sort(printed.begin(),printed.end());assert(printed.size()==want.size()&&std::equal(printed.begin(),printed.end(),want.begin()));\n\
    \    Z best=999;do{Z steps=0;std::string_view last;for(auto x:chosen){Z h=0;while(h<last.size()&&h<x.size()&&x[h]==last[h])++h;steps+=last.size()-h+x.size()-h+1;last=x;}best=std::min(best,steps);}while(std::next_permutation(chosen.begin(),chosen.end()));\n\
    \    assert(w.size()==best);++checks;\n }\n for(auto&keys:words(7,\"ab[]\")){S\
    \ s;Z at=0;for(char c:keys)if(c=='[')at=0;else if(c==']')at=s.size();else{s.insert(at,1,c);++at;}assert(home_end_editor(keys)==s);++checks;}\n\
    \ for(auto&keys:words(9,\"abi\")){S s;for(char c:keys)if(c=='i')std::reverse(s.begin(),s.end());else\
    \ s+=c;assert(reversal_key_editor(keys)==s);++checks;}\n for(auto&p:words(6,\"\
    aA\"))for(unsigned x=0;x<=3;x++)for(unsigned y=0;y<=3;y++)for(unsigned z=0;z<=3;z++){\n\
    \   Z best=999;for(unsigned mask=0;mask<(1u<<p.size());++mask){bool caps=false;Z\
    \ cost=0;for(Z i=0;i<p.size();i++){if(mask>>i&1){cost+=z;caps=!caps;}cost+=(caps==(p[i]=='A'))?x:y;}best=std::min(best,cost);}\n\
    \   auto w=caps_shift_typing(p,x,y,z);assert(w&&w->cost==best);bool caps=false;Z\
    \ replay=0;for(Z i=0;i<p.size();i++){if(w->toggled[i]){caps=!caps;replay+=z;}replay+=(caps==(p[i]=='A'))?x:y;}assert(replay==best);++checks;\n\
    \ }\n assert(caps_shift_typing(\"a\",UINT64_MAX,UINT64_MAX,UINT64_MAX)->cost==UINT64_MAX);\n\
    \ for(auto&p:words(5,\"abc\"))for(unsigned k=1;k<=3;k++){\n    std::array<char,3>\
    \ ord{'a','b','c'};Z best=999;do{Z sum=0;for(char c:p){auto j=std::find(ord.begin(),ord.end(),c)-ord.begin();sum+=Z(j)/k+1;}best=std::min(best,sum);}while(std::next_permutation(ord.begin(),ord.end()));\n\
    \    auto w=best_multitap_layout(p,k);assert(w&&w->presses==best);std::set<std::pair<Z,Z>>used;Z\
    \ val=0;\n    for(auto a:w->bindings){assert(used.emplace(a.key,a.taps).second);val+=a.taps*Z(std::count(p.begin(),p.end(),char(a.byte)));}assert(val==best);++checks;\n\
    \ }\n for(auto&p:words(8,\"27\")){Z ways=0;for(unsigned mask=0;mask<(1u<<p.size());mask++){\n\
    \      if(!p.empty()&&!(mask>>(p.size()-1)&1))continue;\n      bool valid=true;Z\
    \ j=0;for(Z i=0;i<p.size();++i)if(mask>>i&1){auto len=i-j+1;valid=valid&&len<=unsigned(p[i]=='7'?4:3)&&p.substr(j,len)==S(len,p[i]);j=i+1;}ways+=valid;\n\
    \    }for(auto m:{UINT64_C(1),UINT64_C(7),UINT64_MAX}){assert(multitap_message_count(p,m)==ways%m);++checks;}\n\
    \ }\n // Independent enumeration spells the digits via named lit segments (no\
    \ shared mask table).\n const VS names{\"abcdef\",\"bc\",\"abdeg\",\"abcdg\",\"\
    bcfg\",\"acdfg\",\"acdefg\",\"abc\",\"abcdefg\",\"abcdfg\"};std::array<unsigned,10>\
    \ masks{};\n for(Z d=0;d<10;d++)for(char c:names[d])masks[d]|=1u<<(c-'a');\n for(int\
    \ rep=0;rep<550;rep++){unsigned n=unsigned(rep%4);std::vector<std::uint8_t> a(n);for(auto&\
    \ v:a)v=std::uint8_t(rng()%128);\n    std::vector<std::optional<S>> best(7*n+1);auto\
    \ dfs=[&](auto&& self,Z i,unsigned cost,S s)->void{if(i==n){if(!best[cost]||s>*best[cost])best[cost]=s;return;}\n\
    \         for(unsigned d=0;d<10;d++)if((a[i]&masks[d])==a[i])self(self,i+1,cost+std::popcount(a[i]^masks[d]),s+char('0'+d));};dfs(dfs,0,0,\"\
    \");\n    for(unsigned k=0;k<=7*n;++k){assert(brighten_seven_segments(a,k)==best[k]);++checks;}\n\
    \ }\n assert(!best_multitap_layout(\"x\",0)&&!multitap_message_count(\"0\",2)&&!caps_shift_typing(\"\
    2\",1,1,1));\n std::cout<<checks<<\" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/string/EditorHistoryOperations.hpp
  - daily/string/KeypadDisplayOperations.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_05.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_05.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_05.cpp
- /library/tests/fixed_string_operations_05.cpp.html
title: tests/fixed_string_operations_05.cpp
---
