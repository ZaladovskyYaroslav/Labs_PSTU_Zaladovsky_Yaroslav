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

// Структура очереди
struct Queue{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    // Добавить узел в очередь
    void push(int value){
        Node* newNode = new Node(value);
        if(head == nullptr){
            head = newNode;
            tail = newNode;
            size++;
            return;
        } else{
            tail->next = newNode;
            tail = newNode;
            size++;
        }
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
        if(temp == tail) tail = newNode;
        size++;
    }

    // Вставка перед узлом
    void insertBefore(int k, int value){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            Node* newNode = new Node(value);
            newNode->next = head;
            head = newNode;
            size++;
            return;
        }
        int i = 0;
        Node* temp = head;
        while(i < k - 1 && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(temp == nullptr || temp->next == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    // Удалить узел из очереди
    void pop(){
        if(head == nullptr) return;
        if(head->next == nullptr){
            delete head;
            head = nullptr;
            tail = nullptr;
            size = 0;
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
    }

    // Удалить узел по индексу
    void erase(int k){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            pop();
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
        if(toDelete == tail) tail = temp;
        delete toDelete;
        size--;
    }

    // Метод сортировки
    void sort() {
        if(head == nullptr || head->next == nullptr) return;
        Node* sorted = nullptr;
        Node* current = head;
        while(current != nullptr){
            Node* nextNode = current->next;
            if(sorted == nullptr || current->value <= sorted->value){
                current->next = sorted;
                sorted = current;
            } else{
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->value < current->value){
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = nextNode;
        }
        head = sorted;
        Node* temp = head;
        while(temp->next != nullptr){
            temp = temp->next;
        }
        tail = temp;
    }

    // Печать очереди
    void print(){
        if(head == nullptr){
            cout << "Очередь пуста" << '\n' << '\n';
            return;
        }
        Node* temp = head;
        while(temp != nullptr){
            cout << temp->value << " ";
            temp = temp->next;
        }
        cout << '\n' << '\n';
    }

    // Удаление очереди
    void clear(){
        while(head != nullptr) pop();
    }

    // Деструктор
    ~Queue(){
        clear();
    }
};

int main(){
    setlocale(LC_ALL, ".UTF8");

    Queue queue;
    int n;
    cout << "Введите количество узлов очереди: ";
    cin >> n;
    cout << "Введите узлы очереди: ";
    for(int i = 0; i < n; i++){
        int temp;
        cin >> temp;
        queue.push(temp);
    }

    cout << "Исходная очередь: ";
    queue.print();

    int toAdd;
    cout << "Введите значение узла, который будет добавлен в очередь: ";
    cin >> toAdd;
    queue.push(toAdd);
    queue.print();

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    queue.insertAfter(afterIndex, afterValue);
    queue.print();

    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    queue.insertBefore(beforeIndex, beforeValue);
    queue.print();

    int s_e;
    int count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    for(int i = 0; i < count_e; i++){
        queue.erase(s_e);
    }

    queue.print();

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
        queue.insertAfter(s_p, temp);
        s_p++;
    }

    queue.print();

    
    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из очереди: ";
    cin >> deleteCount;
    for(int i = 0; i < deleteCount; i++){
        queue.pop();
    }
    
    queue.print();
    
    cout << "Очередь, отсортированная с помощью метода вставки: ";
    queue.sort();
    queue.print();
    
    return 0;
}