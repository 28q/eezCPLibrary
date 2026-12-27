#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp.html
#include "SuffixIndex.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::vector<std::size_t> matches_after_single_step_letter_substitutions(std::string_view s,std::string_view p,std::span<const std::pair<char,char>> rules){
    if(p.empty())throw std::invalid_argument("nonempty pattern");
    if(p.size()>s.size())return {};
    std::array<std::array<bool,256>,256> ok{};for(int i=0;i<256;++i)ok[i][i]=true;for(auto [a,b]:rules)ok[static_cast<unsigned char>(a)][static_cast<unsigned char>(b)]=true;
    std::size_t blocks=(p.size()-1)/64+1;std::array<std::vector<std::uint64_t>,256> masks;
    for(unsigned c=0;c<256;++c){masks[c].resize(blocks);for(std::size_t i=0;i<p.size();++i)if(ok[static_cast<unsigned char>(p[i])][c])masks[c][i/64]|=std::uint64_t(1)<<(i%64);}
    std::vector<std::uint64_t> d(blocks);std::vector<std::size_t> out;for(std::size_t i=0;i<s.size();++i){std::uint64_t carry=1;auto& m=masks[static_cast<unsigned char>(s[i])];for(std::size_t j=0;j<blocks;++j){auto x=d[j];d[j]=((x<<1)|carry)&m[j];carry=x>>63;}
        if(d.back()&(std::uint64_t(1)<<((p.size()-1)%64)))out.push_back(i+1-p.size());}return out;
}
inline std::optional<std::vector<std::size_t>> fewest_binary_power_of_five_pieces(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary");
    struct Node{std::array<std::size_t,2> child{};bool word=false;};std::vector<Node> trie(1);std::string p="1";
    while(p.size()<=s.size()){std::size_t u=0;for(auto it=p.rbegin();it!=p.rend();++it){int h=*it-'0';if(!trie[u].child[h]){trie[u].child[h]=trie.size();trie.emplace_back();}u=trie[u].child[h];}trie[u].word=true;
        int carry=0;for(char& c:p){int v=5*(c-'0')+carry;c=char('0'+v%2);carry=v/2;}while(carry){p+=char('0'+carry%2);carry/=2;}}
    std::vector<std::size_t> d(s.size()+1,s.size()+1),parent(d.size());d[0]=0;for(std::size_t i=0;i<s.size();++i)if(d[i]<=s.size()){std::size_t u=0;for(auto j=i;j<s.size();++j){u=trie[u].child[s[j]-'0'];if(!u)break;if(trie[u].word&&d[j+1]>d[i]+1){d[j+1]=d[i]+1;parent[j+1]=i;}}}
    if(d.back()>s.size())return {};
    std::vector<std::size_t> ends;for(auto i=s.size();i;i=parent[i])ends.push_back(i);std::reverse(ends.begin(),ends.end());return ends;
}
struct ExpressionGrading{int correct_score_value;std::vector<bool> reachable;int points(int answer)const{
    if(answer<0||std::size_t(answer)>=reachable.size())throw std::out_of_range("answer exceeds limit");
    return answer==correct_score_value?5:reachable[answer]?2:0;}};
inline ExpressionGrading grade_add_multiply_parenthesizations(std::string_view s,int limit=1000){
    if(limit<0||limit==std::numeric_limits<int>::max()||s.empty()||s.size()%2==0)throw std::invalid_argument("nonnegative limit and alternating expression");
    for(std::size_t i=0;i<s.size();++i)if(i%2?(s[i]!='+'&&s[i]!='*'):(s[i]<'0'||s[i]>'9'))throw std::invalid_argument("single digits and + or *");
    int cap=limit+1;auto eval=[&](int a,int b,char op){std::int64_t z=op=='+'?std::int64_t(a)+b:std::int64_t(a)*b;return int(std::min<std::int64_t>(cap,z));};
    int sum=0,product=std::min(cap,s[0]-'0');for(std::size_t i=1;i<s.size();i+=2){int v=std::min(cap,s[i+1]-'0');if(s[i]=='+'){sum=eval(sum,product,'+');product=v;}else product=eval(product,v,'*');}
    int expected=eval(sum,product,'+');auto n=s.size()/2+1;std::vector<std::vector<std::vector<int>>> d(n,std::vector<std::vector<int>>(n));
    for(std::size_t i=0;i<n;++i)d[i][i]={std::min(cap,s[2*i]-'0')};
    for(std::size_t len=2;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){auto r=l+len-1;std::vector<bool> seen(std::size_t(cap)+1);for(auto m=l;m<r;++m)for(int a:d[l][m])for(int b:d[m+1][r]){
            int v=eval(a,b,s[2*m+1]);if(!seen[v]){seen[v]=true;d[l][r].push_back(v);}}}
    std::vector<bool> possible(cap);for(int v:d[0][n-1])if(v<=limit)possible[v]=true;return {expected,std::move(possible)};
}
inline std::optional<int> minimum_semipalindrome_partition_changes(std::string_view s,int k){
    if(k<0||s.size()>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::invalid_argument("dimensions");
    int n=int(s.size());if(!k)return n?std::nullopt:std::optional{0};if(k>n/2)return {};const int inf=n+1;
    std::vector<std::vector<int>> cost(n,std::vector<int>(n+1,inf)),prefix(n,std::vector<int>(n+1));
    for(int gap=1;gap<n;++gap)for(int i=0;i<n-gap;++i)prefix[gap][i+1]=prefix[gap][i]+(s[i]!=s[i+gap]);
    for(int step=1;step<=n/2;++step){std::array<std::vector<int>,2> old{std::vector<int>(n+1),std::vector<int>(n+1)};
        for(int len=2*step;len<=n;len+=step){auto& row=old[(len/step)%2];auto& pre=prefix[len-step];for(int l=0;l<=n-len;++l){
                row[l]=row[l+step]+pre[l+step]-pre[l];cost[l][l+len]=std::min(cost[l][l+len],row[l]);}}}
    std::vector<int> d(n+1,inf);d[0]=0;
    for(int z=0;z<k;++z){std::vector<int> next(n+1,inf);for(int l=0;l<n;++l)if(d[l]<inf)for(int r=l+2;r<=n;++r)next[r]=std::min(next[r],d[l]+cost[l][r]);d.swap(next);}
    return d[n];
}
inline int count_partitions_with_exactly_k_markers(std::string_view s,std::size_t k,char marker='S'){
    if(!k)throw std::invalid_argument("positive number of markers");
    constexpr std::uint64_t mod=1000000007;std::size_t used=0,last=0;std::uint64_t ways=1;for(std::size_t i=0;i<s.size();++i){if(s[i]==marker){
        if(used&&used%k==0)ways=ways*((i-last)%mod)%mod;
        ++used;last=i;}}
    return used&&used%k==0?int(ways):0;
}
inline std::optional<std::uint64_t> first_power_substring_in_power(std::string_view a,std::string_view b,std::uint64_t x,std::uint64_t y){
    using U=std::uint64_t;if(!y||b.empty())return 0;if(!x||a.empty())return {};
    const U max=std::numeric_limits<U>::max();if(a.size()>max/x||b.size()>max/y)throw std::overflow_error("expanded length");
    auto n=a.size(),m=b.size();U na=U(n)*x,nb=U(m)*y;if(na<nb)return {};
    U delta=U(m)-std::gcd(n,m),cap=(U(n)>max-delta?max:U(n)+delta);U need=std::min(nb,cap);if(need>std::string{}.max_size())throw std::length_error("periodic prefix");
    std::string p;for(U i=0;i<need;++i)p+=b[i%m];auto pi=prefix_function(p);U last=std::min(U(n)-1,na-nb),end=last+need;std::size_t k=0;
    for(U i=0;i<end;++i){char c=a[i%n];while(k&&p[k]!=c)k=pi[k-1];if(p[k]==c)++k;if(k==p.size())return i-(need-1);}
    return {};
}
inline std::optional<std::vector<std::size_t>> reorder_equal_width_word_blocks(std::string_view source,std::string_view target,std::size_t blocks){
    if(!blocks||source.size()!=target.size()||source.size()%blocks||source.empty())throw std::invalid_argument("positive number of nonempty equal blocks");
    auto w=source.size()/blocks;std::map<std::string_view,std::vector<std::size_t>> from;for(std::size_t j=blocks;j-->0;)from[source.substr(j*w,w)].push_back(j);
    std::vector<std::size_t> plan;for(std::size_t j=0;j<blocks;++j){auto it=from.find(target.substr(j*w,w));if(it==from.end()||it->second.empty())return {};plan.push_back(it->second.back());it->second.pop_back();}return plan;
}
inline std::uint64_t count_distinct_contiguous_square_words(std::string_view s){
    SuffixIndex ix(s);int n=ix.size();std::uint64_t ans=0;for(int h=1;h<=n/2;++h){int prev=-1;for(int i:ix.suffix_array()){
            if(i>n-2*h||ix.lce(i,i+h)<h)continue;
            if(prev<0||ix.lce(prev,i)<h)++ans;
            prev=i;}}return ans;
}
inline std::vector<std::string> all_minimum_parenthesis_deletion_results(std::string_view s){
    if(s.size()>28)throw std::length_error("explicit enumeration limited to 28 bytes");
    std::set<std::string> out;std::string work;std::size_t open=0,close=0;for(char c:s){if(c=='(')++open;else if(c==')'){if(open)--open;else ++close;}}
    auto go=[&](auto&& self,std::size_t i,std::size_t bal,std::size_t drop_l,std::size_t drop_r)->void{
        if(drop_l+drop_r>s.size()-i||bal>s.size()-i-drop_l-drop_r)return;
        if(i==s.size()){out.insert(work);return;}char c=s[i];
        if(c=='('&&drop_l)self(self,i+1,bal,drop_l-1,drop_r);
        if(c==')'&&drop_r)self(self,i+1,bal,drop_l,drop_r-1);
        if(c!=')'||bal){work+=c;self(self,i+1,bal+(c=='(')-(c==')'),drop_l,drop_r);work.pop_back();}};
    go(go,0,0,open,close);return {out.begin(),out.end()};
}
class ChunkedHyphenatedWordCounter{
    std::map<std::string,std::size_t,std::less<>> counts_;std::string current_;bool dash_=false;
    void flush(){if(!current_.empty()){++counts_[current_];current_.clear();}dash_=false;}
public:
    void append(std::string_view chunk){for(char c:chunk){if(c>='a'&&c<='z'){if(dash_)current_+='-';current_+=c;dash_=false;}
        else if(c=='-'&&!dash_&&!current_.empty())dash_=true;else flush();}}
    void finish(){flush();}
    std::size_t count(std::string_view w)const{auto p=counts_.find(w);return p==counts_.end()?0:p->second;}
};
} // namespace eez::daily
