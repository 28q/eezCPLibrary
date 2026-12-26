#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditableWordSchedules.hpp
// https://28q.github.io/eezCPLibrary/daily/string/EditableWordSchedules.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::int64_t max_wildcard_occurrence_difference(std::string_view s,std::string_view gain,std::string_view loss,
    std::string_view alphabet="abcdefghijklmnopqrstuvwxyz",char hole='*',std::size_t state_cap=2'000'000){
    using I=std::int64_t;using T=std::size_t;std::array<int,256> id;id.fill(-1);
    if(gain.empty()||loss.empty()||alphabet.empty()||s.size()>std::uint64_t(std::numeric_limits<I>::max()/2))throw std::invalid_argument("invalid input length");
    for(T j=0;j<alphabet.size();++j){auto c=static_cast<unsigned char>(alphabet[j]);if(id[c]>=0||alphabet[j]==hole)throw std::invalid_argument("ambiguous alphabet");id[c]=int(j);}
    if(gain.size()>state_cap/loss.size()||gain.size()>state_cap/alphabet.size()||loss.size()>state_cap/alphabet.size())throw std::length_error("automaton capacity");
    auto automaton=[&](std::string_view pat){
        auto pi=prefix_function(pat);std::vector<T> tr(pat.size()*alphabet.size());
        for(T j=0;j<pat.size();++j)for(T c=0;c<alphabet.size();++c)
            tr[j*alphabet.size()+c]=pat[j]==alphabet[c]?j+1:j?tr[pi[j-1]*alphabet.size()+c]:0;
        return std::pair{std::move(tr),pi.back()};
    };
    auto [a,af]=automaton(gain);auto [b,bf]=automaton(loss);
    constexpr auto neg=std::numeric_limits<I>::min();std::vector<I> dp(gain.size()*loss.size(),neg),nx=dp;dp[0]=0;
    for(unsigned char c:s){bool any=c==static_cast<unsigned char>(hole);if(!any&&id[c]<0)throw std::invalid_argument("forbidden word symbol");
        T l=any?0:T(id[c]),r=any?alphabet.size():l+1;std::fill(nx.begin(),nx.end(),neg);
        for(T j=0;j<dp.size();++j)if(dp[j]!=neg)for(T v=l;v<r;++v){
            auto x=a[(j/loss.size())*alphabet.size()+v],y=b[(j%loss.size())*alphabet.size()+v];bool plus=x==gain.size(),minus=y==loss.size();
            auto dest=(plus?af:x)*loss.size()+(minus?bf:y);nx[dest]=std::max(nx[dest],dp[j]+I(plus)-I(minus));}
        dp.swap(nx);
    }return *std::max_element(dp.begin(),dp.end());
}
struct InventoryOccurrences {std::size_t count;std::string arrangement;};
inline InventoryOccurrences arrange_for_most_substring_occurrences(std::string_view bag,std::string_view pattern){
    if(pattern.empty())throw std::invalid_argument("nonempty pattern required");
    using F=std::array<std::size_t,256>;F have{},need{},extra{};
    for(unsigned char c:bag)++have[c];
    for(unsigned char c:pattern)++need[c];
    for(std::size_t i=0;i<256;++i)if(have[i]<need[i])return {0,std::string(bag)};
    auto overlap=prefix_function(pattern).back();auto tail=pattern.substr(overlap);for(unsigned char c:tail)++extra[c];
    std::size_t repeat=bag.size();for(std::size_t i=0;i<256;++i){have[i]-=need[i];if(extra[i])repeat=std::min(repeat,have[i]/extra[i]);}
    std::string out(pattern);for(std::size_t j=0;j<repeat;++j)out+=tail;
    for(std::size_t i=0;i<256;++i)out.append(have[i]-repeat*extra[i],static_cast<char>(i));
    return {repeat+1,std::move(out)};
}
inline std::uint64_t count_single_erasure_to_constant(std::string_view s){
    using U=std::uint64_t;constexpr U top=std::numeric_limits<U>::max();
    if(s.empty())return 0;
    U n=s.size(),a=1,b=1;while(a<n&&s[a]==s[0])++a;
    if(a==n){U x=n,y=n/2+1;if(n%2==0){x=n/2;y=n+1;}if(x&&y>top/x)throw std::overflow_error("interval count");return x*y;}
    while(b<n&&s[n-1-b]==s.back())++b;
    if(s.front()!=s.back())return a+b+1;
    if(a+1>top/(b+1))throw std::overflow_error("interval count");
    return (a+1)*(b+1);
}
struct LiveLetterErase {std::size_t left,right;char symbol;};
inline std::string erase_letters_in_live_ranges(std::string s,const std::vector<LiveLetterErase>& edits){
    using I=std::int64_t;if(s.size()>std::uint64_t(std::numeric_limits<I>::max()))throw std::length_error("word too long");
    auto n=s.size();FenwickTree<I> live(std::vector<I>(n,1));std::array<std::set<std::size_t>,256> ids;
    for(std::size_t i=0;i<n;++i)ids[static_cast<unsigned char>(s[i])].insert(i);
    std::vector<bool> gone(n);auto left=n;
    for(auto [l,r,c]:edits){if(l>r||r>left)throw std::out_of_range("live interval");if(l==r)continue;
        auto a=live.lower_bound(I(l+1)),b=live.lower_bound(I(r));auto& positions=ids[static_cast<unsigned char>(c)];
        for(auto it=positions.lower_bound(a);it!=positions.end()&&*it<=b;){gone[*it]=true;live.add(*it,-1);--left;it=positions.erase(it);}}
    std::string out;out.reserve(left);for(std::size_t i=0;i<n;++i)if(!gone[i])out+=s[i];return out;
}
inline std::vector<std::uint64_t> palindromic_characteristic_histogram(std::string_view s,std::size_t cell_cap=30'000'000){
    auto n=s.size();if(n&&n>cell_cap/n)throw std::length_error("palindrome table capacity");
    std::vector<unsigned char> deg(n*n);std::vector<std::uint64_t> at_least(n);
    for(std::size_t w=1;w<=n;++w)for(std::size_t l=0;l+w<=n;++l){
        if(s[l]!=s[l+w-1]||(w>2&&!deg[(l+1)*n+w-3]))continue;
        unsigned char d=1;if(w>=2)d=static_cast<unsigned char>(d+deg[l*n+w/2-1]);deg[l*n+w-1]=d;++at_least[d-1];}
    for(std::size_t k=n;k>1;--k)at_least[k-2]+=at_least[k-1];
    return at_least;
}
struct CommonRotationEdits {std::uint64_t cost;std::string target;std::vector<std::size_t> left_steps;};
inline std::optional<CommonRotationEdits> align_by_unit_left_rotations(const std::vector<std::string>& words){
    using U=std::uint64_t;
    if(words.empty())return CommonRotationEdits{0,{},{}};
    auto& base=words.front();auto n=base.size();for(auto& w:words)if(w.size()!=n)return {};
    if(!n)return CommonRotationEdits{0,{},std::vector<std::size_t>(words.size())};
    if(base.size()>base.max_size()/2)throw std::length_error("rotation workspace");
    auto k=n-prefix_function(base).back();auto p=n%k?n:k;
    if(p>1&&words.size()>std::numeric_limits<U>::max()/(p-1))throw std::length_error("rotation cost capacity");
    auto doubled=base+base;std::vector<std::size_t> idx,freq(p);U cost=0;
    for(auto& w:words){auto hits=kmp_occurrences(doubled,w);if(hits.empty())return {};auto h=hits.front()%p;idx.push_back(h);++freq[h];cost+=h?p-h:0;}
    U best=cost;std::size_t t=0;for(std::size_t j=1;j<p;++j){cost-=U(freq[j])*(p-1);cost+=words.size()-freq[j];if(cost<best){best=cost;t=j;}}
    for(auto& d:idx)d=t>=d?t-d:p-(d-t);
    return CommonRotationEdits{best,doubled.substr(t,n),std::move(idx)};
}
inline std::vector<std::string> greatest_suffix_truncations_for_order(std::vector<std::string> words){
    for(std::size_t i=words.size();i>1;--i){auto& a=words[i-2];auto& b=words[i-1];auto t=std::mismatch(a.begin(),a.end(),b.begin(),b.end());
        if(t.first!=a.end()&&(t.second==b.end()||static_cast<unsigned char>(*t.first)>static_cast<unsigned char>(*t.second)))a.resize(std::size_t(t.first-a.begin()));}
    return words;
}
struct LimitedSegmentProfile {std::uint32_t count_mod;std::size_t longest;std::optional<std::size_t> min_parts;};
inline LimitedSegmentProfile segment_by_per_letter_length_cap(std::string_view s,const std::array<std::size_t,256>& cap,
                                                             std::uint32_t mod=1'000'000'007){
    if(!mod)throw std::invalid_argument("positive modulus");
    for(unsigned char c:s)if(!cap[c])return {0,0,{}};
    using U=std::uint64_t;
    std::deque<std::size_t> q;auto n=s.size();std::vector<std::uint32_t> pref(n+2);std::vector<std::size_t> parts(n+1);
    std::uint32_t ways=1%mod;pref[1]=ways;std::size_t l=0,width=0;
    for(std::size_t i=0;i<n;++i){auto v=cap[static_cast<unsigned char>(s[i])];
        while(!q.empty()&&cap[static_cast<unsigned char>(s[q.back()])]>=v)q.pop_back();
        q.push_back(i);while(i-l+1>cap[static_cast<unsigned char>(s[q.front()])]){if(q.front()==l)q.pop_front();++l;}
        width=std::max(width,i-l+1);parts[i+1]=parts[l]+1;
        ways=static_cast<std::uint32_t>((U(pref[i+1])+mod-pref[l])%mod);pref[i+2]=static_cast<std::uint32_t>((U(pref[i+1])+ways)%mod);}
    return {ways,width,parts[n]};
}
struct LexicalReversalPlan {std::uint64_t cost;std::vector<std::size_t> reversed;};
inline std::optional<LexicalReversalPlan> sort_by_optional_word_reversals(const std::vector<std::string>& words,const std::vector<std::uint32_t>& costs){
    using U=std::uint64_t;auto n=words.size();if(n!=costs.size())throw std::invalid_argument("cost count mismatch");
    if(n>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many words");
    if(!n)return LexicalReversalPlan{0,{}};
    auto reversed=[](const std::string& s){return std::string(s.rbegin(),s.rend());};
    std::array<std::string,2> prev{words[0],reversed(words[0])};std::array<std::optional<U>,2> dp{U(0),U(costs[0])};
    std::vector<std::array<int,2>> from(n);for(std::size_t i=1;i<n;++i){
        std::array<std::string,2> now{words[i],reversed(words[i])};std::array<std::optional<U>,2> nx{};
        for(int j=0;j<2;++j)for(int a=0;a<2;++a)if(dp[a]&&prev[a]<=now[j]){
            auto cand=*dp[a]+(j?costs[i]:0);if(!nx[j]||cand<*nx[j]){nx[j]=cand;from[i][j]=a;}}
        dp=nx;prev=std::move(now);}
    if(!dp[0]&&!dp[1])return {};
    int x=!dp[0]||(dp[1]&&*dp[1]<*dp[0]);LexicalReversalPlan plan{*dp[x],{}};
    for(std::size_t i=n;i-- >0;){if(x)plan.reversed.push_back(i);if(i)x=from[i][x];}
    std::reverse(plan.reversed.begin(),plan.reversed.end());return plan;
}
struct MatchedScopeEdit {std::string text;std::optional<std::size_t> cursor;};
inline MatchedScopeEdit edit_parentheses_by_matched_scope(std::string_view s,std::size_t cursor,std::string_view commands){
    auto n=s.size();if((n&&cursor>=n)||(!n&&cursor!=0))throw std::out_of_range("cursor position");
    std::vector<std::size_t> match(n),stack,pre(n),next(n);for(std::size_t j=0;j<n;++j){pre[j]=j?j-1:n;next[j]=j+1;
        if(s[j]=='(')stack.push_back(j);else if(s[j]==')'&&!stack.empty()){auto i=stack.back();stack.pop_back();match[i]=j;match[j]=i;}
        else throw std::invalid_argument("balanced parentheses required");}
    if(!stack.empty())throw std::invalid_argument("unbalanced parentheses");
    std::size_t head=n?0:n;for(char op:commands){if(cursor==n)throw std::out_of_range("empty editor");
        if(op=='L'||op=='R'){cursor=op=='L'?pre[cursor]:next[cursor];if(cursor==n)throw std::out_of_range("move beyond editor");}
        else if(op=='D'){auto [l,r]=std::minmax(cursor,match[cursor]);auto a=pre[l],b=next[r];if(a<n)next[a]=b;else head=b;if(b<n)pre[b]=a;cursor=b<n?b:a;}
        else throw std::invalid_argument("commands must be L, R or D");}
    MatchedScopeEdit out;for(auto j=head;j<n;j=next[j]){if(j==cursor)out.cursor=out.text.size();out.text+=s[j];}return out;
}
}
