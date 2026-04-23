/* Program name: Product Sorting Linked List (unorderedLinkedList.h)
* Author: Dalila Ait fella
* Date last updated: 4/22/2026
* Purpose: Implements an unordered linked list with merge sort using function pointers for comparison.
*/

#ifndef UNORDERED_H
#define UNORDERED_H

#include <stdexcept>
#include "linkedlist.h"

template <class t>
class unorderedLinkedList : public linkedListType<t>
{
public:
    enum directionType { FORWARD, BACKWARD };

    unorderedLinkedList(directionType = FORWARD);

    void insert(const t &newInfo);
    void deleteNode(const t &deleteItem);
    bool search(const t &searchItem) const;

    void mergeSort(int (*func)(t &, t &));

    ~unorderedLinkedList(); // IMPORTANT pour les pois 

private:
    directionType direction;

    void insertFirst(node<t> *newNode);
    void insertLast(node<t> *newNode);

    void recMergeSort(node<t> *&start, int (*func)(t &, t &));
    void divideList(node<t> *left, node<t> *&right);
    node<t> *mergeList(node<t> *left, node<t> *right, int (*func)(t &, t &));
};

/* constructor */
template <class t>
unorderedLinkedList<t>::unorderedLinkedList(directionType d)
{
    direction = d;
}

/* destructor  */
template <class t>
unorderedLinkedList<t>::~unorderedLinkedList()
{
    node<t> *temp;

    while (this->head != nullptr)
    {
        temp = this->head;
        this->head = this->head->link;
        delete temp; // deletes node + data
    }

    this->tail = nullptr;
    this->count = 0;
}

/* insert */
template <class t>
void unorderedLinkedList<t>::insert(const t &newInfo)
{
    node<t> *newNode = new node<t>;
    newNode->data = new t(newInfo);
    newNode->link = nullptr;

    if (this->isEmptyList())
    {
        this->head = this->tail = newNode;
    }
    else if (direction == FORWARD)
    {
        insertLast(newNode);
    }
    else
    {
        insertFirst(newNode);
    }

    this->count++;
}

/* search */
template <class t>
bool unorderedLinkedList<t>::search(const t &searchItem) const
{
    node<t> *current = this->head;

    while (current != nullptr)
    {
        if (*(current->data) == searchItem)
            return true;
        current = current->link;
    }

    return false;
}

/* delete */
template <class t>
void unorderedLinkedList<t>::deleteNode(const t &deleteItem)
{
    node<t> *current = this->head;
    node<t> *trail = nullptr;

    while (current != nullptr && *(current->data) != deleteItem)
    {
        trail = current;
        current = current->link;
    }

    if (current == nullptr)
        throw std::out_of_range("Item not found");

    if (trail == nullptr)
        this->head = current->link;
    else
        trail->link = current->link;

    if (current == this->tail)
        this->tail = trail;

    delete current;
    this->count--;
}

/* insert helpers */
template <class t>
void unorderedLinkedList<t>::insertFirst(node<t> *newNode)
{
    newNode->link = this->head;
    this->head = newNode;
}

template <class t>
void unorderedLinkedList<t>::insertLast(node<t> *newNode)
{
    this->tail->link = newNode;
    this->tail = newNode;
}

/* merge sort entry */
template <class t>
void unorderedLinkedList<t>::mergeSort(int (*func)(t &, t &))
{
    recMergeSort(this->head, func);

    this->tail = this->head;
    while (this->tail && this->tail->link != nullptr)
        this->tail = this->tail->link;
}

/* recursive merge sort */
template <class t>
void unorderedLinkedList<t>::recMergeSort(node<t> *&start, int (*func)(t &, t &))
{
    node<t> *other;

    if (start != nullptr && start->link != nullptr)
    {
        divideList(start, other);

        recMergeSort(start, func);
        recMergeSort(other, func);

        start = mergeList(start, other, func);
    }
}

/* divide list */
template <class t>
void unorderedLinkedList<t>::divideList(node<t> *left, node<t> *&right)
{
    node<t> *fast;
    node<t> *slow;

    if (left == nullptr || left->link == nullptr)
    {
        right = nullptr;
        return;
    }

    slow = left;
    fast = left->link;

    while (fast != nullptr)
    {
        fast = fast->link;
        if (fast != nullptr)
        {
            slow = slow->link;
            fast = fast->link;
        }
    }

    right = slow->link;
    slow->link = nullptr;
}

/* merge */
template <class t>
node<t> *unorderedLinkedList<t>::mergeList(node<t> *left, node<t> *right, int (*func)(t &, t &))
{
    if (left == nullptr) return right;
    if (right == nullptr) return left;

    node<t> *result = nullptr;

    if (func(*(left->data), *(right->data)) <= 0)
    {
        result = left;
        result->link = mergeList(left->link, right, func);
    }
    else
    {
        result = right;
        result->link = mergeList(left, right->link, func);
    }

    return result;
}
