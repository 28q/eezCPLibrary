#include "../daily/string/WordSelectionAndBrackets.hpp"
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily;using S=std::string;using Words=std::vector<S>;static std::size_t checks;
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static int depth(const S&s){int d=0,m=0;for(char c:s){d+=c=='('?1:-1;if(d<0)return -1;m=std::max(d,m);}return d?-1:m;}
static bool sub(const S&s,const S&t){std::size_t i=0;for(char c:s)if(i<t.size()&&c==t[i])++i;return i==t.size();}
static void consensus(){
    for(int n=0;n<=4;++n){Words w;words("ab",n,[&](const S&s){if(int(s.size())==n)w.push_back(s);});
        for(const auto&x:w)for(const auto&y:w)for(const auto&z:w){auto ok=[&](const S&t){for(auto&v:{x,y,z}){int d=0;for(std::size_t i=0;i<v.size();++i)d+=t[i]!=v[i];if(d>1)return false;}return true;};
            auto got=one_mismatch_consensus({x,y,z});assert(bool(got)==std::any_of(w.begin(),w.end(),ok));if(got)assert(ok(*got));++checks;}}
    Words balanced;words("()",12,[&](const S&s){if(depth(s)!=-1)balanced.push_back(s);});
    std::sort(balanced.begin(),balanced.end(),[](const S&a,const S&b){return a.size()<b.size();});
    words("()",3,[&](const S&a){words("()",3,[&](const S&b){auto got=shortest_balanced_common_superword(a,b);auto it=std::find_if(balanced.begin(),balanced.end(),[&](const S&s){return sub(s,a)&&sub(s,b);});
        assert(it!=balanced.end()&&it->size()==got.size()&&depth(got)!=-1&&sub(got,a)&&sub(got,b));++checks;});});
    for(auto& s:balanced)if(s.size()<=10)for(int k:{1,2,3}){auto labels=balanced_depth_groups(s,k);assert(labels.size()==s.size());
        auto cost=[&](const auto& lab){Words v(k);for(std::size_t i=0;i<s.size();++i)v.at(lab[i])+=s[i];int ans=0;for(auto&t:v){int x=depth(t);if(x<0)return 1000;ans=std::max(x,ans);}return ans;};
        int best=1000;std::vector<int> brute(s.size());auto f=[&](auto&& rec,std::size_t i)->void{if(i==s.size()){best=std::min(best,cost(brute));return;}
            for(int g=0;g<k;++g){brute[i]=g;rec(rec,i+1);}};f(f,0);assert(best==cost(labels));++checks;}
}
static void mirrors(){
    words("abc",8,[](const S&s){std::size_t best=0;
        for(unsigned m=0;m<(1u<<s.size());++m){S t;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)t+=s[i];
            if(pal(t)){std::size_t runs=0;for(std::size_t i=0;i<t.size();++i)runs+=!i||t[i-1]!=t[i];if(runs<=3)best=std::max(best,t.size());}}
        assert(longest_three_block_mirror(s)==best);++checks;
        for(std::size_t k=1;k<=s.size()+1;++k){std::vector<std::size_t> dp(s.size()+1);
            for(std::size_t r=1;r<=s.size();++r){dp[r]=dp[r-1];for(std::size_t l=0;l+k<=r;++l)if(pal(s.substr(l,r-l)))dp[r]=std::max(dp[r],dp[l]+1);}
            auto got=pack_long_palindromic_spans(s,k);assert(got.size()==dp.back());std::size_t prev=0;
            for(auto [l,r]:got){assert(prev<=l&&r<=s.size()&&r-l>=k&&pal(s.substr(l,r-l)));prev=r;}++checks;}
    });
    words("ab",7,[](const S&s){for(std::size_t i=0;i<=s.size();++i)for(std::size_t j=i;j<=s.size();++j){
        S t=s;std::sort(t.begin(),t.end());int best=0;
        do{best=std::max(best,int(pal(t.substr(0,i)))+pal(t.substr(i,j-i))+pal(t.substr(j)));}while(std::next_permutation(t.begin(),t.end()));
        assert(max_palindromes_after_word_swaps({s.substr(0,i),s.substr(i,j-i),s.substr(j)})==std::size_t(best));++checks;
    }});
}
static void dicts(){
    Words options{"","ba","ab","cc","abc","Cd","baE","Boi","c"};
    auto lower=[](S s){for(auto &c:s)if('A'<=c&&c<='Z')c+=32;return s;};
    auto classify=[&](const S& x,const S&y){if(x==y)return 0;if(x.size()!=y.size())return 3;auto a=lower(x),b=lower(y);if(a==b)return 1;
        for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]&&(S("aeiou").find(a[i])==S::npos||S("aeiou").find(b[i])==S::npos))return 3;
        return 2;};
    for(auto& a:options)for(auto& b:options)for(auto& c:options){Words w{a,b,c};CaseVowelDictionary dict(w);
        for(auto& q:Words{"","c","cd","BA","Bee","bIE","Bb","boZ","Boi"}){std::optional<S> want;int best=3;
            for(auto& p:w){int n=classify(p,q);if(n<best){want=p;best=n;}}assert(dict.lookup(q)==want);++checks;}
        w={lower(a),lower(b),lower(c)};std::size_t best=0;for(unsigned m=0;m<8;++m){S s;for(int i=0;i<3;++i)if(m>>i&1)s+=w[i];
            if(std::set<char>(s.begin(),s.end()).size()==s.size())best=std::max(best,s.size());}assert(best==max_disjoint_letter_word_concat(w));++checks;
    }
    words("/*ax\n",6,[](const S&s){Words lines{""};for(char c:s){if(c=='\n')lines.emplace_back();else lines.back()+=c;}
        S ref=s;bool ok=true;std::size_t i=0;while(i<ref.size()){
            auto line=ref.find("//",i),block=ref.find("/*",i);if(line==S::npos&&block==S::npos)break;
            if(line<block){auto e=ref.find('\n',line);ref.erase(line,e==S::npos?S::npos:e-line);i=line;}
            else{auto e=ref.find("*/",block+2);if(e==S::npos){ok=false;break;}ref.erase(block,e+2-block);i=block;}
        }
        Words expected;S acc;for(char c:ref+"\n"){if(c=='\n'){if(!acc.empty())expected.push_back(acc);acc.clear();}else acc+=c;}
        try{auto got=erase_literal_comment_lines(lines);assert(ok&&got==expected);}catch(const std::invalid_argument&){assert(!ok);}++checks;
    });
}
static void doubling(){
    words("abc",8,[](const S&s){if(s.empty())return;
        for(unsigned k=0;k<=14;++k){std::optional<S> best;for(std::size_t p=1;p<=s.size();++p){S t;while(t.size()<k)t+=s.substr(0,p);t.resize(k);if(!best||t<*best)best=t;}
            assert(minimum_doubled_truncated_word(s,k)==*best);++checks;}
        if(s.size()<=4){Words frontier{s};std::set<S> seen{s};
            for(std::size_t i=0;i<frontier.size();++i){auto t=frontier[i];if(t.empty())continue;
                for(auto u:{t.substr(0,t.size()-1),t+t})if(u.size()<=12&&seen.insert(u).second)frontier.push_back(u);}
            for(unsigned k=0;k<=6;++k){auto it=std::find_if(seen.begin(),seen.end(),[&](const S&t){return t.size()==k;});assert(it!=seen.end()&&*it==minimum_doubled_truncated_word(s,k));++checks;}}
    });
}
int main(){consensus();mirrors();dicts();doubling();std::cout<<checks<<" independent checks\n";}
