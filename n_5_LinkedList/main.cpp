#include <iostream>

#include "LinkedList.h"

void printConstList(const LinkedList<int>& constList)
{
    std::cout << "Const list iteration (range-for): ";
    for (const int& item : constList)
    {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

int main()
{
    int arr[] = { 10, 20, 30, 40 };
    LinkedList<int> list1(arr, 4);
    list1.addToHead(5);
    std::cout << "addToHead: " << list1 << std::endl;
    list1.addToTail(50);
    std::cout << "addToTail 50: " << list1 << std::endl;
    list1.insertAt(2, 15);
    std::cout << "insertAt (2 15): " << list1 << std::endl;
    list1.insertAfterKey(30, 35);
    std::cout << "insertAfterKey (30 35): " << list1 << std::endl;

    std::cout << "list1: " << list1 << " (size = " << list1.getListSize() << ")" << std::endl;

    list1.removeHead();
    std::cout << "removeHead: " << list1 << std::endl;
    list1.removeTail();
    std::cout << "removeTail: " << list1 << std::endl;
    list1.removeAt(1);
    std::cout << "removeAt 1: " << list1 << std::endl;
    list1.removeByKey(35);
    std::cout << "After removeByKey 35: " << list1 << std::endl;

    LinkedList<int> list2 = list1;
    std::cout << "list1 != list2: " << (list1 != list2 ? "true" : "false") << std::endl;

    int arr1[] = { 40, 10, 50, 20, 30 };
    LinkedList<int> list3(arr1, 5);
    std::cout << "Min: " << list3.findMin() << ", Max: " << list3.findMax() << std::endl;
    list3.sort();
    std::cout << "Sorted list3: " << list3 << std::endl;

    int arr2[] = { 60, 70 };
    LinkedList<int> list4(arr2, 2);

    LinkedList<int> list5 = list3 + list4;
    std::cout << "(list1 + list2): " << list5 << std::endl;

    LinkedList<int>::iterator it = list5.begin();
    ++it;
    ++it;
    list5.insert(it, 25);
    std::cout << "After insert 25 before 10: " << list5 << std::endl;

    LinkedList<int>::iterator eraseIt = list5.begin();
    ++eraseIt;
    list5.erase(eraseIt);
    std::cout << "After erase second element: " << list5 << std::endl;

    LinkedList<int>::iterator first = list5.begin();
    ++first;
    LinkedList<int>::iterator last = list5.end();
    --last; 
    list5.erase(first, last);
    std::cout << "After range erase [40 .. 70): " << list5 << std::endl;

    printConstList(list5);

    list5.clear();
    std::cout << "After clear, isEmpty: " << (list5.isEmpty() ? "true" : "false") << std::endl;


    return 0;
}