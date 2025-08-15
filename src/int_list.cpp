/**
 * @file int_list.cpp
 * @brief Implementation of a minimal singly linked list of integers
 *        without using the C/C++ standard library.
 */

#include "int_list.hpp"

namespace intlist {

IntList::IntList()
    : head_(0), tail_(0), count_(0) {}

IntList::~IntList() {
    clear();
}

ListStatus IntList::append(int value) {
    Node* n = 0;

    // Allocate node without relying on std::nothrow or std::bad_alloc headers.
    // Use a generic catch to detect allocation failure.
    try {
        n = new Node();
    } catch (...) {
        return LIST_ALLOCATION_FAILED;
    }

    n->value = value;

    if (tail_ == 0) {
        // Empty list: head and tail become the new node.
        head_ = n;
        tail_ = n;
        ++count_;
    } else {
        // Non-empty: link at tail.
        tail_->next = n;
        tail_ = n;
        ++count_;
    }
    return LIST_OK;
}

ListStatus IntList::remove_first(int* out_value) {
    Node* old_head = head_;
    if (out_value != 0) {
        *out_value = old_head->value;
    }

    head_ = old_head->next;

    if (head_ == 0) {
        // List became empty.
        tail_ = 0;
        count_ = 0;
    }

    delete old_head;
    return LIST_OK;
}

void IntList::clear() {
    Node* cur = head_;
    while (cur != 0) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head_ = 0;
    tail_ = 0;
    count_ = 0;
}

bool IntList::is_empty() const {
    return head_ == 0;
}

int IntList::size() const {
    return count_;
}

Node* IntList::head() const {
    return head_;
}

Node* IntList::tail() const {
    return tail_;
}

} // namespace intlist
