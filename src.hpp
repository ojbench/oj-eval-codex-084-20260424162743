//
// Created by wzj on 2021/12/3.
// Modified by Yifei Ma on 2023/10/25.
// Implemented by Codex on 2026/04/24.
//

#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>

// If the two following commands bother you, you may comment them and write
// std::vector and std::string instead.
using std::string;
using std::vector;

struct LinkedHashMap;
struct Node {
  Node* next = nullptr;
  Node* timePre = nullptr;
  Node* timeNext = nullptr;

  int key = 0;
  string value;
};

struct Data {
  int key;
  string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

struct LinkedHashMap {
  // You can modify beg, cur and related parts in the constructor as you wish.
  // 你可以根据自己写链表的习惯修改或删除头尾节点并修改构造函数。

  int len;
  Node** array;
  Node* beg;  // sentinel head for time-order doubly linked list
  Node* cur;  // tail pointer for time-order list (last real node or beg if empty)

  // function pointer for traversal method
  vector<Data> (*forEachMethod)(const LinkedHashMap&);

  void init(int len_, bool forEachByTime) {
    len = len_;
    beg = new Node();
    cur = beg;
    array = new Node*[len];
    for (int i = 0; i < len; i++) {
      array[i] = nullptr;
    }
    if (forEachByTime)
      forEachMethod = traverseByTime;
    else
      forEachMethod = traverseByIndex;
  }

  void clearMemory() {
    // delete all nodes via time-order list
    Node* p = beg->timeNext;
    while (p != nullptr) {
      Node* to_del = p;
      p = p->timeNext;
      delete to_del;
    }
    // delete sentinel and buckets
    delete beg;
    delete[] array;
    // reset pointers (not required but safer if reused)
    beg = nullptr;
    cur = nullptr;
    array = nullptr;
    len = 0;
  }

  void insert(int key, string value) {
    // create node
    Node* node = new Node();
    node->key = key;
    node->value = value;

    // insert to head of bucket list
    node->next = array[key];
    array[key] = node;

    // append to tail of time list
    node->timePre = cur;
    node->timeNext = nullptr;
    cur->timeNext = node;
    cur = node;
  }

  void remove(int key, string value) {
    Node* prev = nullptr;
    Node* p = array[key];
    while (p != nullptr) {
      if (p->value == value) {
        // unlink from bucket list
        Node* to_del = p;
        if (prev == nullptr) {
          array[key] = p->next;
        } else {
          prev->next = p->next;
        }

        // unlink from time list in O(1)
        Node* tp = to_del->timePre;
        Node* tn = to_del->timeNext;
        if (tp != nullptr) tp->timeNext = tn;
        if (tn != nullptr) tn->timePre = tp;
        if (cur == to_del) cur = tp;  // update tail if needed

        // advance p before deleting
        p = p->next;
        // delete node
        delete to_del;
        // do not move prev (it stays same when head removed)
      } else {
        prev = p;
        p = p->next;
      }
    }
  }

  vector<string> ask(int key) const {
    vector<string> res;
    Node* p = array[key];
    while (p != nullptr) {
      res.push_back(p->value);
      p = p->next;
    }
    return res;
  }

  vector<Data> forEach() const { return forEachMethod(*this); }
};

vector<Data> traverseByTime(const LinkedHashMap& obj) {
  vector<Data> res;
  Node* p = obj.beg->timeNext;
  while (p != nullptr) {
    Data d;
    d.key = p->key;
    d.value = p->value;
    res.push_back(d);
    p = p->timeNext;
  }
  return res;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj) {
  vector<Data> res;
  for (int i = 0; i < obj.len; i++) {
    Node* p = obj.array[i];
    while (p != nullptr) {
      Data d;
      d.key = p->key;
      d.value = p->value;
      res.push_back(d);
      p = p->next;
    }
  }
  return res;
}

#endif  // FINAL_SRC_HPP

