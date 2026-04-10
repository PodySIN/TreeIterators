#include <iostream>

template< class T, size_t K >
struct BTree {
  T val[K];
  BTree< T, K >* childs[K + 1];
  BTree< T, K >* parent;
};

template< class T, size_t K >
struct BTreeIt {
  size_t s;
  BTree< T, K >* curr;
};

template< class T, size_t K >
BTree< T, K >* minimum(BTree< T, K >* root)
{
  if (!root) {
    return root;
  }
  while (root->childs[0]) {
    root = root->childs[0];
  }
  return root;
}

template< class T, size_t K >
BTree< T, K >* maximum(BTree< T, K >* root)
{
  if (!root) {
    return root;
  }
  while (root->childs[K]) {
    root = root->childs[K];
  }
  return root;
}

template< class T, size_t K >
BTreeIt< T, K > next(BTreeIt< T, K > it)
{
  BTree< T, K >* next = it.curr;
  size_t ind = it.s;
  if (!next) {
    return it;
  }
  if (next->childs[ind+1]) {
    next = next->childs[ind+1];
    next = minimum(next);
    ind = 0;
    return { ind, next };
  }
  if (ind + 1 < K) {
    return { ind + 1, next };
  }
  BTree< T, K >* parent = next->parent;
  while (parent) {
    for (size_t i = 0; i <= K; i++) {
      if (parent->childs[i] == next) {
        if (i < K) {
          return { i, parent };
        }
        break;
      }
    }
    next = parent;
    parent = next->parent;
  }
  return { 0, nullptr };
}

template< class T, size_t K >
BTreeIt< T, K > prev(BTreeIt< T, K > it)
{
  BTree< T, K >* next = it.curr;
  size_t ind = it.s;
  if (!next) {
    return it;
  }
  if (next->childs[ind]) {
    next = next->childs[ind];
    next = maximum(next);
    return { K - 1, next };
  }
  if (ind > 0) {
    return { ind - 1, next };
  }
  BTree< T, K >* parent = next->parent;
  while (parent) {
    for (size_t i = 0; i <= K; i++) {
      if (parent->childs[i] == next) {
        if (i > 0) {
          return { i - 1, parent };
        }
        break;
      }
    }
    next = parent;
    parent = next->parent;
  }
  return { 0, nullptr };

}

template< class T, size_t K >
bool hasNext(BTreeIt< T, K > it)
{
  return next(it).curr;
}

template< class T, size_t K >
bool hasPrev(BTreeIt< T, K > it)
{
  return prev(it).curr;
}

template< class T, size_t K >
T& val(BTreeIt< T, K > it)
{
  return it.curr->val[it.s];
}

int main() {
  const size_t K = 4;
  BTree<int, K>* n0 = new BTree<int, K>{50, 100, 150, 200};
  BTree<int, K>* n1 = new BTree<int, K>{10, 20, 30, 40};
  BTree<int, K>* n2 = new BTree<int, K>{60, 70, 80, 90};
  BTree<int, K>* n3 = new BTree<int, K>{110, 120, 130, 140};
  BTree<int, K>* n4 = new BTree<int, K>{160, 170, 180, 190};

  BTree<int, K>* n1_left = new BTree<int, K>{1, 2, 3, 4};
  BTree<int, K>* n1_right = new BTree<int, K>{45, 46, 47, 48};
  n1_left->parent = n1;
  n1_right->parent = n1;
  n1->childs[0] = n1_left;
  n1->childs[4] = n1_right;
  
  BTree<int, K>* n4_left = new BTree<int, K>{150, 151, 152, 153};
  BTree<int, K>* n4_mid = new BTree<int, K>{175, 176, 177, 178};
  BTree<int, K>* n4_right = new BTree<int, K>{195, 196, 197, 198};
  n4_left->parent = n4;
  n4_mid->parent = n4;
  n4_right->parent = n4;
  n4->childs[0] = n4_left;
  n4->childs[2] = n4_mid;
  n4->childs[4] = n4_right;
  
  n1->parent = n0;
  n0->childs[0] = n1;
  n2->parent = n0;
  n0->childs[1] = n2;
  n3->parent = n0;
  n0->childs[2] = n3;
  n4->parent = n0;
  n0->childs[3] = n4;
  n0->childs[4] = nullptr;

  std::cout << "Forward: ";
  BTreeIt<int, K> it = {0, minimum(n0)};
  while (hasNext(it)) {
    std::cout << val(it) << " ";
    it = next(it);
  }
  std::cout << val(it) << "\n";
  std::cout << "Backward: ";
  it = {K-1, maximum(n0)};
  while (hasPrev(it)) {
    std::cout << val(it) << " ";
    it = prev(it);
  }
  std::cout << val(it) << "\n"; 
  return 0;
}
