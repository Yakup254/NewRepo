#pragma once

#include <cstdint>
#include <iostream>
#include <cassert>

template<typename ItemType>
class LinkedList
{
public:
    class ListNode;
    class iterator;
    class const_iterator;

    LinkedList() = default;
    LinkedList(const ItemType* arrayData, const uint32_t arrayLength);
    LinkedList(const LinkedList& other);
    ~LinkedList();

    LinkedList& operator=(const LinkedList& other);

    uint32_t getListSize() const;
    void swap(LinkedList& other) noexcept;
    bool isEmpty() const;
    void clear();
    void input();
    void output() const;

    ListNode* getHead() const;
    ListNode* getTail() const;

    ListNode* find(const ItemType& key) const;
    ItemType findMin() const;
    ItemType findMax() const;
    void sort();

    void addToHead(const ItemType& data);
    void addToTail(const ItemType& data);
    void insertAt(const uint32_t index, const ItemType& data);
    void insertAfterKey(const ItemType& key, const ItemType& data);
    iterator insert(const_iterator pos, const ItemType& data);

    void removeHead();
    void removeTail();
    void removeAt(const uint32_t index);
    bool removeByKey(const ItemType& key);
    iterator erase(const_iterator pos);
    iterator erase(const_iterator first, const_iterator last);

    ItemType& operator[](const uint32_t index);
    const ItemType& operator[](const uint32_t index) const;

    bool operator==(const LinkedList& other) const;
    bool operator!=(const LinkedList& other) const;

    LinkedList& operator+=(const LinkedList& other);
    LinkedList operator+(const LinkedList& other) const;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

private:
    void clearInternal();

    ListNode* head_ = nullptr;
    ListNode* tail_ = nullptr;
    uint32_t size_ = 0;
};

template<typename ItemType>
class LinkedList<ItemType>::ListNode
{
public:
    ListNode() = default;
    ListNode(const ItemType& data, ListNode* const next = nullptr, ListNode* const prev = nullptr);
    ~ListNode() = default;

    ItemType& getDataRef();
    const ItemType& getDataRef() const;
    ItemType getData() const;
    void setData(const ItemType& data);

    ListNode* getLinkToNext() const;
    void setLinkToNext(ListNode* const next);

    ListNode* getLinkToPrev() const;
    void setLinkToPrev(ListNode* const prev);

private:
    ItemType data_ = ItemType();
    ListNode* next_ = nullptr;
    ListNode* prev_ = nullptr;
};


template<typename ItemType>
class LinkedList<ItemType>::iterator
{
public:
    iterator() = default;
    iterator(ListNode* node, const LinkedList<ItemType>* list);

    bool operator==(const iterator& other) const;
    bool operator!=(const iterator& other) const;

    iterator& operator++();
    iterator operator++(int);
    iterator& operator--();
    iterator operator--(int);

    ItemType& operator*();
    ItemType* operator->();

    ListNode* getNode() const;
    const LinkedList<ItemType>* getList() const;

private:
    ListNode* currentNode_ = nullptr;
    const LinkedList<ItemType>* list_ = nullptr;
};

template<typename ItemType>
class LinkedList<ItemType>::const_iterator
{
public:
    const_iterator() = default;
    const_iterator(const ListNode* node, const LinkedList<ItemType>* list);
    const_iterator(const iterator& other);

    bool operator==(const const_iterator& other) const;
    bool operator!=(const const_iterator& other) const;

    const_iterator& operator++();
    const_iterator operator++(int);
    const_iterator& operator--();
    const_iterator operator--(int);

    const ItemType& operator*() const;
    const ItemType* operator->() const;

    const ListNode* getNode() const;

private:
    const ListNode* currentNode_ = nullptr;
    const LinkedList<ItemType>* list_ = nullptr;
};

template<typename ItemType>
std::ostream& operator<<(std::ostream& outputStream, const LinkedList<ItemType>& list);

template<typename ItemType>
std::istream& operator>>(std::istream& inputStream, LinkedList<ItemType>& list);

#include "LinkedList.inl"
