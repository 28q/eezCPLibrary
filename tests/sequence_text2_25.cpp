#include "../daily/string/WordProgramEditPlans.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void program(){
    std::mt19937 rng(382);for(int z=0;z<500;++z){W all;for(unsigned i=0;i<3;++i){S s;for(unsigned n=rng()%7;n--;)s+=char('0'+rng()%2);all.push_back(s);}auto seed=all;std::vector<std::pair<std::size_t,std::size_t>> q;std::vector<unsigned> answer;
        for(int j=0;j<8;++j){auto a=rng()%all.size(),b=rng()%all.size();q.emplace_back(a,b);all.push_back(all[a]+all[b]);unsigned k=0;for(unsigned m=1;;++m){std::set<S> hits;auto& s=all.back();
                for(std::size_t i=0;i+m<=s.size();++i)hits.insert(s.substr(i,m));
                if(hits.size()!=(std::size_t{1}<<m))break;
                k=m;}answer.push_back(k);}assert(binary_factor_universality_of_concats(seed,q)==answer);++checks;}
    W goals;words("ab",4,[&](S s){goals.push_back(s);});words("ab.",7,[&](S s){std::map<S,std::size_t> all;for(unsigned m=0;m<(1u<<s.size());++m){S w;bool ok=true;
        for(std::size_t i=0;i<s.size();++i)if(m>>i&1){if(s[i]!='.')w+=s[i];else if(w.empty()){ok=false;break;}else w.pop_back();}
        if(ok){auto v=s.size()-std::popcount(m);auto [it,ins]=all.emplace(w,v);if(!ins)it->second=std::min(it->second,v);}}
        for(auto& t:goals){auto p=minimum_skipped_keys_for_stack_output(s,t);assert(bool(p)==bool(all.count(t)));if(p)assert(*p==all[t]);++checks;}});
    words("ab",6,[&](S s){std::map<S,unsigned> count;auto rec=[&](auto&& self,std::size_t i,S w)->void{for(std::size_t p=0;p<=w.size();++p)++count[w.substr(0,p)];
        if(i<s.size()){self(self,i+1,s[i]+w);self(self,i+1,w+s[i]);}};rec(rec,0,"");for(auto& t:goals){assert(count_deque_builds_with_prefix(s,t,13)==count[t]%13);++checks;}});
    for(int z=0;z<1500;++z){S s;for(int i=0,n=int(rng()%15);i<n;++i)s+=char('a'+rng()%2);W dict;for(int i=0,n=int(rng()%12);i<n;++i)dict.push_back(goals[1+rng()%(goals.size()-1)]);
        std::vector<U> score(s.size()+1);for(auto& a:dict)for(auto& b:dict)for(std::size_t j=0;j+a.size()+b.size()<=s.size();++j)score[j+a.size()]+=s.compare(j,a.size()+b.size(),a+b)==0;
        assert(dictionary_pair_counts_by_seam(s,dict)==score);++checks;}
    for(int z=0;z<200;++z){S s;for(int i=0,n=int(rng()%9);i<n;++i)s+=char('a'+rng()%3);ThreeSubsequenceDisjointEditor ed(s,{3,3,3});std::array<S,3> w;
        for(int j=0;j<35;++j){auto c=rng()%3;bool got;if(w[c].empty()||(w[c].size()<3&&rng()%2)){char a=char('a'+rng()%3);got=ed.push(c,a);w[c]+=a;}else{got=ed.pop(c);w[c].pop_back();}
            std::array<std::size_t,3> take{};auto rec=[&](auto&& self,std::size_t i)->bool{if(i==s.size()){for(int h=0;h<3;++h)if(take[h]!=w[h].size())return false;return true;}if(self(self,i+1))return true;
                for(int h=0;h<3;++h)if(take[h]<w[h].size()&&w[h][take[h]]==s[i]){++take[h];bool ok=self(self,i+1);--take[h];if(ok)return true;}
                return false;};
            assert(got==rec(rec,0));++checks;}}
}
static void numeric(){
    for(std::size_t n=0;n<=12;++n){std::vector<U> best(n+1);for(unsigned m=0;m<(1u<<n);++m){U c=0;for(std::size_t l=0;l<n;++l){bool yes=false;for(std::size_t r=l;r<n;++r){yes|=bool(m>>r&1);c+=yes;}}best[std::popcount(m)]=std::max(best[std::popcount(m)],c);}
        for(std::size_t k=0;k<=n;++k){auto v=maximize_windows_containing_one(n,k);assert(v&&v->count==best[k]&&count_maximum_windows_containing_one(n,k)==best[k]&&std::count(v->word.begin(),v->word.end(),'1')==std::ptrdiff_t(k));++checks;}}
    bool threw=false;try{(void)count_maximum_windows_containing_one(100000000000ULL,1);}catch(const std::overflow_error&){threw=true;}assert(threw);
    words("abc",6,[&](S s){if(s.empty())return;auto rec=[&](auto&& self,std::size_t l,std::size_t r)->std::set<int>{if(r-l==1)return {1<<(s[l]-'a')};
            std::set<int> result;for(std::size_t i=l+1;i<r;++i)for(auto a:self(self,l,i))for(auto b:self(self,i,r))result.insert(b-a);return result;};
        auto values=rec(rec,0,s.size());for(int t=-26;t<=26;++t){auto p=poman_parenthesization_signs(s,t);assert(bool(p)==bool(values.count(t)));if(p){int sum=0;for(std::size_t i=0;i<s.size();++i)sum+=(*p)[i]*(1<<(s[i]-'a'));assert(sum==t);}++checks;}});
    words("abc",8,[&](S s){OneShotPairDeletionSuffixIndex idx(s);for(std::size_t l=0;l<=s.size();++l){auto t=s.substr(l),opt=t;auto rec=[&](auto&& self,std::size_t i,S w)->void{
                if(i==t.size()){opt=std::min(opt,w);return;}self(self,i+1,w+t[i]);if(i+1<t.size()&&t[i]==t[i+1])self(self,i+2,w);};rec(rec,0,"");
            assert(idx.length(l)==opt.size()&&idx.prefix(l,s.size())==opt&&idx.last_two(l)==opt.substr(opt.size()>2?opt.size()-2:0));++checks;}});
    words("abc",6,[&](S s){S w=s;std::sort(w.begin(),w.end());U best=0;auto count=[](const S& v){U n=0;for(std::size_t i=0;i<v.size();++i)for(std::size_t j=i+1;j<=v.size();++j){auto x=v.substr(i,j-i);n+=std::equal(x.begin(),x.end(),x.rbegin());}return n;};
        do{best=std::max(best,count(w));}while(std::next_permutation(w.begin(),w.end()));auto p=maximize_palindromic_factors_in_bag(s);assert(p.first==best&&count(p.second)==best);++checks;});
    words("abc",5,[&](S s){std::map<S,std::size_t> d{{s,0}};W q{s};for(std::size_t h=0;h<q.size();++h){auto x=q[h];for(std::size_t l=0;l<x.size();++l)for(std::size_t r=l+2;r<=x.size();++r){
                auto y=x;std::rotate(y.begin()+l,y.begin()+r-1,y.begin()+r);if(d.emplace(y,d[x]+1).second)q.push_back(y);}}
        for(auto& [y,c]:d){assert(minimum_right_rotations_to_word(s,y)==c);++checks;}});
}
int main(){program();numeric();std::cout<<checks<<" independent comparisons\n";}
