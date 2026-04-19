#ifndef NODE_H
#define NODE_H

#include <memory>

using namespace std;

template <typename T>
struct Node {
    T value;
    shared_ptr<Node<T>> next;
    weak_ptr<Node<T>> prev;

    explicit Node(T val) : value(move(val)), next(nullptr) {}
};

#endif
