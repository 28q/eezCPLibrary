#include "../daily/string/DecimalAndBinaryWordChanges.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <set>
using namespace eez::daily;using S=std::string;
static std::size_t checks;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
static bool game(const S&s,bool alice,std::map<std::pair<S,bool>,bool>&memo) {
    if(auto t=memo.find({s,alice});t!=memo.end())return t->second;
    bool full=true;
    for(std::size_t i=0;i<s.size();++i)if(s[i]=='?'){
        full=false;for(char c='0';c<='9';++c){S w=s;w[i]=c;if(game(w,!alice,memo)==alice)return memo[{s,alice}]=alice;}
    }
    if(!full)return memo[{s,alice}]=!alice;
    int d=0;for(std::size_t i=0;i<s.size();++i)d+=((i<s.size()/2)?1:-1)*(s[i]-'0');return d!=0;
}
int main(){
    for(int n=0;n<=20000;++n){
        int x=n;for(int d=1;;++d){if(n>=d&&pal(std::to_string(n-d))){x=n-d;break;}if(pal(std::to_string(n+d))){x=n+d;break;}}
        assert(nearest_other_decimal_palindrome(std::to_string(n))==std::to_string(x));++checks;
        if(n){int hi=n,lo=n;for(char i='0';i<='9';++i)for(char j='0';j<='9';++j){
            S t=std::to_string(n);std::replace(t.begin(),t.end(),i,j);if(t[0]!='0'){int v=std::stoi(t);hi=std::max(hi,v);lo=std::min(lo,v);}}
            auto got=nonzero_digit_remap_extremes(std::to_string(n));assert(got.maximum==std::to_string(hi)&&got.minimum==std::to_string(lo)&&got.difference==std::to_string(hi-lo));++checks;}
    }
    words("012",7,[](const S&s){if(s.empty())return;
        bool have=false;std::vector<std::size_t> witness;unsigned ways[9][9]={};
        for(unsigned mask=1;mask<(1u<<(s.size()-1));++mask){
            std::size_t p=0;int prev=-1;bool ok=true;
            for(std::size_t i=1;i<=s.size();++i)if(i==s.size()||(mask>>(i-1)&1u)){
                int v=std::stoi(s.substr(p,i-p));if(prev>=0&&prev!=v+1)ok=false;prev=v;p=i;}
            have|=ok;
        }
        auto got=descending_unit_decimal_cuts(s);assert(bool(got)==have);
        if(got){assert(got->size()>=2&&got->back()==s.size());std::size_t p=0;int prev=-1;
            for(auto e:*got){assert(e>p&&e<=s.size());int v=std::stoi(s.substr(p,e-p));assert(prev<0||prev==v+1);prev=v;p=e;}}
        ++checks;
        for(unsigned m=0;m<(1u<<(s.size()-1));++m){unsigned cnt=0,shortest=8;std::size_t p=0;bool ok=true;
            for(std::size_t i=1;i<=s.size();++i)if(i==s.size()||(m>>(i-1)&1u)){
                ok&=s[p]=='2'&&s[i-1]!='2';++cnt;shortest=std::min(shortest,unsigned(i-p));p=i;}
            if(ok)for(unsigned d=1;d<=shortest;++d)++ways[cnt][d];
        }
        for(unsigned k=0;k<=s.size();++k)for(unsigned d=1;d<=s.size();++d){assert(prime_head_decimal_partitions(s,k,d)==ways[k][d]);++checks;}
    });
    std::map<S,S> reachable;
    auto best=[&](auto&& self,const S&s)->S{if(reachable.count(s))return reachable[s];
        S out=s;for(std::size_t i=1;i<s.size();++i)if(s[i]=='0'){S t=s;if(t[i-1]=='0')t[i-1]='1';else std::swap(t[i-1],t[i]);out=std::max(out,self(self,t));}return reachable[s]=out;};
    words("01",12,[&](const S&s){
        assert(maximal_binary_pair_rewrite(s)==best(best,s));++checks;
        unsigned ways=0;for(std::size_t i=1;i<s.size();++i)for(std::size_t j=i+1;j<s.size();++j){
            const auto a=std::count(s.begin(),s.begin()+i,'1'),b=std::count(s.begin()+i,s.begin()+j,'1'),c=std::count(s.begin()+j,s.end(),'1');ways+=a==b&&b==c;}
        assert(ways==three_equal_onecount_splits(s));++checks;
        if(!s.empty()&&s[0]=='1'){auto n=std::stoul(s,nullptr,2);std::size_t steps=0;while(n>1){n=n%2?n+1:n/2;++steps;}
            assert(binary_increment_halve_steps(s)==steps);++checks;}
    });
    S w="0";for(unsigned i=1;i<=15;++i){for(std::size_t k=1;k<=w.size();++k){assert(reflected_inverted_word_bit(i,k)==(w[k-1]=='1'));++checks;}
        auto t=S(w.rbegin(),w.rend());for(auto& c:t)c=c=='1'?'0':'1';w+="1"+t;}
    assert(reflected_inverted_word_bit(65,~std::uint64_t(0))==reflected_inverted_word_bit(64,~std::uint64_t(0)));
    std::map<std::pair<S,bool>,bool> memo;words("01?9",4,[&](const S&s){if(s.size()%2==0){assert(unequal_halves_game_first_wins(s)==game(s,true,memo));++checks;}});
    words("012",7,[](S s){if(s.empty())return;std::sort(s.begin(),s.end());S best;
        do{for(std::size_t len=1;len<=s.size();++len){auto t=s.substr(0,len);if((len==1||t[0]!='0')&&pal(t)&&(len>best.size()||(len==best.size()&&t>best)))best=t;}}while(std::next_permutation(s.begin(),s.end()));
        assert(greatest_digit_bag_palindrome(s)==best);++checks;});
    assert(nearest_other_decimal_palindrome("1"+S(1200,'0'))==S(1200,'9'));
    std::cout<<checks<<" independent checks\n";
}
