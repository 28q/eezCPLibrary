#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedWordBagsAndPrefixes.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedWordBagsAndPrefixes.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::optional<std::string> realize_distinct_palindrome_prefix_counts(std::size_t n,const std::vector<std::pair<std::size_t,std::size_t>>& checkpoints){
    if(checkpoints.size()>23)throw std::invalid_argument("at most 23 checkpoints");
    std::string s=std::string("abc").substr(0,n);std::size_t known=s.size(),previous=0;int next=3,filler=0;
    for(auto [len,want]:checkpoints){if(len<=previous||len>n)throw std::invalid_argument("strict prefix lengths in 1..n");previous=len;
        if(len<=3){if(len!=want)return {};continue;}if(want<known||want-known>len-s.size())return {};
        if(want>known)s.append(want-known,char('a'+next++));
        known=want;while(s.size()<len){s+=char('a'+filler);filler=(filler+1)%3;}}
    while(s.size()<n){s+=char('a'+filler);filler=(filler+1)%3;}return s;
}
inline std::uint64_t count_binary_factors_covered_by_nonsingle_palindromes(std::string_view s,char x='A',char y='B'){
    if(x==y)throw std::invalid_argument("distinct letters");
    for(char c:s)if(c!=x&&c!=y)throw std::invalid_argument("binary alphabet");
    using U=std::uint64_t;U n=s.size();if(!n)return 0;U a=n,b=n-1;if(n%2)b/=2;else a/=2;if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error("pair count");
    U total=a*b,prev=0;for(std::size_t i=0,j;i<s.size();i=j){for(j=i+1;j<s.size()&&s[j]==s[i];++j){}U len=j-i;if(prev)total-=prev+len-1;prev=len;}return total;
}
inline std::optional<std::pair<std::size_t,std::size_t>> shortest_factor_with_strictly_dominant_first_letter(std::string_view s,std::string_view alphabet="abc"){
    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw std::invalid_argument("three distinct letters");
    for(char c:s)if(alphabet.find(c)==s.npos)throw std::invalid_argument("outside alphabet");
    std::optional<std::pair<std::size_t,std::size_t>> best;
    for(std::size_t i=0;i<s.size();++i){std::array<int,3> f{};for(std::size_t j=0;j<std::min(s.size()-i,std::size_t(7));++j){++f[alphabet.find(s[i+j])];
            if(j&&f[0]>std::max(f[1],f[2])&&(!best||j+1<best->second-best->first))best=std::pair{i,i+j+1};}}return best;
}
struct TwoLiteralPacking{std::size_t first,second;std::string word;};
inline TwoLiteralPacking maximize_two_literal_copies_by_bag_reordering(std::string_view bag,std::string_view x,std::string_view y){
    if(x.empty()||y.empty())throw std::invalid_argument("nonempty words");
    using F=std::array<std::size_t,26>;auto hist=[](std::string_view w){F f{};for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");++f[c-'a'];}return f;};
    auto a=hist(bag),b=hist(x),c=hist(y);auto fit=[](const F& f,const F& p){auto v=std::numeric_limits<std::size_t>::max();for(int j=0;j<26;++j)if(p[j])v=std::min(v,f[j]/p[j]);return v;};
    auto maxx=fit(a,b);std::size_t bestx=0,besty=0;for(std::size_t i=0;i<=maxx;++i){auto r=a;for(int j=0;j<26;++j)r[j]-=i*b[j];auto t=fit(r,c);if(i+t>bestx+besty){bestx=i;besty=t;}}
    std::string w;w.reserve(bag.size());for(std::size_t i=0;i<bestx;++i)w+=x;for(std::size_t j=0;j<besty;++j)w+=y;for(int j=0;j<26;++j)w.append(a[j]-bestx*b[j]-besty*c[j],char('a'+j));return {bestx,besty,w};
}
struct OppositeCasePairPlan{std::size_t pairs;std::vector<std::size_t> flip;};
inline OppositeCasePairPlan maximize_opposite_case_pairs_with_budget(std::string_view s,std::size_t budget){
    std::array<std::vector<std::size_t>,52> p;for(std::size_t i=0;i<s.size();++i){auto c=s[i];if(c>='a'&&c<='z')p[c-'a'].push_back(i);else if(c>='A'&&c<='Z')p[26+c-'A'].push_back(i);else throw std::invalid_argument("ASCII letters");}
    OppositeCasePairPlan r{0,{}};for(int c=0;c<26;++c){auto a=p[c].size(),b=p[c+26].size();r.pairs+=std::min(a,b);auto& v=a>b?p[c]:p[c+26];auto k=std::min(budget,(std::max(a,b)-std::min(a,b))/2);
        for(std::size_t i=0;i<k;++i)r.flip.push_back(v[std::min(a,b)+2*i]);
        budget-=k;r.pairs+=k;}return r;
}
struct LongestRepeatedPrefixStrip{struct Step{std::size_t first,last,copy_at;};std::vector<Step> steps;std::size_t remaining_from;};
inline LongestRepeatedPrefixStrip strip_longest_prefix_occurring_again(std::string_view s){
    SuffixIndex index(s);auto n=s.size();std::vector<std::size_t> length(n),copy(n);std::set<int> ranks;
    for(auto i=n;i-- >0;){auto [it,fresh]=ranks.insert(index.rank(int(i)));(void)fresh;auto test=[&](int rank){auto p=index.suffix_array()[rank];auto l=std::size_t(index.lce(int(i),p));if(l>length[i]){length[i]=l;copy[i]=std::size_t(p);}};
        if(it!=ranks.begin())test(*std::prev(it));
        if(std::next(it)!=ranks.end())test(*std::next(it));}
    LongestRepeatedPrefixStrip r{{},0};while(r.remaining_from<n&&length[r.remaining_from]){auto l=r.remaining_from;r.remaining_from+=length[l];r.steps.push_back({l,r.remaining_from,copy[l]});}return r;
}
inline std::optional<std::vector<std::string>> allocate_fixed_width_words_minimizing_rank(std::string bag,std::size_t n,std::size_t width,std::size_t k){
    if(!n||!width||!k||k>n)throw std::invalid_argument("positive sizes and 1-based rank");
    if(bag.size()%n||bag.size()/n!=width)return {};
    std::sort(bag.begin(),bag.end(),[](char a,char b){return static_cast<unsigned char>(a)<static_cast<unsigned char>(b);});
    std::vector<std::string> w(n);std::size_t at=0,start=0;
    for(std::size_t col=0;col<width;++col){for(auto i=start;i<k;++i)w[i]+=bag[at++];while(start+1<k&&w[start][col]!=w[k-1][col])++start;}
    for(auto& s:w){auto rem=width-s.size();s.append(bag,at,rem);at+=rem;}std::sort(w.begin(),w.end());return w;
}
inline std::optional<std::vector<std::size_t>> equal_size_complementary_role_split(std::string_view a,std::string_view b){
    auto n=a.size();if(n!=b.size()||n%2)return {};std::array<std::vector<std::size_t>,3> h;std::size_t target=0;
    for(std::size_t i=0;i<n;++i){if((a[i]!='0'&&a[i]!='1')||(b[i]!='0'&&b[i]!='1'))throw std::invalid_argument("two binary roles");
        h[(a[i]-'0')+(b[i]-'0')].push_back(i);target+=b[i]=='1';}
    for(std::size_t both=0;both<=std::min(h[2].size(),target/2);++both){auto one=target-2*both;if(one>h[1].size()||both+one>n/2)continue;auto zero=n/2-both-one;if(zero>h[0].size())continue;
        std::array<std::size_t,3> need{zero,one,both};std::vector<std::size_t> out;for(int j=0;j<3;++j)out.insert(out.end(),h[j].begin(),h[j].begin()+need[j]);return out;}return {};
}
inline char minimum_last_survivor_after_mandatory_digit_swap_and_pop(std::string_view s){
    if(s.empty()||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("nonempty digit word");
    return s.size()==2?s[1]:*std::min_element(s.begin(),s.end());
}
inline std::optional<std::string> palindrome_after_every_letter_steps_exactly_once(std::string_view s){
    if(s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase");
    std::string w(s);for(std::size_t i=0;i<w.size()/2+w.size()%2;++i){auto j=w.size()-1-i;bool seen=false;
        for(int sign:{-1,1}){int c=s[i]+sign;if(c<'a'||c>'z'||(c-s[j]!=1&&s[j]-c!=1))continue;w[i]=w[j]=char(c);seen=true;break;}if(!seen)return {};}return w;
}
} // namespace eez::daily
