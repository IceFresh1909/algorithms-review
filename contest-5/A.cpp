#include <iostream>
#include <vector>

struct Node {
  int x = 0;
  int left = 0;
  int right = 0;
  int h = 1;
};

struct AVLTree {
  std::vector<Node> tree;
  int root = 0;

  AVLTree() {
    tree.push_back(Node());
    tree[0].h = 0;
  }

  void FixHeight(int v) {
    int a = tree[tree[v].left].h;
    int b = tree[tree[v].right].h;
    if (a > b) {
      tree[v].h = a + 1;
    } else {
      tree[v].h = b + 1;
    }
  }

  int GetBalance(int v) const {
    return tree[tree[v].right].h - tree[tree[v].left].h;
  }

  int RotateLeft(int v) {
    int u = tree[v].right;
    tree[v].right = tree[u].left;
    tree[u].left = v;
    FixHeight(v);
    FixHeight(u);
    return u;
  }

  int RotateRight(int v) {
    int u = tree[v].left;
    tree[v].left = tree[u].right;
    tree[u].right = v;
    FixHeight(v);
    FixHeight(u);
    return u;
  }

  int Balance(int v) {
    FixHeight(v);
    int d = GetBalance(v);
    if (d == 2) {
      int u = tree[v].right;
      if (GetBalance(u) < 0) {
        tree[v].right = RotateRight(u);
      }
      return RotateLeft(v);
    }
    if (d == -2) {
      int u = tree[v].left;
      if (GetBalance(u) > 0) {
        tree[v].left = RotateLeft(u);
      }
      return RotateRight(v);
    }
    return v;
  }

  int InsertNode(int v, int x) {
    if (v == 0) {
      int new_v = static_cast<int>(tree.size());
      tree.push_back({x, 0, 0, 1});
      return new_v;
    }
    if (x == tree[v].x) {
      return v;
    }
    if (x < tree[v].x) {
      int u = InsertNode(tree[v].left, x);
      tree[v].left = u;
    } else {
      int u = InsertNode(tree[v].right, x);
      tree[v].right = u;
    }
    return Balance(v);
  }

  void Insert(int x) { root = InsertNode(root, x); }

  int LowerBound(int x) {
    int v = root;
    int ans = -1;
    while (v != 0) {
      if (tree[v].x >= x) {
        ans = tree[v].x;
        v = tree[v].left;
      } else {
        v = tree[v].right;
      }
    }
    return ans;
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  const int c_mod = 1000000000;
  int q;
  std::cin >> q;
  AVLTree tree;
  int last_ans = -2;
  for (int i = 0; i < q; ++i) {
    char z;
    int x;
    std::cin >> z >> x;
    if (z == '+') {
      if (last_ans != -2) {
        x = (x + last_ans) % c_mod;
      }
      tree.Insert(x);
      last_ans = -2;
    } else {
      last_ans = tree.LowerBound(x);
      std::cout << last_ans << '\n';
    }
  }
  return 0;
}
