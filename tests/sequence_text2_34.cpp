#include "../daily/string/NestedWordOperationsAndSubsequenceClasses.hpp"
#include <cassert>
#include <iostream>
#include <queue>
using namespace eez::daily;
using S=std::string;using U=std::uint64_t;static U checks;
template<class F>static void words(S alphabet,int n,F f,S s={}){f(s);if(n)for(char c:alphabet)words(alphabet,n-1,f,s+c);}
static bool dyck(std::string_view s){int b=0;for(char c:s){b+=c=='('?1:-1;if(b<0)return false;}return b==0;}
static void edits(){
    words("ABC",7,[](S s){std::map<S,int> ways;int longest=0;S best=s;
        for(unsigned mask=0;mask<(1u<<s.size());++mask){S sub;std::vector<int> ix;for(int i=0;i<int(s.size());++i)if(mask>>i&1){sub+=s[i];ix.push_back(i);}
            if(mask)++ways[sub];
            if(sub.size()%2==0){S v=s;for(int i=0;i<int(ix.size());++i)v[ix[i]]=sub[sub.size()-1-i];best=std::min(best,v);
                bool ok=true;std::set<char> types;for(unsigned i=0;i<sub.size();i+=2)if(sub[i]!=sub[i+1]||!types.insert(sub[i]).second)ok=false;if(ok)longest=std::max(longest,int(sub.size()));}}
        std::vector<int> a;for(char c:s)a.push_back(c-'A');
        int uniq=0;for(auto& row:ways)uniq+=row.second==1;assert(count_uniquely_embedded_subsequences(a)==uniq);
        auto plan=least_word_by_one_subsequence_reversal(s);S v=s;int l=-1,r=int(s.size());for(auto [x,y]:plan.pairs){assert(l<x&&x<y&&y<r);std::swap(v[x],v[y]);l=x;r=y;}assert(v==best&&v==plan.word);
        assert(longest_subsequence_of_distinct_equal_pairs(a,3)==longest);U factors=0;for(std::size_t i=0;i<s.size();++i){std::array<int,3> counts{};for(auto j=i;j<s.size();++j){++counts[s[j]-'A'];factors+=std::set<int>(counts.begin(),counts.end()).size()==3;}}
        assert(count_factors_with_three_distinct_frequencies(s)==factors);checks+=4;
    });
    for(int n=0;n<=8;++n){int count=1<<n;for(int src=0;src<count;++src){std::vector<int>d(count,-1),q{src};d[src]=0;
            for(std::size_t i=0;i<q.size();++i){int v=q[i];for(int j=1;j<n;++j)if(v>>j&1){int u=v^(3<<(j-1));if(d[u]<0){q.push_back(u);d[u]=d[v]+1;}}}
            auto bits=[&](int x){S s;for(int i=0;i<n;++i)s+=char('0'+((x>>i)&1));return s;};for(int i=0;i<count;++i){auto v=minimum_left_toggle_burns(bits(src),bits(i));assert((v?int(*v):-1)==d[i]);++checks;}}}
    words("AB",10,[](S s){if(s.empty())return;S t=s;while(t.size()>1){S a,b;for(std::size_t i=1;i<t.size();++i)(t[i-1]=='A'?a:b)+=t[i];t=a+b;}assert(last_letter_after_successor_partitions(s)==t.at(0));++checks;});
}
static void constructions(){
    for(int base=2;base<=4;++base)for(int width=1;width<=6;++width){int cap=1;for(int i=1;i<width;++i)cap*=base;
        for(int n=0;n<=std::min(30,cap+1);++n){auto ans=minimax_column_balanced_words(n,width,base);assert(bool(ans)==(n<=cap));if(ans){std::set<S> unique(ans->begin(),ans->end());assert(unique.size()==std::size_t(n*base));for(int i=0;i<width;++i){std::vector<int> cnt(base);for(auto& w:unique){assert(int(w.size())==width);++cnt.at(w[i]-'0');}for(int v:cnt)assert(v==n);}
                if(n){int rank=0;for(char c:*unique.rbegin())rank=rank*base+(c-'0');assert(rank==(base-1)*cap+n-1);}
                if(base==2&&width<=3&&n>0){std::vector<S> all;words("01",width,[&](S w){if(int(w.size())==width)all.push_back(w);});S opt(width,'2');for(unsigned m=1;m<(1u<<all.size());++m)if(std::popcount(m)==2*n){std::vector<int> col(width);S top;for(unsigned j=0;j<all.size();++j)if(m>>j&1){top=all[j];for(int i=0;i<width;++i)col[i]+=top[i]=='1';}if(std::all_of(col.begin(),col.end(),[&](int v){return v==n;}))opt=std::min(opt,top);}assert(*unique.rbegin()==opt);}}++checks;}}
    for(S a:{"a","ba","abab"})for(S b:{"b","aab","cba"}){S x=a,y=b;for(unsigned t=1;t<=10;++t){if(t>2){auto z=y+x;x=y;y=z;}auto s=t==1?x:y;for(unsigned h:{0u,1u,7u,12u,30u}){FibonacciWordLetterCounts ix(a,b,t,h);auto len=std::min(s.size(),std::size_t(h));assert(ix.size()==len);
                    for(std::size_t l=0;l<=len;++l)for(auto r=l;r<=len;++r)for(char c:S("abc")){assert(ix.count(l,r,c)==U(std::count(s.begin()+l,s.begin()+r,c)));++checks;}}}}
    FibonacciWordLetterCounts huge("abc","bab",~U(0),~U(0));auto end=~U(0);U all=0;for(char c:S("abc"))all+=huge.count(end-20,end,c);assert(all==20);
}
static void games(){
    words("abc",7,[](S s){auto win=[&](auto&& self,S w)->bool{for(char c:S("abc"))if(s.find(w+c)!=s.npos&&!self(self,w+c))return true;return false;};
        S first;for(char c:S("abc"))if(s.find(c)!=s.npos&&!win(win,S(1,c)))first+=c;assert(winning_first_letters_in_substring_game(s)==first);++checks;});
    for(int n=0;n<=7;++n){std::map<S,int> cls;std::vector<S> all;auto gen=[&](auto&& self,S s,int a,int b)->void{if(a==n&&b==n){all.push_back(s);return;}if(a<n)self(self,s+"(",a+1,b);if(b<a)self(self,s+")",a,b+1);};gen(gen,"",0,0);
        for(auto& start:all)if(!cls.contains(start)){std::vector<S>q{start};cls[start]=0;for(std::size_t k=0;k<q.size();++k){auto s=q[k];for(std::size_t l=0;l<s.size();++l)for(auto r=l+2;r<=s.size();r+=2){if(!dyck(std::string_view(s).substr(l,r-l)))continue;S v=s;std::reverse(v.begin()+l,v.begin()+r);for(auto i=l;i<r;++i)v[i]=v[i]=='('?')':'(';if(!cls.contains(v)){cls[v]=0;q.push_back(v);}}}for(auto& s:q)cls[s]=int(q.size());}
        for(auto& s:all){assert(count_balanced_factor_mirror_words(s)==cls[s]);++checks;}}
}
int main(){edits();constructions();games();std::cout<<checks<<" independent checks\n";}
