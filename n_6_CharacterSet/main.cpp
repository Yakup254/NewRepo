#include <iostream>
#include "CharacterSet.h"

int main()
{
    std::cout << "Enter string for Set A: ";
    CharacterSet setA;
    setA.inputFromConsole();

    CharacterSet setB("characters");

    std::cout << "Set A: " << setA << " | Cardinality: " << setA.getCardinality() << std::endl;
    std::cout << "Set B: " << setB << " | Cardinality: " << setB.getCardinality() << std::endl;

    std::cout << "Min in A: '" << setA.findMin() << "', Max in A: '" << setA.findMax() << std::endl;

    std::cout << " (A | B): " << (setA | setB) << std::endl;
    std::cout << " (A & B): " << (setA & setB) << std::endl;
    std::cout << " (A / B): " << (setA / setB) << std::endl;

    std::cout << "Set A: " << setA << std::endl;
    setA += '!';
    setA -= 'l';
    std::cout << "Set A after +'!' and -'l': " << setA << std::endl;

    return 0;
}
