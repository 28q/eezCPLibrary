#include "../daily/string/DictionarySpellingOperations.hpp"
#include "../daily/string/WordAssemblyPuzzles.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using S=std::string;using Z=std::size_t;using VS=std::vector<S>;
VS words(unsigned hi,S a="ab"){VS v{""},cur{""};while(hi--){VS next;for(auto&s:cur)for(char c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return v;}
std::vector<std::string_view> views(const VS& v){return {v.begin(),v.end()};}
bool edge(std::string_view x,std::string_view y){if(x.size()+1!=y.size())return false;for(Z i=0;i<y.size();i++)if(S(y.substr(0,i))+S(y.substr(i+1))==x)return true;return false;}
int main(){
 Z checks=0;std::mt19937 rng(77818);VS pool{"a","b","aa","ab","ba","bb"};
 for(unsigned m=0;m<64;m++){VS d;for(unsigned j=0;j<6;j++)if(m>>j&1)d.push_back(pool[j]);auto v=views(d);
    for(auto&q:words(5)){
        std::set<unsigned> covers;VS pieces;for(auto&s:d){for(Z k=1;k<=s.size();++k)pieces.push_back(s.substr(0,k));for(Z i=0;i+s.size()<=q.size();i++)if(q.substr(i,s.size())==s)covers.insert(((1u<<s.size())-1)<<i);}
        std::vector<Z> dist(1u<<q.size(),999);dist[0]=0;for(unsigned a=0;a<dist.size();a++)for(auto b:covers)dist[a|b]=std::min(dist[a|b],dist[a]+1);auto w=overlap_word_cover(v,q);
        assert(bool(w)==(dist.back()!=999));if(w){assert(w->size()==dist.back());unsigned bits=0;for(auto z:*w){assert(q.substr(z.begin,z.end-z.begin)==v[z.word]);bits|=((1u<<(z.end-z.begin))-1)<<z.begin;}assert(bits+1==dist.size());}++checks;
        std::vector<Z> best(q.size()+1,999);best[0]=0;for(Z i=0;i<q.size();i++)for(S s:pieces)if(q.substr(i,s.size())==s)best[i+s.size()]=std::min(best[i+s.size()],best[i]+1);
        auto p=dictionary_prefix_pieces(v,q);assert(bool(p)==(best.back()!=999));if(p){assert(p->size()==best.back());S t;for(auto z:*p){assert(z.begin==t.size());t+=v[z.word].substr(0,z.end-z.begin);}assert(t==q);}++checks;
    }
 }
 for(unsigned rep=0;rep<900;++rep){auto n=rng()%6,c=rng()%6;VS grid(n,S(c,'a'));for(auto&s:grid)for(char&x:s)x=char('a'+rng()%2);auto v=views(grid);
    Z best=n?c:0;for(unsigned mask=0;mask<(1u<<c);mask++){VS clipped(n);for(Z i=0;i<n;i++)for(Z j=0;j<c;j++)if(mask>>j&1)clipped[i]+=grid[i][j];if(std::is_sorted(clipped.begin(),clipped.end()))best=std::min(best,Z(c-std::popcount(mask)));}
    auto del=lexicographic_column_erases(v);assert(del.size()==best);++checks;
    for(auto&q:words(3)){std::uint64_t count=0;auto paths=[&](auto&& self,Z i,Z j)->void{if(j==q.size()){++count;return;}for(Z k=i;k<c;k++)for(const auto&s:grid)if(s[k]==q[j])self(self,k+1,j+1);};paths(paths,0,0);
        assert(column_word_spell_count(v,q,UINT64_MAX)==count);assert(column_word_spell_count(v,q,7)==count%7);checks+=2;}
 }
 {VS vocab=words(3);for(unsigned rep=0;rep<750;rep++){VS d;for(unsigned i=0;i<5;i++)d.push_back(vocab[rng()%vocab.size()]);auto v=views(d);
    std::vector<int> group;for(Z i=0;i<v.size();i++)group.push_back(int(rng()%3));Z longest=0;
    std::vector<Z> perm(d.size());std::iota(perm.begin(),perm.end(),0);
    do{Z len=1;for(Z i=1;i<perm.size()&&edge(d[perm[i-1]],d[perm[i]]);i++)++len;longest=std::max(longest,len);}while(std::next_permutation(perm.begin(),perm.end()));
    auto w=dictionary_insertion_chain(v);assert(w.size()==longest);for(Z i=1;i<w.size();i++)assert(edge(d[w[i-1]],d[w[i]]));++checks;
    auto ok=[&](Z a,Z b){if(group[a]==group[b]||d[a].size()!=d[b].size())return false;Z diff=0;for(Z j=0;j<d[a].size();j++)diff+=d[a][j]!=d[b][j];return diff==1;};
    Z best=0;for(unsigned mask=0;mask<(1u<<v.size());mask++){std::optional<Z> last;bool valid=true;Z cnt=0;for(Z i=0;i<v.size();i++)if(mask>>i&1){if(last&&!ok(*last,i))valid=false;last=i;++cnt;}if(valid)best=std::max(best,cnt);}
    auto chain=grouped_one_letter_chain(v,group);assert(chain.size()==best);for(Z j=1;j<chain.size();j++)assert(chain[j-1]<chain[j]&&ok(chain[j-1],chain[j]));++checks;
 }}
 for(unsigned rep=0;rep<400;rep++){auto n=rng()%5;VS d;for(unsigned j=0;j<3;j++){S s(n,'a');for(char&c:s)c=char('a'+rng()%2);d.push_back(s);}auto v=views(d);bool ok=false;
    std::vector<Z> rows;auto go=[&](auto&& self)->void{if(rows.size()==n){for(Z i=0;i<n;i++)for(Z j=0;j<n;j++)if(d[rows[i]][j]!=d[rows[j]][i])return;ok=true;return;}for(Z i=0;i<d.size();i++){rows.push_back(i);self(self);rows.pop_back();}};go(go);
    auto w=dictionary_word_square(n,v);assert((w.status==WordSearchStatus::found)==ok);if(ok)for(Z i=0;i<n;i++)for(Z j=0;j<n;j++)assert(v[w.rows[i]][j]==v[w.rows[j]][i]);++checks;
 }
 auto drop=[](S s){for(;;){bool changed=false;for(Z l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;if(r-l>=3){s.erase(l,r-l);changed=true;break;}l=r;}if(!changed)return s;}};
 for(auto& b:words(5))if(drop(b)==b)for(auto&h:words(3)){
    auto go=[&](auto&& self,S s,S hand)->Z{if(s.empty())return 0;Z best=999;for(Z i=0;i<=s.size();++i)for(Z j=0;j<hand.size();++j){auto t=s,k=hand;t.insert(i,1,k[j]);k.erase(j,1);best=std::min(best,1+self(self,drop(t),k));}return best;};
    auto best=go(go,b,h);auto w=zuma_hand_clear(b,h);assert((w.status==WordSearchStatus::found)==(best<999));if(best<999){assert(w.moves.size()==best);S s=b,stock=h;for(auto m:w.moves){auto i=stock.find(m.byte);assert(i!=S::npos);stock.erase(i,1);s.insert(m.before,1,m.byte);s=drop(s);}assert(s.empty());}++checks;
 }
 for(unsigned rep=0;rep<1000;rep++){VS d;for(Z i=0;i<rng()%7;++i)d.push_back(pool[rng()%pool.size()]);auto v=views(d);
    std::set<S> states{""};for(auto&s:d){std::set<S> next;for(auto&t:states){next.insert(t+s.substr(!t.empty()&&t.back()==s.front()));
        next.insert(s+t.substr(!t.empty()&&t.front()==s.back()));}states=std::move(next);}
    Z best=9999;for(auto&s:states)best=std::min(best,s.size());assert(boundary_fusion_length(v)==best);++checks;
 }
 for(unsigned rep=0;rep<600;rep++){VS d;for(unsigned j=0;j<3;j++)d.push_back(pool[rng()%pool.size()]);auto v=views(d);
    S s;for(unsigned i=0;i<rng()%8;i++)s+=char('a'+rng()%2);auto w=recover_pivot_word_bag(s,v);unsigned sol=0;std::vector<Z> expected;
    for(Z a=0;a<=s.size();a++)for(Z b=0;b<=s.size();b++)for(Z c=0;c<=s.size();c++){
       std::vector<Z>cnt{a,b,c};Z aa=0,bb=0;for(Z j=0;j<3;j++){auto x=std::count(d[j].begin(),d[j].end(),'a');aa+=x*cnt[j];bb+=(d[j].size()-x)*cnt[j];}
       auto x=Z(std::count(s.begin(),s.end(),'a'));if(aa==x&&bb==s.size()-x){++sol;expected=cnt;}}
    if(w.status==WordBagStatus::recovered)assert(sol==1&&w.count==expected);
    if(w.status==WordBagStatus::impossible)assert(sol==0);
    ++checks;
 }
 assert(dictionary_word_square(1,std::array<std::string_view,1>{"a"},0).status==WordSearchStatus::limit);
 assert(zuma_hand_clear("a","ab",0).status==WordSearchStatus::limit);
 std::cout<<checks<<" independently checked cases passed\n";
}
