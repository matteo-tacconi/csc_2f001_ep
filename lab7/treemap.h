#ifndef TREEMAP_H
#define TREEMAP_H

#include <cstdlib>
#include <iostream>
#include <string>

template <class K, class V>
struct treemap_t {
  struct pair_t {
    K key;
    V value;
  };

  struct node_t : public pair_t {
    node_t* parent;
    node_t* left;
    node_t* right;

    node_t(node_t* p) : parent(p), left(nullptr), right(nullptr) {}
  };

  struct iterator_t {
    node_t* cur;

    iterator_t(node_t* root) {
      cur = root;
      if (cur != nullptr) {
        while (cur->left != nullptr) {
          cur = cur->left;
        }
      }
    }

    void next() {
      if (cur == nullptr) {
        return;
      }
      if (cur->right != nullptr) {
        cur = cur->right;
        while (cur->left != nullptr) {
          cur = cur->left;
        }
      } else {
        while (cur->parent != nullptr && cur == cur->parent->right) {
          cur = cur->parent;
        }
        cur = cur->parent;
      }
    }

    iterator_t& operator++() {
      next();
      return *this;
    }

    bool operator!=(const iterator_t& it) const {
      return this->cur != it.cur;
    }

    pair_t& operator*() {
      return *cur;
    }
  };

  node_t* root;

  treemap_t() : root(nullptr) {}

  ~treemap_t() {
    free_node(root);
  }

  void free_node(node_t* n) {
    if (n == nullptr) {
      return;
    }
    free_node(n->left);
    free_node(n->right);
    delete n;
  }

  node_t* lookup(node_t** pcur, node_t* parent, const K* key, bool create) {
    if (*pcur == nullptr) {
      if (!create) {
        return nullptr;
      }
      *pcur = new node_t { parent };
      (*pcur)->key = *key;
    }

    node_t* cur = *pcur;
    if (*key < cur->key) {
      return lookup(&cur->left, cur, key, create);
    } else if (cur->key < *key) {
      return lookup(&cur->right, cur, key, create);
    } else {
      return cur;
    }
  }

  void set_at(const K& key, const V& value) {
    node_t* n = lookup(&root, nullptr, &key, true);
    n->value = value;
  }

  V& at(const K& key) {
    node_t* n = lookup(&root, nullptr, &key, false);
    if (n == nullptr) {
      std::cerr << "Error: key not found in treemap" << std::endl;
      std::exit(EXIT_FAILURE);
    }
    return n->value;
  }

  V& operator[](const K& key) {
    node_t* n = lookup(&root, nullptr, &key, true);
    return n->value;
  }

  void display(node_t* cur, const std::string& prefix) {
    if (cur == nullptr) {
      return;
    }
    display(cur->left, prefix + "  ");
    std::cout << prefix << "(" << cur->key << ", " << cur->value << ")" << std::endl;
    display(cur->right, prefix + "  ");
  }

  void display() {
    display(root, "");
  }

  iterator_t begin() {
    return iterator_t { root };
  }

  iterator_t end() {
    return iterator_t { nullptr };
  }
};

#endif