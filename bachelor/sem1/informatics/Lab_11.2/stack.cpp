#include <iostream>
#include <clocale>
using namespace std;

// Структура узла
struct Node{
    int value;
    Node* next;

    // Конструктор узла
    Node(int v){
        value = v;
        next = nullptr;
    }
};

// Структура стека
struct Stack{
    Node* head = nullptr;
    int size = 0;

    // Добавить узел в начало
    void pushFront(int value){
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        size++;
    }

    // Добавить узел в конец стека
    void pushBack(int value){
        Node* newNode = new Node(value);
        if(head == nullptr){
            head = newNode;
            size++;
            return;
        }
        Node* temp = head;
        while(temp->next != nullptr){
            temp = temp->next;
        }
        temp->next = newNode;
        size++;
    }

    // Вставка после узла
    void insertAfter(int k, int value){
        if(k < 0 || head == nullptr) return;
        Node* temp = head;
        int i = 0;
        while(i < k && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(temp == nullptr) return;
        Node* newNode = new Node(value); 
        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    // Вставка перед узлом
    void insertBefore(int k, int value){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            pushFront(value);
            return;
        }
        Node* temp = head;
        int i = 0;
        while(i < k - 1 && temp != 0){
            temp = temp->next;
            i++;
        }
        if(temp == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    // Удалить вершину (верхний узел)
    void popFront(){
        if(head == nullptr) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
    }

    // Удалить нижний узел
    void popBack(){
        if(head == nullptr) return;
        if(head->next == nullptr){
            popFront();
            return;
        }
        Node* temp = head;
        while(temp->next->next != nullptr){
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
        size--;
    }

    // Удалить узел по индексу
    void erase(int k){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            popFront();
            return;
        }
        Node* temp = head;
        int i = 0;
        while(i < k - 1 && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(temp == nullptr || temp->next == nullptr) return;
        Node* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
        size--;
    }

    // Метод сортировки
    void sort() {
        if (head == nullptr || head->next == nullptr) return;
        Node* sorted = nullptr;
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            if (sorted == nullptr || current->value <= sorted->value) {
                current->next = sorted;
                sorted = current;
            } 
            else {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->value < current->value) {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = nextNode;
        }
        head = sorted;
    }

    // Печать стека
    void print(){
        if(head == nullptr) return;
        Node* temp = head;
        while(temp != nullptr){
            cout << temp->value << " ";
            temp = temp->next;
        }
        cout << '\n';
        cout << '\n';
    }

    // Удаление стека
    void clear(){
        while(head != nullptr) popFront();
    }

    // Деструктор
    ~Stack(){
        clear();
    }
};

int main(){
    setlocale(LC_ALL, ".UTF8");

    Stack stack;
    int n;
    cout << "Введите количество узлов стека: ";
    cin >> n;
    cout << "Введите узлы стека: ";
    for(int i = 0; i < n; i++){
        int temp;
        cin >> temp;
        stack.pushFront(temp);
    }

    cout << "Исходный стек: ";
    stack.print();

    int start;
    cout << "Введите значение узла, который будет добавлен в начало: ";
    cin >> start;
    stack.pushFront(start);
    stack.print();

    int end;
    cout << "Введите значение узла, который будет добавлен в конец: ";
    cin >> end;
    stack.pushBack(end);
    stack.print();

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    stack.insertAfter(afterIndex, afterValue);
    stack.print();

    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    stack.insertBefore(beforeIndex, beforeValue);
    stack.print();

    int s_e;
    int count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    for(int i = 0; i < count_e; i++){
        stack.erase(s_e);
    }

    stack.print();

    int s_p;
    int count_p;
    cout << "Введите индекс узла, после которого будут добавлены ещё несколько узлов: ";
    cin >> s_p;
    cout << "Введите количество узлов, которые будут добавлены: ";
    cin >> count_p;
    for(int i = 0; i < count_p; i++){
        int temp;
        cout << "Введите значение узла, который будет добавлен: ";
        cin >> temp;
        stack.insertAfter(s_p, temp);
        s_p++;
    }

    stack.print();

    cout << "Стек, отсортированный с помощью метода вставки: ";
    stack.sort();
    stack.print();

    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из стека: ";
    cin >> deleteCount;
    for(int i = 0; i < deleteCount; i++){
        stack.popFront();
    }

    stack.print();

    return 0;
}