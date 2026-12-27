#include "../daily/string/BinaryRepairsAndIndexedRewrites.hpp"
#include <cassert>
#include <iostream>
#include <queue>
#include <random>
using namespace eez::daily;using S=std::string;using Z=std::size_t;using U=std::uint64_t;static Z checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static S bits(int x,int n){S s(n,'0');for(int i=0;i<n;++i)s[i]+=bool(x&(1<<i));return s;}
static void binary(){for(int n=0;n<=6;++n){int m=1<<n;for(int x=0;x<m;++x){std::vector<int> d(m,-1),q{x};d[x]=0;
            for(Z it=0;it<q.size();++it){int v=q[it];auto push=[&](int y){if(d[y]<0){d[y]=d[v]+1;q.push_back(y);}};
                for(int i=0;i<n;++i){if(!(v&(1<<i)))push(v|(1<<i));if(i+1<n&&((v>>i)&3)==3)push(v^(3<<i));}}
            for(int y=0;y<m;++y){auto s=bits(x,n),t=bits(y,n);auto plan=binary_raise_or_reset_adjacent_ones(s,t);assert(bool(plan)==(d[y]>=0));if(plan){assert(int(plan->steps.size())==d[y]);
                    for(auto [i,pair]:plan->steps){if(pair){assert(s.at(i)=='1'&&s.at(i+1)=='1');s[i]=s[i+1]='0';}else{assert(s.at(i)=='0');s[i]='1';}}assert(s==t);}++checks;}}}
    for(int n=0;n<=4;++n)for(auto cost:std::vector<std::array<int,3>>{{1,5,7},{7,4,0},{10,1,8},{5,4,8},{3,9,1},{6,0,2}}){
        int m=1<<n,h=m*m;std::vector<int>d(h,1000000);std::priority_queue<std::pair<int,int>> pq;for(int a=0;a<m;++a){int id=a*m+a;d[id]=0;pq.emplace(0,id);}
        while(!pq.empty()){auto [minus,x]=pq.top();pq.pop();if(-minus!=d[x])continue;auto offer=[&](int y,int c){if(d[x]+c<d[y]){d[y]=d[x]+c;pq.emplace(-d[y],y);}};
            for(int i=0;i<2*n;++i){offer(x^(1<<i),cost[0]);if(i<n&&((x>>i)^(x>>(i+n)))%2)offer(x^(1<<i)^(1<<(i+n)),cost[2]);
                for(int j=i+1;j<(i<n?n:2*n);++j)if(((x>>i)^(x>>j))%2)offer(x^(1<<i)^(1<<j),cost[1]);}}
        for(int x=0;x<h;++x){assert(minimum_binary_row_column_repair_cost(bits(x%m,n),bits(x/m,n),cost[0],cost[1],cost[2])==U(d[x]));++checks;}}
    for(int n=0;n<=8;++n)for(int x=0;x<(1<<n);++x){auto s=bits(x,n);auto [cost,target]=repair_no_011_or_110_subsequence(s);
        int best=n+1;auto valid=[](const S& word){for(Z i=0;i<word.size();++i)for(Z j=i+1;j<word.size();++j)for(Z k=j+1;k<word.size();++k){
            auto p=word.substr(i,1)+word[j]+word[k];if(p=="011"||p=="110")return false;}
            return true;};
        for(int y=0;y<(1<<n);++y){auto v=bits(y,n);if(valid(v)){int h=0;for(int i=0;i<n;++i)h+=v[i]!=s[i];best=std::min(best,h);}}
        int dist=0;for(int i=0;i<n;++i)dist+=s[i]!=target[i];assert(int(cost)==best&&dist==best&&valid(target));++checks;}
}
static void strings(){std::mt19937 g(2829);for(int it=0;it<250;++it){S s;for(int j=0;j<7;++j)s+=char('a'+g()%3);AlternatingRunDeletionIndex idx(s);
        for(int q=0;q<8;++q){Z p=g()%7;char c=char('a'+g()%3);idx.assign(p,c);s[p]=c;
            for(Z l=0;l<=s.size();++l)for(Z r=l;r<=s.size();++r){Z best=r-l;for(unsigned m=0;m<(1u<<(r-l));++m){S w;for(Z j=l;j<r;++j)if(m&(1u<<(j-l)))w+=s[j];
                        if(std::adjacent_find(w.begin(),w.end())==w.end())best=std::min(best,r-l-w.size());}assert(idx.min_erases(l,r)==best);++checks;}}}
    words("ab",3,[](S a){words("ab",3,[&](S b){words("ab",4,[&](S t){auto go=[&](auto&& self,Z i,Z j,Z h,bool A,bool B)->U{if(h==t.size())return A&&B;U z=0;
                    for(Z k=i;k<a.size();++k)if(a[k]==t[h])z+=self(self,k+1,j,h+1,true,B);
                    for(Z k=j;k<b.size();++k)if(b[k]==t[h])z+=self(self,i,k+1,h+1,A,true);
                    return z;};assert(count_two_source_partial_embeddings(a,b,t,13)==go(go,0,0,0,false,false)%13);++checks;});});});
    words("abc",7,[](S s){std::set<char> required(s.begin(),s.end());std::optional<S> best;for(unsigned m=0;m<(1u<<s.size());++m){S w;for(Z j=0;j<s.size();++j)if(m&(1u<<j))w+=s[j];
            if(std::set<char>(w.begin(),w.end())==required&&(!best||w<*best))best=w;}assert(least_subsequence_preserving_all_present_letters(s)==*best);++checks;
        std::pair<Z,Z> want{};for(Z i=0;i<s.size();++i)for(Z j=i+1;j<=s.size();++j){bool yes=false;for(Z d=i;d<j;++d){auto w=s.substr(i,d-i)+s.substr(d+1,j-d-1);yes|=std::equal(w.begin(),w.end(),w.rbegin());}
                if(yes&&j-i>want.second-want.first)want={i,j};}assert(longest_one_erasure_palindromic_factor(s)==want);++checks;
        for(Z k=0;k<=s.size();++k){auto v=s;std::vector<Z> pos;for(Z i=0;i<s.size();++i)pos.push_back(i);std::vector<std::pair<Z,Z>> merges;
            for(;;){bool did=false;for(Z i=0;i<v.size()&&!did;++i)for(Z j=i+1;j<v.size()&&j-i<=k;++j)if(v[i]==v[j]){merges.emplace_back(pos[i],pos[j]);v.erase(j,1);pos.erase(pos.begin()+j);did=true;break;}if(!did)break;}
            auto p=merge_leftmost_close_equal_letters(s,k);assert(p.word==v&&p.merged==merges);++checks;}});
    std::vector<std::set<S>> good(12);for(Z n=1;n<good.size();++n){if(n%2){good[n].insert(S(n,'a'));good[n].insert(S(n,'b'));}
        for(Z j=1;j<n;++j)for(auto& a:good[j])for(auto& b:good[n-j])if(a.back()!=b.front())good[n].insert(a+b);
        for(unsigned q:{1,5,1009}){assert(count_words_glued_at_unlike_odd_runs(n,q)==good[n].size()%q);++checks;}}
    for(int it=0;it<2000;++it){Z n=g()%7;S s,t;for(Z j=0;j<n;++j){s+=char('a'+g()%2);t+=char('a'+g()%2);}std::vector<DisjointWildcardRewrite> rules;
        for(int j=0;j<4;++j){S a,b;Z len=1+g()%3;for(Z k=0;k<len;++k){a+="ab*"[g()%3];b+=char('a'+g()%2);}rules.push_back({a,b,unsigned(g()%4)});}
        auto oracle=[&](auto&& self,Z i,S v,U value)->std::optional<U>{if(i>=n)return v==t?std::optional<U>{value}:std::nullopt;auto best=self(self,i+1,v,value);
            for(auto& rule:rules){auto m=rule.pattern.size();if(m>n-i)continue;bool ok=true;auto w=v;U charge=rule.base_cost;for(Z j=0;j<m;++j){if(rule.pattern[j]=='*')++charge;else ok&=v[i+j]==rule.pattern[j];w[i+j]=rule.replacement[j];}
                if(ok){auto cand=self(self,i+m,w,value+charge);if(cand&&(!best||*cand<*best))best=cand;}}return best;};
        auto expected=oracle(oracle,0,s,0);auto plan=cheapest_disjoint_wildcard_word_rewrites(s,t,rules);assert(bool(plan)==bool(expected));if(plan){assert(plan->cost==*expected);Z end=0;U cost=0;for(auto [i,id]:plan->uses){
                auto& r=rules.at(id);assert(i>=end);end=i+r.pattern.size();cost+=r.base_cost;for(Z j=0;j<r.pattern.size();++j){assert(r.pattern[j]=='*'||r.pattern[j]==s.at(i+j));cost+=r.pattern[j]=='*';s[i+j]=r.replacement[j];}}assert(s==t&&cost==*expected);}++checks;}
}
int main(){binary();strings();std::cout<<checks<<" independent checks\n";}
