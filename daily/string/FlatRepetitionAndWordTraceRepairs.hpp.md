---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_44.cpp
    title: tests/sequence_text2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_44_samples.cpp
    title: tests/sequence_text2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/FlatRepetitionAndWordTraceRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/FlatRepetitionAndWordTraceRepairs.hpp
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
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FlatRepetitionAndWordTraceRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/FlatRepetitionAndWordTraceRepairs.hpp.html\n\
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
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/FlatRepetitionAndWordTraceRepairs.hpp
  requiredBy:
  - tests/sequence_text2_44.cpp
  - tests/sequence_text2_44_samples.cpp
  timestamp: '2026-12-27 18:41:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/FlatRepetitionAndWordTraceRepairs.hpp
layout: document
title: "\u5E73\u5766\u306A\u53CD\u5FA9\u7B26\u53F7\u30FB\u96A3\u63A5\u30DA\u30A2\u524A\
  \u9664\u3068\u6841\u8868\u8A18"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-shortest-flat-decimal-count-and-repeat-block-code"></a>

## 回数と生の語片を並べる平坦な最短符号を求める

各語片を十進の繰り返し回数と文字列で記録する。各記録を展開して元の語に一致する表現の最小長と分割を求める。

- **API:** `shortest_flat_counted_block_encoding(s)`。入れ子圧縮は不可。回数1にも数字1字が必要。空語は0。
- **根拠:** 各開始点から接頭関数を更新し、全ての終点で割り切れる最小周期を得る。より長い周期へ変えて減る回数の桁数は増えた周期長を超えず、最小周期で最適。各区間の最適符号長で接頭DPを更新する。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 補助空間。

<a id="text-normalize-decimal-scientific-and-plain-spellings"></a>

## 浮動小数点を使わず十進の指数表記と通常表記を正規化する

非負の十進表記（小数点・任意の十進指数を許す）から余分なゼロを除いた有効数字と指数を求め、通常表記または科学表記を出力する。

- **API:** `normalize_nonnegative_decimal_notation(s); scientific(); plain(output_cap)`。指数と小数点位置の和がint64に収まること。通常表記の展開は上限を先に確認。
- **根拠:** 最初の非零桁の左に小数点が何桁離れていたかで正規指数が決まる。入力の指数を足してから、両端のゼロを除いた有効数字の間または外に小数点を戻すため丸めが入らない。
- **計算量:** 入力N・要求出力Lとして $O(N+L)$ 時間・空間。

<a id="text-sum-run-together-prices-with-dot-grouping"></a>

## 通貨小数点と桁区切りが同じ記号の連結明細を合算する

英小文字名と金額が交互に続く明細を与える。整数部の3桁区切りと末尾2桁のセントに同じドットを使う書式を解析し、正確な合計を同じ形式で出す。

- **API:** `sum_dotted_receipt_prices(s)`。整数部の先頭ゼロ・不正な区切りは拒否、uint64上の加算・桁更新は検査付き。
- **根拠:** 名が終われば次の数字とドットの連続列が一品の価格。最後のドットの後が2桁のときだけ小数と区別し、残る各区切りが3桁か検証して整数セントで加算する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間（uint64）。

<a id="text-stable-sort-fixed-width-words-under-alternating-collation"></a>

## 桁ごとに昇順・降順が交替する辞書順で等長語を並べる

同じ長さの語を並べ替える。最初に異なる桁が0始まり偶数ならバイト昇順、奇数なら降順とし、完全に等しい語は入力順を保つ。

- **API:** `order_words_alternating_byte_collation(words)`。バイト値を符号なしで比較。
- **根拠:** 末尾桁から安定計数ソートを繰り返す。降順の桁はキーを255から引くので、最初の相違桁の規則に一致する。
- **計算量:** D語・幅Wで $O((D+256)W+D)$ 時間、$O(D+256)$ 空間。

<a id="text-replay-alphabetically-increasing-deque-insertions"></a>

## アルファベット順の文字を両端に追加した語か手順で示す

aから順に互いに異なる英字を一つずつ、左端か右端に追加して与えられた語になるか判定する。

- **API:** `alphabetical_deque_build_sides(word)`。26字以下。最初の字は左右どちらでも同じ。
- **根拠:** 最後の追加は最大の字で、左右端以外に置かれることはない。端から対象の字を大きい順に取り除けることが必要十分で、逆順に読めば手順が得られる。
- **計算量:** $O(N)$ 時間、$O(N)$ 出力。

<a id="text-extract-longest-concatenation-of-equal-letter-pairs"></a>

## 同字ペアだけを並べた最長部分列を取り出す

好きな位置を削除して残った語をaa,bbなどの同字2文字の対だけにする。残せる長さを最大化する元添字列を求める。

- **API:** `longest_equal_pair_concatenation_extraction(s)`。ペア間で同じ字を再使用可。非連続の添字を選べる。
- **根拠:** 直前のペアより後ろで同じ文字が2回出現した最初の終点を採用する。この終点は他の先頭ペアより遅くならず、交換しても後続候補は減らない。
- **計算量:** $O(N)$ 時間、$O(256)$ 補助空間と出力。

<a id="text-keep-target-by-deleting-any-neighboring-pairs"></a>

## 任意の隣接二文字削除を繰り返して目標を残す添字を求める

現在隣接する任意の二文字を同時に消す。元語から目標語を残せるかを判定し、できるなら残す添字を求める。

- **API:** `keep_target_after_adjacent_pair_deletions(source,target)`。空の目標も可。文字が等しい条件や括弧の種類条件はない。
- **根拠:** 残す字は削除でまたげないため、各隙間と両端の消える長さが偶数であることが必要十分。元長と目標長の偶奇が一致し、各目標位置jを元位置iで同じ偶奇に置けばよい。最左から一致を選ぶ。
- **計算量:** $O(N+M)$ 時間、出力 $O(M)$ 空間。

<a id="text-least-word-having-given-per-position-previous-frequency"></a>

## 各位置の同じ字の既出回数列から辞書最小の語を構成する

位置ごとに、それより左にある同じ字の個数を指定する。指定したアルファベットで条件を満たす辞書順最小の語を求める。

- **API:** `least_word_with_prior_letter_counts(trace,alphabet)`。アルファベットは重複のないバイト列。文字順は符号なしバイト順。
- **根拠:** 次の要求回数と現在の出現回数が一致する字を使う。該当する字は現在の回数が同じなので、どれを使っても回数の多重集合の遷移は同一。よって辞書最小候補を貪欲に選べる。
- **計算量:** アルファベット幅Aで $O(A\log A+NA)$ 時間、出力以外 $O(A)$ 空間。

<a id="text-minimize-distinct-word-endings-in-bounded-length-partition"></a>

## 上限長で分けた語片の末尾に必要な字種を最小にする

指定アルファベットの語を、各片の長さがK以下となるように分割する。全片の最後の文字の種類数を最小にする字種集合を求める。

- **API:** `minimum_word_ending_alphabet_for_bounded_pieces(s,letters,k)`。先頭Aから最大20種類の大文字、Kは正。
- **根拠:** 使える末尾字を全て切れ目にしてよい。選択集合は最後の字を含み、長さKの全窓と交わることが必要十分。各窓の字種集合の補集合と、その全ての部分集合を不適格として伝播する。
- **計算量:** 字種数Cで $O(N+C2^C)$ 時間、$O(2^C+C)$ 空間。

<a id="text-minimum-flips-for-each-exact-overlapping-pattern-count"></a>

## 二進の指定語の出現回数ごとに最小反転数を求める

二進列の各ビットを反転できる。指定した非空の二進語の連続出現がちょうどK個になる最少反転数を、可能な全てのKで求める。

- **API:** `minimum_bit_flips_by_exact_literal_count(s,pattern)`。出現同士が重なっても開始位置ごとに数える。
- **根拠:** 構築済み部分の一致接頭長と発生回数をDP状態とし、次の0/1を違う場合だけ費用1で追加。完全一致したら最長の真の境界へ戻るため、次の重なる一致も検出する。
- **計算量:** 最大出現数H・パターン長Mで $O(NM(H+1))$ 時間、$O(M(H+1))$ 空間。M>Nなら答えは0回・0反転。

## 使用例

~~~cpp
#include "daily/string/FlatRepetitionAndWordTraceRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(normalize_nonnegative_decimal_notation(".0100").scientific()=="1E-2");
    assert(sum_dotted_receipt_prices("item1.234.50x0.50").formatted=="1.235");
    assert(keep_target_after_adjacent_pair_deletions("abcde","c"));
    assert(shortest_flat_counted_block_encoding("aaaaaaaaaa").cost==3);
}
~~~
