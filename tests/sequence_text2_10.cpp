#include "../daily/string/WordTrainAndFrontier.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static S pick(const S&s,unsigned m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];return w;}
static bool train_ok(const S&s){std::set<char> seen;for(std::size_t i=0;i<s.size();++i)if(!i||s[i]!=s[i-1]){if(!seen.insert(s[i]).second)return false;}return true;}
static void buses(){
    W atoms{"","a","b","c","aa","ab","bc","ba","aba","abc","cab","ac","ca"};std::mt19937 rng(187924);
    for(int z=0;z<5000;++z){W w(rng()%7);for(auto& x:w)x=atoms[rng()%atoms.size()];std::vector<std::size_t> at(w.size());std::iota(at.begin(),at.end(),0);
        auto good=[&](auto ids){S s;for(auto i:ids)s+=w[i];return train_ok(s);};
        bool pos=false;do{pos|=good(at);}while(!pos&&std::next_permutation(at.begin(),at.end()));
        auto got=single_run_word_train(w);assert(bool(got)==pos);if(got){assert(got->size()==w.size()&&good(*got));auto v=*got;std::sort(v.begin(),v.end());for(std::size_t i=0;i<v.size();++i)assert(v[i]==i);}++tests;
        std::set<S> used;auto brute=[&](auto&& rec,unsigned mask)->int{if(!mask)return 0;int i=std::countr_zero(mask);unsigned rest=mask^(1u<<i);int best=rec(rec,rest);
            for(unsigned j=unsigned(i+1);j<w.size();++j)if(rest>>j&1){
                for(std::size_t len=1;len<=std::min(w[i].size(),w[j].size());++len){S suffix=w[i].substr(w[i].size()-len);
                    if(w[j].ends_with(suffix)&&used.insert(suffix).second){best=std::max(best,2+rec(rec,rest^(1u<<j)));used.erase(suffix);}}}
            return best;};
        assert(most_words_with_distinct_rhymes(w)==std::size_t(brute(brute,(1u<<w.size())-1)));++tests;
    }
}
static void cols(){
    for(int n=1;n<=3;++n){W w;words("ab",n,[&](const S&s){if(int(s.size())==n)w.push_back(s);});for(unsigned m=1;m<(1u<<w.size());++m){
        W a;for(unsigned j=0;j<w.size();++j)if(m>>j&1)a.push_back(w[j]);std::optional<S> best;
        for(auto& t:w){bool ok=std::find(a.begin(),a.end(),t)==a.end();for(int j=0;j<n;++j)ok&=std::any_of(a.begin(),a.end(),[&](const S&s){return s[j]==t[j];});if(ok){best=t;break;}}
        assert(first_missing_column_word(a)==best);++tests;}}
    W all;auto upper=S("abcdefghijklmnopqrstuvwxyz");words(upper,2,[&](const S&s){if(s.size()==2)all.push_back(s);});
    std::mt19937 g(1313);for(int j=0;j<12000;++j){auto l=g()%all.size(),r=g()%all.size();if(r<l)std::swap(l,r);
        S ban=j%4?S(1,"abcde"[g()%5]):S("ab");int count=0;for(auto i=l;i<=r;++i)count+=all[i].find(ban)==S::npos;
        assert(std::uint32_t(count)==count_pattern_free_lex_interval(all[l],all[r],ban));++tests;}
}
static void stack(){
    words("abc",7,[](const S&s){S best;
        std::vector<std::vector<std::optional<S>>> quotas(s.size()+1,std::vector<std::optional<S>>(s.size()+2));
        std::size_t max_len=0;for(unsigned m=0;m<(1u<<s.size());++m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w.insert(w.begin(),s[i]);else w+=s[i];
            best=std::max(best,w);w=pick(s,m);bool ok=w.size()%2==0;for(std::size_t j=1;j<w.size();j+=2)ok&=w[j-1]!=w[j];
            if(ok)max_len=std::max(max_len,w.size());
            auto a=std::count(w.begin(),w.end(),'a');for(int k=0;k<=a;++k){auto& target=quotas[w.size()][k];if(!target||w<*target)target=w;}}
        assert(greatest_front_back_insertion_word(s)==best);++tests;
        auto pairs=longest_unequal_adjacent_pairs(s);assert(pairs.size()==max_len);std::size_t pos=0;for(char c:s)if(pos<pairs.size()&&c==pairs[pos])++pos;assert(pos==pairs.size());
        for(std::size_t i=1;i<pairs.size();i+=2)assert(pairs[i]!=pairs[i-1]);
        ++tests;
        for(std::size_t len=0;len<=s.size();++len)for(std::size_t k=0;k<=len+1;++k){assert(smallest_subsequence_with_quota(s,len,'a',k)==quotas[len][k]);++tests;}
    });
    std::map<std::pair<S,char>,int> memo;
    auto rounds=[&](auto&& f,const S&s,char target)->int{if(auto t=memo.find({s,target});t!=memo.end())return t->second;
        if(!s.empty()&&s.find_first_not_of(target)==S::npos)return 0;
        int best=99;for(unsigned del=1;del<(1u<<s.size())-1;++del)if(!(del&(del>>1))){S t=pick(s,~del);best=std::min(best,1+f(f,t,target));}
        return memo[{s,target}]=best;};
    words("abc",7,[&](const S&s){auto ans=min_independent_delete_rounds(s);if(s.empty()){assert(!ans.retained&&ans.rounds==0);return;}
        int best=99;char t='a';for(char c:S("abc")){int v=rounds(rounds,s,c);if(v<best){best=v;t=c;}}
        assert(ans.retained&&*ans.retained==t&&ans.rounds==std::size_t(best));++tests;});
}
static void numeric(){
    words("017",7,[](const S&s){if(s.empty())return;U total=0;for(unsigned m=0;m<(1u<<(s.size()-1));++m){U cur=0,sum=0;
            for(std::size_t j=0;j<s.size();++j){cur=10*cur+s[j]-'0';if(j+1==s.size()||(m>>j&1)){sum+=cur;cur=0;}}total+=sum;}
        assert(sum_all_plus_insertions_exact(s)==std::to_string(total));++tests;for(auto mod:{1u,7u,998244353u,4294967295u}){assert(sum_all_plus_insertions_mod(s,mod)==total%mod);++tests;}
    });
    words("ab",4,[](const S&s){if(s.empty())return;S t=s;while(t.size()<500){S y=t;std::rotate(y.begin(),y.end()-1,y.end());t+=y;}
        for(std::size_t i=0;i<t.size();++i){assert(t[i]==rotated_append_tape_byte(s,i+1));++tests;}});
    assert(rotated_append_tape_byte("z",~U(0))=='z');
}
int main(){buses();cols();stack();numeric();std::cout<<tests<<" independent checks\n";}
