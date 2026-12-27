#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCorpusCountsAndLayouts.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordCorpusCountsAndLayouts.hpp.html
#include "../graph/MaxFlow.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
namespace eez::daily {
inline std::vector<unsigned> sum_letter_monomials_over_dictionary_phrases(const std::vector<std::string>& dict,const std::vector<std::string>& terms,unsigned k){
    constexpr unsigned mod=10009;std::vector<std::array<unsigned,26>>freq(dict.size());for(std::size_t i=0;i<dict.size();++i)for(char c:dict[i]){if(c<'a'||c>'z')throw std::invalid_argument("dictionary letter");auto& v=freq[i][c-'a'];v=(v+1)%mod;}
    std::vector<unsigned> out(k);for(const auto&t:terms){if(t.size()>10||t.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=std::string::npos)throw std::invalid_argument("monomial");
        unsigned top=1u<<t.size();std::vector<unsigned> sums(top),dp(top),next(top),one(top);dp[0]=1;
        for(const auto&f:freq){one[0]=1;for(unsigned s=1;s<top;++s){auto l=std::countr_zero(s);one[s]=one[s&(s-1)]*f[t[l]-'a']%mod;}for(unsigned s=0;s<top;++s)sums[s]=(sums[s]+one[s])%mod;}
        for(unsigned j=0;j<k;++j){for(unsigned s=0;s<top;++s){unsigned val=0;for(unsigned x=s;;x=(x-1)&s){val=(val+dp[s^x]*sums[x])%mod;if(!x)break;}next[s]=val;}dp.swap(next);out[j]=(out[j]+dp.back())%mod;}
    }return out;
}
inline std::size_t minimum_shared_bilingual_vocabulary(const std::vector<std::vector<std::string>>& sentences){
    if(sentences.size()<2)throw std::invalid_argument("two anchor sentences required");
    std::map<std::string,std::size_t> ids;for(const auto&s:sentences)for(const auto&w:s)ids.emplace(w,ids.size());
    auto v=ids.size(),n=sentences.size();if(n>std::size_t(std::numeric_limits<int>::max())||v>(std::size_t(std::numeric_limits<int>::max())-n)/2)throw std::length_error("flow size");
    MaxFlow flow(int(n+2*v));auto inf=static_cast<long long>(v+1);
    for(std::size_t j=0;j<v;++j)flow.add_edge(int(n+2*j),int(n+2*j+1),1);
    for(std::size_t i=0;i<n;++i){for(const auto&w:sentences[i]){auto j=ids.at(w);flow.add_edge(int(i),int(n+2*j),inf);flow.add_edge(int(n+2*j+1),int(i),inf);}}
    return std::size_t(flow.flow(0,1));
}
inline std::vector<bool> dictionary_hits_with_scrambled_interiors(std::string_view s,const std::vector<std::string>& words){
    auto valid=[](std::string_view a){return a.find_first_not_of("abcdefghijklmnopqrstuvwxyz")==a.npos;};
    if(!valid(s))throw std::invalid_argument("text alphabet");
    using Key=std::array<std::size_t,28>;using Bucket=std::map<Key,std::vector<std::size_t>>;
    std::map<std::size_t,Bucket> by;std::vector<bool> out(words.size());
    for(std::size_t i=0;i<words.size();++i){const auto&w=words[i];if(!valid(w)||w.empty())throw std::invalid_argument("dictionary entry");if(w.size()>s.size())continue;Key key{};for(char c:w)++key[c-'a'];key[26]=w.front()-'a';key[27]=w.back()-'a';by[w.size()][key].push_back(i);}
    for(auto&[n,bucket]:by){Key key{};for(std::size_t j=0;j<s.size();++j){++key[s[j]-'a'];if(j>=n)--key[s[j-n]-'a'];if(j+1<n)continue;key[26]=s[j+1-n]-'a';key[27]=s[j]-'a';auto it=bucket.find(key);if(it!=bucket.end()){for(auto i:it->second)out[i]=true;bucket.erase(it);if(bucket.empty())break;}}}return out;
}
struct ShortRangeBitCount { std::size_t l,r;unsigned ones; };
inline std::optional<std::string> unrank_bit_word_with_short_range_counts(std::size_t n,const std::vector<ShortRangeBitCount>& rules,std::uint64_t rank){
    if(!rank)throw std::invalid_argument("rank starts at one");
    unsigned w=1;std::vector<std::vector<std::pair<unsigned,unsigned>>> ends(n+1);
    for(auto [l,r,c]:rules){if(l>=r||r>n||r-l>16)throw std::invalid_argument("range must have 1..16 bits");if(c>r-l)return std::nullopt;w=std::max(w,unsigned(r-l));ends[r].emplace_back((1u<<(r-l))-1,c);}
    unsigned states=1u<<(w-1),mask=states-1;std::vector<std::vector<std::uint64_t>>dp(n+1,std::vector<std::uint64_t>(states));std::fill(dp.back().begin(),dp.back().end(),1);
    auto get=[&](std::size_t i,unsigned old,unsigned b){auto ns=(old<<1)|b;for(auto [m,c]:ends[i+1])if(unsigned(std::popcount(ns&m))!=c)return std::uint64_t(0);return dp[i+1][ns&mask];};
    for(std::size_t i=n;i-->0;){for(unsigned h=0;h<states;++h){auto a=get(i,h,0),b=get(i,h,1);dp[i][h]=a>=rank-b?rank:a+b;}}
    if(dp[0][0]<rank)return std::nullopt;
    unsigned h=0;std::string out;for(std::size_t i=0;i<n;++i){auto a=get(i,h,0);unsigned b=rank>a;if(b)rank-=a;out+=char('0'+b);h=(2*h+b)&mask;}return out;
}
inline unsigned expected_palindromes_after_random_erasures(std::string_view s){
    constexpr std::int64_t mod=1000000007;std::size_t n=s.size();if(n==0)return 0;if(n>=std::size_t(mod)||n>2500)throw std::length_error("cubic DP limit 2500");
    std::vector<std::int64_t>fac(n+1,1);for(std::size_t i=1;i<=n;++i)fac[i]=fac[i-1]*std::int64_t(i)%mod;
    auto pow=[](std::int64_t x,std::int64_t e){std::int64_t r=1;while(e){if(e&1)r=r*x%mod;x=x*x%mod;e>>=1;}return r;};
    auto invf=pow(fac[n],mod-2);std::int64_t ans=1;
    using V=std::vector<int>;std::size_t sz=n+1;std::vector<V> prev2(sz,V(sz,1)),prev1(sz,V(sz)),cur(sz,V(sz));
    for(std::size_t l=0;l<n;++l)for(std::size_t r=l+1;r<=n;++r)prev1[l][r]=int(r-l);
    if(n>1)++ans;
    for(std::size_t k=2;k<n;++k){for(std::size_t l=n;l-->0;){for(std::size_t r=l;r<=n;++r){if(r-l<k){cur[l][r]=0;continue;}auto count=std::int64_t(cur[l+1][r])+cur[l][r-1]-cur[l+1][r-1]+(s[l]==s[r-1]?prev2[l+1][r-1]:0);cur[l][r]=int((count+mod)%mod);}}ans=(ans+cur[0][n]*fac[k]%mod*fac[n-k]%mod*invf)%mod;prev2.swap(prev1);prev1.swap(cur);}return unsigned(ans);
}
template<class Emit> inline void enumerate_word_stack_transcriptions(std::string_view source,std::string_view target,Emit emit){
    if(source.size()!=target.size())return;
    struct Frame { std::size_t i,j;unsigned phase;char restore; };
    std::vector<Frame> f{{0,0,0,0}};std::string st,steps;while(!f.empty()){auto&v=f.back();if(v.j==target.size()){emit(std::string_view(steps));v.phase=2;}
        if(v.phase==0){++v.phase;if(v.i<source.size()){auto i=v.i,j=v.j;st+=source[i];steps+='i';f.push_back({i+1,j,0,0});continue;}}
        if(v.phase==1){++v.phase;if(!st.empty()&&st.back()==target[v.j]){auto i=v.i,j=v.j;char c=st.back();st.pop_back();steps+='o';f.push_back({i,j+1,0,c});continue;}}
        auto c=v.restore;f.pop_back();if(!steps.empty()){if(steps.back()=='i')st.pop_back();else st+=c;steps.pop_back();}
    }
}
inline std::vector<std::string> align_ragged_word_columns(const std::vector<std::string>& lines){
    std::vector<std::size_t> widths;std::vector<std::vector<std::string>> rows;for(auto&s:lines){std::istringstream in(s);rows.emplace_back();std::string word;while(in>>word){auto j=rows.back().size();if(j==widths.size())widths.push_back(0);widths[j]=std::max(widths[j],word.size());rows.back().push_back(std::move(word));}}
    std::vector<std::string> out;for(const auto&r:rows){std::string line;for(std::size_t i=0;i<r.size();++i){line+=r[i];if(i+1<r.size())line.append(widths[i]+1-r[i].size(),' ');}out.push_back(std::move(line));}return out;
}
inline std::string reverse_level_order_of_postfix_tree(std::string_view s){
    std::vector<std::pair<int,int>> child;std::vector<int>stack;if(s.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("tree");
    for(char c:s){std::pair<int,int> v{-1,-1};if(c>='A'&&c<='Z'){if(stack.size()<2)throw std::invalid_argument("postfix tree");v.second=stack.back();stack.pop_back();v.first=stack.back();stack.pop_back();}else if(c<'a'||c>'z')throw std::invalid_argument("tree symbol");stack.push_back(int(child.size()));child.push_back(v);}
    if(stack.size()!=1)throw std::invalid_argument("incomplete tree");
    std::queue<int> q;q.push(stack.back());std::string r;while(!q.empty()){auto u=q.front();q.pop();r+=s[u];if(child[u].first>=0){q.push(child[u].first);q.push(child[u].second);}}std::reverse(r.begin(),r.end());return r;
}
inline std::vector<std::size_t> most_keyword_rich_lines(const std::vector<std::string>& keywords,const std::vector<std::string>& lines){
    auto lower=[](char c){if(c>='A'&&c<='Z')return char(c-'A'+'a');return c;};std::set<std::string> keys;for(auto w:keywords){for(char&c:w){c=lower(c);if(c<'a'||c>'z')throw std::invalid_argument("keyword");}if(w.empty())throw std::invalid_argument("empty keyword");keys.insert(std::move(w));}
    std::size_t best=0;std::vector<std::size_t> ids;for(std::size_t i=0;i<lines.size();++i){std::size_t score=0;std::string w;auto commit=[&]{if(!w.empty()){score+=keys.contains(w);w.clear();}};for(char c:lines[i]){c=lower(c);if(c>='a'&&c<='z')w+=c;else commit();}commit();if(score>best){best=score;ids.clear();}if(score==best)ids.push_back(i);}return ids;
}
inline std::vector<std::string> sorted_column_major_directory(std::vector<std::string> names,std::size_t width=60,std::size_t gap=2){
    if(names.empty())return {};
    std::size_t w=0;for(auto&s:names){if(s.empty()||s.size()>width)throw std::invalid_argument("name width");w=std::max(w,s.size());}if(gap>std::numeric_limits<std::size_t>::max()-w)throw std::length_error("gap");std::sort(names.begin(),names.end());auto cols=std::min(names.size(),1+(width-w)/(w+gap));auto rows=1+(names.size()-1)/cols;std::vector<std::string> out(rows);
    for(std::size_t i=0;i<names.size();++i){auto&r=out[i%rows];if(!r.empty())r.resize((i/rows)*(w+gap),' ');r+=names[i];}return out;
}
}
