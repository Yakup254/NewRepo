#pragma once

template<typename ItemType>
LinkedList<ItemType>::LinkedList(const ItemType* arrayData, const uint32_t arrayLength)
{
    assert((arrayData != nullptr || arrayLength == 0) && "Null array pointer.");
    for (uint32_t i = 0; i < arrayLength; ++i)
    {
        addToTail(arrayData[i]);
    }
}

template<typename ItemType>
LinkedList<ItemType>::LinkedList(const LinkedList& other)
{
    ListNode* current = other.head_;
    while (current != nullptr)
    {
        addToTail(current->getData());
        current = current->getLinkToNext();
    }
}

template<typename ItemType>
LinkedList<ItemType>::~LinkedList()
{
    clearInternal();
}

template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator=(const LinkedList& other)
{
    if (this != &other)
    {
        LinkedList copy(other);
        swap(copy);
    }
    return *this;
}

template<typename ItemType>
void LinkedList<ItemType>::clearInternal()
{
    while (head_ != nullptr)
    {
        removeHead();
    }
}

template<typename ItemType>
uint32_t LinkedList<ItemType>::getListSize() const
{
    return size_;
}

template<typename ItemType>
void LinkedList<ItemType>::swap(LinkedList& other) noexcept
{
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
}

template<typename ItemType>
bool LinkedList<ItemType>::isEmpty() const
{
    return size_ == 0;
}

template<typename ItemType>
void LinkedList<ItemType>::clear()
{
    while (head_ != nullptr)
    {
        removeHead();
    }
}

template<typename ItemType>
void LinkedList<ItemType>::input()
{
    uint32_t count = 0;
    std::cout << "Enter number of elements: ";
    if (std::cin >> count)
    {
        clear();
        for (uint32_t i = 0; i < count; ++i)
        {
            ItemType value;
            std::cout << "Element (" << i << "): ";
            std::cin >> value;
            addToTail(value);
        }
    }
}

template<typename ItemType>
void LinkedList<ItemType>::output() const
{
    std::cout << "[";
    ListNode* current = head_;
    while (current != nullptr)
    {
        std::cout << current->getData();
        if (current->getLinkToNext() != nullptr)
        {
            std::cout << ", ";
        }
        current = current->getLinkToNext();
    }
    std::cout << "]" << std::endl;
}



template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::getHead() const
{
    return head_;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::getTail() const
{
    return tail_;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::find(const ItemType& key) const
{
    ListNode* current = head_;
    while (current != nullptr)
    {
        if (current->getData() == key)
        {
            return current;
        }
        current = current->getLinkToNext();
    }
    return nullptr;
}

template<typename ItemType>
ItemType LinkedList<ItemType>::findMin() const
{
    assert(!isEmpty() && "Cannot find minimum in an empty list.");
    ItemType minVal = head_->getData();
    ListNode* current = head_->getLinkToNext();

    while (current != nullptr)
    {
        if (current->getData() < minVal)
        {
            minVal = current->getData();
        }
        current = current->getLinkToNext();
    }
    return minVal;
}

template<typename ItemType>
ItemType LinkedList<ItemType>::findMax() const
{
    assert(!isEmpty() && "Cannot find maximum in an empty list.");
    ItemType maxVal = head_->getData();
    ListNode* current = head_->getLinkToNext();

    while (current != nullptr)
    {
        if (current->getData() > maxVal)
        {
            maxVal = current->getData();
        }
        current = current->getLinkToNext();
    }
    return maxVal;
}
template<typename ItemType>
void LinkedList<ItemType>::sort()
{
    if (size_ < 2)
    {
        return;
    }

    bool swapped = true;
    while (swapped)
    {
        swapped = false;
        ListNode* current = head_;
        while (current->getLinkToNext() != nullptr)
        {
            ListNode* nextNode = current->getLinkToNext();
            if (nextNode->getDataRef() < current->getDataRef())
            {
                std::swap(current->getDataRef(), nextNode->getDataRef());
                swapped = true;
            }
            current = nextNode;
        }
    }
}

template<typename ItemType>
void LinkedList<ItemType>::addToHead(const ItemType& data)
{
    ListNode* newNode = new ListNode(data, head_, nullptr);
    if (head_ != nullptr)
    {
        head_->setLinkToPrev(newNode);
    }
    head_ = newNode;
    if (tail_ == nullptr)
    {
        tail_ = newNode;
    }
    ++size_;
}

template<typename ItemType>
void LinkedList<ItemType>::addToTail(const ItemType& data)
{
    ListNode* newNode = new ListNode(data, nullptr, tail_);
    if (tail_ != nullptr)
    {
        tail_->setLinkToNext(newNode);
    }
    tail_ = newNode;
    if (head_ == nullptr)
    {
        head_ = newNode;
    }
    ++size_;
}

template<typename ItemType>
void LinkedList<ItemType>::insertAt(const uint32_t index, const ItemType& data)
{
    assert(index <= size_ && "Index is out of range.");
    if (index == 0)
    {
        addToHead(data);
        return;
    }
    if (index == size_)
    {
        addToTail(data);
        return;
    }

    ListNode* current = head_;
    for (uint32_t i = 0; i < index; ++i)
    {
        current = current->getLinkToNext();
    }

    ListNode* prevNode = current->getLinkToPrev();
    ListNode* newNode = new ListNode(data, current, prevNode);
    prevNode->setLinkToNext(newNode);
    current->setLinkToPrev(newNode);
    ++size_;
}

template<typename ItemType>
void LinkedList<ItemType>::insertAfterKey(const ItemType& key, const ItemType& data)
{
    ListNode* target = find(key);
    if (target == nullptr)
    {
        return;
    }
    if (target == tail_)
    {
        addToTail(data);
        return;
    }

    ListNode* nextNode = target->getLinkToNext();
    ListNode* newNode = new ListNode(data, nextNode, target);
    target->setLinkToNext(newNode);
    nextNode->setLinkToPrev(newNode);
    ++size_;
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::insert(const_iterator pos, const ItemType& data)
{
    const ListNode* targetConst = pos.getNode();
    if (targetConst == head_)
    {
        addToHead(data);
        return iterator(head_, this);
    }
    if (targetConst == nullptr)
    {
        addToTail(data);
        return iterator(tail_, this);
    }

    ListNode* target = const_cast<ListNode*>(targetConst);
    ListNode* prevNode = target->getLinkToPrev();
    ListNode* newNode = new ListNode(data, target, prevNode);

    prevNode->setLinkToNext(newNode);
    target->setLinkToPrev(newNode);
    ++size_;

    return iterator(newNode, this);
}

template<typename ItemType>
void LinkedList<ItemType>::removeHead()
{
    if (head_ == nullptr)
    {
        return;
    }
    ListNode* temp = head_;
    head_ = head_->getLinkToNext();
    if (head_ != nullptr)
    {
        head_->setLinkToPrev(nullptr);
    }
    else
    {
        tail_ = nullptr;
    }
    delete temp;
    --size_;
}

template<typename ItemType>
void LinkedList<ItemType>::removeTail()
{
    if (tail_ == nullptr)
    {
        return;
    }
    ListNode* temp = tail_;
    tail_ = tail_->getLinkToPrev();
    if (tail_ != nullptr)
    {
        tail_->setLinkToNext(nullptr);
    }
    else
    {
        head_ = nullptr;
    }
    delete temp;
    --size_;
}

template<typename ItemType>
void LinkedList<ItemType>::removeAt(const uint32_t index)
{
    assert(index < size_ && "Index is out of range.");
    if (index == 0)
    {
        removeHead();
        return;
    }
    if (index == size_ - 1)
    {
        removeTail();
        return;
    }

    ListNode* current = head_;
    for (uint32_t i = 0; i < index; ++i)
    {
        current = current->getLinkToNext();
    }

    ListNode* prevNode = current->getLinkToPrev();
    ListNode* nextNode = current->getLinkToNext();
    prevNode->setLinkToNext(nextNode);
    nextNode->setLinkToPrev(prevNode);
    delete current;
    --size_;
}

template<typename ItemType>
bool LinkedList<ItemType>::removeByKey(const ItemType& key)
{
    ListNode* target = find(key);
    if (target == nullptr)
    {
        return false;
    }
    if (target == head_)
    {
        removeHead();
        return true;
    }
    if (target == tail_)
    {
        removeTail();
        return true;
    }

    ListNode* prevNode = target->getLinkToPrev();
    ListNode* nextNode = target->getLinkToNext();
    prevNode->setLinkToNext(nextNode);
    nextNode->setLinkToPrev(prevNode);
    delete target;
    --size_;
    return true;
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::erase(const_iterator pos)
{
    const ListNode* targetConst = pos.getNode();
    assert(targetConst != nullptr && "Cannot erase end() iterator.");

    ListNode* target = const_cast<ListNode*>(targetConst);
    ListNode* nextNode = target->getLinkToNext();

    if (target == head_)
    {
        removeHead();
        return iterator(nextNode, this);
    }
    if (target == tail_)
    {
        removeTail();
        return iterator(nullptr, this);
    }

    ListNode* prevNode = target->getLinkToPrev();
    prevNode->setLinkToNext(nextNode);
    nextNode->setLinkToPrev(prevNode);
    delete target;
    --size_;

    return iterator(nextNode, this);
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::erase(const_iterator first, const_iterator last)
{
    const_iterator current = first;
    while (current != last)
    {
        current = erase(current);
    }
    return iterator(const_cast<ListNode*>(last.getNode()), this);
}

template<typename ItemType>
ItemType& LinkedList<ItemType>::operator[](const uint32_t index)
{
    assert(index < size_ && "Index is out of range.");
    ListNode* current = head_;
    for (uint32_t i = 0; i < index; ++i)
    {
        current = current->getLinkToNext();
    }
    return current->getDataRef();
}

template<typename ItemType>
const ItemType& LinkedList<ItemType>::operator[](const uint32_t index) const
{
    assert(index < size_ && "Index is out of range.");
    ListNode* current = head_;
    for (uint32_t i = 0; i < index; ++i)
    {
        current = current->getLinkToNext();
    }
    return current->getDataRef();
}

template<typename ItemType>
bool LinkedList<ItemType>::operator==(const LinkedList& other) const
{
    if (size_ != other.size_)
    {
        return false;
    }
    ListNode* left = head_;
    ListNode* right = other.head_;
    while (left != nullptr)
    {
        if (left->getData() != right->getData())
        {
            return false;
        }
        left = left->getLinkToNext();
        right = right->getLinkToNext();
    }
    return true;
}

template<typename ItemType>
bool LinkedList<ItemType>::operator!=(const LinkedList& other) const
{
    return !(*this == other);
}

template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator+=(const LinkedList& other)
{
    LinkedList copy(other);
    ListNode* current = copy.head_;
    while (current != nullptr)
    {
        addToTail(current->getData());
        current = current->getLinkToNext();
    }
    return *this;
}

template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::operator+(const LinkedList& other) const
{
    LinkedList result(*this);
    result += other;
    return result;
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::begin()
{
    return iterator(head_, this);
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::end()
{
    return iterator(nullptr, this);
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::begin() const
{
    return const_iterator(head_, this);
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::end() const
{
    return const_iterator(nullptr, this);
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cbegin() const
{
    return const_iterator(head_, this);
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cend() const
{
    return const_iterator(nullptr, this);
}

template<typename ItemType>
LinkedList<ItemType>::ListNode::ListNode(const ItemType& data, ListNode* const next, ListNode* const prev)
    : data_(data), next_(next), prev_(prev)
{
}

template<typename ItemType>
ItemType& LinkedList<ItemType>::ListNode::getDataRef()
{
    return data_;
}

template<typename ItemType>
const ItemType& LinkedList<ItemType>::ListNode::getDataRef() const
{
    return data_;
}

template<typename ItemType>
ItemType LinkedList<ItemType>::ListNode::getData() const
{
    return data_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setData(const ItemType& data)
{
    data_ = data;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToNext() const
{
    return next_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToNext(ListNode* const next)
{
    next_ = next;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToPrev() const
{
    return prev_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToPrev(ListNode* const prev)
{
    prev_ = prev;
}

template<typename ItemType>
LinkedList<ItemType>::iterator::iterator(ListNode* node, const LinkedList<ItemType>* list)
    : currentNode_(node), list_(list)
{
}

template<typename ItemType>
bool LinkedList<ItemType>::iterator::operator==(const iterator& other) const
{
    return currentNode_ == other.currentNode_ && list_ == other.list_;
}

template<typename ItemType>
bool LinkedList<ItemType>::iterator::operator!=(const iterator& other) const
{
    return !(*this == other);
}

// Шаг вперёд (++it): сразу переходим к следующему узлу
template<typename ItemType>
typename LinkedList<ItemType>::iterator& LinkedList<ItemType>::iterator::operator++()
{
    assert(currentNode_ != nullptr && "Cannot increment end() iterator.");
    currentNode_ = currentNode_->getLinkToNext();
    return *this;
}

// Шаг вперёд (it++): запоминаем старую позицию, шагаем, возвращаем старую
template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::iterator::operator++(int)
{
    iterator temp(*this);
    ++(*this);
    return temp;
}

// Шаг назад (--it): если стоим на end() (nullptr), переходим на хвост списка
template<typename ItemType>
typename LinkedList<ItemType>::iterator& LinkedList<ItemType>::iterator::operator--()
{
    if (currentNode_ == nullptr)
    {
        assert(list_ != nullptr && list_->getTail() != nullptr && "Cannot decrement end() of empty list.");
        currentNode_ = list_->getTail();
    }
    else
    {
        assert(currentNode_->getLinkToPrev() != nullptr && "Cannot decrement begin() iterator.");
        currentNode_ = currentNode_->getLinkToPrev();
    }
    return *this;
}

// Шаг назад (it--)
template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::iterator::operator--(int)
{
    iterator temp(*this);
    --(*this);
    return temp;
}

// Разыменование (*it): получаем доступ к данным узла
template<typename ItemType>
ItemType& LinkedList<ItemType>::iterator::operator*()
{
    assert(currentNode_ != nullptr && "Dereferencing end() iterator.");
    return currentNode_->getDataRef();
}

// Доступ к полям объекта (it->)
template<typename ItemType>
ItemType* LinkedList<ItemType>::iterator::operator->()
{
    assert(currentNode_ != nullptr && "Dereferencing end() iterator.");
    return &currentNode_->getDataRef();
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::iterator::getNode() const
{
    return currentNode_;
}

template<typename ItemType>
const LinkedList<ItemType>* LinkedList<ItemType>::iterator::getList() const
{
    return list_;
}

template<typename ItemType>
LinkedList<ItemType>::const_iterator::const_iterator(const ListNode* node, const LinkedList<ItemType>* list)
    : currentNode_(node), list_(list)
{
}

template<typename ItemType>
LinkedList<ItemType>::const_iterator::const_iterator(const iterator& other)
    : currentNode_(other.getNode()), list_(other.getList())
{
}

template<typename ItemType>
bool LinkedList<ItemType>::const_iterator::operator==(const const_iterator& other) const
{
    return currentNode_ == other.currentNode_ && list_ == other.list_;
}

template<typename ItemType>
bool LinkedList<ItemType>::const_iterator::operator!=(const const_iterator& other) const
{
    return !(*this == other);
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator& LinkedList<ItemType>::const_iterator::operator++()
{
    assert(currentNode_ != nullptr && "Cannot increment end() const_iterator.");
    currentNode_ = currentNode_->getLinkToNext();
    return *this;
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::const_iterator::operator++(int)
{
    const_iterator temp(*this);
    ++(*this);
    return temp;
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator& LinkedList<ItemType>::const_iterator::operator--()
{
    if (currentNode_ == nullptr)
    {
        assert(list_ != nullptr && list_->getTail() != nullptr && "Cannot decrement end() of empty list.");
        currentNode_ = list_->getTail();
    }
    else
    {
        assert(currentNode_->getLinkToPrev() != nullptr && "Cannot decrement begin() const_iterator.");
        currentNode_ = currentNode_->getLinkToPrev();
    }
    return *this;
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::const_iterator::operator--(int)
{
    const_iterator temp(*this);
    --(*this);
    return temp;
}

template<typename ItemType>
const ItemType& LinkedList<ItemType>::const_iterator::operator*() const
{
    assert(currentNode_ != nullptr && "Dereferencing end() const_iterator.");
    return currentNode_->getDataRef();
}

template<typename ItemType>
const ItemType* LinkedList<ItemType>::const_iterator::operator->() const
{
    assert(currentNode_ != nullptr && "Dereferencing end() const_iterator.");
    return &currentNode_->getDataRef();
}

template<typename ItemType>
const typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::const_iterator::getNode() const
{
    return currentNode_;
}


template<typename ItemType>
std::ostream& operator<<(std::ostream& outputStream, const LinkedList<ItemType>& list)
{
    outputStream << "[";
    typename LinkedList<ItemType>::ListNode* current = list.getHead();
    while (current != nullptr)
    {
        outputStream << current->getData();
        if (current->getLinkToNext() != nullptr)
        {
            outputStream << ", ";
        }
        current = current->getLinkToNext();
    }
    outputStream << "]";
    return outputStream;
}

template<typename ItemType>
std::istream& operator>>(std::istream& inputStream, LinkedList<ItemType>& list)
{
    uint32_t count = 0;
    if (inputStream >> count)
    {
        LinkedList<ItemType> temp;
        for (uint32_t i = 0; i < count; ++i)
        {
            ItemType val;
            if (inputStream >> val)
            {
                temp.addToTail(val);
            }
        }
        list.swap(temp);
    }
    return inputStream;
}
