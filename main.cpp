#include <iostream>
#include <string>
using namespace std;

class Node{
    public:
        int key;
        Node* next;

        Node(int key ){
            this->key = key;
            next = nullptr;
        }
};

class Hashtable{
    int size;
    Node** table;
    public:
    Hashtable(int size){
        this->size = size;

        table = new Node*[size];
        for(int i = 0; i < size; i++){
            table[i] = nullptr;
        }
    }
    int hashFunction(int key){
        int index = key % size;
        return index;
    }

    void insert(int key){
        // calculate the index
        int index = hashFunction(key);
        // create a new node
        Node* newNode = new Node(key);
        // next of current-->point of prev
        newNode->next = table[index];
        //pointer[index] (head)-> newNode
        table[index] = newNode;
    }



    bool search(int key){
        //calculate the index
        int index = hashFunction(key);
        Node* current = table[index];
        while(current != nullptr){
            if(current->key == key){
                return true;  
            }
            current = current->next;
        }
        return false;
    }
    void display(){
        for(int i =0;i<size;i++){
            Node* current = table[i];
            while(current != nullptr){
                cout << current->key<<endl;
                current = current->next;
            }
        }
    }


     


    ~Hashtable(){
        for(int i =0;i<size;i++){
            Node* current = table[i];
            while(current != nullptr){
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
        table = nullptr;
    }


};
class Nodehashmap{
    public:
        string key;
        string value;
        Nodehashmap* next;

        Nodehashmap(string key, string value){
            this->key = key;
            this->value = value;
            next = nullptr;
        }
};




class Hashmap{
        int size;
    Nodehashmap** table;
    public:
    Hashmap(int size){
        this->size = size;

        table = new Nodehashmap*[size];
        for(int i = 0; i < size; i++){
            table[i] = nullptr;
        }
    }
    int hashFunction(string key){
        unsigned long hash = 0;
       for(char c : key){
            hash= hash * 31 + c;

       }
       return hash % size;
    }

    void insert(string key, string value){
        // calculate the index
        int index = hashFunction(key);
        //check if the key already exists, if yes, update the value
        Nodehashmap* current = table[index];
        while(current != nullptr){
            if(current->key == key){
                current->value = value;
                return;
            }
            current = current->next;
        }
        // create a new node
        Nodehashmap* newNode = new Nodehashmap(key, value);
        // next of current-->point of prev
        newNode->next = table[index];
        //pointer[index] (head)-> newNode
        table[index] = newNode;

    }



    string search(string key){
        //calculate the index
        int index = hashFunction(key);
        Nodehashmap* current = table[index];
        while(current != nullptr){
            if(current->key == key){
                return current->value;
            }
            current = current->next;
        }
        return "key not found";
    }
    void display(){
        for(int i =0;i<size;i++){
            Nodehashmap* current = table[i];
            while(current != nullptr){
                cout << current->key << ": " << current->value <<   endl;
                current = current->next;
            }
        }
    }


      


    ~Hashmap(){
        for(int i =0;i<size;i++){
            Nodehashmap* current = table[i];
            while(current != nullptr){
                Nodehashmap* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
        table = nullptr;
    }

};








int main() {
    Hashtable ht(10);
    ht.insert(15);
    ht.insert(10);
    ht.insert(115);
    ht.insert(215);
    cout << ht.search(215) << endl;
    cout << ht.search(0) << endl;
    ht.display();


    cout << "--------------------" << endl;
    Hashmap hm(10);
    hm.hashFunction("abc");
    hm.hashFunction("cab");
    hm.hashFunction("bac");
    hm.hashFunction("aaa");

    hm.insert("name", "John");
    hm.insert("age", "30");
    hm.insert("abc", "value1");
    hm.insert("cab", "value2");
    hm.insert("bac", "value3");  
    cout << hm.search("name") << endl;
    cout << hm.search("abc") << endl;
    hm.insert("abc", "newValue");
    cout << hm.search("abc") << endl;
    hm.display();

    return 0;
}

 