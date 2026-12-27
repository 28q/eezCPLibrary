#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalTapeAndTextReports.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DecimalTapeAndTextReports.hpp.html
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
namespace eez::daily {
inline char digit_in_concatenation_of_decimal_prefixes(std::uint32_t position){
    if(!position)throw std::invalid_argument("one-based position");
    using U=std::uint64_t;auto len=[](U k,bool total){U res=0;for(U lo=1,d=1;lo<=k;lo*=10,++d){U hi=std::min(k,lo*10-1),t=hi-lo+1;res+=d*(total?(t*(k-hi+1)+t*(t-1)/2):t);}return res;};auto first=[&](U pos,U hi,bool total){U lo=1;while(lo<hi){auto mid=(lo+hi)/2;if(len(mid,total)>=pos)hi=mid;else lo=mid+1;}return lo;};
    U hi=1;while(len(hi,true)<position)hi*=2;auto group=first(position,hi,true);U rest=position-len(group-1,true);auto number=first(rest,group,false);return std::to_string(number)[std::size_t(rest-len(number-1,false)-1)];
}
inline std::optional<std::string> unrank_common_column_alphabet_words(const std::vector<std::string>& a,const std::vector<std::string>& b,std::size_t width,std::uint64_t rank){
    if(!rank)throw std::invalid_argument("one-based rank");
    std::vector<std::array<unsigned char,256>> flags(width);for(auto p:{&a,&b}){unsigned char bit=p==&a?1:2;for(const auto&s:*p){if(s.size()!=width)throw std::invalid_argument("row width");for(std::size_t i=0;i<width;++i)flags[i][static_cast<unsigned char>(s[i])]|=bit;}}
    std::vector<std::string> axes(width);for(std::size_t i=0;i<width;++i){for(unsigned j=0;j<256;++j)if(flags[i][j]==3)axes[i]+=static_cast<char>(j);}
    std::string out(width,' ');auto k=rank-1;for(std::size_t i=width;i-->0;){if(axes[i].empty())return std::nullopt;out[i]=axes[i][std::size_t(k%axes[i].size())];k/=axes[i].size();}if(k)return std::nullopt;return out;
}
inline std::string consonant_class_soundex_digits(std::string_view s){
    static constexpr std::string_view codes="01230120022455012623010202";std::string out;char previous='0';
    for(char c:s){if(c<'A'||c>'Z')throw std::invalid_argument("uppercase ASCII");char cur=codes[c-'A'];if(cur!='0'&&cur!=previous)out+=cur;previous=cur;}return out;
}
struct CrossedPhraseLines { std::string plain,completed; };
inline CrossedPhraseLines complete_marked_crossed_phrase(std::string_view first,std::string_view second){
    std::array<std::string_view,5> part;std::size_t p=0;for(std::size_t i=0;i<4;++i){auto h=first.find_first_of("<>",p);if(h==first.npos||first[h]!="<><>"[i])throw std::invalid_argument("two marked spans");part[i]=first.substr(p,h-p);p=h+1;}part[4]=first.substr(p);if(part[4].find_first_of("<>")!=first.npos||!second.ends_with("..."))throw std::invalid_argument("crossed-phrase template");
    CrossedPhraseLines out;for(auto z:part)out.plain+=z;out.completed=second.substr(0,second.size()-3);for(int j:{3,2,1,4})out.completed+=part[j];return out;
}
inline std::vector<std::string> longest_typeable_words_with_unavailable_fingers(const std::vector<std::string>& words,const std::vector<std::string>& finger_keys,const std::vector<bool>& disabled){
    if(disabled.size()!=finger_keys.size()){throw std::invalid_argument("finger count");}std::array<bool,256> ok{};for(std::size_t j=0;j<disabled.size();++j)if(!disabled[j])for(unsigned char c:finger_keys[j])ok[c]=true;
    std::size_t best=0;std::set<std::string> out;for(auto&s:words){if(s.size()<best||!std::all_of(s.begin(),s.end(),[&](unsigned char c){return ok[c];}))continue;if(s.size()>best){out.clear();best=s.size();}out.insert(s);}return {out.begin(),out.end()};
}
enum class TextComparisonVerdict {identical,format_difference,different_digits};
inline TextComparisonVerdict compare_report_lines_and_digit_stream(const std::vector<std::string>& ref,const std::vector<std::string>& actual){
    if(ref==actual)return TextComparisonVerdict::identical;
    auto stream=[](const auto&v){std::string t;for(auto&s:v)for(char c:s)if(c>='0'&&c<='9')t+=c;return t;};return stream(ref)==stream(actual)?TextComparisonVerdict::format_difference:TextComparisonVerdict::different_digits;
}
inline std::optional<std::uint64_t> sum_per_byte_publication_tariff(const std::vector<std::string>& lines,const std::array<std::uint64_t,256>& rates){
    std::uint64_t total=0;for(auto&s:lines){for(unsigned char c:s){if(rates[c]>std::numeric_limits<std::uint64_t>::max()-total)return std::nullopt;total+=rates[c];}}return total;
}
struct MissingElectricalQuantity { char symbol,unit;double value; };
inline MissingElectricalQuantity missing_pui_quantity_in_text(std::string_view s){
    static constexpr std::string_view concepts="PUI",units="WVA";std::array<std::optional<double>,3> val{};std::size_t n=0;
    for(std::size_t i=0;i<s.size();++i){if(s[i]!='=')continue;auto c=i?concepts.find(s[i-1]):s.npos;if(c==s.npos||val[c])throw std::invalid_argument("field label");auto p=s.data()+i+1,end=s.data()+s.size();if(p<end&&*p=='+')++p;double x=0;auto [q,err]=std::from_chars(p,end,x);if(err!=std::errc()||q==end||!std::isfinite(x))throw std::invalid_argument("number or unit");char u=*q;if(u=='m'||u=='k'||u=='M'){x*=u=='m'?0.001:u=='k'?1000.:1000000.;++q;}if(q==end||*q!=units[c]||!std::isfinite(x))throw std::invalid_argument("unit");val[c]=x;i=std::size_t(q-s.data());++n;}
    if(n!=2)throw std::invalid_argument("two given fields");
    auto c=std::size_t(std::find(val.begin(),val.end(),std::nullopt)-val.begin());double x=0;if(!c)x=(*val[1]) * (*val[2]);else{auto divisor=*val[3-c];if(divisor==0)throw std::domain_error("zero divisor");x=*val[0]/divisor;}if(!std::isfinite(x))throw std::overflow_error("result");return {concepts[c],units[c],x};
}
inline std::optional<unsigned> smallest_base_dividing_value_by_base_minus_one(std::string_view s){
    if(!s.empty()&&(s.front()=='-'||s.front()=='+'))s.remove_prefix(1);
    if(s.empty()){throw std::invalid_argument("empty numeral");}unsigned largest=0;std::array<unsigned,62> rem{};for(char c:s){unsigned d;if(c>='0'&&c<='9')d=unsigned(c-'0');else if(c>='A'&&c<='Z')d=10u+unsigned(c-'A');else if(c>='a'&&c<='z')d=36u+unsigned(c-'a');else throw std::invalid_argument("digit");largest=std::max(largest,d);for(unsigned j=1;j<=61;++j)rem[j]=(rem[j]+d)%j;}
    for(unsigned b=std::max(2u,largest+1);b<=62;++b)if(!rem[b-1])return b;
    return std::nullopt;
}
inline std::optional<std::uint64_t> count_completions_with_prescribed_damaged_runs(std::string_view s,const std::vector<std::size_t>& groups){
    using U=std::uint64_t;using Z=std::size_t;struct Count{U val=0;bool excess=false;};auto add=[](Count a,Count b){if(a.excess||b.excess||b.val>std::numeric_limits<U>::max()-a.val)return Count{0,true};return Count{a.val+b.val,false};};
    if(s.find_first_not_of(".#?")!=s.npos||std::find(groups.begin(),groups.end(),Z(0))!=groups.end())throw std::invalid_argument("row or run length");
    Z n=s.size();std::vector<Z>dots(n+1);std::vector<Count> old(n+1),cur(n+1);old[0]={1,false};for(Z i=0;i<n;++i){dots[i+1]=dots[i]+(s[i]=='.');if(s[i]!='#')old[i+1]=old[i];}
    for(Z len:groups){cur[0]={};for(Z i=1;i<=n;++i){cur[i]=s[i-1]=='#'?Count{}:cur[i-1];if(len>i)continue;Z l=i-len;if(dots[i]==dots[l]&&(!l||s[l-1]!='#'))cur[i]=add(cur[i],old[l?l-1:0]);}old.swap(cur);}
    if(old.back().excess)return std::nullopt;
    return old.back().val;
}
}
