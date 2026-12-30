---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DecimalTapeAndTextReports.hpp
    title: "\u6697\u9ED9\u5341\u9032\u6570\u5B57\u5217\u306E\u6307\u5B9A\u4F4D\u7F6E\
      \u30FB\u8F9E\u66F8\u9078\u629E\u30FB\u6570\u5024\u96C6\u8A08"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DecimalTapeAndTextReports.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DecimalTapeAndTextReports.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <charconv>\n#include <cmath>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <vector>\n\
    namespace eez::daily {\ninline char digit_in_concatenation_of_decimal_prefixes(std::uint32_t\
    \ position){\n    if(!position)throw std::invalid_argument(\"one-based position\"\
    );\n    using U=std::uint64_t;auto len=[](U k,bool total){U res=0;for(U lo=1,d=1;lo<=k;lo*=10,++d){U\
    \ hi=std::min(k,lo*10-1),t=hi-lo+1;res+=d*(total?(t*(k-hi+1)+t*(t-1)/2):t);}return\
    \ res;};auto first=[&](U pos,U hi,bool total){U lo=1;while(lo<hi){auto mid=(lo+hi)/2;if(len(mid,total)>=pos)hi=mid;else\
    \ lo=mid+1;}return lo;};\n    U hi=1;while(len(hi,true)<position)hi*=2;auto group=first(position,hi,true);U\
    \ rest=position-len(group-1,true);auto number=first(rest,group,false);return std::to_string(number)[std::size_t(rest-len(number-1,false)-1)];\n\
    }\ninline std::optional<std::string> unrank_common_column_alphabet_words(const\
    \ std::vector<std::string>& a,const std::vector<std::string>& b,std::size_t width,std::uint64_t\
    \ rank){\n    if(!rank)throw std::invalid_argument(\"one-based rank\");\n    std::vector<std::array<unsigned\
    \ char,256>> flags(width);for(auto p:{&a,&b}){unsigned char bit=p==&a?1:2;for(const\
    \ auto&s:*p){if(s.size()!=width)throw std::invalid_argument(\"row width\");for(std::size_t\
    \ i=0;i<width;++i)flags[i][static_cast<unsigned char>(s[i])]|=bit;}}\n    std::vector<std::string>\
    \ axes(width);for(std::size_t i=0;i<width;++i){for(unsigned j=0;j<256;++j)if(flags[i][j]==3)axes[i]+=static_cast<char>(j);}\n\
    \    std::string out(width,' ');auto k=rank-1;for(std::size_t i=width;i-->0;){if(axes[i].empty())return\
    \ std::nullopt;out[i]=axes[i][std::size_t(k%axes[i].size())];k/=axes[i].size();}if(k)return\
    \ std::nullopt;return out;\n}\ninline std::string consonant_class_soundex_digits(std::string_view\
    \ s){\n    static constexpr std::string_view codes=\"01230120022455012623010202\"\
    ;std::string out;char previous='0';\n    for(char c:s){if(c<'A'||c>'Z')throw std::invalid_argument(\"\
    uppercase ASCII\");char cur=codes[c-'A'];if(cur!='0'&&cur!=previous)out+=cur;previous=cur;}return\
    \ out;\n}\nstruct CrossedPhraseLines { std::string plain,completed; };\ninline\
    \ CrossedPhraseLines complete_marked_crossed_phrase(std::string_view first,std::string_view\
    \ second){\n    std::array<std::string_view,5> part;std::size_t p=0;for(std::size_t\
    \ i=0;i<4;++i){auto h=first.find_first_of(\"<>\",p);if(h==first.npos||first[h]!=\"\
    <><>\"[i])throw std::invalid_argument(\"two marked spans\");part[i]=first.substr(p,h-p);p=h+1;}part[4]=first.substr(p);if(part[4].find_first_of(\"\
    <>\")!=first.npos||!second.ends_with(\"...\"))throw std::invalid_argument(\"crossed-phrase\
    \ template\");\n    CrossedPhraseLines out;for(auto z:part)out.plain+=z;out.completed=second.substr(0,second.size()-3);for(int\
    \ j:{3,2,1,4})out.completed+=part[j];return out;\n}\ninline std::vector<std::string>\
    \ longest_typeable_words_with_unavailable_fingers(const std::vector<std::string>&\
    \ words,const std::vector<std::string>& finger_keys,const std::vector<bool>& disabled){\n\
    \    if(disabled.size()!=finger_keys.size()){throw std::invalid_argument(\"finger\
    \ count\");}std::array<bool,256> ok{};for(std::size_t j=0;j<disabled.size();++j)if(!disabled[j])for(unsigned\
    \ char c:finger_keys[j])ok[c]=true;\n    std::size_t best=0;std::set<std::string>\
    \ out;for(auto&s:words){if(s.size()<best||!std::all_of(s.begin(),s.end(),[&](unsigned\
    \ char c){return ok[c];}))continue;if(s.size()>best){out.clear();best=s.size();}out.insert(s);}return\
    \ {out.begin(),out.end()};\n}\nenum class TextComparisonVerdict {identical,format_difference,different_digits};\n\
    inline TextComparisonVerdict compare_report_lines_and_digit_stream(const std::vector<std::string>&\
    \ ref,const std::vector<std::string>& actual){\n    if(ref==actual)return TextComparisonVerdict::identical;\n\
    \    auto stream=[](const auto&v){std::string t;for(auto&s:v)for(char c:s)if(c>='0'&&c<='9')t+=c;return\
    \ t;};return stream(ref)==stream(actual)?TextComparisonVerdict::format_difference:TextComparisonVerdict::different_digits;\n\
    }\ninline std::optional<std::uint64_t> sum_per_byte_publication_tariff(const std::vector<std::string>&\
    \ lines,const std::array<std::uint64_t,256>& rates){\n    std::uint64_t total=0;for(auto&s:lines){for(unsigned\
    \ char c:s){if(rates[c]>std::numeric_limits<std::uint64_t>::max()-total)return\
    \ std::nullopt;total+=rates[c];}}return total;\n}\nstruct MissingElectricalQuantity\
    \ { char symbol,unit;double value; };\ninline MissingElectricalQuantity missing_pui_quantity_in_text(std::string_view\
    \ s){\n    static constexpr std::string_view concepts=\"PUI\",units=\"WVA\";std::array<std::optional<double>,3>\
    \ val{};std::size_t n=0;\n    for(std::size_t i=0;i<s.size();++i){if(s[i]!='=')continue;auto\
    \ c=i?concepts.find(s[i-1]):s.npos;if(c==s.npos||val[c])throw std::invalid_argument(\"\
    field label\");auto p=s.data()+i+1,end=s.data()+s.size();if(p<end&&*p=='+')++p;double\
    \ x=0;auto [q,err]=std::from_chars(p,end,x);if(err!=std::errc()||q==end||!std::isfinite(x))throw\
    \ std::invalid_argument(\"number or unit\");char u=*q;if(u=='m'||u=='k'||u=='M'){x*=u=='m'?0.001:u=='k'?1000.:1000000.;++q;}if(q==end||*q!=units[c]||!std::isfinite(x))throw\
    \ std::invalid_argument(\"unit\");val[c]=x;i=std::size_t(q-s.data());++n;}\n \
    \   if(n!=2)throw std::invalid_argument(\"two given fields\");\n    auto c=std::size_t(std::find(val.begin(),val.end(),std::nullopt)-val.begin());double\
    \ x=0;if(!c)x=(*val[1]) * (*val[2]);else{auto divisor=*val[3-c];if(divisor==0)throw\
    \ std::domain_error(\"zero divisor\");x=*val[0]/divisor;}if(!std::isfinite(x))throw\
    \ std::overflow_error(\"result\");return {concepts[c],units[c],x};\n}\ninline\
    \ std::optional<unsigned> smallest_base_dividing_value_by_base_minus_one(std::string_view\
    \ s){\n    if(!s.empty()&&(s.front()=='-'||s.front()=='+'))s.remove_prefix(1);\n\
    \    if(s.empty()){throw std::invalid_argument(\"empty numeral\");}unsigned largest=0;std::array<unsigned,62>\
    \ rem{};for(char c:s){unsigned d;if(c>='0'&&c<='9')d=unsigned(c-'0');else if(c>='A'&&c<='Z')d=10u+unsigned(c-'A');else\
    \ if(c>='a'&&c<='z')d=36u+unsigned(c-'a');else throw std::invalid_argument(\"\
    digit\");largest=std::max(largest,d);for(unsigned j=1;j<=61;++j)rem[j]=(rem[j]+d)%j;}\n\
    \    for(unsigned b=std::max(2u,largest+1);b<=62;++b)if(!rem[b-1])return b;\n\
    \    return std::nullopt;\n}\ninline std::optional<std::uint64_t> count_completions_with_prescribed_damaged_runs(std::string_view\
    \ s,const std::vector<std::size_t>& groups){\n    using U=std::uint64_t;using\
    \ Z=std::size_t;struct Count{U val=0;bool excess=false;};auto add=[](Count a,Count\
    \ b){if(a.excess||b.excess||b.val>std::numeric_limits<U>::max()-a.val)return Count{0,true};return\
    \ Count{a.val+b.val,false};};\n    if(s.find_first_not_of(\".#?\")!=s.npos||std::find(groups.begin(),groups.end(),Z(0))!=groups.end())throw\
    \ std::invalid_argument(\"row or run length\");\n    Z n=s.size();std::vector<Z>dots(n+1);std::vector<Count>\
    \ old(n+1),cur(n+1);old[0]={1,false};for(Z i=0;i<n;++i){dots[i+1]=dots[i]+(s[i]=='.');if(s[i]!='#')old[i+1]=old[i];}\n\
    \    for(Z len:groups){cur[0]={};for(Z i=1;i<=n;++i){cur[i]=s[i-1]=='#'?Count{}:cur[i-1];if(len>i)continue;Z\
    \ l=i-len;if(dots[i]==dots[l]&&(!l||s[l-1]!='#'))cur[i]=add(cur[i],old[l?l-1:0]);}old.swap(cur);}\n\
    \    if(old.back().excess)return std::nullopt;\n    return old.back().val;\n}\n\
    }\n#line 2 \"tests/sequence_text2_49.cpp\"\n#include <tuple>\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <random>\nusing namespace eez::daily;using\
    \ S=std::string;using V=std::vector<S>;using Z=std::size_t;static Z checks;\n\
    template<class F>static void words(S a,int n,F fn,S w={}){fn(w);if(n)for(char\
    \ c:a)words(a,n-1,fn,w+c);}\nint main(){std::mt19937 g(49);S block,tape;for(int\
    \ i=1;i<=200;++i){block+=std::to_string(i);tape+=block;}for(Z i=0;i<tape.size();++i){assert(digit_in_concatenation_of_decimal_prefixes(std::uint32_t(i+1))==tape[i]);++checks;}\n\
    for(int it=0;it<500;++it){int n=g()%5;V a(3,S(n,'a')),b=a;for(auto*v:{&a,&b})for(auto&s:*v)for(auto&c:s)c=char('a'+g()%3);V\
    \ accepted;words(\"abc\",n,[&](S s){if(int(s.size())!=n)return;for(int j=0;j<n;++j){for(const\
    \ auto*v:{&a,&b})if(std::none_of(v->begin(),v->end(),[&](auto&str){return str[j]==s[j];}))return;}accepted.push_back(s);});for(Z\
    \ k=1;k<=accepted.size()+1;++k){auto r=unrank_common_column_alphabet_words(a,b,n,k);assert(k<=accepted.size()?r==accepted[k-1]:!r);++checks;}}\n\
    for(int it=0;it<1000;++it){static const V pool={\"AEIOUHWY\",\"BFPV\",\"CGJKQSXZ\"\
    ,\"DT\",\"L\",\"MN\",\"R\"};S s,raw;for(int j=0,n=g()%12;j<n;++j){auto k=g()%pool.size();s+=pool[k][g()%pool[k].size()];raw+=char('0'+k);}raw.erase(std::unique(raw.begin(),raw.end()),raw.end());std::erase(raw,'0');assert(consonant_class_soundex_digits(s)==raw);++checks;}\n\
    for(int it=0;it<1200;++it){std::array<S,6>a;for(auto&v:a)for(int j=0,k=g()%6;j<k;++j)v+=char('a'+g()%4);auto\
    \ r=complete_marked_crossed_phrase(a[0]+\"<\"+a[1]+\">\"+a[2]+\"<\"+a[3]+\">\"\
    +a[4],a[5]+\"...\");assert(r.plain==a[0]+a[1]+a[2]+a[3]+a[4]&&r.completed==a[5]+a[3]+a[2]+a[1]+a[4]);++checks;}\n\
    for(int it=0;it<700;++it){V keys={\"ab\",\"bd\",\"c\"},dict;for(int j=0;j<10;++j){S\
    \ w;for(int i=0,k=g()%6;i<k;++i)w+=\"abcde\"[g()%5];dict.push_back(w);}std::vector<bool>off(3);for(int\
    \ i=0;i<3;++i)off[i]=g()%2;std::set<S>ok;Z best=0;for(auto&w:dict){bool good=true;for(char\
    \ c:w){bool found=false;for(Z j=0;j<keys.size();++j)if(!off[j]&&keys[j].find(c)!=S::npos)found=true;if(!found)good=false;}if(good){ok.insert(w);best=std::max(best,w.size());}}V\
    \ ref;for(auto&w:ok)if(w.size()==best)ref.push_back(w);assert(longest_typeable_words_with_unavailable_fingers(dict,keys,off)==ref);++checks;}\n\
    for(int t=0;t<1400;++t){auto text=[&]{V w(1+g()%3);for(auto&x:w)for(int j=0,k=g()%6;j<k;++j)x+=\"\
    ab12\"[g()%4];return w;};auto a=text();auto b=g()%3?a:text();auto digits=[](V\
    \ v){S s;for(auto&w:v)for(char c:w)if(c=='1'||c=='2')s+=c;return s;};auto expect=a==b?TextComparisonVerdict::identical:digits(a)==digits(b)?TextComparisonVerdict::format_difference:TextComparisonVerdict::different_digits;assert(compare_report_lines_and_digit_stream(a,b)==expect);std::array<std::uint64_t,256>cost{};for(auto&c:cost)c=g()%23;std::uint64_t\
    \ v=0;for(Z c=0;c<256;++c){for(auto&w:a)v+=cost[c]*std::count(w.begin(),w.end(),char(c));}assert(sum_per_byte_publication_tariff(a,cost)==v);checks+=2;}\n\
    std::array<std::uint64_t,256> big{};big['X']=~std::uint64_t(0);assert(!sum_per_byte_publication_tariff({\"\
    XX\"},big));\nfor(int t=0;t<300;++t){int u=1+g()%50,i=1+g()%50,p=u*i;auto P=\"\
    P=\"+std::to_string(1000*p)+\"mW\",U=\"U=\"+std::to_string(u)+\"V\",I=\"I=\"+std::to_string(i)+\"\
    A\";for(auto&[str,c,d]:std::vector<std::tuple<S,char,int>>{{U+\" ... \"+I,'P',p},{I+\"\
    \ \"+P,'U',u},{P+\" \"+U,'I',i}}){auto out=missing_pui_quantity_in_text(str);assert(out.symbol==c&&std::abs(out.value-d)<1e-10);++checks;}}\n\
    for(int it=0;it<1500;++it){S text;std::vector<int>d;for(int j=0,n=1+g()%5;j<n;++j){int\
    \ x=g()%62;d.push_back(x);text+=\"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz\"\
    [x];}std::optional<unsigned> best;for(int b=2;b<=62;++b){std::uint64_t val=0;bool\
    \ valid=true;for(int x:d){if(x>=b)valid=false;val=val*b+x;}if(valid&&val%(b-1)==0){best=unsigned(b);break;}}assert(smallest_base_dividing_value_by_base_minus_one(\"\
    -\"+text)==best);++checks;}\nwords(\".#?\",7,[&](S s){std::map<std::vector<Z>,Z>result;auto\
    \ rec=[&](auto self,Z i)->void{if(i==s.size()){std::vector<Z>runs;for(Z j=0;j<s.size();){if(s[j]=='.'){++j;continue;}auto\
    \ k=s.find('.',j);if(k==s.npos)k=s.size();runs.push_back(k-j);j=k;}++result[runs];return;}if(s[i]=='?'){for(char\
    \ c:S(\".#\")){s[i]=c;self(self,i+1);}s[i]='?';}else self(self,i+1);};rec(rec,0);for(auto&[gr,n]:result){assert(count_completions_with_prescribed_damaged_runs(s,gr)==n);++checks;}assert(count_completions_with_prescribed_damaged_runs(s,{9})==0);++checks;});\n\
    assert(!count_completions_with_prescribed_damaged_runs(S(150,'?'),std::vector<Z>(40,1)));std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: '#include "../daily/string/DecimalTapeAndTextReports.hpp"

    #include <tuple>

    #include <cassert>

    #include <iostream>

    #include <map>

    #include <random>

    using namespace eez::daily;using S=std::string;using V=std::vector<S>;using Z=std::size_t;static
    Z checks;

    template<class F>static void words(S a,int n,F fn,S w={}){fn(w);if(n)for(char
    c:a)words(a,n-1,fn,w+c);}

    int main(){std::mt19937 g(49);S block,tape;for(int i=1;i<=200;++i){block+=std::to_string(i);tape+=block;}for(Z
    i=0;i<tape.size();++i){assert(digit_in_concatenation_of_decimal_prefixes(std::uint32_t(i+1))==tape[i]);++checks;}

    for(int it=0;it<500;++it){int n=g()%5;V a(3,S(n,''a'')),b=a;for(auto*v:{&a,&b})for(auto&s:*v)for(auto&c:s)c=char(''a''+g()%3);V
    accepted;words("abc",n,[&](S s){if(int(s.size())!=n)return;for(int j=0;j<n;++j){for(const
    auto*v:{&a,&b})if(std::none_of(v->begin(),v->end(),[&](auto&str){return str[j]==s[j];}))return;}accepted.push_back(s);});for(Z
    k=1;k<=accepted.size()+1;++k){auto r=unrank_common_column_alphabet_words(a,b,n,k);assert(k<=accepted.size()?r==accepted[k-1]:!r);++checks;}}

    for(int it=0;it<1000;++it){static const V pool={"AEIOUHWY","BFPV","CGJKQSXZ","DT","L","MN","R"};S
    s,raw;for(int j=0,n=g()%12;j<n;++j){auto k=g()%pool.size();s+=pool[k][g()%pool[k].size()];raw+=char(''0''+k);}raw.erase(std::unique(raw.begin(),raw.end()),raw.end());std::erase(raw,''0'');assert(consonant_class_soundex_digits(s)==raw);++checks;}

    for(int it=0;it<1200;++it){std::array<S,6>a;for(auto&v:a)for(int j=0,k=g()%6;j<k;++j)v+=char(''a''+g()%4);auto
    r=complete_marked_crossed_phrase(a[0]+"<"+a[1]+">"+a[2]+"<"+a[3]+">"+a[4],a[5]+"...");assert(r.plain==a[0]+a[1]+a[2]+a[3]+a[4]&&r.completed==a[5]+a[3]+a[2]+a[1]+a[4]);++checks;}

    for(int it=0;it<700;++it){V keys={"ab","bd","c"},dict;for(int j=0;j<10;++j){S
    w;for(int i=0,k=g()%6;i<k;++i)w+="abcde"[g()%5];dict.push_back(w);}std::vector<bool>off(3);for(int
    i=0;i<3;++i)off[i]=g()%2;std::set<S>ok;Z best=0;for(auto&w:dict){bool good=true;for(char
    c:w){bool found=false;for(Z j=0;j<keys.size();++j)if(!off[j]&&keys[j].find(c)!=S::npos)found=true;if(!found)good=false;}if(good){ok.insert(w);best=std::max(best,w.size());}}V
    ref;for(auto&w:ok)if(w.size()==best)ref.push_back(w);assert(longest_typeable_words_with_unavailable_fingers(dict,keys,off)==ref);++checks;}

    for(int t=0;t<1400;++t){auto text=[&]{V w(1+g()%3);for(auto&x:w)for(int j=0,k=g()%6;j<k;++j)x+="ab12"[g()%4];return
    w;};auto a=text();auto b=g()%3?a:text();auto digits=[](V v){S s;for(auto&w:v)for(char
    c:w)if(c==''1''||c==''2'')s+=c;return s;};auto expect=a==b?TextComparisonVerdict::identical:digits(a)==digits(b)?TextComparisonVerdict::format_difference:TextComparisonVerdict::different_digits;assert(compare_report_lines_and_digit_stream(a,b)==expect);std::array<std::uint64_t,256>cost{};for(auto&c:cost)c=g()%23;std::uint64_t
    v=0;for(Z c=0;c<256;++c){for(auto&w:a)v+=cost[c]*std::count(w.begin(),w.end(),char(c));}assert(sum_per_byte_publication_tariff(a,cost)==v);checks+=2;}

    std::array<std::uint64_t,256> big{};big[''X'']=~std::uint64_t(0);assert(!sum_per_byte_publication_tariff({"XX"},big));

    for(int t=0;t<300;++t){int u=1+g()%50,i=1+g()%50,p=u*i;auto P="P="+std::to_string(1000*p)+"mW",U="U="+std::to_string(u)+"V",I="I="+std::to_string(i)+"A";for(auto&[str,c,d]:std::vector<std::tuple<S,char,int>>{{U+"
    ... "+I,''P'',p},{I+" "+P,''U'',u},{P+" "+U,''I'',i}}){auto out=missing_pui_quantity_in_text(str);assert(out.symbol==c&&std::abs(out.value-d)<1e-10);++checks;}}

    for(int it=0;it<1500;++it){S text;std::vector<int>d;for(int j=0,n=1+g()%5;j<n;++j){int
    x=g()%62;d.push_back(x);text+="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"[x];}std::optional<unsigned>
    best;for(int b=2;b<=62;++b){std::uint64_t val=0;bool valid=true;for(int x:d){if(x>=b)valid=false;val=val*b+x;}if(valid&&val%(b-1)==0){best=unsigned(b);break;}}assert(smallest_base_dividing_value_by_base_minus_one("-"+text)==best);++checks;}

    words(".#?",7,[&](S s){std::map<std::vector<Z>,Z>result;auto rec=[&](auto self,Z
    i)->void{if(i==s.size()){std::vector<Z>runs;for(Z j=0;j<s.size();){if(s[j]==''.''){++j;continue;}auto
    k=s.find(''.'',j);if(k==s.npos)k=s.size();runs.push_back(k-j);j=k;}++result[runs];return;}if(s[i]==''?''){for(char
    c:S(".#")){s[i]=c;self(self,i+1);}s[i]=''?'';}else self(self,i+1);};rec(rec,0);for(auto&[gr,n]:result){assert(count_completions_with_prescribed_damaged_runs(s,gr)==n);++checks;}assert(count_completions_with_prescribed_damaged_runs(s,{9})==0);++checks;});

    assert(!count_completions_with_prescribed_damaged_runs(S(150,''?''),std::vector<Z>(40,1)));std::cout<<checks<<"
    independent checks\n";}

    '
  dependsOn:
  - daily/string/DecimalTapeAndTextReports.hpp
  isVerificationFile: false
  path: tests/sequence_text2_49.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_49.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_49.cpp
- /library/tests/sequence_text2_49.cpp.html
title: tests/sequence_text2_49.cpp
---
