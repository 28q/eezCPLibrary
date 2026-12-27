#include "../daily/string/LetterFrequencyEditProfiles.hpp"
#include <cassert>
#include <bit>
#include <functional>
#include <iostream>
#include <map>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool balanced(S s){std::map<char,int> f;for(char c:s)++f[c];for(auto [c,v]:f)if(v!=f.begin()->second)return false;return true;}
static void common(){
    words("abc",7,[](S s){std::optional<std::size_t> best;for(std::size_t l=0;l<s.size();++l){std::map<char,std::size_t> f;
        for(std::size_t r=l;r<s.size();++r){++f[s[r]];for(auto [a,v]:f)for(auto [b,w]:f)if(a!=b&&v>=w)best=std::max(best.value_or(0),v-w);}}
        auto b=maximum_two_present_letter_gap(s);assert(bool(b)==bool(best));if(b){auto t=s.substr(b->l,b->r-b->l);assert(b->gap==best&&t.find(b->rare)!=t.npos&&t.find(b->frequent)!=t.npos
            &&std::count(t.begin(),t.end(),b->frequent)-std::count(t.begin(),t.end(),b->rare)==std::ptrdiff_t(b->gap));}++checks;
        auto p=first_each_letter_erasure_rounds(s);std::vector<std::size_t> rounds(s.size());S cur=s,last;std::size_t round=0;std::vector<std::size_t> src;for(std::size_t i=0;i<s.size();++i)src.push_back(i);
        while(!cur.empty()){++round;last=cur;S rem;std::set<char> seen;std::vector<std::size_t> next;for(std::size_t i=0;i<cur.size();++i){if(seen.insert(cur[i]).second)rounds[src[i]]=round;else{rem+=cur[i];next.push_back(src[i]);}}cur=rem;src=next;}
        assert(p.final_nonempty==last&&p.deleted_in==rounds&&p.rounds==round);++checks;
        std::size_t count=s.size();for(unsigned mask=0;mask<(1u<<s.size());++mask){std::size_t l=0,k=0;bool ok=true;for(std::size_t i=0;i<s.size();++i)if((mask>>i&1)||i+1==s.size()){
                ok&=balanced(s.substr(l,i+1-l));l=i+1;++k;}
            if(ok)count=std::min(count,k);}
        auto parts=minimum_uniform_frequency_parts(s);assert(parts.size()==count);std::size_t end=0;for(auto [l,r]:parts){assert(l==end&&r>l&&balanced(s.substr(l,r-l)));end=r;}assert(end==s.size());++checks;});
    for(std::size_t a=0;a<5;++a)for(std::size_t b=0;b<5;++b)for(std::size_t c=0;c<5;++c){std::size_t best=0;
        auto rec=[&](auto&& self,std::size_t x,std::size_t y,std::size_t z,S w)->void{if(w.find("AAA")!=w.npos||w.find("BBB")!=w.npos)return;best=std::max(best,w.size());
            if(x)self(self,x-1,y,z,w+"AA");
            if(y)self(self,x,y-1,z,w+"BB");
            if(z)self(self,x,y,z-1,w+"AB");};rec(rec,a,b,c,"");auto p=longest_triple_free_block_word(a,b,c);
        assert(p.word.size()==best&&p.aa<=a&&p.bb<=b&&p.ab<=c&&p.word.find("AAA")==S::npos&&p.word.find("BBB")==S::npos);++checks;}
    words("ab",6,[](S s){RevertByBlockChopIndex idx(s);for(std::size_t k=1;k<=s.size();++k){W tails;words("ab",int(k),[&](S x){if(x.size()==k)tails.push_back(x);});std::set<S> q{s};std::size_t d=0;
            do{std::set<S> next;for(auto& w:q)for(auto& x:tails)next.insert(w.substr(k)+x);q=std::move(next);++d;}while(!q.count(s));assert(idx.minimum(k)==d);++checks;
            if(s.size()%k)continue;
            std::map<S,int> freq;for(std::size_t i=0;i<s.size();i+=k)++freq[s.substr(i,k)];
            std::size_t min_cost=s.size()/k;for(auto& [w,n]:freq)min_cost=std::min(min_cost,s.size()/k-std::size_t(n));auto p=minimum_aligned_copies_to_periodic(s,k);assert(p.overwrite.size()==min_cost);
            S w=s;for(auto i:p.overwrite)w.replace(i*k,k,s,p.source*k,k);for(std::size_t i=k;i<s.size();++i)assert(w[i]==w[i-k]);++checks;}});
}
static void advanced(){
    W bank;words("ab",3,[&](S s){bank.push_back(s);});words("ab",5,[&](S s){for(auto& t:bank)for(unsigned m=0;m<(1u<<s.size());++m){std::vector<std::size_t> a;for(std::size_t i=0;i<s.size();++i)if((m>>i)&1)a.push_back(i);
            std::optional<std::size_t> opt;for(unsigned u=m;;u=(u-1)&m){std::size_t j=0;for(std::size_t i=0;i<s.size();++i)if(!(u>>i&1)&&j<t.size()&&s[i]==t[j])++j;if(j==t.size())opt=std::max(opt.value_or(0),std::size_t(std::popcount(u)));if(!u)break;}
            assert(maximum_removable_designated_letters(s,t,a)==opt);++checks;}});
    words("abc",7,[](S s){std::set<S> all;for(unsigned u=0;u<(1u<<s.size());++u){S t;for(std::size_t i=0;i<s.size();++i)if(u>>i&1)t+=s[i];
            auto shape=[](S x){x.erase(std::unique(x.begin(),x.end()),x.end());return x;};if(shape(t)!=shape(s))continue;
            std::vector<int> real,req;for(auto pair:{std::pair{&real,&s},std::pair{&req,&t}}){char last=0;for(char c:*pair.second){if(c!=last)pair.first->push_back(0);++pair.first->back();last=c;}}
            bool ok=true;for(std::size_t i=0;i<real.size();++i)ok&=req[i]<=real[i];if(ok)all.insert(t);}
        for(std::size_t k=0;k<=s.size()+1;++k){auto total=std::count_if(all.begin(),all.end(),[&](auto& x){return x.size()>=k;});assert(count_long_press_sources_with_length_floor(s,k,7)==total%7);++checks;}});
    words("azby",7,[](S s){std::vector<bool> used(s.size());U total=0;std::vector<std::pair<std::size_t,std::size_t>> pairs;for(std::size_t i=0;i<s.size();++i)for(auto j=i;j-- >0;)if(!used[j]&&s[j]-'a'=='z'-s[i]){
                total+=i-j;pairs.emplace_back(j,i);used[i]=used[j]=true;break;}
        auto p=pair_with_latest_unmarked_mirror(s);assert(p.pairs==pairs&&p.score==total);++checks;});
    for(auto& s:W{"??","?a?","zz??","?b?cz","abcdefghijklmnopqrstuvwxyza??","abc",""}){auto best=std::make_pair(std::size_t(-1),S{});
        auto rec=[&](auto&& self,S w)->void{auto i=w.find('?');if(i==w.npos){std::size_t score=0;for(std::size_t j=0;j<w.size();++j)for(std::size_t k=0;k<j;++k)score+=w[j]==w[k];best=std::min(best,std::make_pair(score,w));return;}for(char c='a';c<='z';++c){w[i]=c;self(self,w);}};
        rec(rec,s);assert(least_filling_with_minimum_equal_pairs(s)==best.second);++checks;}
}
int main(){common();advanced();std::cout<<checks<<" independent comparisons\n";}
