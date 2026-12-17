// test driver for Task 1 
#include "Product.h"
#include <iostream>
using namespace std;

int main() {


    // feature1 : adding books with author and category
    // f2: search by author ,, display by category
    ProductList list;
    list.loadFromFile("products.txt");

    cout << "\n F1-T1 (valid): add book with author & category \n";
    list.addProduct("Algorithms", "Hana Fathy", "Computer Science", 50, 8);

    cout << "\n F1-T2 (invalid): add book with empty author \n";
    list.addProduct("Statistics", "", "Mathematics", 30, 5);

    cout << "\n F1-T3 (boundary): add book with stock 0 \n";
    list.addProduct("Old Atlas", "Karim Adel", "History", 20, 0);

    cout << "\n F2-T1 (valid): search author 'omar' \n";
    list.searchByAuthor("omar");

    cout << "\n F2-T2 (invalid): search author 'Zaki' \n";
    list.searchByAuthor("Zaki");

    cout << "\n F2-T3 (valid): category 'computer science' \n";
    list.displayByCategory("computer science");

    cout << "\n F2-T4 (invalid): category 'Cooking' \n";
    list.displayByCategory("Cooking");

    cout << "\n Modify P0404 stock to 0, delete P0499 / P0412 \n";
    list.modifyProduct("P0404", "", "", "", -1, 0); //only change stock to 0
    list.deleteProduct("P0499"); //not found
    list.deleteProduct("P0412"); //successful delete

    cout << "\n Available books (stock > 0) \n";
    list.displayAvailable();

    cout << "\n All books \n";
    list.displayAll();

    cout << "\n Save and reload \n";
    list.saveToFile("products_test.txt"); //createnew file
    ProductList list2;
    list2.loadFromFile("products_test.txt"); //read it 
    list2.displayAll();

    return 0;
}
