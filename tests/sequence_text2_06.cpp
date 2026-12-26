#include "../daily/string/WordSupplyAndMatching.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;static std::size_t checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void dictionaries(){
    W all{"","a","b","ab","ba","aa","baa","abb"};
    for(auto& x:all)for(auto& y:all)for(auto& z:all){W dict{x,y,z};
        const auto t=minimum_suffix_word_tape(dict);std::size_t best=1000;
        for(unsigned mask=0;mask<8;++mask){W tape;std::size_t sum=0;for(unsigned j=0;j<3;++j)if(mask>>j&1){tape.push_back(dict[j]);sum+=dict[j].size()+1;}
            if(std::all_of(dict.begin(),dict.end(),[&](const S& s){return std::any_of(tape.begin(),tape.end(),[&](const S&w){return w.ends_with(s);});}))best=std::min(best,sum);}
        assert(t.tape.size()==best);for(std::size_t i=0;i<dict.size();++i){auto p=t.offsets[i],end=t.tape.find('#',p);assert(end!=t.tape.npos&&t.tape.substr(p,end-p)==dict[i]);}++checks;
        std::vector<std::pair<std::size_t,std::size_t>> pairs;for(std::size_t i=0;i<dict.size();++i)for(std::size_t j=0;j<dict.size();++j)if(i!=j&&pal(dict[i]+dict[j]))pairs.emplace_back(i,j);
        auto got=palindromic_ordered_join_pairs(dict);std::sort(got.begin(),got.end());assert(got==pairs);++checks;
        std::optional<S> target;for(auto&w:dict)if(!w.empty()){
            bool ok=true;for(std::size_t i=1;i<w.size();++i)ok&=std::find(dict.begin(),dict.end(),w.substr(0,i))!=dict.end();
            if(ok&&(!target||w.size()>target->size()||(w.size()==target->size()&&w<*target)))target=w;}
        assert(longest_prefix_buildable_word(dict)==target);++checks;
        dict.erase(std::remove(dict.begin(),dict.end(),""),dict.end());DictionaryRootShortener idx(dict);
        words("ab",5,[&](const S&s){S v=s;for(auto&w:dict)if(s.starts_with(w)&&v.size()>w.size())v=w;assert(v==idx.shorten(s));++checks;});
    }
}
static void rearrange(){
    words("abc",6,[](S s){
        std::array<S,5> best;std::sort(s.begin(),s.end());
        do{for(std::size_t i=0;i<=s.size();++i){auto t=s.substr(0,i);unsigned m=0,run=0;char prev=0;
            for(char c:t){run=c==prev?run+1:1;m=std::max(m,run);prev=c;}
            for(unsigned j=m;j<best.size();++j)best[j]=std::max(best[j],t);}}while(std::next_permutation(s.begin(),s.end()));
        for(std::size_t k=0;k<best.size();++k){assert(lexicographic_run_limited_supply(s,k)==best[k]);++checks;}
    });
    words("acd",8,[](const S&s){
        std::array<unsigned,26> dp{};char last=0;
        for(char c:s){std::array<unsigned,26> next;next.fill(100);
            for(char y='a';y<='z';++y){for(char x='a';x<='z';++x)if(!last||x+1<y||y+1<x)
                next[y-'a']=std::min(next[y-'a'],dp[x-'a']+(c!=y));}
            dp=next;last=c;}
        auto got=separate_almost_equal_neighbors(s);assert(got.word.size()==s.size()&&got.edits==*std::min_element(dp.begin(),dp.end()));unsigned dif=0;
        for(std::size_t i=0;i<s.size();++i){auto c=got.word[i];assert(c>='a'&&c<='z');if(i)assert(std::abs(c-got.word[i-1])>=2);dif+=c!=s[i];}assert(dif==got.edits);++checks;
        std::uint64_t best=0;for(std::size_t cut=1;cut<s.size();++cut){
            std::uint64_t l=0,r=0;
            for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();j+=2)if(pal(s.substr(i,j-i))){
                if(j<=cut)l=std::max(l,std::uint64_t(j-i));
                if(i>=cut)r=std::max(r,std::uint64_t(j-i));}
            best=std::max(best,l*r);}
        assert(best==max_product_two_odd_palindromes(s));++checks;
    });
}
static void names(){
    std::vector<W> bags{W{},W{"a"},W{"a","a"},W{"a","b","x"},W{"abc","c","bb"},W{"a","a","a","b"}};
    for(auto parts:bags)for(unsigned hi=1;hi<=9;++hi)for(unsigned lo=0;lo<=hi;++lo){
        std::set<S> possible;std::sort(parts.begin(),parts.end());
        do{if(parts.empty())continue;
            for(unsigned m=0;m<(1u<<hi);++m){S x;std::size_t j=0;for(unsigned bit=0;bit<hi&&j<parts.size();++bit){
                if((m>>bit)&1)x+='_';else x+=parts[j++];}
                bool valid=!x.empty()&&x.front()!='_'&&x.back()!='_'&&lo<=x.size()&&x.size()<=hi&&j==parts.size();
                if(valid){W chunks;for(std::size_t l=0;l<x.size();){auto r=x.find('_',l);if(r==S::npos)r=x.size();chunks.push_back(x.substr(l,r-l));l=x.find_first_not_of('_',r);if(l==S::npos)break;}
                    if(chunks==parts)possible.insert(x);}}
        }while(std::next_permutation(parts.begin(),parts.end()));
        for(int mode=0;mode<3;++mode){std::set<S> blocked;for(const auto&w:possible)if(mode==2||(mode==1&&w.size()%2))blocked.insert(w);
            auto got=unlisted_joined_username(parts,blocked,lo,hi);assert(bool(got)==(blocked.size()!=possible.size()));if(got)assert(possible.contains(*got)&&!blocked.contains(*got));++checks;}
    }
}
static void match(){
    std::mt19937 rng(86273);for(int rep=0;rep<16000;++rep){std::size_t n=rng()%9;S a(n,'a'),b=a;for(auto& c:a)c+=rng()%4;for(auto& c:b)c+=rng()%4;
        std::size_t k=rng()%5;
        auto score=[&](const S& chosen){
            std::uint64_t value=0;
            for(std::size_t l=0;l<n;++l){
                for(std::size_t r=l;r<n;++r){
                    bool ok=true;
                    for(std::size_t i=l;i<=r;++i){
                        if(a[i]!=b[i]&&chosen.find(a[i])==S::npos)ok=false;
                    }
                    value+=ok;
                }
            }
            return value;
        };
        std::uint64_t best=0;for(unsigned m=0;m<16;++m)if(std::size_t(std::popcount(m))<=k){
            S chars;for(unsigned j=0;j<4;++j)if(m>>j&1)chars+=char('a'+j);best=std::max(best,score(chars));}
        auto got=maximize_flexible_match_intervals(a,b,k);assert(got.intervals==best&&got.chosen.size()<=k&&score(got.chosen)==best);++checks;
        if(!n)continue;
        std::array<S,2>w{a,b};std::uint64_t t=0;std::vector<std::uint64_t> till(n);TimedBlockedWordComparison st(a,b);
        for(unsigned step=0;step<30;++step){t+=rng()%3;auto i=rng()%n,j=rng()%n;int r=rng()%2,z=rng()%2;
            if(rng()%2){unsigned d=rng()%8;st.block(t,i,d);till[i]=std::max(till[i],t+d);}
            else{st.exchange(t,r,i,z,j);std::swap(w[r][i],w[z][j]);}
            bool ok=true;for(std::size_t p=0;p<n;++p)if(till[p]<=t&&w[0][p]!=w[1][p])ok=false;assert(st.equal(t)==ok);++checks;}
    }
}
int main(){dictionaries();rearrange();names();match();std::cout<<checks<<" independent checks\n";}
