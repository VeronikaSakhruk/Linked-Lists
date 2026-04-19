#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <memory>
#include <stdexcept>
#include "node.h"

using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    using NodeT = Node<T>;
    shared_ptr<NodeT> head_{};
    shared_ptr<NodeT> tail_{};
    size_t size_ = 0;

    shared_ptr<NodeT> node_at(size_t index) const {
        if (index >= size_) throw out_of_range("DoublyLinkedList: Index out of range");
        auto cur = head_;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        return cur;
    }

public:
    DoublyLinkedList() = default;

    bool empty() const noexcept { return size_ == 0; }
    size_t size() const noexcept { return size_; }

    void push_front(T value) {
        auto node = make_shared<NodeT>(move(value));
        node->next = head_;
        if (head_) head_->prev = node;
        else tail_ = node;
        head_ = node;
        ++size_;
    }

    void push_back(T value) {
        auto node = make_shared<NodeT>(move(value));
        node->prev = tail_;
        if (tail_) tail_->next = node;
        else head_ = node;
        tail_ = node;
        ++size_;
    }

    void pop_front() {
        if (empty()) throw out_of_range("List is empty");
        head_ = head_->next;
        if (head_) head_->prev.reset();
        else tail_.reset();
        --size_;
    }

    void pop_back() {
        if (empty()) throw out_of_range("List is empty");
        auto prevNode = tail_->prev.lock();
        if (prevNode) {
            prevNode->next.reset();
            tail_ = prevNode;
        } else {
            head_.reset();
            tail_.reset();
        }
        if (size_ > 0) --size_;
    }

    void insert(size_t index, T value) {
        if (index > size_) throw out_of_range("Index out of range");
        if (index == 0) return push_front(move(value));
        if (index == size_) return push_back(move(value));

        auto nextNode = node_at(index);
        auto prevNode = nextNode->prev.lock();
        auto node = make_shared<NodeT>(move(value));

        node->next = nextNode;
        node->prev = prevNode;
        if (prevNode) prevNode->next = node;
        nextNode->prev = node;
        ++size_;
    }

    void erase(size_t index) {
        if (index >= size_) throw out_of_range("Index out of range");
        if (index == 0) return pop_front();
        if (index == size_ - 1) return pop_back();

        auto cur = node_at(index);
        auto prevNode = cur->prev.lock();
        auto nextNode = cur->next;

        if (prevNode) prevNode->next = nextNode;
        if (nextNode) nextNode->prev = prevNode;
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

    friend ostream& operator<<(ostream& os, const DoublyLinkedList& list) {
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
