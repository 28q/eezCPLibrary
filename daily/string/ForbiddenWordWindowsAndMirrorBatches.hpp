#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp.html
#include "AhoCorasick.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
// A fixed contest format, not an HTML renderer or sanitizer.
inline std::string decode_six_named_byte_references(std::string_view text){
    constexpr std::array<std::string_view,6> source{"&quot;","&apos;","&amp;","&gt;","&lt;","&frasl;"};
    constexpr char dest[6]={char(34),char(39),'&','>','<','/'};
    std::string result;result.reserve(text.size());
    for(std::size_t i=0;i<text.size();){
        bool match=false;
        if(text[i]=='&'){
            for(std::size_t j=0;j<source.size();++j){
                if(text.substr(i,source[j].size())==source[j]){result+=dest[j];i+=source[j].size();match=true;break;}
            }
        }
        if(!match)result+=text[i++];
    }
    return result;
}

inline std::string advance_leftmost_lucky_digit_rewrite(std::string s,std::uint64_t k){
    if(s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("decimal");
    for(std::size_t i=0;k&&i+1<s.size();++i){if(s[i]!='4'||s[i+1]!='7')continue;bool even=i%2==0;
        bool loop=even?(i+2<s.size()&&s[i+2]=='7'):(i&&s[i-1]=='4');if(!loop||k%2)s[even?i+1:i]=even?'4':'7';if(loop)break;--k;
    }return s;
}
inline std::pair<std::size_t,std::size_t> longest_vowel_limited_factor_count(std::string_view s){
    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw std::length_error("score");
    std::vector<std::int64_t> sum{0};std::vector<std::size_t> lows{0};for(char c:s){if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')))throw std::invalid_argument("ASCII letters");
        bool vowel=std::string_view("aeiouAEIOU").find(c)!=s.npos;sum.push_back(sum.back()+(vowel?-1:2));if(sum.back()<sum[lows.back()])lows.push_back(sum.size()-1);}
    std::size_t best=0;for(auto r=sum.size();r-->0;){while(!lows.empty()&&sum[lows.back()]<=sum[r]){auto i=lows.back();if(i<=r)best=std::max(best,r-i);lows.pop_back();}}
    std::size_t count=0;if(best)for(auto r=best;r<sum.size();++r)count+=sum[r]>=sum[r-best];return {best,count};
}
inline std::string recolor_original_forbidden_letter_coverage(std::string s,const std::vector<std::string>& patterns,char preferred){
    auto lower=[](char c)->char{if(c>='a'&&c<='z')return c;if(c>='A'&&c<='Z')return char(c-'A'+'a');throw std::invalid_argument("ASCII word");};
    preferred=lower(preferred);auto words=patterns;for(auto& w:words){if(w.empty())throw std::invalid_argument("nonempty patterns");for(char& c:w)c=lower(c);}
    AhoCorasick ac(words);std::vector<std::size_t> lens(ac.states());for(std::size_t j=0;j<words.size();++j){auto v=ac.terminal_state(j);lens[v]=words[j].size();}
    for(int v:ac.bfs_order())lens[v]=std::max(lens[v],lens[ac.failure(v)]);
    std::vector<std::size_t> reach(s.size());int v=0;for(std::size_t i=0;i<s.size();++i){v=ac.advance(v,lower(s[i]));auto len=lens[v];if(len){auto l=i+1-len;reach[l]=std::max(reach[l],i+1);}}
    std::size_t end=0;for(std::size_t i=0;i<s.size();++i){end=std::max(end,reach[i]);if(i>=end)continue;auto x=lower(s[i])==preferred?(preferred=='a'?'b':'a'):preferred;s[i]=s[i]>='a'?x:char(x-'a'+'A');}return s;
}
struct TwoFactorSpelling{std::size_t l1,r1,l2,r2;};
inline std::optional<TwoFactorSpelling> spell_word_by_two_ordered_disjoint_factors(std::string_view text,std::string_view word){
    auto m=word.size(),n=text.size();if(m<2||m>n)return {};
    auto earliest=[](std::string_view t,std::string_view p){auto fail=prefix_function(p);std::vector<std::size_t> first(p.size()+1,t.size()+1);std::size_t k=0;
        for(std::size_t i=0;i<t.size();++i){while(k&&t[i]!=p[k])k=fail[k-1];if(t[i]==p[k])++k;if(k)first[k]=std::min(first[k],i+1);if(k==p.size())k=fail[k-1];}return first;};
    auto left=earliest(text,word);std::string a(text.rbegin(),text.rend()),b(word.rbegin(),word.rend());auto rev=earliest(a,b);
    for(std::size_t k=1;k<m;++k)if(left[k]<=n&&rev[m-k]<=n-left[k]){auto l=n-rev[m-k];return TwoFactorSpelling{left[k]-k,left[k],l,l+m-k};}
    return {};
}
inline std::pair<std::size_t,std::size_t> longest_factor_avoiding_all_dictionary_literals(std::string_view s,const std::vector<std::string>& patterns){
    struct Byte{unsigned operator()(char c)const{return static_cast<unsigned char>(c);}};
    for(auto& w:patterns)if(w.empty())throw std::invalid_argument("nonempty forbidden literals");
    AhoCorasick<256,Byte> ac(patterns);std::vector<std::size_t> lens(ac.states(),s.npos);for(std::size_t j=0;j<patterns.size();++j)lens[ac.terminal_state(j)]=patterns[j].size();
    for(int v:ac.bfs_order())lens[v]=std::min(lens[v],lens[ac.failure(v)]);
    std::size_t l=0;std::pair<std::size_t,std::size_t> best{};int v=0;for(std::size_t i=0;i<s.size();++i){v=ac.advance(v,s[i]);if(lens[v]<=i+1)l=std::max(l,i+2-lens[v]);
        if(i+1-l>best.second-best.first)best={l,i+1};}return best;
}
inline std::optional<std::pair<std::size_t,std::size_t>> all_single_erase_positions_for_target(std::string_view word,std::string_view target){
    if(word.empty()||word.size()-1!=target.size())return {};
    std::size_t pref=0,suf=0;while(pref<target.size()&&word[pref]==target[pref])++pref;while(suf<target.size()&&word[word.size()-1-suf]==target[target.size()-1-suf])++suf;
    auto lo=target.size()-suf;if(lo>pref)return {};return std::pair{lo,pref+1};
}
inline std::optional<std::vector<std::string>> maximin_equal_length_palindrome_collection(std::string_view s,std::size_t k){
    if(!k)throw std::invalid_argument("positive word count");
    if(k>s.size())return {};
    std::array<std::size_t,256> f{};for(unsigned char c:s)++f[c];std::size_t pairs=0;for(auto v:f)pairs+=v/2;auto h=pairs/k;bool center=(s.size()-2*h*k>=k);
    std::vector<std::string> out(k);unsigned c=0;for(auto& w:out)for(std::size_t j=0;j<h;++j){while(f[c]<2)++c;w+=char(c);f[c]-=2;}
    c=0;for(auto& w:out){auto left=w;if(center){while(!f[c])++c;w+=char(c);--f[c];}w.append(left.rbegin(),left.rend());}return out;
}
inline std::optional<std::string> greatest_even_decimal_by_one_swap(std::string s){
    if(s.empty()||s.front()=='0'||s.find_first_not_of("0123456789")!=s.npos||(s.back()-'0')%2==0)throw std::invalid_argument("canonical positive odd decimal");
    std::size_t p=s.size();for(std::size_t i=0;i+1<s.size();++i)if((s[i]-'0')%2==0){p=i;if(s[i]<s.back())break;}
    if(p==s.size())return {};
    std::swap(s[p],s.back());return s;
}
inline std::vector<std::uint64_t> factor_diversity_histogram(std::string_view s){
    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("64-bit histogram");
    std::array<std::size_t,256> last{};std::vector<unsigned char> recency;std::vector<std::uint64_t> out(1);
    for(std::size_t r=0;r<s.size();++r){auto c=static_cast<unsigned char>(s[r]);auto it=std::find(recency.begin(),recency.end(),c);if(it!=recency.end())recency.erase(it);else out.push_back(0);recency.insert(recency.begin(),c);last[c]=r+1;
        for(std::size_t j=0;j<recency.size();++j)out[j+1]+=last[recency[j]]-(j+1<recency.size()?last[recency[j+1]]:0);}
    return out;
}
inline std::string apply_concentric_interval_reversals(std::string s,std::span<const std::size_t> lefts){
    auto h=s.size()/2;std::vector<bool> flip(h+1);for(auto l:lefts){if(l>h)throw std::out_of_range("left endpoint beyond center");flip[l]=!flip[l];}
    bool parity=false;for(std::size_t i=0;i<h;++i){parity^=flip[i];if(parity)std::swap(s[i],s[s.size()-i-1]);}return s;
}
} // namespace eez::daily
