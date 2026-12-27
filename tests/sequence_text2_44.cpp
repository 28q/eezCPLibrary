#include "../daily/string/FlatRepetitionAndWordTraceRepairs.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using Z=std::size_t;using S=std::string;static Z checks;
template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static void edits(){words("ab",8,[](S w){int n=int(w.size());std::vector<int> d(n+1,99);d[0]=0;for(int i=0;i<n;++i)for(int p=1;i+p<=n;++p){S s=w.substr(i,p),x;for(int k=1;i+p*k<=n;++k){x+=s;if(w.compare(i,x.size(),x))break;d[i+p*k]=std::min(d[i+p*k],d[i]+p+int(std::to_string(k).size()));}}auto a=shortest_flat_counted_block_encoding(w);assert(a.cost==d[n]);S rebuilt;int length=0;for(auto [i,p,k]:a.pieces){assert(i==int(rebuilt.size()));auto s=w.substr(i,p);length+=p+int(std::to_string(k).size());while(k--)rebuilt+=s;}assert(rebuilt==w&&length==a.cost);++checks;
    int best=0;for(unsigned m=0;m<(1u<<n);++m){S s;for(int j=0;j<n;++j)if(m>>j&1)s+=w[j];if(s.size()%2)continue;bool valid=true;for(Z j=0;j<s.size();j+=2)valid&=s[j]==s[j+1];if(valid)best=std::max(best,int(s.size()));}
    auto ix=longest_equal_pair_concatenation_extraction(w);assert(int(ix.size())==best);for(Z j=0;j<ix.size();++j){if(j)assert(ix[j]>ix[j-1]);if(j%2)assert(w[ix[j]]==w[ix[j-1]]);}++checks;
    std::set<S> seen;std::vector<S> todo{w};for(Z i=0;i<todo.size();++i){auto s=todo[i];if(!seen.insert(s).second)continue;for(Z j=0;j+1<s.size();++j){auto x=s;x.erase(j,2);todo.push_back(x);}}words("ab",4,[&](S target){auto q=keep_target_after_adjacent_pair_deletions(w,target);assert(bool(q)==seen.contains(target));if(q){for(Z j=0;j<q->size();++j){assert(w[(*q)[j]]==target[j]&&((*q)[j]-j)%2==0);if(j)assert((*q)[j]>(*q)[j-1]);}}++checks;});
});}
static S amount(std::uint64_t v){auto w=std::to_string(v/100);S dollars;for(Z i=0;i<w.size();++i){if(i&&(w.size()-i)%3==0)dollars+='.';dollars+=w[i];}if(v%100){dollars+='.';dollars+=std::to_string(100+v%100).substr(1);}return dollars;}
static void formatting(){for(int x=0;x<1200;++x)for(int shift=-6;shift<=6;++shift){auto raw=std::to_string(x);auto d=normalize_nonnegative_decimal_notation(raw+"e"+std::to_string(shift));S flat=raw;if(x&&shift>=0)flat.append(shift,'0');if(x&&shift<0){auto extra=std::max(0,1-shift-int(raw.size()));flat=S(extra,'0')+flat;flat.insert(flat.size()-Z(-shift),1,'.');while(flat.back()=='0')flat.pop_back();if(flat.back()=='.')flat.pop_back();}
    assert(d.plain()==flat);auto round=normalize_nonnegative_decimal_notation(d.scientific());assert(round.digits==d.digits&&round.exponent==d.exponent&&round.plain()==flat);++checks;}
    for(auto x:{"","1E","1.2.3","-.1","1E+","1E2E3"}){bool bad=false;try{(void)normalize_nonnegative_decimal_notation(x);}catch(const std::exception&){bad=true;}assert(bad);++checks;}
    {auto w=normalize_nonnegative_decimal_notation("1E-9223372036854775808");bool bad=false;try{(void)w.plain(12);}catch(const std::length_error&){bad=true;}assert(bad);++checks;}
    std::mt19937 g(440);for(int i=0;i<2250;++i){int n=g()%13;std::uint64_t sum=0;S text;while(n--){std::uint64_t v=(i%3==0?std::uint64_t(g()%900)*100:g()%800000000);sum+=v;text+="item"+amount(v);}auto p=sum_dotted_receipt_prices(text);assert(p.cents==sum&&p.formatted==amount(sum));++checks;}
    for(auto x:{"a.","a9..3","a.99","a0.1","a7.0000","a00.50","a1234","x1y","x.12"}){bool bad=false;try{(void)sum_dotted_receipt_prices(x);}catch(const std::exception&){bad=true;}assert(bad);++checks;}
    for(int i=0;i<800;++i){Z n=g()%15,k=g()%7;std::vector<S> bag(n,S(k,'a'));for(auto& s:bag)for(auto& c:s)c=char(g()%255);std::vector<Z> want(n);std::iota(want.begin(),want.end(),Z{});std::stable_sort(want.begin(),want.end(),[&](Z a,Z b){for(Z j=0;j<k;++j){auto x=static_cast<unsigned char>(bag[a][j]),y=static_cast<unsigned char>(bag[b][j]);if(x!=y)return (j%2?x>y:x<y);}return false;});assert(order_words_alternating_byte_collation(bag)==want);++checks;}
}
static void choices(){std::set<S> made{""};for(char c='a';c<='f';++c){auto old=made;for(auto& s:old)if(s.size()==Z(c-'a')){made.insert(s+c);made.insert(c+s);}}
    words("abcd",5,[&](S w){auto x=alphabetical_deque_build_sides(w);assert(bool(x)==made.contains(w));if(x){S got;for(Z i=0;i<x->size();++i)if((*x)[i]=='L')got=char('a'+i)+got;else got+=char('a'+i);assert(got==w);}++checks;});
    std::map<std::vector<int>,S> examples;words("abc",7,[&](S s){std::vector<int> trace;std::map<char,int> f;for(char c:s)trace.push_back(f[c]++);if(!examples.contains(trace)||s<examples[trace])examples[trace]=s;});
    for(auto& [a,w]:examples){assert(least_word_with_prior_letter_counts(a,"abc")==w);++checks;}std::mt19937 g(441);for(int i=0;i<1220;++i){std::vector<int>a(g()%8);for(auto& x:a)x=int(g()%5);assert(bool(least_word_with_prior_letter_counts(a,"abc"))==examples.contains(a));++checks;}
    words("ABC",6,[](S s){for(Z k=1;k<=std::max<Z>(1,s.size());++k){int best=99;std::set<unsigned> masks;auto dfs=[&](auto&&self,Z p,unsigned m)->void{if(p==s.size()){int n=std::popcount(m);if(n<best){best=n;masks.clear();}if(n==best)masks.insert(m);return;}for(auto r=p+1;r<=std::min(s.size(),p+k);++r)self(self,r,m|(1u<<(s[r-1]-'A')));};dfs(dfs,0,0);auto got=minimum_word_ending_alphabet_for_bounded_pieces(s,3,k);assert(masks.contains(got));++checks;}});
    words("01",6,[](S s){words("01",3,[&](S pat){if(pat.empty())return;int n=int(s.size()),m=int(pat.size());std::vector<int> best(std::max(0,n-m+1)+1,99);for(int mask=0;mask<(1<<n);++mask){auto w=s;for(int i=0;i<n;++i)if(mask>>i&1)w[i]=w[i]=='0'?'1':'0';int cnt=0;for(int i=0;i+m<=n;++i)cnt+=w.compare(i,m,pat)==0;best[cnt]=std::min(best[cnt],std::popcount(unsigned(mask)));}for(auto& x:best)if(x==99)x=-1;assert(minimum_bit_flips_by_exact_literal_count(s,pat)==best);++checks;});});
}
int main(){edits();formatting();choices();std::cout<<checks<<" independent checks\n";}
