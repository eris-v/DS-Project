#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

// node
class Product {
public:
    string id;
    string name;
    string author;     
    string category;   
    double price;
    int stock;
    Product* next;

    Product(string id, string name, string author, string category,double price, int stock);
};

// linked list
class ProductList {
private:
    Product* head;
    int lastNumber;   // last number used in P04xx

    string generateId();
    void insertAtEnd(Product* p);

public:
    ProductList();
    ~ProductList();

    Product* getHead();

    //main functs
    string addProduct(string name, string author, string category,
                      double price, int stock);
    Product* searchById(string id);
    bool modifyProduct(string id, string newName, string newAuthor,
                       string newCategory, double newPrice, int newStock);
    bool deleteProduct(string id);
    void displayAvailable();      // stock > 0  (for customer)
    void displayAll();            // all books  (admin)

    
    void searchByAuthor(string author);
    void displayByCategory(string category);

    // file handling
    bool loadFromFile(string fileName);
    void saveToFile(string fileName);
};

#endif
