#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/TandemAndMirrorWordConstructions.hpp
// https://28q.github.io/eezCPLibrary/daily/string/TandemAndMirrorWordConstructions.hpp.html
#include "ZAlgorithm.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
struct TwoOfThreeSuperword{std::string word;int first,second;};
inline TwoOfThreeSuperword bounded_superword_for_two_of_three_binary_words(const std::array<std::string,3>& w){
    auto n=w[0].size();if(n%2)throw std::invalid_argument("even length");
    for(auto& s:w)if(s.size()!=n||s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("equal binary lengths");
    for(char c:std::string_view("01"))for(int i=0;i<3;++i)for(int j=i+1;j<3;++j)if(std::size_t(std::count(w[i].begin(),w[i].end(),c))>=n/2&&std::size_t(std::count(w[j].begin(),w[j].end(),c))>=n/2){
        auto& a=w[i];auto& b=w[j];std::string s;std::size_t l=0,r=0;while(l<n&&r<n){
            if(a[l]==c&&b[r]==c){s+=c;++l;++r;}else if(a[l]!=c)s+=a[l++];else s+=b[r++];}
        s+=a.substr(l);s+=b.substr(r);return {std::move(s),i,j};
    }
    throw std::logic_error("majority");
}
inline bool tile_with_prescribed_oriented_digraphs(std::string_view s,std::size_t a,std::size_t b,std::size_t ab,std::size_t ba){
    if(s.find_first_not_of("AB")!=s.npos)throw std::invalid_argument("AB");
    auto na=std::size_t(std::count(s.begin(),s.end(),'A')),nb=s.size()-na;
    if(a>na||ab>na-a||ba!=na-a-ab||b>nb||ab>nb-b||ba!=nb-b-ab)return false;
    std::array<std::vector<std::size_t>,2> fixed;std::size_t flex=0;
    for(std::size_t l=0,r;l<s.size();l=r){r=l+1;while(r<s.size()&&s[r-1]!=s[r])++r;auto n=r-l;if(n%2)flex+=n/2;else fixed[s[l]=='B'].push_back(n/2);}
    for(int rev=0;rev<2;++rev){auto& need=rev?ba:ab;auto& f=fixed[rev];std::sort(f.begin(),f.end());for(auto v:f){if(need>=v)need-=v;else flex+=v-1;}}
    return ab<=flex&&ba<=flex-ab;
}
inline std::optional<std::string> avoid_a_literal_in_double_length_dyck_word(std::string_view s){
    if(s.find_first_not_of("()")!=s.npos)throw std::invalid_argument("brackets");
    if(s.size()>std::string{}.max_size()/2)throw std::length_error("word");
    auto n=s.size();std::string t(n,'(');t.append(n,')');if(t.find(s)==t.npos)return t;
    for(std::size_t i=0;i<n;++i){t[2*i]='(';t[2*i+1]=')';}if(t.find(s)==t.npos)return t;return {};
}
inline std::string least_bidirectional_anagram_ceiling(std::string s){
    std::array<std::size_t,256> f{};for(unsigned char c:s)++f[c];std::string left,right;
    for(int c=0;c<256;++c){auto p=f[c]/2;left.append(p,char(c));right.append(p,char(c));if(f[c]%2==0)continue;
        int kinds=0,last=-1;for(int d=c+1;d<256;++d)if(f[d]){++kinds;last=d;}
        if(!kinds)left+=char(c);
        else if(kinds==1){left.append((f[last]+1)/2,char(last));left+=char(c);left.append(f[last]/2,char(last));}
        else{for(int d=c+1;d<256;++d)left.append(f[d],char(d));left+=char(c);}
        break;
    }left.append(right.rbegin(),right.rend());return left;
}
inline std::string word_with_only_odd_substring_multiplicities(std::size_t n){
    if(n<2)return std::string(n,'a');
    auto h=n/2;std::string out(h,'a');out+='b';if(n%2)out+='c';out.append(h-1,'a');return out;
}
struct WildTandemRange{std::size_t l,r;std::string half;};
inline WildTandemRange longest_wildcard_tandem_factor(std::string_view s,char wild='?',char fill='a'){
    if(wild==fill)throw std::invalid_argument("literal fill");
    for(auto d=s.size()/2;d>0;--d){std::size_t run=0;for(std::size_t j=0;j<s.size()-d;++j){
        if(s[j]!=s[j+d]&&s[j]!=wild&&s[j+d]!=wild){run=0;continue;}
        if(++run==d){std::size_t l=j+1-d;std::string half;for(auto i=l;i<l+d;++i)half+=s[i]!=wild?s[i]:s[i+d]!=wild?s[i+d]:fill;return {l,l+2*d,std::move(half)};}}}
    return {0,0,""};
}
inline std::string shortest_period_after_one_substitution(std::string_view s){
    if(s.empty())return {};
    std::vector<std::size_t> divisors;for(std::size_t d=1;d<=s.size()/d;++d)if(s.size()%d==0){divisors.push_back(d);if(d!=s.size()/d)divisors.push_back(s.size()/d);}
    std::sort(divisors.begin(),divisors.end());for(auto d:divisors){for(std::size_t block=0;block<std::min<std::size_t>(2,s.size()/d);++block){auto p=s.substr(block*d,d);int bad=0;
            for(std::size_t i=0;i<s.size()&&bad<=1;++i)bad+=s[i]!=p[i%d];
            if(bad<=1)return std::string(p);}}
    throw std::logic_error("whole word");
}
inline std::vector<std::size_t> maximum_common_prefix_for_each_partition_count(std::string_view s){
    const auto n=s.size();auto z=z_algorithm(s);std::vector<std::vector<std::size_t>> by(n+1);for(std::size_t i=0;i<n;++i)by[z[i]].push_back(i);
    std::set<std::size_t> starts;std::vector<std::size_t> ans(n+1);
    for(std::size_t len=n;len>0;--len){starts.insert(by[len].begin(),by[len].end());std::size_t count=0;
        for(auto p=starts.begin();p!=starts.end();p=starts.lower_bound(*p+len))++count;
        ans[count]=std::max(ans[count],len);}
    for(auto k=n;k>1;--k)ans[k-1]=std::max(ans[k-1],ans[k]);
    return ans;
}
inline std::optional<std::size_t> minimum_swaps_to_derange_mirror_pairs(std::string_view s){
    if(s.size()%2)return {};
    std::array<std::size_t,256> hist{},bad{};std::size_t total=0;for(unsigned char c:s)++hist[c];
    if(*std::max_element(hist.begin(),hist.end())>s.size()/2)return {};
    for(std::size_t i=0;i<s.size()/2;++i)if(s[i]==s[s.size()-1-i]){++bad[static_cast<unsigned char>(s[i])];++total;}
    return std::max((total+1)/2,*std::max_element(bad.begin(),bad.end()));
}
inline std::optional<std::string> common_pattern_with_no_more_stars_than_letters(std::string_view a,std::string_view b){
    if(a.find('*')!=a.npos||b.find('*')!=b.npos)throw std::invalid_argument("literal word");
    if(a.empty()||b.empty()){if(a.empty()&&b.empty())return std::string{};return {};}
    if(a.front()==b.front())return std::string(1,a.front())+"*";
    if(a.back()==b.back())return "*"+std::string(1,a.back());
    std::set<std::pair<char,char>> pairs;for(std::size_t i=1;i<a.size();++i)pairs.emplace(a[i-1],a[i]);
    for(std::size_t i=1;i<b.size();++i)if(pairs.contains({b[i-1],b[i]}))return "*"+std::string(b.substr(i-1,2))+"*";
    return {};
}
} // namespace eez::daily
