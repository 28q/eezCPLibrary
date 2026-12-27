#include "../daily/algorithm/VerticalCorridorDistance.hpp"
#include "../daily/algorithm/DownhillSinkLabels.hpp"
#include "../daily/algorithm/OrderedStripeRepainting.hpp"
#include "../daily/algorithm/LexicographicLitterRoute.hpp"
#include "../daily/algorithm/KnightPassGridRoute.hpp"
#include "../daily/algorithm/CoveredRowColumnSelection.hpp"
#include "../daily/algorithm/BudgetedLossWaiverPath.hpp"
#include "../daily/algorithm/OrderedSkewerPacking.hpp"
#include "../daily/algorithm/MaskingTapeRegions.hpp"
#include "../daily/algorithm/RainbowRotationGroups.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  if (!b) {
    throw std::logic_error("case " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 gen(202624);
int rd(int n) { return gen() % n; }
int man(int i, int j, int w) { return std::abs(i / w - j / w) + std::abs(i % w - j % w); }
void corridors() {
  for (int it = 0; it < 220; ++it) {
    int n = 1 + rd(7), w = 6;
    std::vector<std::pair<int, int>> ranges;
    for (int i = 0; i < n; ++i) {
      int mid =
          i ? ranges.back().first + rd(ranges.back().second - ranges.back().first + 1) : rd(w);
      int lo = rd(mid + 1), hi = mid + rd(w - mid);
      ranges.emplace_back(lo, hi);
    }
    VerticalCorridorDistance index(ranges);
    auto ok = [&](int i) { return ranges[i / w].first <= i % w && i % w <= ranges[i / w].second; };
    for (int s = 0; s < n * w; ++s) {
      if (ok(s)) {
        std::vector<int> dist(n * w, -1), q{s};
        dist[s] = 0;
        for (std::size_t z = 0; z < q.size(); ++z) {
          int i = q[z];
          for (int j = 0; j < n * w; ++j) {
            if (ok(j) && man(i, j, w) == 1 && dist[j] < 0) {
              dist[j] = dist[i] + 1;
              q.push_back(j);
            }
          }
        }
        for (int t = 0; t < n * w; ++t) {
          if (ok(t)) {
            ck(index.distance(s / w, s % w, t / w, t % w) == dist[t]);
          }
        }
      }
    }
  }
  VerticalCorridorDistance extreme({{INT32_MIN, INT32_MAX}});
  ck(extreme.distance(0, INT32_MIN, 0, INT32_MAX) == 4294967295LL);
}
void ridges() {
  for (int it = 0; it < 550; ++it) {
    int h = 1 + rd(5), w = 1 + rd(5), n = h * w;
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rd(9);
      }
    }
    auto v = downhill_sink_labels(a);
    for (int s = 0; s < n; ++s) {
      std::set<int> reachable{s}, sinks;
      std::vector<int> q{s};
      for (std::size_t z = 0; z < q.size(); ++z) {
        int i = q[z], next = 0;
        for (int j = 0; j < n; ++j) {
          if (man(i, j, w) == 1 && a[j / w][j % w] < a[i / w][i % w]) {
            ++next;
            if (reachable.insert(j).second) {
              q.push_back(j);
            }
          }
        }
        if (!next) {
          sinks.insert(i);
        }
      }
      ck(v[s / w][s % w] == (sinks.size() == 1 ? *sinks.begin() : -1));
    }
  }
}
void bands() {
  for (int it = 0; it < 800; ++it) {
    int h = 1 + rd(7), w = rd(6), k = rd(h + 2);
    std::string p;
    while (int(p.size()) < k) {
      p += char('A' + rd(3));
    }
    Bits a(h, std::string(w, 'A'));
    for (auto &row : a) {
      for (auto &x : row) {
        x += rd(4);
      }
    }
    auto x = ordered_stripe_repainting(a, p);
    int want = 1000000;
    for (int mask = 0; mask < 1 << (h - 1); ++mask) {
      if (1 + std::popcount(unsigned(mask)) == k) {
        int j = 0, v = 0;
        for (int r = 0; r < h; ++r) {
          if (r && ((mask >> (r - 1)) & 1)) {
            ++j;
          }
          for (char c : a[r]) {
            v += c != p[j];
          }
        }
        want = std::min(want, v);
      }
    }
    ck(bool(x) == (want < 1000000));
    if (x) {
      ck(x->first == want && int(x->second.size()) == k && x->second[0] == 0);
      int score = 0;
      for (int j = 0; j < k; ++j) {
        int e = j + 1 < k ? x->second[j + 1] : h;
        ck(0 <= x->second[j] && x->second[j] < e && e <= h);
        for (int r = x->second[j]; r < e; ++r) {
          for (char c : a[r]) {
            score += c != p[j];
          }
        }
      }
      ck(score == want);
    }
  }
}
void roads() {
  for (int it = 0; it < 450; ++it) {
    int h = 1 + rd(4), w = 1 + rd(4), n = h * w, s = rd(n), t = rd(n), k = rd(4);
    Bits a(h, std::string(w, '.')), b(h, std::string(w, '0'));
    for (int i = 0; i < n; ++i) {
      a[i / w][i % w] = ".g#"[rd(3)];
      if (i == s || i == t) {
        a[i / w][i % w] = '.';
      }
      b[i / w][i % w] = a[i / w][i % w] == '#' ? '1' : '0';
    }
    Cell S{s / w, s % w}, T{t / w, t % w};
    constexpr int inf = 999999;
    std::vector<int> shortest(n, inf);
    shortest[s] = 0;
    for (int step = 0; step < n - 1; ++step) {
      auto next = shortest;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          if (man(i, j, w) == 1 && a[j / w][j % w] != '#') {
            int v = 0;
            if (j != s && j != t) {
              if (a[j / w][j % w] == 'g') {
                v = n + 1;
              } else {
                for (int x = 0; x < n; ++x) {
                  if (man(j, x, w) == 1 && a[x / w][x % w] == 'g') {
                    v = 1;
                  }
                }
              }
            }
            next[j] = std::min(next[j], shortest[i] + v);
          }
        }
      }
      shortest.swap(next);
    }
    auto z = lexicographic_litter_route(a, S, T);
    ck(bool(z) == (shortest[t] != inf));
    if (z) {
      ck(z->first * (n + 1) + z->second == shortest[t]);
    }
    std::vector<int> dist(n * (k + 1), inf);
    dist[s] = 0;
    for (int step = 0; step < n - 1; ++step) {
      auto next = dist;
      for (int h0 = 0; h0 <= k; ++h0) {
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < n; ++j) {
            if (b[j / w][j % w] == '0') {
              int dy = std::abs(i / w - j / w), dx = std::abs(i % w - j % w), leap = dx * dy == 2;
              if (dx + dy == 1 || (leap && h0 < k)) {
                int nd = (h0 + leap) * n + j;
                next[nd] = std::min(next[nd], dist[h0 * n + i] + 1);
              }
            }
          }
        }
      }
      dist.swap(next);
    }
    int ans = inf;
    for (int j = 0; j <= k; ++j) {
      ans = std::min(ans, dist[j * n + t]);
    }
    ck(knight_pass_grid_route(b, S, T, k) == (ans == inf ? -1 : ans));
  }
}
void selections() {
  for (int i = 0; i < 700; ++i) {
    int h = 1 + rd(7), w = rd(7), k = rd(w + 1);
    Bits a(h, std::string(w, '0'));
    for (auto &row : a) {
      for (auto &x : row) {
        x += rd(2);
      }
    }
    auto score = [&](const std::vector<int> &sel) {
      int cnt = 0;
      for (const auto &row : a) {
        bool ok = true;
        for (int c = 0; c < w; ++c) {
          if (row[c] == '1' && std::find(sel.begin(), sel.end(), c) == sel.end()) {
            ok = false;
          }
        }
        cnt += ok;
      }
      return cnt;
    };
    int want = -1;
    for (int m = 0; m < 1 << w; ++m) {
      std::vector<int> s;
      for (int j = 0; j < w; ++j) {
        if (m >> j & 1) {
          s.push_back(j);
        }
      }
      if (int(s.size()) == k) {
        want = std::max(want, score(s));
      }
    }
    auto [v, c] = covered_row_column_selection(a, k);
    ck(v == want && int(c.size()) == k && v == score(c));
  }
}
void waiver() {
  for (int it = 0; it < 800; ++it) {
    int h = 1 + rd(5), w = 1 + rd(5), k = rd(7);
    Matrix b(h, std::vector<std::int32_t>(w));
    for (auto &row : b) {
      for (auto &x : row) {
        x = rd(19) - 11;
      }
    }
    std::int64_t best = std::numeric_limits<std::int64_t>::min();
    for (int m = 0; m < 1 << (h + w - 2); ++m) {
      if (std::popcount(unsigned(m)) == h - 1) {
        std::vector<int> neg;
        int r = 0, c = 0;
        std::int64_t val = 0;
        for (int e = 0; e < h + w - 1; ++e) {
          val += b[r][c];
          if (b[r][c] < 0) {
            neg.push_back(b[r][c]);
          }
          if (m >> e & 1) {
            ++r;
          } else {
            ++c;
          }
        }
        std::sort(neg.begin(), neg.end());
        for (int j = 0; j < std::min(k, int(neg.size())); ++j) {
          val -= neg[j];
        }
        best = std::max(best, val);
      }
    }
    ck(budgeted_loss_waiver_path(b, k) == best);
  }
}
void skewers() {
  for (int it = 0; it < 1600; ++it) {
    int h = 1 + rd(5), w = 1 + rd(6);
    Bits a(h, std::string(w, 'R'));
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        a[r][c] = std::string("RGW")[(it % 3 ? (r + c + rd(2)) : rd(3)) % 3];
      }
    }
    std::vector<unsigned> cand;
    for (int i = 0; i < h * w; ++i) {
      for (int d : {1, w}) {
        if (d == 1 && i % w + 2 >= w) {
          continue;
        }
        if (i + 2 * d >= h * w) {
          continue;
        }
        if (a[i / w][i % w] == 'R' && a[(i + d) / w][(i + d) % w] == 'G' &&
            a[(i + 2 * d) / w][(i + 2 * d) % w] == 'W') {
          cand.push_back((1U << i) | (1U << (i + d)) | (1U << (i + 2 * d)));
        }
      }
    }
    if (w == 1) {
      cand.clear();
      for (int i = 0; i + 2 < h; ++i) {
        if (a[i][0] == 'R' && a[i + 1][0] == 'G' && a[i + 2][0] == 'W') {
          cand.push_back(7u << i);
        }
      }
    }
    auto best = [&](auto &&self, int j, unsigned mask) -> int {
      if (j == int(cand.size())) {
        return 0;
      }
      int no = self(self, j + 1, mask);
      if (!(mask & cand[j])) {
        return std::max(no, 1 + self(self, j + 1, mask | cand[j]));
      }
      return no;
    };
    ck(ordered_skewer_packing(a) == best(best, 0, 0));
  }
}
void tape() {
  for (int it = 0; it < 1000; ++it) {
    int w = 1 + rd(8), h = 1 + rd(8);
    std::vector<std::array<int, 4>> rs;
    std::vector<int> g(w * h);
    for (int j = 0, n = rd(8); j < n; ++j) {
      int l = rd(w), u = rd(h), r = l + 1 + rd(w - l), b = u + 1 + rd(h - u);
      rs.push_back({l, u, r, b});
      for (int y = u; y < b; ++y) {
        for (int x = l; x < r; ++x) {
          g[y * w + x] = 1;
        }
      }
    }
    std::vector<std::int64_t> ans;
    for (int i = 0; i < h * w; ++i) {
      if (!g[i]) {
        std::vector<int> q{i};
        g[i] = 1;
        for (std::size_t z = 0; z < q.size(); ++z) {
          for (int j = 0; j < h * w; ++j) {
            if (!g[j] && man(j, q[z], w) == 1) {
              q.push_back(j);
              g[j] = 1;
            }
          }
        }
        ans.push_back(q.size());
      }
    }
    std::sort(ans.begin(), ans.end());
    ck(masking_tape_regions(w, h, rs) == ans);
  }
}
std::pair<std::int64_t, Matrix> play(Matrix a) {
  int n = a.size();
  std::int64_t score = 0;
  auto grav = [&]() {
    bool moved = true;
    while (moved) {
      moved = false;
      for (int r = 0; r + 1 < n; ++r) {
        for (int c = 0; c < n; ++c) {
          if (a[r][c] >= 0 && a[r + 1][c] == -2) {
            std::swap(a[r][c], a[r + 1][c]);
            moved = true;
          }
        }
      }
    }
  };
  while (true) {
    std::array<int, 3> best{1, 0, -1};
    std::set<int> choice;
    for (int seed = 0; seed < n * n; ++seed) {
      if (a[seed / n][seed % n] > 0) {
        int col = a[seed / n][seed % n];
        std::set<int> group{seed};
        for (int rep = 0; rep < n * n; ++rep) {
          for (int x = 0; x < n * n; ++x) {
            if (!group.contains(x) && (a[x / n][x % n] == 0 || a[x / n][x % n] == col)) {
              for (int y : group) {
                if (man(x, y, n) == 1) {
                  group.insert(x);
                  break;
                }
              }
            }
          }
        }
        int sep = 0, first = n * n;
        for (int j : group) {
          if (a[j / n][j % n] == 0) {
            ++sep;
          } else {
            first = std::min(first, j);
          }
        }
        std::array<int, 3> key{int(group.size()), sep, first};
        if (group.size() >= 2 && key > best) {
          best = key;
          choice = group;
        }
      }
    }
    if (choice.empty()) {
      break;
    }
    score += int(choice.size() * choice.size());
    for (int i : choice) {
      a[i / n][i % n] = -2;
    }
    grav();
    for (int r = 0; r < n; ++r) {
      for (int c = 0; c < r; ++c) {
        std::swap(a[r][c], a[c][r]);
      }
    }
    std::reverse(a.begin(), a.end());
    grav();
  }
  return {score, a};
}
void games() {
  for (int i = 0; i < 450; ++i) {
    int n = 1 + rd(4);
    Matrix a(n, std::vector<std::int32_t>(n));
    for (auto &row : a) {
      for (auto &x : row) {
        x = rd(6) - 2;
      }
    }
    ck(rainbow_rotation_groups(a) == play(a));
  }
}
} // namespace
int main() {
  corridors();
  ridges();
  bands();
  roads();
  selections();
  waiver();
  skewers();
  tape();
  games();
  std::cout << checks << " independent checks\n";
}
