---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/FlatRepetitionAndWordTraceRepairs.hpp
    title: "\u5E73\u5766\u306A\u53CD\u5FA9\u7B26\u53F7\u30FB\u96A3\u63A5\u30DA\u30A2\
      \u524A\u9664\u3068\u6841\u8868\u8A18"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/FlatRepetitionAndWordTraceRepairs.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/FlatRepetitionAndWordTraceRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <charconv>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\nnamespace eez::daily {\nnamespace flat_trace_detail\
    \ {\ninline bool digit(char c){return c>='0'&&c<='9';}\ninline int len(std::string_view\
    \ s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()/2))throw std::length_error(\"\
    word too long\");return int(s.size());}\ninline void add_digit(std::uint64_t&\
    \ v,char d){auto x=std::uint64_t(d-'0');if(v>(std::numeric_limits<std::uint64_t>::max()-x)/10)throw\
    \ std::overflow_error(\"bill price\");v=v*10+x;}\n}\nstruct FlatRepeatCode{int\
    \ cost;struct Piece{int start,period,copies;};std::vector<Piece> pieces;};\ninline\
    \ FlatRepeatCode shortest_flat_counted_block_encoding(std::string_view s){\n \
    \   int n=flat_trace_detail::len(s);std::vector<int> dp(n+1,2*n+1),digits(n+1),pi(n);std::vector<FlatRepeatCode::Piece>\
    \ prev(n+1);dp[0]=0;\n    for(int i=1;i<=n;++i)digits[i]=digits[i/10]+1;\n   \
    \ for(int l=0;l<n;++l){for(int h=1;l+h<=n;++h){int j=h>1?pi[h-2]:0;if(h>1){while(j&&s[l+j]!=s[l+h-1])j=pi[j-1];if(s[l+j]==s[l+h-1])++j;}pi[h-1]=j;\n\
    \        int p=h-j;if(h%p)p=h;int copies=h/p;int cost=dp[l]+p+digits[copies];if(cost<dp[l+h]){dp[l+h]=cost;prev[l+h]={l,p,copies};}\n\
    \    }}\n    FlatRepeatCode out{dp.back(),{}};for(int t=n;t;t=prev[t].start)out.pieces.push_back(prev[t]);std::reverse(out.pieces.begin(),out.pieces.end());return\
    \ out;\n}\nstruct CanonicalDecimalSignificand{\n    std::string digits;std::int64_t\
    \ exponent;\n    std::string scientific()const{auto w=digits;if(w.size()>1)w.insert(1,1,'.');if(exponent)w+=\"\
    E\"+std::to_string(exponent);return w;}\n    std::string plain(std::size_t output_cap=1000000)const{\n\
    \        if(digits.empty()||digits==\"0\")return \"0\";\n        if(exponent<0){std::uint64_t\
    \ zero=std::uint64_t(-(exponent+1));if(zero>output_cap||digits.size()>output_cap-zero||output_cap-zero-digits.size()<2)throw\
    \ std::length_error(\"decimal expansion exceeds cap\");return \"0.\"+std::string(std::size_t(zero),'0')+digits;}\n\
    \        auto left=std::uint64_t(exponent)+1;if(left>=digits.size()){if(left>output_cap)throw\
    \ std::length_error(\"decimal expansion exceeds cap\");return digits+std::string(std::size_t(left)-digits.size(),'0');}\n\
    \        if(digits.size()>=output_cap)throw std::length_error(\"decimal expansion\
    \ exceeds cap\");\n        auto w=digits;w.insert(std::size_t(left),1,'.');return\
    \ w;\n    }\n};\ninline CanonicalDecimalSignificand normalize_nonnegative_decimal_notation(std::string_view\
    \ s){\n    flat_trace_detail::len(s);auto ep=s.find_first_of(\"eE\");auto m=s.substr(0,ep);std::int64_t\
    \ shift=0;\n    if(ep!=s.npos){auto p=s.substr(ep+1);if(!p.empty()&&p[0]=='+')p.remove_prefix(1);if(p.empty())throw\
    \ std::invalid_argument(\"missing exponent\");auto r=std::from_chars(p.data(),p.data()+p.size(),shift);if(r.ec!=std::errc{}||r.ptr!=p.data()+p.size())throw\
    \ std::invalid_argument(\"bad exponent\");}\n    auto dot=m.find('.');std::string\
    \ digits;for(std::size_t i=0;i<m.size();++i){if(flat_trace_detail::digit(m[i]))digits+=m[i];else\
    \ if(i!=dot)throw std::invalid_argument(\"bad decimal\");}\n    if(digits.empty())throw\
    \ std::invalid_argument(\"missing significand\");\n    auto first=digits.find_first_not_of('0');if(first==digits.npos)return\
    \ {\"0\",0};\n    std::int64_t base=std::int64_t(dot==m.npos?m.size():dot)-std::int64_t(first)-1;\n\
    \    if((base>0&&shift>std::numeric_limits<std::int64_t>::max()-base)||(base<0&&shift<std::numeric_limits<std::int64_t>::min()-base))throw\
    \ std::overflow_error(\"decimal exponent\");\n    return {digits.substr(first,digits.find_last_not_of('0')+1-first),shift+base};\n\
    }\nstruct GroupedBillTotal{std::uint64_t cents;std::string formatted;};\ninline\
    \ GroupedBillTotal sum_dotted_receipt_prices(std::string_view s){\n    using U=std::uint64_t;U\
    \ total=0;std::size_t p=0;while(p<s.size()){auto name=p;while(p<s.size()&&s[p]>='a'&&s[p]<='z')++p;if(p==name||p==s.size())throw\
    \ std::invalid_argument(\"expected item\");\n        auto begin=p;while(p<s.size()&&(flat_trace_detail::digit(s[p])||s[p]=='.'))++p;if(begin==p)throw\
    \ std::invalid_argument(\"expected price\");auto w=s.substr(begin,p-begin);auto\
    \ last=w.rfind('.');int fraction=0;\n        if(last!=w.npos&&w.size()-last==3){if(!flat_trace_detail::digit(w[last+1])||!flat_trace_detail::digit(w[last+2]))throw\
    \ std::invalid_argument(\"bad cents\");fraction=(w[last+1]-'0')*10+w[last+2]-'0';w=w.substr(0,last);}\n\
    \        if(w.empty()||(w.size()>1&&w[0]=='0'))throw std::invalid_argument(\"\
    bad dollars\");\n        U dollars=0;int group=0;bool sep=false;for(char c:w){if(c=='.'){if(!group||group>3||(sep&&group!=3))throw\
    \ std::invalid_argument(\"bad grouping\");sep=true;group=0;}else{flat_trace_detail::add_digit(dollars,c);++group;}}\n\
    \        if(!group||group>3||(sep&&group!=3))throw std::invalid_argument(\"bad\
    \ final group\");\n        if(dollars>(std::numeric_limits<U>::max()-U(fraction))/100)throw\
    \ std::overflow_error(\"bill price\");\n        U add=dollars*100+U(fraction);if(add>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"bill total\");total+=add;\n    }\n    auto w=std::to_string(total/100);for(int\
    \ i=int(w.size())-3;i>0;i-=3)w.insert(std::size_t(i),1,'.');auto c=total%100;if(c){w+='.';w+=char('0'+c/10);w+=char('0'+c%10);}return\
    \ {total,w};\n}\ninline std::vector<std::size_t> order_words_alternating_byte_collation(std::span<const\
    \ std::string> words){\n    using Z=std::size_t;std::vector<Z> ord(words.size()),tmp(ord.size());std::iota(ord.begin(),ord.end(),Z{});auto\
    \ w=words.empty()?0:words[0].size();for(auto& s:words)if(s.size()!=w)throw std::invalid_argument(\"\
    unequal widths\");\n    for(Z j=w;j--;){std::array<Z,256> bins{};auto key=[&](Z\
    \ i){auto x=static_cast<unsigned char>(words[i][j]);return j%2?255-x:int(x);};for(auto\
    \ i:ord)++bins[key(i)];Z count=0;for(auto& x:bins){auto n=x;x=count;count+=n;}for(auto\
    \ i:ord)tmp[bins[key(i)]++]=i;ord.swap(tmp);}\n    return ord;\n}\ninline std::optional<std::string>\
    \ alphabetical_deque_build_sides(std::string_view word){\n    if(word.size()>26)return\
    \ {};\n    std::size_t l=0,r=word.size();std::string sides(r,'L');for(auto n=r;n--;){auto\
    \ c=char('a'+n);if(word[l]==c)++l;else if(word[r-1]==c){--r;sides[n]='R';}else\
    \ return {};}return sides;\n}\ninline std::vector<std::size_t> longest_equal_pair_concatenation_extraction(std::string_view\
    \ s){\n    std::array<std::size_t,256> last;last.fill(s.npos);std::size_t start=0;std::vector<std::size_t>\
    \ idx;for(std::size_t i=0;i<s.size();++i){auto& prev=last[static_cast<unsigned\
    \ char>(s[i])];if(prev!=s.npos&&prev>=start){idx.push_back(prev);idx.push_back(i);start=i+1;}prev=i;}return\
    \ idx;\n}\ninline std::optional<std::vector<std::size_t>> keep_target_after_adjacent_pair_deletions(std::string_view\
    \ source,std::string_view target){\n    if(source.size()<target.size()||(source.size()-target.size())%2)return\
    \ {};\n    std::vector<std::size_t> out;for(std::size_t i=0;i<source.size()&&out.size()<target.size();++i){auto\
    \ j=out.size();if(i%2==j%2&&source[i]==target[j])out.push_back(i);}\n    if(out.size()!=target.size())return\
    \ {};\n    return out;\n}\ninline std::optional<std::string> least_word_with_prior_letter_counts(std::span<const\
    \ int> trace,std::string alphabet=\"abcdefghijklmnopqrstuvwxyz\"){\n    std::sort(alphabet.begin(),alphabet.end(),[](unsigned\
    \ char a,unsigned char b){return a<b;});if(std::adjacent_find(alphabet.begin(),alphabet.end())!=alphabet.end())throw\
    \ std::invalid_argument(\"duplicate letters\");\n    std::vector<std::size_t>\
    \ freq(alphabet.size());std::string w;for(int x:trace){if(x<0)return {};auto j=std::find(freq.begin(),freq.end(),std::size_t(x));if(j==freq.end())return\
    \ {};w+=alphabet[std::size_t(j-freq.begin())];++*j;}return w;\n}\ninline std::uint32_t\
    \ minimum_word_ending_alphabet_for_bounded_pieces(std::string_view s,int letters,std::size_t\
    \ k){\n    if(letters<0||letters>20||!k)throw std::invalid_argument(\"invalid\
    \ alphabet or width\");\n    if(s.empty())return 0;\n    for(char c:s)if(c<'A'||c>='A'+letters)throw\
    \ std::invalid_argument(\"letter outside alphabet\");\n    unsigned all=(1u<<letters)-1,mask=0;std::vector<unsigned\
    \ char> bad(all+1);std::array<std::size_t,20> freq{};\n    for(std::size_t i=0;i<s.size();++i){unsigned\
    \ v=s[i]-'A';++freq[v];mask|=1u<<v;if(i>=k){v=s[i-k]-'A';if(!--freq[v])mask^=1u<<v;}if(i+1>=k)bad[all^mask]=1;}\n\
    \    for(int j=0;j<letters;++j)for(unsigned m=0;m<=all;++m)if(!(m>>j&1))bad[m]|=bad[m|(1u<<j)];\n\
    \    unsigned last=1u<<(s.back()-'A'),best=all;for(unsigned m=last;m<=all;++m)if((m&last)&&!bad[m]&&std::popcount(m)<std::popcount(best))best=m;return\
    \ best;\n}\ninline std::vector<int> minimum_bit_flips_by_exact_literal_count(std::string_view\
    \ s,std::string_view pat){\n    int n=flat_trace_detail::len(s),m=flat_trace_detail::len(pat);if(!m)throw\
    \ std::invalid_argument(\"empty literal\");for(auto w:{s,pat})for(char c:w)if(c!='0'&&c!='1')throw\
    \ std::invalid_argument(\"expected bits\");if(m>n)return {0};\n    std::vector<int>\
    \ f(m);for(int i=1,j=0;i<m;++i){while(j&&pat[i]!=pat[j])j=f[j-1];if(pat[i]==pat[j])++j;f[i]=j;}std::vector<std::array<int,2>>\
    \ tr(m);for(int j=0;j<m;++j)for(int c=0;c<2;++c)tr[j][c]=pat[j]==char('0'+c)?j+1:(j?tr[f[j-1]][c]:0);\n\
    \    int high=n-m+1,inf=n+1;auto idx=[m](int hits,int j){return std::size_t(hits)*m+j;};std::vector<int>\
    \ a(idx(high,m),inf),b(a.size());a[0]=0;\n    for(int i=0;i<n;++i){std::fill(b.begin(),b.end(),inf);for(int\
    \ h=0;h<=std::max(0,i-m+1);++h)for(int j=0;j<m;++j){if(a[idx(h,j)]==inf)continue;for(int\
    \ c=0;c<2;++c){int v=tr[j][c];int u=v==m?f[m-1]:v;auto& dest=b[idx(h+(v==m),u)];dest=std::min(dest,a[idx(h,j)]+(s[i]!=char('0'+c)));}}\n\
    \        a.swap(b);\n    }std::vector<int> ans(high+1,-1);for(int h=0;h<=high;++h){auto\
    \ v=*std::min_element(a.begin()+idx(h,0),a.begin()+idx(h,m));if(v!=inf)ans[h]=v;}return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_44.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using Z=std::size_t;using S=std::string;static\
    \ Z checks;\ntemplate<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void edits(){words(\"ab\",8,[](S w){int\
    \ n=int(w.size());std::vector<int> d(n+1,99);d[0]=0;for(int i=0;i<n;++i)for(int\
    \ p=1;i+p<=n;++p){S s=w.substr(i,p),x;for(int k=1;i+p*k<=n;++k){x+=s;if(w.compare(i,x.size(),x))break;d[i+p*k]=std::min(d[i+p*k],d[i]+p+int(std::to_string(k).size()));}}auto\
    \ a=shortest_flat_counted_block_encoding(w);assert(a.cost==d[n]);S rebuilt;int\
    \ length=0;for(auto [i,p,k]:a.pieces){assert(i==int(rebuilt.size()));auto s=w.substr(i,p);length+=p+int(std::to_string(k).size());while(k--)rebuilt+=s;}assert(rebuilt==w&&length==a.cost);++checks;\n\
    \    int best=0;for(unsigned m=0;m<(1u<<n);++m){S s;for(int j=0;j<n;++j)if(m>>j&1)s+=w[j];if(s.size()%2)continue;bool\
    \ valid=true;for(Z j=0;j<s.size();j+=2)valid&=s[j]==s[j+1];if(valid)best=std::max(best,int(s.size()));}\n\
    \    auto ix=longest_equal_pair_concatenation_extraction(w);assert(int(ix.size())==best);for(Z\
    \ j=0;j<ix.size();++j){if(j)assert(ix[j]>ix[j-1]);if(j%2)assert(w[ix[j]]==w[ix[j-1]]);}++checks;\n\
    \    std::set<S> seen;std::vector<S> todo{w};for(Z i=0;i<todo.size();++i){auto\
    \ s=todo[i];if(!seen.insert(s).second)continue;for(Z j=0;j+1<s.size();++j){auto\
    \ x=s;x.erase(j,2);todo.push_back(x);}}words(\"ab\",4,[&](S target){auto q=keep_target_after_adjacent_pair_deletions(w,target);assert(bool(q)==seen.contains(target));if(q){for(Z\
    \ j=0;j<q->size();++j){assert(w[(*q)[j]]==target[j]&&((*q)[j]-j)%2==0);if(j)assert((*q)[j]>(*q)[j-1]);}}++checks;});\n\
    });}\nstatic S amount(std::uint64_t v){auto w=std::to_string(v/100);S dollars;for(Z\
    \ i=0;i<w.size();++i){if(i&&(w.size()-i)%3==0)dollars+='.';dollars+=w[i];}if(v%100){dollars+='.';dollars+=std::to_string(100+v%100).substr(1);}return\
    \ dollars;}\nstatic void formatting(){for(int x=0;x<1200;++x)for(int shift=-6;shift<=6;++shift){auto\
    \ raw=std::to_string(x);auto d=normalize_nonnegative_decimal_notation(raw+\"e\"\
    +std::to_string(shift));S flat=raw;if(x&&shift>=0)flat.append(shift,'0');if(x&&shift<0){auto\
    \ extra=std::max(0,1-shift-int(raw.size()));flat=S(extra,'0')+flat;flat.insert(flat.size()-Z(-shift),1,'.');while(flat.back()=='0')flat.pop_back();if(flat.back()=='.')flat.pop_back();}\n\
    \    assert(d.plain()==flat);auto round=normalize_nonnegative_decimal_notation(d.scientific());assert(round.digits==d.digits&&round.exponent==d.exponent&&round.plain()==flat);++checks;}\n\
    \    for(auto x:{\"\",\"1E\",\"1.2.3\",\"-.1\",\"1E+\",\"1E2E3\"}){bool bad=false;try{(void)normalize_nonnegative_decimal_notation(x);}catch(const\
    \ std::exception&){bad=true;}assert(bad);++checks;}\n    {auto w=normalize_nonnegative_decimal_notation(\"\
    1E-9223372036854775808\");bool bad=false;try{(void)w.plain(12);}catch(const std::length_error&){bad=true;}assert(bad);++checks;}\n\
    \    std::mt19937 g(440);for(int i=0;i<2250;++i){int n=g()%13;std::uint64_t sum=0;S\
    \ text;while(n--){std::uint64_t v=(i%3==0?std::uint64_t(g()%900)*100:g()%800000000);sum+=v;text+=\"\
    item\"+amount(v);}auto p=sum_dotted_receipt_prices(text);assert(p.cents==sum&&p.formatted==amount(sum));++checks;}\n\
    \    for(auto x:{\"a.\",\"a9..3\",\"a.99\",\"a0.1\",\"a7.0000\",\"a00.50\",\"\
    a1234\",\"x1y\",\"x.12\"}){bool bad=false;try{(void)sum_dotted_receipt_prices(x);}catch(const\
    \ std::exception&){bad=true;}assert(bad);++checks;}\n    for(int i=0;i<800;++i){Z\
    \ n=g()%15,k=g()%7;std::vector<S> bag(n,S(k,'a'));for(auto& s:bag)for(auto& c:s)c=char(g()%255);std::vector<Z>\
    \ want(n);std::iota(want.begin(),want.end(),Z{});std::stable_sort(want.begin(),want.end(),[&](Z\
    \ a,Z b){for(Z j=0;j<k;++j){auto x=static_cast<unsigned char>(bag[a][j]),y=static_cast<unsigned\
    \ char>(bag[b][j]);if(x!=y)return (j%2?x>y:x<y);}return false;});assert(order_words_alternating_byte_collation(bag)==want);++checks;}\n\
    }\nstatic void choices(){std::set<S> made{\"\"};for(char c='a';c<='f';++c){auto\
    \ old=made;for(auto& s:old)if(s.size()==Z(c-'a')){made.insert(s+c);made.insert(c+s);}}\n\
    \    words(\"abcd\",5,[&](S w){auto x=alphabetical_deque_build_sides(w);assert(bool(x)==made.contains(w));if(x){S\
    \ got;for(Z i=0;i<x->size();++i)if((*x)[i]=='L')got=char('a'+i)+got;else got+=char('a'+i);assert(got==w);}++checks;});\n\
    \    std::map<std::vector<int>,S> examples;words(\"abc\",7,[&](S s){std::vector<int>\
    \ trace;std::map<char,int> f;for(char c:s)trace.push_back(f[c]++);if(!examples.contains(trace)||s<examples[trace])examples[trace]=s;});\n\
    \    for(auto& [a,w]:examples){assert(least_word_with_prior_letter_counts(a,\"\
    abc\")==w);++checks;}std::mt19937 g(441);for(int i=0;i<1220;++i){std::vector<int>a(g()%8);for(auto&\
    \ x:a)x=int(g()%5);assert(bool(least_word_with_prior_letter_counts(a,\"abc\"))==examples.contains(a));++checks;}\n\
    \    words(\"ABC\",6,[](S s){for(Z k=1;k<=std::max<Z>(1,s.size());++k){int best=99;std::set<unsigned>\
    \ masks;auto dfs=[&](auto&&self,Z p,unsigned m)->void{if(p==s.size()){int n=std::popcount(m);if(n<best){best=n;masks.clear();}if(n==best)masks.insert(m);return;}for(auto\
    \ r=p+1;r<=std::min(s.size(),p+k);++r)self(self,r,m|(1u<<(s[r-1]-'A')));};dfs(dfs,0,0);auto\
    \ got=minimum_word_ending_alphabet_for_bounded_pieces(s,3,k);assert(masks.contains(got));++checks;}});\n\
    \    words(\"01\",6,[](S s){words(\"01\",3,[&](S pat){if(pat.empty())return;int\
    \ n=int(s.size()),m=int(pat.size());std::vector<int> best(std::max(0,n-m+1)+1,99);for(int\
    \ mask=0;mask<(1<<n);++mask){auto w=s;for(int i=0;i<n;++i)if(mask>>i&1)w[i]=w[i]=='0'?'1':'0';int\
    \ cnt=0;for(int i=0;i+m<=n;++i)cnt+=w.compare(i,m,pat)==0;best[cnt]=std::min(best[cnt],std::popcount(unsigned(mask)));}for(auto&\
    \ x:best)if(x==99)x=-1;assert(minimum_bit_flips_by_exact_literal_count(s,pat)==best);++checks;});});\n\
    }\nint main(){edits();formatting();choices();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  code: "#include \"../daily/string/FlatRepetitionAndWordTraceRepairs.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using Z=std::size_t;using S=std::string;static\
    \ Z checks;\ntemplate<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void edits(){words(\"ab\",8,[](S w){int\
    \ n=int(w.size());std::vector<int> d(n+1,99);d[0]=0;for(int i=0;i<n;++i)for(int\
    \ p=1;i+p<=n;++p){S s=w.substr(i,p),x;for(int k=1;i+p*k<=n;++k){x+=s;if(w.compare(i,x.size(),x))break;d[i+p*k]=std::min(d[i+p*k],d[i]+p+int(std::to_string(k).size()));}}auto\
    \ a=shortest_flat_counted_block_encoding(w);assert(a.cost==d[n]);S rebuilt;int\
    \ length=0;for(auto [i,p,k]:a.pieces){assert(i==int(rebuilt.size()));auto s=w.substr(i,p);length+=p+int(std::to_string(k).size());while(k--)rebuilt+=s;}assert(rebuilt==w&&length==a.cost);++checks;\n\
    \    int best=0;for(unsigned m=0;m<(1u<<n);++m){S s;for(int j=0;j<n;++j)if(m>>j&1)s+=w[j];if(s.size()%2)continue;bool\
    \ valid=true;for(Z j=0;j<s.size();j+=2)valid&=s[j]==s[j+1];if(valid)best=std::max(best,int(s.size()));}\n\
    \    auto ix=longest_equal_pair_concatenation_extraction(w);assert(int(ix.size())==best);for(Z\
    \ j=0;j<ix.size();++j){if(j)assert(ix[j]>ix[j-1]);if(j%2)assert(w[ix[j]]==w[ix[j-1]]);}++checks;\n\
    \    std::set<S> seen;std::vector<S> todo{w};for(Z i=0;i<todo.size();++i){auto\
    \ s=todo[i];if(!seen.insert(s).second)continue;for(Z j=0;j+1<s.size();++j){auto\
    \ x=s;x.erase(j,2);todo.push_back(x);}}words(\"ab\",4,[&](S target){auto q=keep_target_after_adjacent_pair_deletions(w,target);assert(bool(q)==seen.contains(target));if(q){for(Z\
    \ j=0;j<q->size();++j){assert(w[(*q)[j]]==target[j]&&((*q)[j]-j)%2==0);if(j)assert((*q)[j]>(*q)[j-1]);}}++checks;});\n\
    });}\nstatic S amount(std::uint64_t v){auto w=std::to_string(v/100);S dollars;for(Z\
    \ i=0;i<w.size();++i){if(i&&(w.size()-i)%3==0)dollars+='.';dollars+=w[i];}if(v%100){dollars+='.';dollars+=std::to_string(100+v%100).substr(1);}return\
    \ dollars;}\nstatic void formatting(){for(int x=0;x<1200;++x)for(int shift=-6;shift<=6;++shift){auto\
    \ raw=std::to_string(x);auto d=normalize_nonnegative_decimal_notation(raw+\"e\"\
    +std::to_string(shift));S flat=raw;if(x&&shift>=0)flat.append(shift,'0');if(x&&shift<0){auto\
    \ extra=std::max(0,1-shift-int(raw.size()));flat=S(extra,'0')+flat;flat.insert(flat.size()-Z(-shift),1,'.');while(flat.back()=='0')flat.pop_back();if(flat.back()=='.')flat.pop_back();}\n\
    \    assert(d.plain()==flat);auto round=normalize_nonnegative_decimal_notation(d.scientific());assert(round.digits==d.digits&&round.exponent==d.exponent&&round.plain()==flat);++checks;}\n\
    \    for(auto x:{\"\",\"1E\",\"1.2.3\",\"-.1\",\"1E+\",\"1E2E3\"}){bool bad=false;try{(void)normalize_nonnegative_decimal_notation(x);}catch(const\
    \ std::exception&){bad=true;}assert(bad);++checks;}\n    {auto w=normalize_nonnegative_decimal_notation(\"\
    1E-9223372036854775808\");bool bad=false;try{(void)w.plain(12);}catch(const std::length_error&){bad=true;}assert(bad);++checks;}\n\
    \    std::mt19937 g(440);for(int i=0;i<2250;++i){int n=g()%13;std::uint64_t sum=0;S\
    \ text;while(n--){std::uint64_t v=(i%3==0?std::uint64_t(g()%900)*100:g()%800000000);sum+=v;text+=\"\
    item\"+amount(v);}auto p=sum_dotted_receipt_prices(text);assert(p.cents==sum&&p.formatted==amount(sum));++checks;}\n\
    \    for(auto x:{\"a.\",\"a9..3\",\"a.99\",\"a0.1\",\"a7.0000\",\"a00.50\",\"\
    a1234\",\"x1y\",\"x.12\"}){bool bad=false;try{(void)sum_dotted_receipt_prices(x);}catch(const\
    \ std::exception&){bad=true;}assert(bad);++checks;}\n    for(int i=0;i<800;++i){Z\
    \ n=g()%15,k=g()%7;std::vector<S> bag(n,S(k,'a'));for(auto& s:bag)for(auto& c:s)c=char(g()%255);std::vector<Z>\
    \ want(n);std::iota(want.begin(),want.end(),Z{});std::stable_sort(want.begin(),want.end(),[&](Z\
    \ a,Z b){for(Z j=0;j<k;++j){auto x=static_cast<unsigned char>(bag[a][j]),y=static_cast<unsigned\
    \ char>(bag[b][j]);if(x!=y)return (j%2?x>y:x<y);}return false;});assert(order_words_alternating_byte_collation(bag)==want);++checks;}\n\
    }\nstatic void choices(){std::set<S> made{\"\"};for(char c='a';c<='f';++c){auto\
    \ old=made;for(auto& s:old)if(s.size()==Z(c-'a')){made.insert(s+c);made.insert(c+s);}}\n\
    \    words(\"abcd\",5,[&](S w){auto x=alphabetical_deque_build_sides(w);assert(bool(x)==made.contains(w));if(x){S\
    \ got;for(Z i=0;i<x->size();++i)if((*x)[i]=='L')got=char('a'+i)+got;else got+=char('a'+i);assert(got==w);}++checks;});\n\
    \    std::map<std::vector<int>,S> examples;words(\"abc\",7,[&](S s){std::vector<int>\
    \ trace;std::map<char,int> f;for(char c:s)trace.push_back(f[c]++);if(!examples.contains(trace)||s<examples[trace])examples[trace]=s;});\n\
    \    for(auto& [a,w]:examples){assert(least_word_with_prior_letter_counts(a,\"\
    abc\")==w);++checks;}std::mt19937 g(441);for(int i=0;i<1220;++i){std::vector<int>a(g()%8);for(auto&\
    \ x:a)x=int(g()%5);assert(bool(least_word_with_prior_letter_counts(a,\"abc\"))==examples.contains(a));++checks;}\n\
    \    words(\"ABC\",6,[](S s){for(Z k=1;k<=std::max<Z>(1,s.size());++k){int best=99;std::set<unsigned>\
    \ masks;auto dfs=[&](auto&&self,Z p,unsigned m)->void{if(p==s.size()){int n=std::popcount(m);if(n<best){best=n;masks.clear();}if(n==best)masks.insert(m);return;}for(auto\
    \ r=p+1;r<=std::min(s.size(),p+k);++r)self(self,r,m|(1u<<(s[r-1]-'A')));};dfs(dfs,0,0);auto\
    \ got=minimum_word_ending_alphabet_for_bounded_pieces(s,3,k);assert(masks.contains(got));++checks;}});\n\
    \    words(\"01\",6,[](S s){words(\"01\",3,[&](S pat){if(pat.empty())return;int\
    \ n=int(s.size()),m=int(pat.size());std::vector<int> best(std::max(0,n-m+1)+1,99);for(int\
    \ mask=0;mask<(1<<n);++mask){auto w=s;for(int i=0;i<n;++i)if(mask>>i&1)w[i]=w[i]=='0'?'1':'0';int\
    \ cnt=0;for(int i=0;i+m<=n;++i)cnt+=w.compare(i,m,pat)==0;best[cnt]=std::min(best[cnt],std::popcount(unsigned(mask)));}for(auto&\
    \ x:best)if(x==99)x=-1;assert(minimum_bit_flips_by_exact_literal_count(s,pat)==best);++checks;});});\n\
    }\nint main(){edits();formatting();choices();std::cout<<checks<<\" independent\
    \ checks\\n\";}\n"
  dependsOn:
  - daily/string/FlatRepetitionAndWordTraceRepairs.hpp
  isVerificationFile: false
  path: tests/sequence_text2_44.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_44.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_44.cpp
- /library/tests/sequence_text2_44.cpp.html
title: tests/sequence_text2_44.cpp
---
