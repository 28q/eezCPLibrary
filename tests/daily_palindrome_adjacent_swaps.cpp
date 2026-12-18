#include "../daily/string/PalindromeAdjacentSwaps.hpp"
#include <cassert>
#include <array>
#include <queue>
#include <random>
#include <string>
#include <unordered_set>
using namespace eez::daily;

std::optional<std::uint64_t> bfs(std::string s) {
    std::queue<std::pair<std::string,std::uint64_t>> q;
    std::unordered_set<std::string> seen;
    seen.insert(s);
    q.emplace(s,0);
    while (!q.empty()) {
        auto [a,d]=q.front(); q.pop();
        if (std::equal(a.begin(),a.end(),a.rbegin())) return d;
        for (std::size_t i=1;i<a.size();++i) {
            std::swap(a[i-1],a[i]);
            if (seen.insert(a).second) q.emplace(a,d+1);
            std::swap(a[i-1],a[i]);
        }
    }
    return std::nullopt;
}
void check(const std::string& s) {
    const auto want=bfs(s);
    const auto a=palindrome_adjacent_swaps(s);
    std::vector<std::int64_t> v;
    const std::array<std::int64_t,3> values={std::numeric_limits<std::int64_t>::min(),0,
                                             std::numeric_limits<std::int64_t>::max()};
    for (unsigned char c:s) {
        if (c==0) v.push_back(values[0]);
        else if (c==255) v.push_back(values[2]);
        else v.push_back(c);
    }
    const auto b=palindrome_adjacent_swaps(std::span(v));
    assert(bool(a)==bool(want) && bool(b)==bool(want));
    if (!want) return;
    assert(a->swaps==*want && b->swaps==*want);
    for (const auto& plan:{*a,*b}) {
        auto ids=plan.source_indices;
        assert(ids.size()==s.size());
        std::sort(ids.begin(),ids.end());
        std::string result=s;
        std::uint64_t inv=0;
        for (std::size_t i=0;i<s.size();++i) {
            assert(ids[i]==i);
            result[i]=s[plan.source_indices[i]];
            for (std::size_t j=0;j<i;++j) inv+=plan.source_indices[j]>plan.source_indices[i];
        }
        assert(std::equal(result.begin(),result.end(),result.rbegin()) && inv==plan.swaps);
    }
}
int main() {
    check("aabb"); check("letelt"); check("mamad"); check("asflkj"); check("ntiin");
    assert(palindrome_adjacent_swaps("aabb")->swaps==2);
    assert(palindrome_adjacent_swaps("letelt")->swaps==2);
    for (int n=0,lim=1;n<=7;++n,lim*=3) {
        for (int mask=0;mask<lim;++mask) {
            std::string s(n,'x');
            const char alphabet[]={0,'x',static_cast<char>(255)};
            for (int i=0,v=mask;i<n;++i,v/=3) s[i]=alphabet[v%3];
            check(s);
        }
    }
    std::mt19937 rng(488);
    for (int i=0;i<950;++i) {
        std::string s(rng()%10,'a');
        for (auto& c:s) c=char('a'+rng()%4);
        check(s);
    }
    const std::string big=std::string(200000,'a')+std::string(200000,'b');
    const auto r=palindrome_adjacent_swaps(big);
    assert(r && r->swaps==20000000000ULL);
    for (std::size_t i=0;i<big.size();++i)
        assert(big[r->source_indices[i]]==big[r->source_indices[big.size()-1-i]]);
}
