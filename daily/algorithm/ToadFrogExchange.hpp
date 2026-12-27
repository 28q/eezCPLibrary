#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToadFrogExchange.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/ToadFrogExchange.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <map>
#include <string>
namespace eez::daily {
// > moves right, < moves left, into the unique hole; jump exactly one opposing animal or slide.
inline std::optional<std::vector<int>> toad_frog_exchange(const std::string &p, const std::string &q,
                                                          std::size_t limit = 100000) {
    using namespace transport_detail;
    check(p.size() == q.size() && limit > 0);
    int n = size(p.size());
    if (n > 25)
        throw std::length_error("toad row width");
    for (auto x : {&p, &q}) {
        check(std::count(x->begin(), x->end(), '.') == 1);
        for (char c : *x)
            check(c == '>' || c == '<' || c == '.');
    }
    if (std::count(p.begin(), p.end(), '>') != std::count(q.begin(), q.end(), '>'))
        return std::nullopt;
    std::map<std::string, int> seen{{p, 0}};
    std::vector<std::string> s{p};
    std::vector<std::pair<int, int>> pred{{-1, -1}};
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == q) {
            std::vector<int> ans;
            for (int j = int(i); pred[j].first >= 0; j = pred[j].first)
                ans.push_back(pred[j].second);
            std::reverse(ans.begin(), ans.end());
            return ans;
        }
        int h = int(s[i].find('.'));
        for (int delta : {-2, -1, 1, 2}) {
            int v = h + delta;
            char mover = delta < 0 ? '>' : '<';
            if (v < 0 || v >= n || s[i][v] != mover ||
                (std::abs(delta) == 2 && s[i][(h + v) / 2] == mover))
                continue;
            auto t = s[i];
            std::swap(t[h], t[v]);
            if (seen.contains(t))
                continue;
            if (s.size() >= limit)
                throw std::length_error("toad state budget");
            seen[t] = size(s.size());
            s.push_back(std::move(t));
            pred.emplace_back(int(i), v);
        }
    }
    return std::nullopt;
}
} // namespace eez::daily
