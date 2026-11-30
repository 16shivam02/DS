#include <iostream>
#include<string>
#include<limits>
using namespace std;

struct Product
{
    int id;
    string name;
    double price;
    int stock;
    Product*next;  //Linked List pointer
    Product*hashNext; //Hash Table pointer
};

Product*head = NULL;
const int SIZE = 10;
Product*hashTable[SIZE] = {NULL};

int hashFunction(int id)
{
    return id % SIZE;
}

//Helper: find a product using the hash table
Product* findProduct(int id)
{
    Product*temp = hashTable[hashFunction(id)];
    while(temp != NULL)
    {
        if(temp->id == id)
            return temp;
        temp = temp->hashNext;
    }
    return NULL;
}

void addProduct()
{
    Product*p = new Product;
    cout << "Enter Product ID: ";
    cin >> p->id;

    //Check for duplicate ID
    if(findProduct(p->id) != NULL)
    {
        cout << "Product ID already exists!\n";
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cout << "Enter Product Name: ";
    getline(cin, p->name);
    cout << "Enter Price: ";
    cin >> p->price;
    cout << "Enter Stock Quantity: ";
    cin >> p->stock;

    int index = hashFunction(p->id);

    //Insert into Linked List
    p->next = head;
    head = p;
    //Insert into Hash table using Chaining
    p->hashNext = hashTable[index];
    hashTable[index] = p;

    cout << "Product added successfully!\n";
}

void searchProduct()
{
    int id;
    cout << "Enter Product ID to search: ";
    cin >> id;

    Product*temp = findProduct(id);
    if(temp == NULL)
    {
        cout << "Product not found\n";
        return;
    }

    cout << "\nProduct Found!\n";
    cout << "ID: " << temp->id << endl;
    cout << "Name: " << temp->name << endl;
    cout << "Price: " << temp->price << endl;
    cout << "Stock: " << temp->stock << endl;
}

void updateProduct()
{
    int id;
    cout << "Enter Product ID to update: ";
    cin >> id;

    Product*temp = findProduct(id);
    if(temp == NULL)
    {
        cout << "Product not found\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cout << "Enter New Name: ";
    getline(cin, temp->name);
    cout << "Enter New Price: ";
    cin >> temp->price;
    cout << "Enter New Stock Quantity: ";
    cin >> temp->stock;

    cout << "Product updated successfully!\n";
}

void removeProduct()
{
    int id;
    cout << "Enter Product ID to remove: ";
    cin >> id;

    Product*target = findProduct(id);
    if(target == NULL)
    {
        cout << "Product not found\n";
        return;
    }

    //Remove from Hash Table chain
    int index = hashFunction(id);
    Product*cur = hashTable[index];
    Product*prev = NULL;
    while(cur != target)
    {
        prev = cur;
        cur = cur->hashNext;
    }
    if(prev == NULL)
        hashTable[index] = cur->hashNext;
    else
        prev->hashNext = cur->hashNext;

    //Remove from Linked List
    cur = head;
    prev = NULL;
    while(cur != target)
    {
        prev = cur;
        cur = cur->next;
    }
    if(prev == NULL)
        head = cur->next;
    else
        prev->next = cur->next;

    delete target;
    cout << "Product removed successfully!\n";
}

void displayProducts()
{
    Product*temp = head;

    if(temp == NULL)
    {
        cout << "No products available.\n";
        return;
    }
    cout << "\n--All Products--\n";

    while(temp != NULL)
    {
        cout << "\nProduct ID: " << temp->id << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Price: " << temp->price << endl;
        cout << "Stock: " << temp->stock << endl;
        temp = temp->next;
    }
}


int main() {
    int choice;
    do{
        cout << "\n-----E-Commerce Product Catalog----\n";
        cout << "1.Add Product\n";
        cout << "2.Update Product\n";
        cout << "3.Remove Product\n";
        cout << "4.Search Product\n";
        cout << "5.Display All Products\n";
        cout << "6.Exit\n";
        cout << "Enter Choice\n";
        cin >> choice;

        switch(choice)
        {
            case 1: addProduct(); break;
            case 2: updateProduct(); break;
            case 3: removeProduct(); break;
            case 4: searchProduct(); break;
            case 5: displayProducts(); break;
            case 6: cout << "\nTHANK YOU\n"; break;
            default: cout << "\nINVALID CHOICE\n";
        }
    }while(choice != 6);
    return 0;
}