#include <iostream>

template< class T >
struct BiTree {
  T val;
  BiTree< T > *lt, *rt, *parent;
};

template< class T >
struct BiTreeIt {
  BiTree< T >* curr;
};

template< class T >
BiTree< T >* minimum(BiTree< T >* root)
{
  if (!root) {
    return root;
  }
  while (root->lt) {
    root = root->lt;
  }
  return root;
}

template< class T >
BiTree< T >* maximum(BiTree< T >* root)
{
  if (!root) {
    return root;
  }
  while (root->rt) {
    root = root->lt;
  }
  return root;
}

template< class T >
T& value(BiTreeIt< T > it)
{
  return it.curr->val;
}

template< class T >
BiTreeIt< T > next(BiTreeIt< T > it)
{
  BiTree< T >* next = it.curr;
  if (next->rt) {
    next = next->rt;
    next = minimum(next);
  } else {
    parent = next->parent;
    while (parent) {
      if (parent && parent->lt != next) {
        next = parent;
        parent = next->parent;
      }
    }
    next = parent;
    }
  }
  return { next };
}

template< class T >
BiTreeIt< T > prev(BiTreeIt< T > it)
{
  BiTree< T >* next = it.curr;
  if (next->lt) {
    next = next->lt;
    next = maximum(next);
  } else {
    parent = next->parent;
    while (parent) {
      if (parent && parent->rt != next) {
        next = parent;
        parent = next->parent;
      }
    }
    next = parent;
    }
  }
  return { next };
}

template< class T >
bool hasNext(BiTreeIt< T > it)
{
  return next(it).curr;
}

template< class T >
bool hasPrev(BiTreeIt< T > it)
{
  return prev(it).curr;
}

template< class T, class F >
F traverse(BiTree< T >* root, F f)
{
  if (!root) {
    return f;
  }
  root = minimum(root);
  BiTree< T >* next = root;
  BiTree< T >* parent = root;
  while (next) {
    f(next->val);
    if (next->rt) {
      next = next->rt;
      next = minimum(next);
    } else {
      parent = next->parent;
      while (parent) {
        if (parent && parent->lt != next) {
          next = parent;
          parent = next->parent;
        }
      }
      next = parent;
      }
    }
  }
  return f;
}

template< class T >
struct TriTree {
  T val0, val1;
  TriTree< T >* lt, *mid, *rt, *parent;
};

template< class T >
struct TriTreeIt {
  size_t s;
  TriTree< T >* curr;
};

template< class T >
TriTree< T >* minimum(TriTree< T >* root)
{
  if (!root) {
    return root;
  }
  while (root->lt) {
    root = root->lt;
  }
  return root;
}

template< class T >
TriTree< T >* maximum(TriTree< T >* root)
{
  if (!root) {
    return root;
  }
  while (root->rt) {
    root = root->rt;
  }
  return root;
}

template< class T >
T& val(TriTreeIt< T > it)
{
  if (s == 0) {
    return it.curr->val0;
  }
  return it.curr->val1;
}

template< class T >
TriTreeIt< T > next(TriTreeIt< T > it)
{
  TriTree< T >* next = it.curr;
  size_t ind = it.s;
  if (!next) {
    return it;
  }
  if (ind == 0) {
    if (next->mid) {
      next = next->mid;
      next = minimum(next);
      ind = 0;
    } else {
      ind = 1;
    }
  } else {
    if (next->rt) {
      next = next->rt;
      next = minimum(next);
      ind = 0;
    } else {
      TriTree< T >* parent = next->parent;
      while (parent) {
        if (parent->lt == next) {
          ind = 0;
          break;
        }
        if (parent->mid == next) {
          ind = 1;
          break;
        }
        next = parent;
        parent = next->parent;
      }
      next = parent;
    }
  }
  return { ind, next };
}

template< class T >
TriTreeIt< T > prev(TriTreeIt< T > it)
{
  TriTree< T >* next = it.curr;
  size_t ind = it.s;
  if (!next) {
    return it;
  }
  if (ind == 1) {
    if (next->mid) {
      next = next->mid;
      next = minimum(next);
      ind = 1;
    } else {
      ind = 0;
    }
  }
  else {
    if (next->lt) {
      next = next->lt;
      next = maximum(next);
      ind = 0;
    } else {
      TriTree< T >* parent = next->parent;
      while (parent) {
        if (parent->rt == next) {
          ind = 1;
          break;
        }
        if (parent->mid == next) {
          ind = 0;
          break;
        }
        next = parent;
        parent = next->parent;
      }
      next = parent;
    }
  }
  return { ind, next };
}

template< class T >
bool hasNext(TriTreeIt< T > it)
{
  return next(it).curr;
}

template< class T >
bool hasPrev(TriTreeIt< T > it)
{
  return prev(it).curr;
}

template< class T, size_t K >
struct BTree {
  T val[K];
  BTree< T, K >* childs[K + 1];
  BTree< T, K >* parent;
};

template< class T, size_t K >
struct BTreeIt {
  size_t s;
  BTree< T, K >* current;
};

template< class T, size_t K >
template< class T, size_t K >
template< class T, size_t K >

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

int main()
{
  TriTree< int >* root = new TriTree< int >(1, 2, nullptr, nullptr, nullptr, nullptr, nullptr);
  TriTreeIt< int > it(0, root);
  while (hasNext(it)) {
    std::cout << value(it) << "\n";
    it = next(it);
  }
  std::cout << value(it);
  delete root;
}

