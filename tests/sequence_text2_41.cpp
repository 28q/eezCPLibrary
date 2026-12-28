#include "../daily/string/WordMultiplicityAndEditingProfiles.hpp"
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static void profile(){words("aeb",7,[](S s){std::array<int,256> freq{};for(unsigned char c:s)++freq[c];for(int k=0;k<=4;++k){int score=-1,ways=0;for(unsigned m=0;m<1u<<s.size();++m){std::set<char> used;int sum=0,take=0;for(Z i=0;i<s.size();++i)if(m>>i&1){++take;sum+=freq[static_cast<unsigned char>(s[i])];used.insert(s[i]);}
        if(take!=k||used.size()!=Z(k))continue;
        if(sum>score){score=sum;ways=0;}if(score==sum)++ways;}
        auto got=count_best_distinct_letter_extractions(s,k);assert(bool(got)==(score>=0));if(got)assert(int(got->score)==score&&int(got->ways)==ways);++checks;
    }
    std::map<S,int> occ;std::array<int,6> freqhit{},balanced{};int longest=0;
    for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r){auto w=s.substr(l,r-l);std::map<char,int> f;int v=0;for(char c:w){++f[c];v+=c=='a'||c=='e';}if(f.size()==1)++occ[w];for(int k=1;k<=5;++k){int hi=0;for(auto [c,x]:f){(void)c;hi=std::max(hi,x);}freqhit[k]+=hi>=k;balanced[k]+=(2*v==int(w.size())&&v*v%k==0);}
        for(Z j=0;j<w.size();++j){auto v0=w;v0.erase(j,1);if(std::equal(v0.begin(),v0.end(),v0.rbegin()))longest=std::max(longest,int(w.size()));}
    }
    for(int k=1;k<=5;++k){int best=0;for(auto& [w,n]:occ)if(n>=k)best=std::max(best,int(w.size()));auto p=longest_uniform_factor_with_k_starts(s,k);assert((p?p->length:0)==best);if(p)assert(occ[S(best,char(p->letter))]>=k);
        assert(count_factors_with_a_kfold_letter(s,k)==std::uint64_t(freqhit[k]));assert(count_balanced_vowel_factors_with_product_multiple(s,k)==std::uint64_t(balanced[k]));checks+=3;}
    auto [l,r]=longest_factor_palindromic_after_one_erasure(s);assert(r-l==longest);if(r>l){auto w=s.substr(l,r-l);bool ok=false;for(Z j=0;j<w.size();++j){auto v=w;v.erase(j,1);ok|=std::equal(v.begin(),v.end(),v.rbegin());}assert(ok);}++checks;
});}
static void other(){for(int k=0;k<=3;++k){for(int n=0;n<=6;++n){for(int a=1;a<=3;++a){for(int b=1;b<=3;++b){std::vector<int> need;if(k>0)need.push_back(a);if(k>1)need.push_back(b);if(k>2)need.push_back(1);int abc=3,ans=0;words("abc",n,[&](const S&s){if(int(s.size())!=n)return;bool ok=true;for(Z j=0;j<need.size();++j)ok&=std::count(s.begin(),s.end(),char('a'+j))>=need[j];ans+=ok;});assert(count_words_covering_letter_inventory(n,abc,need)==std::uint64_t(ans));++checks;}}}}
    words("10",10,[](S s){int ans=0;for(Z l=0;l<s.size();++l){int zero=0,one=0;for(auto r=l;r<s.size();++r){if(s[r]=='1')++one;else ++zero;ans+=one>=zero*zero;}}assert(count_factors_dominating_squared_zeros(s)==std::uint64_t(ans));++checks;});
    words("aeioux",6,[](const S&s){std::array<int,4> h{};for(Z l=0;l<s.size();++l){std::set<char> v;Z x=0;for(auto r=l;r<s.size();++r){if(s[r]=='x')++x;else v.insert(s[r]);if(v.size()==5&&x<h.size())++h[x];}}
        for(int k=0;k<4;++k){assert(count_factors_with_all_vowels_and_k_other(s,k)==std::uint64_t(h[k]));++checks;}});
    std::vector<S> ws;words("ab",7,[&](S s){ws.push_back(s);});auto group=group_independent_parity_rotations(ws);for(Z i=0;i<ws.size();++i){auto s=ws[i];std::set<S> reachable;for(Z a=0;a<std::max<Z>(1,(s.size()+1)/2);++a)for(Z b=0;b<std::max<Z>(1,s.size()/2);++b){auto w=s;for(Z j=0;j<s.size();++j){auto n=(s.size()+(j%2?0:1))/2;w[j]=s[(j%2)+2*((j/2+(j%2?b:a))%n)];}reachable.insert(w);}
        for(Z j=0;j<ws.size();++j){assert((group[i]==group[j])==reachable.contains(ws[j]));++checks;if(s.size()!=ws[j].size())continue;auto ranges=mismatch_patch_intervals(s,ws[j]);auto v=s;std::vector<int> changed(s.size());Z prev=0;bool first=true;for(auto [l,r]:ranges){assert(l<r&&r<=s.size()&&(first||l>prev));first=false;prev=r;for(auto k=l;k<r;++k){v[k]=ws[j][k];++changed[k];}}assert(v==ws[j]);for(Z k=0;k<s.size();++k)assert(changed[k]==(s[k]!=ws[j][k]));++checks;}
    }
}

static void columns_oracle(){
    auto compare=[](const std::vector<S>& rows){
        auto ids=longest_common_columns_sorting_each_word(rows);const std::size_t n=rows.empty()?0:rows.front().size();
        auto fits=[&](const std::vector<std::size_t>& selected){
            for(const S& row:rows){int previous=-1;for(auto i:selected){int value=static_cast<unsigned char>(row.at(i));if(value<previous)return false;previous=value;}}
            return true;
        };
        std::size_t best=0;
        for(unsigned m=0;m<(1U<<n);++m){std::vector<std::size_t> cols;for(std::size_t i=0;i<n;++i)if(m&(1U<<i))cols.push_back(i);if(fits(cols))best=std::max(best,cols.size());}
        assert(ids.size()==best&&fits(ids)&&std::is_sorted(ids.begin(),ids.end())&&std::adjacent_find(ids.begin(),ids.end())==ids.end());++checks;
    };
    compare({});compare({"",""});compare({S("a\0b",3), S{static_cast<char>(255),'a','z'}});
    for(int n=1;n<=4;++n){
        std::vector<S> rows;words("ab",n,[&](const S& s){if(int(s.size())==n)rows.push_back(s);});
        for(const auto& a:rows){for(const auto& b:rows){for(const auto& c:rows)compare({a,b,c});}}
    }
    bool threw=false;try{longest_common_columns_sorting_each_word(std::vector<S>{"a","ab"});}catch(const std::invalid_argument&){threw=true;}assert(threw);++checks;
}
int main(){columns_oracle();profile();other();std::cout<<checks<<" independent checks\n";}
