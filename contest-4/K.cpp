#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Point {
  int x;
  int y;
  long long w;
};

struct FenwickTree {
  std::vector<int> x_crd;
  std::vector<std::vector<int>> y_crd;
  std::vector<std::vector<long long>> tree;
  int n;

  FenwickTree(const std::vector<Point>& points) {
    for (int i = 1; i < static_cast<int>(points.size()); ++i) {
      x_crd.push_back(points[i].x);
    }
    std::sort(x_crd.begin(), x_crd.end());
    auto last_x = std::unique(x_crd.begin(), x_crd.end());
    x_crd.erase(last_x, x_crd.end());
    n = static_cast<int>(x_crd.size());
    y_crd.resize(n + 1);
    tree.resize(n + 1);
    for (int i = 1; i < static_cast<int>(points.size()); ++i) {
      auto it = std::lower_bound(x_crd.begin(), x_crd.end(), points[i].x);
      int pos = static_cast<int>(it - x_crd.begin()) + 1;
      while (pos <= n) {
        y_crd[pos].push_back(points[i].y);
        pos += pos & -pos;
      }
    }
    for (int i = 1; i <= n; ++i) {
      std::sort(y_crd[i].begin(), y_crd[i].end());
      auto last_y = std::unique(y_crd[i].begin(), y_crd[i].end());
      y_crd[i].erase(last_y, y_crd[i].end());
      tree[i].resize(y_crd[i].size() + 1);
    }
  }

  void Update(int x, int y, long long d) {
    auto it_x = std::lower_bound(x_crd.begin(), x_crd.end(), x);
    int pos = static_cast<int>(it_x - x_crd.begin()) + 1;
    while (pos <= n) {
      auto it_y = std::lower_bound(y_crd[pos].begin(), y_crd[pos].end(), y);
      int j = static_cast<int>(it_y - y_crd[pos].begin()) + 1;
      while (j < static_cast<int>(tree[pos].size())) {
        tree[pos][j] += d;
        j += j & -j;
      }
      pos += pos & -pos;
    }
  }

  long long GetSum(int x, int y) {
    long long ans = 0;
    auto it_x = std::upper_bound(x_crd.begin(), x_crd.end(), x);
    int pos = static_cast<int>(it_x - x_crd.begin());
    while (pos > 0) {
      auto it_y = std::upper_bound(y_crd[pos].begin(), y_crd[pos].end(), y);
      int j = static_cast<int>(it_y - y_crd[pos].begin());
      while (j > 0) {
        ans += tree[pos][j];
        j -= j & -j;
      }
      pos -= pos & -pos;
    }
    return ans;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  std::cin >> n;
  std::vector<Point> points(n + 1);
  for (int i = 1; i <= n; ++i) {
    std::cin >> points[i].x >> points[i].y >> points[i].w;
  }
  FenwickTree tree(points);
  for (int i = 1; i <= n; ++i) {
    tree.Update(points[i].x, points[i].y, points[i].w);
  }
  int q;
  std::cin >> q;
  for (int i = 0; i < q; ++i) {
    std::string z;
    std::cin >> z;
    if (z == "get") {
      int a;
      int b;
      std::cin >> a >> b;
      std::cout << tree.GetSum(a, b) << '\n';
    } else {
      int j;
      long long w;
      std::cin >> j >> w;
      long long d = w - points[j].w;
      tree.Update(points[j].x, points[j].y, d);
      points[j].w = w;
    }
  }
  return 0;
}
