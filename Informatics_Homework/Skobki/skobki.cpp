#include <iostream>
#include <clocale>
#include <string>
using namespace std;

struct Node{
    char value;
    Node* next;

    Node(char val){
        value = val;
        next = nullptr;
    }
};

struct Stack{
    Node* head = nullptr;
    int size = 0;

    void pop(){
        if(head == nullptr) return;
        if(head->next == nullptr){
            delete head;
            head = nullptr;
            size--;
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
    }

    void push(char value){
        Node* newNode = new Node(value);
        if(head == nullptr){
            head = newNode;
            size++;
            return;
        }
        newNode->next = head;
        head = newNode;
        size++;
    }

    void checkSkobki(const string& a){
        for(int i = 0; i < a.size(); i++){
            if(a[i] == '[' || a[i] == '(' || a[i] == '{') push(a[i]);
            else if(a[i] == ']' || a[i] == ')' || a[i] == '}'){
                if(head == nullptr){
                    cout << "Ошибка";
                    return;
                }
                if((head->value == '[' && a[i] == ']') || (head->value == '{' && a[i] == '}') || (head->value == '(' && a[i] == ')')) pop();
                else{
                    cout << "Ошибка";
                    return;
                }
            }
        }

        if(size == 0) cout << "Все скобки расположены верно";
        else cout << "Ошибка";
    }

    ~Stack(){
        while(head != nullptr) pop();
    }
};


int main(){
    setlocale(LC_ALL, ".UTF8");

        Stack stack;
        string stroke;
        int n;
        cout << "Введите количество символов: ";
        cin >> n;
        cout << "Введите последовательность из скобок: ";
        for(int i = 0; i < n; i++){
            char a;
            cin >> a;
            stroke += a;
        }

        stack.checkSkobki(stroke);

    return 0;
}