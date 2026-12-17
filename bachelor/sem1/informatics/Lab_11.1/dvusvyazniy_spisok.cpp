#include <iostream>
#include <clocale>
using namespace std;

// Структура узла
struct Node{
    int value;
    Node* next;
    Node* prev;

    // Конструктор узла
    Node(int v){
        value = v;
        next = nullptr;
        prev = nullptr;
    }
};

// Структура списка
struct List{
    int size = 0;
    Node* head = nullptr;
    Node* tail = nullptr; 

    // Добавить узел в начало
    void pushFront(int value){
        Node* newNode = new Node(value);
        newNode->next = head;
        if(head == nullptr){
            tail = newNode;
        } else{
            head->prev = newNode;
        }
        head = newNode;
        size++;
    }

    // Добавить узел в конец
    void pushBack(int value){
        Node* newNode = new Node(value);
        if(head == nullptr){
            head = newNode;
            tail = newNode;
        }
        else{
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    // Удалить первый узел
    void popFront(){
        if(head == nullptr) return;
        Node* temp = head;
        head = head->next;
        if(head == nullptr) tail = nullptr;
        else{
            head->prev = nullptr;
        }
        delete temp;
        size--;
    }

    // Удалить последний узел
    void popBack(){
        if(head == nullptr) return;
        if(head->next == nullptr){
            delete head;
            head = nullptr;
            tail = nullptr;
            size--;
            return;
        }
        Node* temp = tail;
        tail = tail->prev;
        tail->next = nullptr;
        delete temp;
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
        while(i < k && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(i != k || temp == nullptr) return;
        Node* toDelete = temp;
        if(toDelete->next == nullptr){
            popBack();
            return;
        }
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
        delete toDelete;
        size--;
    }

    // Вставка после узла (по индексу)
    void insertAfter(int k, int value){
        if(k < 0 || head == nullptr) return;
        Node* temp = head;
        int i = 0;
        while(i < k && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(i != k || temp == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = temp->next;
        newNode->prev = temp;
        if(temp->next == nullptr){
            tail = newNode;
        } else{
            temp->next->prev = newNode;
        }
        temp->next = newNode;
        size++;
    }

    // Вставка узла по индексу
    void insertOn(int k, int value){
        if(k < 0 || head == nullptr) return;
        Node* temp = head;
        int i = 0;
        while(i < k && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(i != k || temp == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = temp;
        newNode->prev = temp->prev;
        if(temp->prev == nullptr) head = newNode;
        else temp->prev->next = newNode;
        temp->prev = newNode;
        size++;
    }

    // Вставка узла перед другим узлом (по индексу)
    void insertBefore(int k, int value){
        if(k < 0 || head == nullptr) return;
        Node* temp = head;
        int i = 0;
        while(i < k && temp != nullptr){
            temp = temp->next;
            i++;
        }
        if(i != k || temp == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = temp;
        newNode->prev = temp->prev;
        if(temp->prev == nullptr) head = newNode;
        else temp->prev->next = newNode;
        temp->prev = newNode;
        size++;
    }

    // --- НОВЫЕ МЕТОДЫ ПО ВВЕДЁННОМУ ЗНАЧЕНИЮ УЗЛА ---

    // Вставка ПОСЛЕ узла с заданным значением
    void insertAfterValue(int targetValue, int value){
        if(head == nullptr){
            cout << "Список пуст!" << '\n';
            return;
        }
        Node* temp = head;
        while(temp != nullptr && temp->value != targetValue){
            temp = temp->next;
        }
        if(temp == nullptr){
            cout << "Узел с таким значением не найден!" << '\n';
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = temp->next;
        newNode->prev = temp;
        if(temp->next == nullptr){
            tail = newNode;
        } else{
            temp->next->prev = newNode;
        }
        temp->next = newNode;
        size++;
    }

    // Вставка на место (индекс) узла с заданным значением
    void insertOnValue(int targetValue, int value){
        if(head == nullptr){
            cout << "Список пуст!" << '\n';
            return;
        }
        Node* temp = head;
        while(temp != nullptr && temp->value != targetValue){
            temp = temp->next;
        }
        if(temp == nullptr){
            cout << "Узел с таким значением не найден!" << '\n';
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = temp;
        newNode->prev = temp->prev;
        if(temp->prev == nullptr) head = newNode;
        else temp->prev->next = newNode;
        temp->prev = newNode;
        size++;
    }

    // Вставка ПЕРЕД узлом с заданным значением
    void insertBeforeValue(int targetValue, int value){
        if(head == nullptr){
            cout << "Список пуст!" << '\n';
            return;
        }
        Node* temp = head;
        while(temp != nullptr && temp->value != targetValue){
            temp = temp->next;
        }
        if(temp == nullptr){
            cout << "Узел с таким значением не найден!" << '\n';
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = temp;
        newNode->prev = temp->prev;
        if(temp->prev == nullptr) head = newNode;
        else temp->prev->next = newNode;
        temp->prev = newNode;
        size++;
    }

    // Удаление списка
    void clear(){
        while(head != nullptr){
            popFront();
        }
    }

    // Сортировка методом вставки
    void sort(){
        if(head == nullptr || head->next == nullptr) return;
        Node* cur = head->next;
        while(cur != nullptr){
            Node* nextNode = cur->next;
            Node* search = cur->prev;
            while(search != nullptr && search->value > cur->value){
                search = search->prev;
            }
            if(search != cur->prev){
                cur->prev->next = cur->next;
                if(cur->next != nullptr) cur->next->prev = cur->prev;
                else tail = cur->prev;
                if(search == nullptr){
                    cur->next = head;
                    cur->prev = nullptr;
                    head->prev = cur;
                    head = cur;
                } else{
                    cur->next = search->next;
                    cur->prev = search;
                    search->next->prev = cur;
                    search->next = cur;
                }
            }
            cur = nextNode;
        }
    }

    // Распечатать список
    void print(){
        if(head == nullptr){
            cout << "Двусвязный список пуст" << '\n' << '\n';
            return;
        }
        Node* newNode = head;
        while(newNode){
            cout << newNode->value << " ";
            newNode = newNode->next;
        }
        cout << '\n' << '\n';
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
    cout << "Введите узлы списка: ";
    for(int i = 0; i < n; i++){
        int temp;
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

    // Вставка по значению узла (после, на место и до)
    int afterTarget, afterValue;
    cout << "Введите значение узла, после которого будет добавлен ещё один узел: ";
    cin >> afterTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    list.insertAfterValue(afterTarget, afterValue);
    list.print();

    int onTarget, onValue;
    cout << "Введите значение узла, на место которого будет вставлен новый узел: ";
    cin >> onTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> onValue;
    list.insertOnValue(onTarget, onValue);
    list.print();

    int beforeTarget, beforeValue;
    cout << "Введите значение узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    list.insertBeforeValue(beforeTarget, beforeValue);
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
    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из списка: ";
    cin >> deleteCount;
    for(int i = 0; i < deleteCount; i++){
    list.popBack();
    }
    list.print();
    cout << "Список, отсортированный с помощью метода вставки: ";
    list.sort();
    list.print();
    return 0;
    }