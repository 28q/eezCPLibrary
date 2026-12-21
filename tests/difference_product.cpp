// Independent oracles for Difference Product proposal  #1417.
#include "../daily/convolution/ntt998.hpp"
#include "../daily/fps/DifferenceProduct.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <string_view>
#include <utility>
#include <vector>

namespace {
using Mint=eez::daily::ntt998::mint;
using Word=std::uint64_t;
constexpr Word p=998244353;
Word mul(Word a,Word b){return a*b%p;}
Word neg(Word a){return a?p-a:0;}
Word pow(Word a,Word n){
    Word b=1;
    for(;n;n>>=1,a=mul(a,a))if(n&1)b=mul(a,b);
    return b;
}
Word brute(const std::vector<Word>& a){
    Word ans=1;
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=i+1;j<a.size();++j)
            ans=mul(ans,(a[i]+p-a[j])%p);
    return ans;
}
// Gap k occurs n-k times: product = (-d)^(n choose 2) * product k!.
Word ap(std::size_t n, Word d) {
    if (n < 2) return 1;
    Word fac=1, ans=1;
    for(Word i=1;i<n;++i){
        fac=mul(fac,i);
        ans=mul(ans,fac);
    }
    return mul(ans,pow(neg(d),Word(n)*(n-1)/2));
}
// g^i - g^j = g^i (1-g^(j-i)); sum_{i<j} i = n choose 3.
Word gp(std::size_t n, Word g){
    Word ans=1, powers=1, factors=1;
    for(Word k=1;k<n;++k) {
        powers=mul(powers,g);
        factors=mul(factors,(1+p-powers)%p);
        ans=mul(ans,factors);
    }
    return n<3?ans:mul(ans,pow(g,Word(n)*(n-1)*(n-2)/6));
}
bool odd_permutation(const std::vector<std::size_t>& order) {
    bool odd=false;
    std::vector<bool> visited(order.size());
    for(std::size_t i=0;i<order.size();++i) {
        if(visited[i]) continue;
        for(std::size_t j=i;!visited[j];j=order[j]) {
            if(j!=i)odd=!odd;
            visited[j]=true;
        }
    }
    return odd;
}
std::size_t checks=0;
void check(const std::vector<Word>& a,Word expected,std::string_view label){
    const auto input=std::vector<Mint>(a.begin(), a.end());
    auto candidate=eez::daily::difference_product(input).val();
    if(candidate!=expected) {
        std::fprintf(stderr,"%.*s n=%zu check=%zu got=%lu expected=%lu\n",
              static_cast<int>(label.size()),label.data(),a.size(),checks,
              static_cast<unsigned long>(candidate),static_cast<unsigned long>(expected));
        std::exit(1);
    }
    ++checks;
}
void short_cases(){
    constexpr std::array<Word,4> values{0,1,p-1, (p+1)/2};
    for(std::size_t n=0, count=1;n<=7;++n,count*=values.size()) {
        for(std::size_t k=0;k<count;++k){
            std::vector<Word> a(n);
            for(std::size_t j=0, m=k;j<n;++j,m/=values.size())a[j]=values[m%values.size()];
            check(a,brute(a),"exhaustive");
        }
    }
    const std::vector<Word> normalize={1,1+p,p-1};
    check(normalize,0,"distinct integer inputs normalize to same residue");
    std::mt19937_64 rng(0x436D49250919ull);
    constexpr std::array<std::size_t,33> sizes={0,1,2,3,7,8,9,15,16,17,30,31,32,33,
          47,63,64,65,95,96,97,127,128,129,255,256,257,511,512,513,1023,1024,1025};
    for(auto n:sizes) {
        for(int t=0;t<18;++t){
            std::vector<Word> a(n);
            for(std::size_t i=0;i<n;++i)a[i]=rng()%p;
            if(n>1 && t%7==0)a[n-1]=a[n/2-1];
            check(a,brute(a),"cutoffs and power-of-two boundaries");
            if(n>1 && t%4==0){
                std::swap(a[0],a[n-1]);
                check(a,brute(a),"one swap");
            }
        }
    }
    std::vector<Word> a(32769);
    for(std::size_t i=0;i<a.size();++i)a[i]=rng()%p;
    a.back()=a.front();
    check(a,0,"one induced collision");
}
void limit_cases(){
    std::vector<Word> a(1u<<17);
    check(a,0,"upper limit constant input");
    const std::size_t n=a.size();
    std::mt19937_64 rng(658967);
    const Word step=901993575, shift=319800164;
    for(std::size_t i=0;i<n;++i)a[i]=(shift+i*step)%p;
    check(a,ap(n,step),"upper limit wrapped arithmetic progression");
    std::vector<std::size_t> perm(n);
    std::iota(perm.begin(),perm.end(),std::size_t(0));
    std::shuffle(perm.begin(),perm.end(),rng);
    const bool odd=odd_permutation(perm);
    const auto previous=a;
    for(std::size_t i=0;i<n;++i)a[i]=previous[perm[i]];
    check(a,odd?neg(ap(n,step)):ap(n,step),"upper limit permuted AP");
    std::swap(a[1],a[n-1]);
    check(a,odd?ap(n,step):neg(ap(n,step)),"upper limit one swap after permuting AP");
    // A non-power-of-two count, with an odd number of pairs.
    a.assign(previous.begin(),previous.end()-1);
    std::reverse(a.begin(),a.end());
    const Word size=a.size();
    const auto v=ap(size,step);
    check(a,(size*(size-1)/2)%2?neg(v):v,"near upper limit reversed AP");
    a.resize(n);
    a[0]=1;
    for(std::size_t i=1;i<n;++i)a[i]=mul(a[i-1],3);
    const auto geometric=gp(n,3);
    if (!geometric) std::abort();
    check(a,geometric,"upper limit geometric sequence");
    const auto unity=pow(3,(p-1)/static_cast<Word>(n));
    if (pow(unity,n)!=1 || pow(unity,n/2)==1) std::abort();
    a[0]=1;
    for(std::size_t i=1;i<n;++i)a[i]=mul(a[i-1],unity);
    check(a,gp(n,unity),"upper limit full group of N-th roots");
    a[n-1]=a[111];
    check(a,0,"upper limit one duplicate in distinct input");
}
}
int main(int argc,char** argv){
    const bool onlymax=argc>1 && std::string_view(argv[1])=="max";
    const bool onlysmall=argc>1 && std::string_view(argv[1])=="small";
    if(!onlymax)short_cases();
    if(!onlysmall)limit_cases();
    std::printf("PASS %zu independent check%s\n",checks,checks==1?"":"s");
}
