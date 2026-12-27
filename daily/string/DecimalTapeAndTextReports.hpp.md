---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_49.cpp
    title: tests/sequence_text2_49.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_49_samples.cpp
    title: tests/sequence_text2_49_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DecimalTapeAndTextReports.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalTapeAndTextReports.hpp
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
    }\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalTapeAndTextReports.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DecimalTapeAndTextReports.hpp.html\n\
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
    }\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DecimalTapeAndTextReports.hpp
  requiredBy:
  - tests/sequence_text2_49_samples.cpp
  - tests/sequence_text2_49.cpp
  timestamp: '2026-12-27 18:55:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DecimalTapeAndTextReports.hpp
layout: document
title: "\u6697\u9ED9\u5341\u9032\u30C6\u30FC\u30D7\u30FB\u6B04\u5225\u306E\u9806\u4F4D\
  \u3068\u30C6\u30AD\u30B9\u30C8\u5831\u544A"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-select-digit-in-growing-prefix-number-tape"></a>

## 1からkまでの数字列をkごとに重ねたテープで指定桁を求める

各kについて1,2,…,kの十進表記を連結した群を作り、その群をkの昇順に連結する。巨大なテープの指定位置にある数字を求める。

- **API:** `digit_in_concatenation_of_decimal_prefixes(position)`。1始まりの正の32ビット位置。生成済み文字列は不要。
- **根拠:** 値xはk群目までにk−x+1回現れる。桁数一定の値の区間で等差和をまとめ、群番号は総長で、次に群内の整数は単一群長で二分探索する。
- **計算量:** 位置Pで $O(\log^2 P)$ 時間、$O(\log P)$ 空間。

<a id="text-unrank-word-in-intersection-of-column-alphabets"></a>

## 二つの表の各列で共通する文字から作るK番目の語を求める

幅が等しい二つの文字表から、各列で両方に一度以上現れる文字を一つずつ選ぶ。異なる結果を辞書順に並べた第K語を求める。

- **API:** `unrank_common_column_alphabet_words(a,b,width,rank)`。バイト値順、1始まり。表の同一文字の重複は数えない。
- **根拠:** 各列の共通文字を昇順に並べると全体は直積の混合基数表現。K−1を右端から各基数で割れば総数が巨大でも桁を取り出せる。
- **計算量:** 入力総長L・列数Wで $O(L+256W)$ 時間・$O(256W)$ 補助空間。

<a id="text-encode-uppercase-word-by-consonant-sound-runs"></a>

## 子音クラスの連続をまとめて英単語の音の数字列を作る

英大文字語を指定の六つの子音クラスに写し、隣り合う同じクラスは一つにまとめる。母音などの無音クラスは区切るが出力しない。

- **API:** `consonant_class_soundex_digits(s)`。UVaの数字列形式で、先頭字保存や4桁埋めは行わない。
- **根拠:** 直前のクラスが異なり現在クラスが0でないときだけ出力すれば、極大同クラス区間ごとに一字を出す。無音字を後から消すため、それを挟む同音は別の区間になる。
- **計算量:** $O(N)$ 時間、出力 $O(N)$ 空間。

<a id="text-cross-two-marked-phrase-spans-into-a-second-line"></a>

## 二つの印付き断片を交差させて指定の後半行を構成する

二つの非交差な山括弧部分を含む第一文と、省略記号で終わる第二文に対し、印を外した第一文と指定順に断片を入れ替えた第二文を求める。

- **API:** `complete_marked_crossed_phrase(first,second)`。第一文はA<B>C<D>Eの形。第二文の末尾の三点をD+C+B+Eで置き換える。それぞれ空でもよい。
- **根拠:** 左から境界記号を順に検査すると五断片への分解は一意。二つの出力に必要な順に連結し、印そのものを出力しなければよい。
- **計算量:** 入出力長の和に線形。

<a id="text-select-longest-typeable-words-by-available-finger-keysets"></a>

## 使える指の担当キーだけで打てる最長の語をすべて選ぶ

指と担当するキー集合の対応表、使用不能な指、語一覧を与える。使えるキーだけで入力できる最長語を重複なく辞書順に返す。

- **API:** `longest_typeable_words_with_unavailable_fingers(words,finger_keys,disabled)`。同じキーを複数の指が担当してよい。そこを打てる指が一つでもあれば使える。
- **根拠:** 有効な指のキーの和集合が押せる全キー。各語の全字の所属を調べて最大長だけ残し、順序集合で重複をまとめる。
- **計算量:** キー定義長K、語数M、総入力長Lで $O(K+L\log(M+1))$ 時間、候補語分の空間。

<a id="text-compare-full-report-and-its-decimal-digit-stream"></a>

## 二つの提出文を行完全一致・数字のみ一致・数字不一致に分ける

正解行列と比較行列を与える。行境界を含め完全に同じか、全文字から十進数字だけを取り出した列は同じか、そのいずれでもないかを返す。

- **API:** `compare_report_lines_and_digit_stream(ref,actual)`。明示的に渡した二つの文面だけを比較する。整数トークンには分割しない。
- **根拠:** 完全一致を先に検査し、失敗時の射影列を順序も含めて比較すると、全ての場合が三つの定義に分かれる。
- **計算量:** 総入力長Nで $O(N)$ 時間・空間。

<a id="text-sum-publication-cost-per-literal-byte"></a>

## 文字単価表から複数行の原稿料の正確な合計を求める

各バイトの非負整数単価と文章の各行を入力する。行境界そのものを除く全ての文字について単価を足し合わせた総額を求める。

- **API:** `sum_per_byte_publication_tariff(lines,rates)`。スペースと句読点もそれぞれ独立の価格を持つ。
- **根拠:** 各文字がちょうど一回分の料金を加える。加算前に残り容量と料金を比較して、表現不能な総額のみを区別する。
- **計算量:** 総文字数N、行数Hで $O(N+H)$ 時間、$O(1)$ 補助空間。

<a id="text-complete-two-si-prefixed-power-voltage-current-fields"></a>

## 文章中のSI接頭辞付き2量から欠けた電気量を求める

文章にP、U、Iのうち異なる二項目を値・単位付きで埋め込む。接頭辞を基準単位に直し、固定の関係式 $P=UI$ から残り一量を求める。

- **API:** `missing_pui_quantity_in_text(s)`。PはW、UはV、IはA。m/k/Mを許す。有限のdoubleを用い、ゼロ割や単位不整合は例外。
- **根拠:** 各等号の直前の記号と末尾の単位を検証して係数を掛ける。積の一方または積そのものが欠ける二通りを区別すれば唯一の量が決まる。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

<a id="text-find-smallest-base-with-radix-minus-one-divisibility"></a>

## 数字記号が固定の長い整数で基数−1に割り切れる最小基数を求める

0..9、大文字、小文字を0..61の固定の桁とした整数を与える。これが正しい表記であり、その値を基数−1が割り切る最小の基数を求める。

- **API:** `smallest_base_dividing_value_by_base_minus_one(s)`。先頭の任意の一符号を許す。桁記号の割当は自由でない。
- **根拠:** 基数bはb−1を法として1と合同なので、いかなる長い整数も桁和と同じ余りを持つ。各候補法の桁和を保持し、最大桁より大きい基数の小さい順に照合する。
- **計算量:** 固定最大基数62で $O(N)$ 時間・$O(1)$ 空間。

<a id="text-count-wildcard-rows-with-prescribed-damaged-run-lengths"></a>

## 欠損マスを埋めて指定通りの連続区間長が並ぶ方法を数える

健全・故障・不明の一次元列と、故障部分の極大連続区間の長さを順に指定する。不明を二通りに埋めてその長さ列ちょうどを実現する方法数を求める。

- **API:** `count_completions_with_prescribed_damaged_runs(s,groups)`。各run長は正。個数0と表現上限超過を別に返す。
- **根拠:** 各接頭辞の末尾を健全にするか、最後の故障runが末尾で終わるかで分ける。後者は窓中に健全確定がなく、直前が故障確定でない場合だけ、runとその区切りを除いた数を加える。
- **計算量:** 列長N・run数Kで $O(NK+N+K)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/string/DecimalTapeAndTextReports.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(digit_in_concatenation_of_decimal_prefixes(8)=='2');
    assert(consonant_class_soundex_digits("BOBBY")=="11");
    assert(count_completions_with_prescribed_damaged_runs("???.###",{1,1,3})==1);
}
~~~
