#include <iostream>
#include <vector>

struct Node {
  int left = 0;
  int right = 0;
  int sum = 0;
};

struct SegmentTree {
  std::vector<Node> tree;

  SegmentTree() { tree.push_back(Node()); }

  int Update(int v, int l, int r, int x) {
    int new_v = static_cast<int>(tree.size());
    tree.push_back(tree[v]);
    ++tree[new_v].sum;
    if (l == r) {
      return new_v;
    }
    int mid = (l + r) / 2;
    if (x <= mid) {
      int child = Update(tree[v].left, l, mid, x);
      tree[new_v].left = child;
    } else {
      int child = Update(tree[v].right, mid + 1, r, x);
      tree[new_v].right = child;
    }
    return new_v;
  }

  int GetSum(int v, int l, int r, int ql, int qr) {
    if (r < ql || l > qr || v == 0) {
      return 0;
    }
    if (ql <= l && r <= qr) {
      return tree[v].sum;
    }
    int mid = (l + r) / 2;
    return GetSum(tree[v].left, l, mid, ql, qr) +
           GetSum(tree[v].right, mid + 1, r, ql, qr);
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  int q;
  std::cin >> n >> q;
  SegmentTree tree;
  std::vector<int> root(n + 1);
  for (int i = 1; i <= n; ++i) {
    int x;
    std::cin >> x;
    root[i] = tree.Update(root[i - 1], 1, n, x);
  }
  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    int x;
    int y;
    std::cin >> l >> r >> x >> y;
    int answer =
        tree.GetSum(root[r], 1, n, x, y) - tree.GetSum(root[l - 1], 1, n, x, y);
    std::cout << answer << '\n';
  }
  return 0;
}
