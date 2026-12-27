#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCompositionAndRailRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordCompositionAndRailRepairs.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
struct UniformRunGuarantee {std::size_t width;std::string word;};
inline UniformRunGuarantee maximize_smallest_monochromatic_letter_run(std::string s,int k){
    if(k<1||k>18)throw std::invalid_argument("1..18 letters");
    for(char c:s)if(c!='?'&&(c<'a'||c>='a'+k))throw std::invalid_argument("invalid alphabet");
    auto n=s.size();unsigned states=1u<<k;
    auto trial=[&](std::size_t width,bool write){std::vector<std::vector<std::size_t>> end(k,std::vector<std::size_t>(n+1,n+1));
        for(int c=0;c<k;++c){std::size_t run=0;for(auto i=n;i-- >0;){run=s[i]=='?'||s[i]==char('a'+c)?run+1:0;end[c][i]=run>=width?i+width:end[c][i+1];}}
        std::vector<std::size_t> dp(states,n+1);std::vector<int> last(states,-1);dp[0]=0;
        for(unsigned mask=0;mask<states;++mask)if(dp[mask]<=n)for(int c=0;c<k;++c)if(!(mask&(1u<<c))){auto t=mask|(1u<<c);auto r=end[c][dp[mask]];if(r<dp[t]){dp[t]=r;last[t]=c;}}
        if(dp.back()>n)return false;
        if(write){for(unsigned m=states-1;m;){auto c=last[m];for(std::size_t i=dp[m]-width;i<dp[m];++i)s[i]=char('a'+c);m^=1u<<c;}}return true;};
    std::size_t lo=0,hi=n/k+1;while(hi-lo>1){auto m=lo+(hi-lo)/2;if(trial(m,false))lo=m;else hi=m;}
    if(lo)trial(lo,true);
    std::replace(s.begin(),s.end(),'?','a');return {lo,s};
}
inline std::optional<std::string> equal_rows_by_prefix_suffix_exchange(std::string_view a,std::string_view b){
    if(a.size()!=b.size())return {};
    std::array<std::array<std::size_t,26>,26> h{};for(std::size_t i=0;i<a.size();++i){char x=a[i],y=b[b.size()-1-i];
        if(x<'a'||x>'z'||y<'a'||y>'z')throw std::invalid_argument("lowercase");
        if(x>y)std::swap(x,y);
        ++h[x-'a'][y-'a'];}
    std::string result(a.size(),' ');std::size_t pos=0;bool center=false;
    for(int x=0;x<26;++x)for(int y=x;y<26;++y){auto freq=h[x][y];if(freq%2){if(x!=y||center)return {};center=true;result[a.size()/2]=char('a'+x);}
        for(std::size_t j=0;j<freq/2;++j){result[pos]=char('a'+x);result[a.size()-1-pos]=char('a'+y);++pos;}}
    return result;
}
inline std::optional<std::size_t> order_of_unit_arrow_type(std::string_view s){
    struct Frame{std::size_t left=0,term=0;bool atom=false;};std::vector<Frame> frames(1);
    for(std::size_t i=0;i<s.size();){auto& f=frames.back();if(s[i]=='('&&!f.atom){++i;if(i<s.size()&&s[i]==')'){++i;f.term=0;f.atom=true;}else frames.emplace_back();}
        else if(s[i]==')'&&f.atom&&frames.size()>1){auto v=std::max(f.term,f.left);frames.pop_back();frames.back().term=v;frames.back().atom=true;++i;}
        else if(s[i]=='-'&&i+1<s.size()&&s[i+1]=='>'&&f.atom){f.left=std::max(f.left,f.term+1);f.atom=false;i+=2;}else return {};}
    if(frames.size()!=1||!frames[0].atom)return {};
    return std::max(frames[0].left,frames[0].term);
}
inline std::optional<std::array<std::size_t,25>> adjacent_reordering_with_equal_batch_promotions(std::string_view s,std::string_view t,std::size_t k){
    if(!k)throw std::invalid_argument("positive batch");
    if(s.size()!=t.size())return {};
    std::array<std::size_t,26>a{},b{};for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");++a[c-'a'];}
    for(char c:t){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");++b[c-'a'];}
    std::array<std::size_t,25> plan{};for(int j=0;j<25;++j){if(a[j]<b[j]||(a[j]-b[j])%k)return {};auto pass=a[j]-b[j];plan[j]=pass/k;a[j+1]+=pass;}
    return a[25]==b[25]?std::optional{plan}:std::nullopt;
}
struct WordDequeBuild{std::string word;std::vector<bool> prepend;};
inline WordDequeBuild least_word_by_ordered_whole_piece_end_inserts(const std::vector<std::string>& pieces){
    WordDequeBuild a;for(auto& w:pieces){auto f=w+a.word,b=a.word+w;bool use=f<b;a.prepend.push_back(use);a.word=use?std::move(f):std::move(b);}return a;
}
inline std::optional<std::pair<std::size_t,std::string>> force_equal_nearest_marker_distances(std::string s,char mark='s',char other='u'){
    if(mark==other)throw std::invalid_argument("two distinct symbols");
    for(char c:s)if(c!=mark&&c!=other)throw std::invalid_argument("outside alphabet");
    if(s.size()<2)return {};
    std::size_t mutations=0;auto make=[&](std::size_t i){if(s[i]!=mark){++mutations;s[i]=mark;}};make(0);make(s.size()-1);
    for(std::size_t i=1;i<s.size();++i)if(s[i-1]==other&&s[i]==other)make(i);
    return std::pair{mutations,s};
}
inline std::optional<std::string> letter_template_accepting_two_rejecting_third(std::string_view a,std::string_view b,std::string_view c){
    if(a.size()!=b.size()||a.size()!=c.size())return {};
    for(auto s:{a,b,c})if(s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase");
    std::string w;bool denied=false;for(std::size_t i=0;i<a.size();++i){if(c[i]!=a[i]&&c[i]!=b[i]){w+=char(c[i]-'a'+'A');denied=true;}
        else if(a[i]==b[i])w+=a[i];else{char z='a';while(z==a[i]||z==b[i])++z;w+=char(z-'a'+'A');}}
    return denied?std::optional{w}:std::nullopt;
}
struct UniformLiteralExpansionCount{bool infinite;std::size_t power_of_two;};
inline UniformLiteralExpansionCount count_a_replacements_from_uniform_source(std::size_t source_length,std::string_view replacement){
    if(replacement.empty())throw std::invalid_argument("nonempty replacement");
    if(!source_length||replacement=="a")return {false,0};
    return replacement.find('a')==replacement.npos?UniformLiteralExpansionCount{false,source_length}:UniformLiteralExpansionCount{true,0};
}
inline std::vector<std::string> fewest_equal_length_palindromes_from_character_bag(std::string_view s){
    if(s.empty())return {};
    std::array<std::size_t,256> counts{};for(unsigned char c:s)++counts[c];std::size_t odd=0;for(auto n:counts)odd+=n%2;
    std::size_t pieces=1;for(;pieces<s.size();++pieces)if(s.size()%pieces==0&&((s.size()/pieces)%2?odd<=pieces:!odd))break;
    auto len=s.size()/pieces;std::vector<std::string> p(pieces,std::string(len,' '));
    if(len%2){std::size_t j=0;for(std::size_t c=0;c<256;++c)if(counts[c]%2){p[j++][len/2]=static_cast<char>(c);--counts[c];}
        for(std::size_t c=0;c<256&&j<pieces;++c)while(j<pieces&&counts[c]>=2){p[j++][len/2]=static_cast<char>(c);p[j++][len/2]=static_cast<char>(c);counts[c]-=2;}}
    std::size_t c=0;for(auto& w:p)for(std::size_t i=0;i<len/2;++i){while(!counts[c])++c;w[i]=w[len-i-1]=static_cast<char>(c);counts[c]-=2;}return p;
}
struct EqualBinarySubsequencesPlan{std::vector<std::size_t> rotate_right,first,second;};
inline std::optional<EqualBinarySubsequencesPlan> rotate_one_subsequence_to_create_binary_twins(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary");
    if(s.size()%2||std::count(s.begin(),s.end(),'1')%2)return {};
    EqualBinarySubsequencesPlan p;char take='0';for(std::size_t i=0;i<s.size();i+=2){p.first.push_back(i);p.second.push_back(i+1);if(s[i]!=s[i+1]){p.rotate_right.push_back(s[i]==take?i:i+1);take=take=='0'?'1':'0';}}
    return p;
}
} // namespace eez::daily
