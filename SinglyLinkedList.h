#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <iostream>
#include <memory>
#include <stdexcept>
#include "node.h"

using namespace std;

template <typename T>
class SinglyLinkedList {
private:
    using NodeT = Node<T>;
    shared_ptr<NodeT> head_{};
    shared_ptr<NodeT> tail_{};
    size_t size_ = 0;

    shared_ptr<NodeT> node_at(size_t index) const {
        if (index >= size_) {
            throw out_of_range("SinglyLinkedList: Index out of range");
        }
        auto cur = head_;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        return cur;
    }

public:
    SinglyLinkedList() = default;

    bool empty() const noexcept { return size_ == 0; }
    size_t size() const noexcept { return size_; }

    void push_front(T value) {
        auto node = make_shared<NodeT>(move(value));
        node->next = head_;
        head_ = node;
        if (!tail_) tail_ = head_;
        ++size_;
    }

    void push_back(T value) {
        auto node = make_shared<NodeT>(move(value));
        if (!tail_) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    void pop_front() {
        if (empty()) throw out_of_range("List is empty");
        head_ = head_->next;
        if (--size_ == 0) tail_.reset();
    }

    void pop_back() {
        if (empty()) throw out_of_range("List is empty");
        if (head_ == tail_) {
            head_.reset();
            tail_.reset();
            size_ = 0;
            return;
        }
        auto prev = head_;
        while (prev->next != tail_) prev = prev->next;
        prev->next.reset();
        tail_ = prev;
        --size_;
    }

    void insert(size_t index, T value) {
        if (index > size_) throw out_of_range("Index out of range");
        if (index == 0) return push_front(move(value));
        if (index == size_) return push_back(move(value));

        auto prev = node_at(index - 1);
        auto node = make_shared<NodeT>(move(value));
        node->next = prev->next;
        prev->next = node;
        ++size_;
    }

    void erase(size_t index) {
        if (index >= size_) throw out_of_range("Index out of range");
        if (index == 0) return pop_front();

        auto prev = node_at(index - 1);
        auto target = prev->next;
        prev->next = target->next;
        if (target == tail_) tail_ = prev;
        --size_;
    }

    T& at(size_t index) { return node_at(index)->value; }

    size_t index_of(const T& value) const {
        auto cur = head_;
        for (size_t i = 0; i < size_; ++i) {
            if (cur->value == value) return i;
            cur = cur->next;
        }
        return -1;
    }

    friend ostream& operator<<(ostream& os, const SinglyLinkedList& list) {
        os << "[";
        auto cur = list.head_;
        while (cur) {
            os << cur->value;
            cur = cur->next;
            if (cur) os << ", ";
        }
        os << "]";
        return os;
    }
};

#endif
