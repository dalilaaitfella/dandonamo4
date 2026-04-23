/* Program name: main.cpp
* Author: Dalila Ait fella
* Date last updated: 4/22/2026
* Purpose: Read product data from a file, store it in linked lists, and sort using merge sort with function pointers.
*/

#include <iostream>
#include <fstream>
#include <string>
#include "unorderedLinkedList.h"
#include "Product.h"

/* comparison function prototypes */
int compareByName(Product &, Product &);
int compareByPrice(Product &, Product &);
int compareByRating(Product &, Product &);

int main()
{
    std::ifstream infile("products.txt"); // open file

    if (!infile) // check file
    {
        std::cout << "Error opening file" << std::endl;
        return 1;
    }

    unorderedLinkedList<Product> listName;   // sorted by name
    unorderedLinkedList<Product> listPrice;  // sorted by price
    unorderedLinkedList<Product> listRating; // sorted by rating

    double price;
    std::string description;
    int productNumber;
    double rating;

    while (infile >> price) // read product price
    {
        infile.ignore(); // clear newline
        std::getline(infile, description); // read description
        infile >> productNumber; // read product number
        infile >> rating; // read rating
        infile.ignore(); // clear newline

        Product p(price, description, productNumber, rating); // create product

        listName.insert(p);   // insert into lists
        listPrice.insert(p);
        listRating.insert(p);
    }

    infile.close(); // close file

    listName.mergeSort(compareByName);     // sort by name
    listPrice.mergeSort(compareByPrice);   // sort by price
    listRating.mergeSort(compareByRating); // sort by rating

    std::cout << "Sorted by Name:\n";
    listName.print();

    std::cout << "\nSorted by Price:\n";
    listPrice.print();

    std::cout << "\nSorted by Rating:\n";
    listRating.print();

    return 0;
}

/* comparison by name */
int compareByName(Product &p1, Product &p2)
{
    if (p1.getName() < p2.getName()) return -1;
    if (p1.getName() > p2.getName()) return 1;
    return 0;
}

/* comparison by price */
int compareByPrice(Product &p1, Product &p2)
{
    if (p1.getPrice() < p2.getPrice()) return -1;
    if (p1.getPrice() > p2.getPrice()) return 1;
    return 0;
}

/* comparison by rating */
int compareByRating(Product &p1, Product &p2)
{
    if (p1.getRating() < p2.getRating()) return -1;
    if (p1.getRating() > p2.getRating()) return 1;
    return 0;
}