#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"
#include "../../daily/data-structure/PersistentXorTrie.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    eez::daily::PersistentXorTrie<30> trie(static_cast<std::size_t>(q) * 31);
    auto v = trie.empty();
    while (q--) {
        int type;
        std::uint64_t x;
        std::cin >> type >> x;
        if (type == 0) { if (!trie.count(v, x)) v = trie.insert(v, x); }
        else if (type == 1) { if (trie.count(v, x)) v = trie.erase(v, x); }
        else std::cout << (*trie.kth(v, 0, x) ^ x) << '\n';
    }
}
