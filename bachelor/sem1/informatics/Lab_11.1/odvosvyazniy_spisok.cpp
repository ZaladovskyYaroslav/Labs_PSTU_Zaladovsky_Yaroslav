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
        next = NULL;
    }
};

// Структура списка
struct List{
    Node* head = NULL;
    Node* tail = NULL;

    // Добавить в конец
    void pushBack(int value){
    Node* newNode = new Node(value);
        if(head == NULL){
            head = newNode;
            tail = newNode;
        }
        else{
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Добавить в начало
    void pushFront(int value){
        Node* newNode = new Node(value);
        if(head == NULL){
            head = newNode;
            tail = newNode;
        } 
        else{
            newNode->next = head;
            head = newNode;
        }
    }

    // Вставка после элемента
    void insertAfter(int k, int value){
        if(k < 0 || head == NULL) return;
        Node* cur = head;
        int i = 0;
        while(cur != NULL && i < k){
            cur = cur->next;
            i++;
        }
        if(cur == NULL) return;
        Node* newNode = new Node(value);
        newNode->next = cur->next;
        cur->next = newNode;

        if(cur == tail){
            tail = newNode;
        }
    }

    // Вставка перед элементом
    void insertBefore(int k, int value){
        if(k < 0 || head == NULL) return;
        if(k == 0){
            Node* newNode = new Node(value);
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* prev = head;
        
        int i = 0;
        while(i < k - 1 && prev != NULL){
            prev = prev->next;
            i++;
        }

        if(prev == NULL || prev->next == NULL) return;

        Node* newNode = new Node(value);
        newNode->next = prev->next;
        prev->next = newNode;
    }

    // Удалить первый узел
    void popFront(){
        if(head == NULL) return;
        Node* temp = head;
        head = temp->next;
        if(head == NULL){
            tail = NULL;
        }
        delete temp;
    }

    // Удалить последний узел
    void popBack(){
        if(head == NULL) return;
        if(head->next == NULL){
            delete head;
            head = NULL;
            tail = NULL;
            return;
        }
        Node* temp = head;
        while(temp->next->next != NULL){
            temp = temp->next;
        }
        delete temp->next;
        temp->next = NULL;
        tail = temp;
    }

    // Удалить по индексу
    void erase(int k){
        if(k < 0 || head == NULL) return;
        if(k == 0){
            popFront();
            return;
        }

        Node* prev = head;
        int i = 0;
        while(prev != NULL && i < k - 1){
            prev = prev->next;
            i++;
        }

        if(prev == NULL || prev->next == NULL) return;

        Node* toDelete = prev->next;
        prev->next = toDelete->next;

        if(toDelete == tail){
            tail = prev;
        }
        delete toDelete;
    }

    // Распечатать список
    void print(){
        Node* newNode = head;
        while(newNode){
            cout << newNode->value << " ";
            newNode = newNode->next;
        }
        cout << '\n';
        cout << '\n';
    }

    // Удаление списка
    void clear(){
        while(head != NULL){
            popFront();
        }
    }

    // Сортировка методом вставки
    void sort(){
        if(head == NULL || head->next == NULL) return;
        Node* sorted = NULL;
        Node* cur = head;
        while(cur != NULL){
            Node* nextNode = cur->next;
            if(sorted == NULL || sorted->value >= cur->value){
                cur->next = sorted;
                sorted = cur;
            }
            else{
                Node* temp = sorted;
                while(temp->next != NULL && temp->next->value < cur->value){
                    temp = temp->next;
                }
                cur->next = temp->next;
                temp->next = cur;
            }

            cur = nextNode;
        }
        head = sorted;
        tail = head;
        while(tail->next != NULL) tail = tail->next;
    }

    // Деструктор списка
    ~List(){
        clear();
    }
};


int main(){
    setlocale(LC_ALL, ".UTF8");

    List list;
    int n;
    cout << "Введите количество узлов: ";
    cin >> n;
    int temp;
    cout << "Введите узлы списка: ";
    for(int i = 0; i < n; i++){
        cin >> temp;
        list.pushBack(temp);
    }

    cout << "Исходный список: ";
    list.print();

    int start;
    cout << "Введите значение узла, который будет добавлен в начало: ";
    cin >> start;
    list.pushFront(start);
    list.print();

    int end;
    cout << "Введите значение узла, который будет добавлен в конец: ";
    cin >> end;
    list.pushBack(end);
    list.print();

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    list.insertAfter(afterIndex, afterValue);
    list.print();
    
    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    list.insertBefore(beforeIndex, beforeValue);
    list.print();

    int s_e;
    int count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    for(int i = 0; i < count_e; i++){
        list.erase(s_e);
    }

    list.print();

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
        list.insertAfter(s_p, temp);
        s_p++;
    }

    list.print();

    cout << "Список, отсортированный с помощью метода вставки: ";
    list.sort();
    list.print();

    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из списка: ";
    cin >> deleteCount;
    for(int i = 0; i < deleteCount; i++){
        list.popBack();
    }

    list.print();

    return 0;
}