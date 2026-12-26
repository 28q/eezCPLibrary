#include "../daily/string/WordPrefixesAndCopyEdits.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void deletion(){
    words("abc",7,[](auto s){S tape,cur=s;while(!cur.empty()){tape+=cur;std::optional<S> best;for(std::size_t i=0;i<cur.size();++i){auto x=cur;x.erase(i,1);if(!best||x<*best)best=x;}cur=*best;}
        for(std::size_t j=0;j<=tape.size();++j){auto c=nested_least_deletions_tape_letter(s,j);assert(c==(j==tape.size()?std::nullopt:std::optional{tape[j]}));++tests;}});
    std::mt19937 rng(894);for(int z=0;z<1400;++z){S s;for(unsigned i=0,n=rng()%10;i<n;++i)s+=char('0'+rng()%2);
        std::set<S> result;std::vector<std::pair<std::size_t,std::size_t>> q;for(unsigned j=0;j<20;++j){auto l=rng()%(s.size()+1),r=rng()%(s.size()+1);if(l>r)std::swap(l,r);
            q.emplace_back(l,r);auto w=s;std::sort(w.begin()+l,w.begin()+r);result.insert(w);}assert(distinct_independently_sorted_binary_intervals(s,q)==result.size());++tests;}
    words("ab",6,[](auto s){TemporaryPrefixExtensionIndex idx(s);words("ab",5,[&](auto q){auto w=s+q;auto p=idx.after(q);for(std::size_t j=0;j<q.size();++j){
        std::size_t end=s.size()+j+1,k=end;while(k){--k;if(w.substr(0,k)==w.substr(end-k,k))break;}assert(p[j]==k);}++tests;});});
    words("ab",6,[](auto s){std::vector<MultiplicityWindowRequest> q;words("ab",3,[&](auto p){if(!p.empty())for(unsigned k=0;k<4;++k)q.push_back({p,k});});
        auto got=minimum_windows_by_pattern_multiplicity(s,q);for(std::size_t i=0;i<q.size();++i){std::optional<std::pair<std::size_t,std::size_t>> want;auto& p=q[i].pattern;
            for(std::size_t w=0;w<=s.size()&&!want;++w)for(std::size_t l=0;l+w<=s.size();++l){std::size_t count=0;
                for(std::size_t j=l;j+p.size()<=l+w;++j)count+=s.substr(j,p.size())==p;
                if(count>=q[i].copies){want={l,l+w};break;}}
            assert(want==got[i]);++tests;}});
}
static void optimum(){
    std::mt19937 rng(897);for(int z=0;z<1850;++z){unsigned n=rng()%8;S source(n,'a'),dest(n,'a');for(char& c:source)c=char('a'+rng()%4);for(char& c:dest)c=char('a'+rng()%4);
        std::sort(dest.begin(),dest.end());std::array<std::size_t,256> counts{};for(unsigned char c:dest)++counts[c];std::size_t best=n+1;S plan;
        do{std::size_t d=0;for(unsigned j=0;j<n;++j)d+=source[j]!=dest[j];if(d<best){best=d;plan=dest;}}while(std::next_permutation(dest.begin(),dest.end()));
        auto p=least_word_with_target_histogram(source,counts);assert(p.changes==best&&p.word==plan);++tests;}
    words("abc",5,[](auto s){TernaryNoPalindromeReplacementIndex idx(s);
        for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){std::size_t best=r-l;words("abc",int(r-l),[&](auto t){if(t.size()!=r-l)return;std::size_t d=0;
            for(std::size_t j=0;j<t.size();++j){if(j&&t[j]==t[j-1])return;if(j>=2&&t[j]==t[j-2])return;d+=t[j]!=s[l+j];}best=std::min(best,d);});assert(idx.minimum(l,r)==best);++tests;}});
    words("abcd",5,[](auto s){std::set<S> all{s},front{s};for(std::size_t k=0;k<=3;++k){auto p=minimum_word_with_global_letter_demotions(s,k);assert(p.result==*all.begin());auto w=s;
        for(char c:p.operation_letters){assert(w.find(c)!=w.npos);for(char& x:w)if(x==c)x=c=='a'?'z':char(c-1);}assert(w==p.result&&p.operation_letters.size()<=k);
        std::set<S> next;for(auto& b:front)for(char c:b){auto x=b;for(char& d:x)if(d==c)d=c=='a'?'z':char(c-1);if(all.insert(x).second)next.insert(x);}front=std::move(next);++tests;}});
}
static void merge(){
    words("ab",4,[](auto a){words("ab",4,[&](auto b){U count=0;for(std::size_t l=0;l<a.size();++l)for(std::size_t r=l+1;r<=a.size();++r){
        for(std::size_t x=0;x<b.size();++x)for(std::size_t y=x+1;y<=b.size();++y){auto go=[&](auto&& self,std::size_t i,std::size_t j,char last)->void{
            if(i==r&&j==y){++count;return;}if(i<r&&a[i]!=last)self(self,i+1,j,a[i]);if(j<y&&b[j]!=last)self(self,i,j+1,b[j]);};go(go,l,x,'!');}}
        assert(chaotic_substring_interleaving_count(a,b,31)==count%31);++tests;});});
    words("abc",4,[](auto s){S alphabet(s);std::sort(alphabet.begin(),alphabet.end());alphabet.erase(std::unique(alphabet.begin(),alphabet.end()),alphabet.end());
        for(unsigned k=0;k<=5;++k){std::optional<S> best;words(alphabet,int(k),[&](auto w){if(w.size()==k&&w>s&&(!best||w<*best))best=w;});assert(least_longer_rank_in_observed_alphabet(s,k)==best);++tests;}});
    std::mt19937 rng(239);W words0;words("abc",4,[&](auto s){words0.push_back(s);});
    for(int z=0;z<2500;++z){S src=words0[rng()%words0.size()];W dict;for(unsigned n=rng()%8;n--;)dict.push_back(words0[rng()%words0.size()]);
        std::optional<std::pair<std::size_t,std::size_t>> best;for(std::size_t i=0;i<dict.size();++i){for(unsigned m=0;m<(1u<<src.size());++m){S w;
            for(std::size_t j=0;j<src.size();++j)if(m>>j&1)w+=src[j];
            if(!dict[i].starts_with(w))continue;
            auto q=std::pair{src.size()+dict[i].size()-2*w.size(),i};if(!best||q<*best)best=q;}}
        auto p=nearest_by_deletion_and_right_appends(src,dict);assert(bool(best)==bool(p));if(p){assert(p->cost==best->first&&p->id==best->second);S w;for(auto j:p->kept)w+=src.at(j);assert(w+p->append==dict[p->id]);}++tests;}
}
int main(){deletion();optimum();merge();std::cout<<tests<<" independent comparisons\n";}
