#include "../daily/string/GreedyPartitionAndMirrorPrograms.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void small(){
    words("abc",6,[](S s){auto greedy=[](const S& a,int k){std::size_t cnt=0;std::set<char> letters;for(char c:a){if(letters.empty()||(!letters.count(c)&&letters.size()==std::size_t(k))){++cnt;letters.clear();}letters.insert(c);}return cnt;};
        for(int k=1;k<=4;++k){auto val=greedy(s,k);for(std::size_t i=0;i<s.size();++i)for(char c:{'a','b','c','d'}){auto t=s;t[i]=c;val=std::max(val,greedy(t,k));}
            auto p=maximize_greedy_alphabet_pieces_after_one_edit(s,k);auto t=s;if(p.edit)t.at(p.edit->first)=p.edit->second;assert(p.pieces==val&&greedy(t,k)==val);++checks;}});
    words("01",8,[](S s){for(std::size_t k=0;k<=4;++k){BinaryMinorityWindowCountIndex idx(s,k);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){U count=0;
        for(auto i=l;i<r;++i){std::array<std::size_t,2> n{};for(auto j=i;j<r;++j){++n[s[j]-'0'];count+=std::min(n[0],n[1])<=k;}}
        assert(idx.count(l,r)==count);++checks;}}});
    words("azy",3,[](S s){std::set<S> frontier{s},visited{s};for(std::size_t k=0;k<=3;++k){auto p=least_word_with_local_cyclic_budget(s,k);assert(p.word==*visited.begin()&&p.used<=k);std::set<S> next;
        for(auto& w:frontier)for(std::size_t i=0;i<s.size();++i)for(int sg:{-1,1}){auto t=w;t[i]=char('a'+(t[i]-'a'+sg+26)%26);if(visited.insert(t).second)next.insert(t);}
        ++checks;frontier=std::move(next);}});
    std::mt19937 rng(372);for(int z=0;z<150;++z){std::array<U,26> a{},b{};U d[26][26];
        for(int i=0;i<26;++i)for(int j=0;j<26;++j)d[i][j]=i==j?0:1000000;
        for(int i=0;i<26;++i){d[i][(i+1)%26]=a[i]=rng()%70;d[i][(i+25)%26]=b[i]=rng()%70;}
        for(int k=0;k<26;++k)for(int i=0;i<26;++i)for(int j=0;j<26;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        S s,t;U cost=0;for(int j=0;j<30;++j){auto x=rng()%26,y=rng()%26;s+=char('a'+x);t+=char('a'+y);cost+=d[x][y];}assert(minimum_directional_letter_walk_cost(s,t,a,b)==cost);++checks;}
    for(std::size_t z=1;z<=4;++z)for(std::size_t o=1;o<=4;++o){std::set<S> seen{""};W q{""};for(std::size_t i=0;i<q.size();++i)for(auto& blk:W{S(z,'0'),S(o,'1')})if(q[i].size()+blk.size()<=9){auto t=q[i]+blk;if(seen.insert(t).second)q.push_back(t);}
        for(std::size_t l=0;l<=9;++l)for(std::size_t r=l;r<=9;++r){U count=0;for(auto& w:seen)count+=l<=w.size()&&w.size()<=r;assert(count_two_uniform_append_words(l,r,z,o,7)==count%7);++checks;}}
    words("019",7,[](S s){for(std::size_t k=2;k<=4;++k){auto t=s;while(t.size()>k){S w;for(std::size_t i=0;i<t.size();i+=k){auto part=t.substr(i,k);unsigned n=0;for(char c:part)n+=c-'0';w+=std::to_string(n);}t=w;}
        assert(reduce_decimal_digit_sum_blocks(s,k)==t);++checks;}});
}
static void edits(){
    words("abcz",6,[](S s){std::set<S> all{s};W q{s};for(std::size_t i=0;i<q.size();++i)for(std::size_t j=1;j<q[i].size();++j){auto a=q[i][j],b=q[i][j-1];int diff=std::max(a,b)-std::min(a,b);
        if(diff==1||diff==25){auto t=q[i];t.erase(j-1,2);if(all.insert(t).second)q.push_back(t);}}assert(least_word_after_neighbor_letter_pair_removals(s)==*all.begin());++checks;});
    W bank;words("ab",4,[&](S s){bank.push_back(s);});for(auto& a:bank)for(auto& b:bank){std::size_t best=0;for(std::size_t i=0;i<=a.size();++i)for(std::size_t j=i;j<=a.size();++j){
        for(std::size_t u=0;u<=b.size();++u)for(std::size_t v=u;v<=b.size();++v){auto w=a.substr(i,j-i)+b.substr(u,v-u);if(std::equal(w.begin(),w.end(),w.rbegin()))best=std::max(best,w.size());}}
        assert(longest_palindrome_by_two_contiguous_factors(a,b)==best);++checks;}
    W pat;words("ab",3,[&](S s){if(s.size())pat.push_back(s);});words("TF",4,[&](S mask){for(auto& p:pat){std::optional<S> ans;auto n=mask.size()+p.size()-1;
        words("abc",int(n),[&](S w){if(w.size()!=n)return;bool good=true;for(std::size_t j=0;j<mask.size();++j)if((w.substr(j,p.size())==p)!=(mask[j]=='T'))good=false;
            if(good&&(!ans||w<*ans))ans=w;});assert(least_word_for_exact_literal_window_mask(mask,p)==ans);++checks;}});
    for(int A=0;A<5;++A)for(int B=0;B<5;++B)for(int C=0;C<5;++C){using V=std::array<int,3>;V from{A,B,C};std::map<V,std::size_t> d{{from,0}};std::vector<V> q{from};std::size_t best=0;
        for(std::size_t h=0;h<q.size();++h){auto x=q[h];std::set<int> pos;for(int v:x)if(v)pos.insert(v);if(pos.size()<=1){best=d[x];break;}
            auto add=[&](V y){if(d.emplace(y,d[x]+1).second)q.push_back(y);};for(int j=0;j<3;++j){auto y=x;if(x[j]){--y[j];add(y);if(j<2){++y[j+1];add(y);}}
                if(x[j]<8){y=x;++y[j];add(y);}}}
        S s(A,'a');s+=S(B,'b')+S(C,'c');auto p=equalize_frequencies_by_deleting_adding_or_promoting(s);assert(p.cost==best);std::set<std::size_t> pos;for(auto x:p.target)if(x)pos.insert(x);assert(pos.size()<=1);++checks;}
}
int main(){small();edits();std::cout<<checks<<" independent comparisons\n";}
