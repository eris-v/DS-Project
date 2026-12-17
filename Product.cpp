#include "Product.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;


// --- helpers---------------------------------------

static string toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = tolower(s[i]);
    return s;
}

static void printHeader() {
    cout << left << setw(7) << "ID" 
    << setw(24) << "Name" 
    << setw(20) << "Author"
    << setw(18) << "Category" 
    << setw(9) << "Price" << "Stock" << endl;
    cout << string(83, '-') << endl;
}

static void printBook(Product* p) { //points to product
    cout << left << setw(7) << p->id 
    << setw(24) << p->name 
    << setw(20) << p->author
    << setw(18) << p->category 
    << setw(9) << fixed << setprecision(2) << p->price << p->stock << endl;
}

//***************************************

Product::Product(string id, string name, string author, string category, double price, int stock) {
    this->id = id;
    this->name = name;
    this->author = author;
    this->category = category;
    this->price = price;
    this->stock = stock;
    this->next = NULL;
}


//.............................................

ProductList::ProductList() { // initialise list
    head = NULL;
    lastNumber = 0;
}

ProductList::~ProductList() {  //destructor
    Product* current = head;
    while (current != NULL) {
        Product* temp = current;
        current = current->next;
        delete temp;
    }
}

Product* ProductList::getHead() {
    return head;
}

// P0401, P0402,,,,
string ProductList::generateId() {   
    lastNumber++;                       //2             //20
    string num = to_string(lastNumber); //2             //20
    if (lastNumber < 10) 
        num = "0" + num;                //P0402          //P0420
    return "P04" + num;    

}

void ProductList::insertAtEnd(Product* p) {
    if (head == NULL) {
        head = p;
        return;
    }
    Product* current = head;
    while (current->next != NULL) //awel ma el ba3daha yeb2a null break loop aka last node
        current = current->next;
    current->next = p;
}

string ProductList::addProduct(string name, string author, string category, double price, int stock) {
    if (name == "" || author == "" || category == "") {
        cout << "Error: name, author and category cannot be empty.\n";
        return "";
    }
    if (price <= 0) {
        cout << "Error: price must be greater than 0.\n";
        return "";
    }
    if (stock < 0) {
        cout << "Error: stock cannot be negative.\n";
        return "";
    }
    string id = generateId();                              
    insertAtEnd(new Product(id, name, author, category, price, stock));
    cout << "Book added successfully with ID " << id << ".\n";
    return id;
}


Product* ProductList::searchById(string id) {
    Product* current = head;
    while (current != NULL) {
        if (toLower(current->id) == toLower(id))
            return current;
        current = current->next;
    }
    return NULL;    //
}

// if empty string or negative number ,, keep old value
bool ProductList::modifyProduct(string id, string newName, string newAuthor, string newCategory, double newPrice, int newStock) {

    Product* p = searchById(id);
    if (p == NULL) {
        cout << "Error: book " << id << " not found.\n";
        return false;
    }
    if (newName != "")     p->name = newName;
    if (newAuthor != "")   p->author = newAuthor;
    if (newCategory != "") p->category = newCategory;
    if (newPrice > 0)      p->price = newPrice;
    if (newStock >= 0)     p->stock = newStock;
    cout << "Book " << id << " updated successfully.\n";
    return true;
}

bool ProductList::deleteProduct(string id) {
    if (head == NULL) {
        cout << "Error: product list is empty.\n";
        return false;
    }
    if (toLower(head->id) == toLower(id)) {      // delete first node
        Product* temp = head;
        head = head->next;
        delete temp;
        cout << "Book " << id << " deleted successfully.\n";
        return true;
    }

    Product* prev = head;
    Product* current = head->next; //checking from 2nd node
    while (current != NULL) {
        if (toLower(current->id) == toLower(id)) {
            prev->next = current->next; //connect to prev to the next node, skip one being deleted
            delete current;
            cout << "Book " << id << " deleted successfully.\n";
            return true;
        }
        prev = current;  // cont search
        current = current->next;
    }

    cout << "Error: book " << id << " not found.\n";
    return false;
}

void ProductList::displayAvailable() {
    bool found = false;
    Product* current = head;
    while (current != NULL) {
        if (current->stock > 0) {
            if (!found) 
                printHeader();
            printBook(current);
            found = true;
        }
        current = current->next;
    }
    if (!found)
        cout << "No books are available right now.\n";
}

void ProductList::displayAll() {
    if (head == NULL) {
        cout << "No books in the system.\n";
        return;
    }
    printHeader();
    Product* cur = head;
    while (cur != NULL) {
        printBook(cur);
        cur = cur->next;
    }
}

// case insensitive, partial match 
void ProductList::searchByAuthor(string author) {
    if (author == "") {
        cout << "Error: author name cannot be empty.\n";
        return;
    }
    bool found = false;
    Product* current = head;
    while (current != NULL) {
        if (toLower(current->author).find(toLower(author)) != string::npos) { //if not found then find() returns string npos  // partial so,, find(taha) or find(hussein) returns position number 
            // for each  matching book:
            if (!found) printHeader(); // header print when first match
            printBook(current);
            found = true;
        }
        current = current->next;
    }
    if (!found)
        cout << "No books found for author \"" << author << "\".\n";
}


void ProductList::displayByCategory(string category) { // case insensitive
    if (category == "") {
        cout << "Error: category cannot be empty.\n";
        return;
    }
    bool found = false;
    Product* current = head;
    while (current != NULL) {
        if (toLower(current->category) == toLower(category)) {
            if (!found) printHeader(); 
            printBook(current); 
            found = true;
        }
        current = current->next;
    }
    if (!found)
        cout << "No books found in category \"" << category << "\".\n";
}

//file format, one book per line:  ID|Name|Author|Category|Price|Stock
//reads from txt file
bool ProductList::loadFromFile(string fileName) {
    ifstream file(fileName);
    if (!file) {
        cout << "Could not open " << fileName << ".\n";
        return false;
    }
    string line;
    while (getline(file, line)) {
        if (line == "") continue; //skip empty lines
        stringstream ss(line);
        string id, name, author, category, priceStr, stockStr;
        getline(ss, id, '|'); // split at |
        getline(ss, name, '|');
        getline(ss, author, '|');
        getline(ss, category, '|');
        getline(ss, priceStr, '|');
        getline(ss, stockStr, '|');

        //read was text so nums convert to double/int
        /*insertAtEnd(new Product(id, name, author, category,
                                stod(priceStr), stoi(stockStr)));

        int num = stoi(id.substr(3));        // 12 out of "P0412" 
        if (num > lastNumber) lastNumber = num; //so no id repeats
        */
        try {
            double price = stod(priceStr);
            int stock = stoi(stockStr);
            int num = stoi(id.substr(3));

            if (name == "" || author == "" || category == "" || price <= 0 || stock < 0) {
                cout << "Skipping invalid line: " << line << "\n";
                continue;}
            
            insertAtEnd(new Product(id, name, author, category, price, stock));
            if (num > lastNumber) lastNumber = num; //for id creation, so generateid() doesnt create duplicates, always saves the highest so far
        }
        catch (...) {
             cout << "Skipping invalid line: " << line << "\n";
            }

        
    }
    file.close();
    return true;
}


//3aks load from file ^
//write in file
void ProductList::saveToFile(string fileName) {
    ofstream file(fileName);
    if (!file) {
         cout << "Could not save to " << fileName << ".\n";
        return;
    }
    Product* current = head;
    file << fixed << setprecision(2);   // always 2 decimals
    while (current != NULL) {
        file << current->id << "|" << current->name << "|" << current->author << "|"
             << current->category << "|" << current->price << "|" << current->stock << endl;
        current = current->next;
    }
    file.close();
}
