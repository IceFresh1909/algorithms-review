#include <iostream>
#include <string>
#include <vector>

struct Node {
  std::vector<int> a;
  std::vector<int> ch;
  int sz = 0;
};

struct BTree {
  static constexpr int cDegree = 1000;
  static constexpr int cNone = 2000000000;
  std::vector<Node> tree;
  int root = 0;

  BTree() { tree.push_back(Node()); }

  int NewNode() {
    int v = static_cast<int>(tree.size());
    tree.push_back(Node());
    return v;
  }

  void Fix(int v) {
    tree[v].sz = static_cast<int>(tree[v].a.size());
    for (int u : tree[v].ch) {
      tree[v].sz += tree[u].sz;
    }
  }

  int Pos(int v, int x) {
    int l = 0;
    int r = static_cast<int>(tree[v].a.size());
    while (l < r) {
      int m = (l + r) / 2;
      if (tree[v].a[m] < x) {
        l = m + 1;
      } else {
        r = m;
      }
    }
    return l;
  }

  bool Exists(int x) {
    int v = root;
    while (v != 0) {
      int i = Pos(v, x);
      if (i < static_cast<int>(tree[v].a.size()) && tree[v].a[i] == x) {
        return true;
      }
      if (tree[v].ch.empty()) {
        return false;
      }
      v = tree[v].ch[i];
    }
    return false;
  }

  void Split(int v, int i) {
    int u = tree[v].ch[i];
    int b = NewNode();
    int x = tree[u].a[cDegree - 1];

    for (int j = cDegree; j < 2 * cDegree - 1; ++j) {
      tree[b].a.push_back(tree[u].a[j]);
    }
    tree[u].a.resize(cDegree - 1);

    if (!tree[u].ch.empty()) {
      for (int j = cDegree; j < 2 * cDegree; ++j) {
        tree[b].ch.push_back(tree[u].ch[j]);
      }
      tree[u].ch.resize(cDegree);
    }

    tree[v].a.insert(tree[v].a.begin() + i, x);
    tree[v].ch.insert(tree[v].ch.begin() + i + 1, b);
    Fix(u);
    Fix(b);
    Fix(v);
  }

  void InsertNode(int v, int x) {
    int i = Pos(v, x);
    if (tree[v].ch.empty()) {
      tree[v].a.insert(tree[v].a.begin() + i, x);
    } else {
      int u = tree[v].ch[i];
      if (static_cast<int>(tree[u].a.size()) == 2 * cDegree - 1) {
        Split(v, i);
        if (x > tree[v].a[i]) {
          ++i;
        }
      }
      InsertNode(tree[v].ch[i], x);
    }
    Fix(v);
  }

  void Insert(int x) {
    if (Exists(x)) {
      return;
    }
    if (root == 0) {
      root = NewNode();
      tree[root].a.push_back(x);
      Fix(root);
      return;
    }
    if (static_cast<int>(tree[root].a.size()) == 2 * cDegree - 1) {
      int v = NewNode();
      tree[v].ch.push_back(root);
      root = v;
      Split(root, 0);
    }
    InsertNode(root, x);
  }

  int GetMin(int v) {
    while (!tree[v].ch.empty()) {
      v = tree[v].ch[0];
    }
    return tree[v].a[0];
  }

  int GetMax(int v) {
    while (!tree[v].ch.empty()) {
      v = tree[v].ch.back();
    }
    return tree[v].a.back();
  }

  void Join(int v, int i) {
    int a = tree[v].ch[i];
    int b = tree[v].ch[i + 1];

    tree[a].a.push_back(tree[v].a[i]);
    for (int x : tree[b].a) {
      tree[a].a.push_back(x);
    }
    for (int u : tree[b].ch) {
      tree[a].ch.push_back(u);
    }

    tree[v].a.erase(tree[v].a.begin() + i);
    tree[v].ch.erase(tree[v].ch.begin() + i + 1);
    Fix(a);
    Fix(v);
  }

  void BorrowLeft(int v, int i) {
    int a = tree[v].ch[i - 1];
    int b = tree[v].ch[i];

    tree[b].a.insert(tree[b].a.begin(), tree[v].a[i - 1]);
    tree[v].a[i - 1] = tree[a].a.back();
    tree[a].a.pop_back();

    if (!tree[a].ch.empty()) {
      tree[b].ch.insert(tree[b].ch.begin(), tree[a].ch.back());
      tree[a].ch.pop_back();
    }
    Fix(a);
    Fix(b);
    Fix(v);
  }

  void BorrowRight(int v, int i) {
    int a = tree[v].ch[i];
    int b = tree[v].ch[i + 1];

    tree[a].a.push_back(tree[v].a[i]);
    tree[v].a[i] = tree[b].a.front();
    tree[b].a.erase(tree[b].a.begin());

    if (!tree[b].ch.empty()) {
      tree[a].ch.push_back(tree[b].ch.front());
      tree[b].ch.erase(tree[b].ch.begin());
    }
    Fix(a);
    Fix(b);
    Fix(v);
  }

  void EraseNode(int v, int x) {
    int i = Pos(v, x);
    int m = static_cast<int>(tree[v].a.size());

    if (i < m && tree[v].a[i] == x) {
      if (tree[v].ch.empty()) {
        tree[v].a.erase(tree[v].a.begin() + i);
      } else {
        int a = tree[v].ch[i];
        int b = tree[v].ch[i + 1];

        if (static_cast<int>(tree[a].a.size()) >= cDegree) {
          int y = GetMax(a);
          tree[v].a[i] = y;
          EraseNode(a, y);
        } else if (static_cast<int>(tree[b].a.size()) >= cDegree) {
          int y = GetMin(b);
          tree[v].a[i] = y;
          EraseNode(b, y);
        } else {
          Join(v, i);
          EraseNode(a, x);
        }
      }
    } else if (!tree[v].ch.empty()) {
      int a = tree[v].ch[i];

      if (static_cast<int>(tree[a].a.size()) == cDegree - 1) {
        if (i > 0 &&
            static_cast<int>(tree[tree[v].ch[i - 1]].a.size()) >= cDegree) {
          BorrowLeft(v, i);
        } else if (i < m && static_cast<int>(
                                tree[tree[v].ch[i + 1]].a.size()) >= cDegree) {
          BorrowRight(v, i);
        } else if (i < m) {
          Join(v, i);
        } else {
          Join(v, i - 1);
          --i;
        }
      }
      EraseNode(tree[v].ch[i], x);
    }
    Fix(v);
  }

  void Delete(int x) {
    if (!Exists(x)) {
      return;
    }
    EraseNode(root, x);
    if (tree[root].a.empty()) {
      if (tree[root].ch.empty()) {
        root = 0;
      } else {
        root = tree[root].ch[0];
      }
    }
  }

  int Next(int x) {
    int ans = cNone;
    int v = root;
    while (v != 0) {
      int i = Pos(v, x);
      if (i < static_cast<int>(tree[v].a.size()) && tree[v].a[i] == x) {
        ++i;
      }
      if (i < static_cast<int>(tree[v].a.size())) {
        ans = tree[v].a[i];
      }
      if (tree[v].ch.empty()) {
        break;
      }
      v = tree[v].ch[i];
    }
    return ans;
  }

  int Prev(int x) {
    int ans = cNone;
    int v = root;
    while (v != 0) {
      int i = Pos(v, x);
      if (i > 0) {
        ans = tree[v].a[i - 1];
      }
      if (tree[v].ch.empty()) {
        break;
      }
      v = tree[v].ch[i];
    }
    return ans;
  }

  int GetKth(int v, int k) {
    int m = static_cast<int>(tree[v].a.size());
    for (int i = 0; i < m; ++i) {
      int s = 0;
      if (!tree[v].ch.empty()) {
        s = tree[tree[v].ch[i]].sz;
      }
      if (k < s) {
        return GetKth(tree[v].ch[i], k);
      }
      k -= s;
      if (k == 0) {
        return tree[v].a[i];
      }
      --k;
    }
    return GetKth(tree[v].ch[m], k);
  }

  int Kth(int k) {
    if (k < 0 || k >= tree[root].sz) {
      return cNone;
    }
    return GetKth(root, k);
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  BTree tree;
  std::string op;
  int x;
  while (std::cin >> op >> x) {
    if (op == "insert") {
      tree.Insert(x);
    } else if (op == "delete") {
      tree.Delete(x);
    } else if (op == "exists") {
      if (tree.Exists(x)) {
        std::cout << "true\n";
      } else {
        std::cout << "false\n";
      }
    } else {
      int ans = BTree::cNone;
      if (op == "next") {
        ans = tree.Next(x);
      } else if (op == "prev") {
        ans = tree.Prev(x);
      } else {
        ans = tree.Kth(x);
      }
      if (ans == BTree::cNone) {
        std::cout << "none\n";
      } else {
        std::cout << ans << '\n';
      }
    }
  }
  return 0;
}
