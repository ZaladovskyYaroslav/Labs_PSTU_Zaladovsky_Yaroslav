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

// Структура списка
struct List{
    Node* head = nullptr;
    Node* tail = nullptr;

    // Добавить узел в конец
    void pushBack(int value){
        Node* newNode = new Node(value);
        if(head == nullptr){
            head = newNode;
            tail = newNode;
        }
        else{
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Добавить узел в начало
    void pushFront(int value){
        Node* newNode = new Node(value);
        if(head == nullptr){
            head = newNode;
            tail = newNode;
        } else{
            newNode->next = head;
            head = newNode;
        }
    }

    // Вставка узла после другого узла (по индексу)
    void insertAfter(int k, int value){
        if(k < 0 || head == nullptr) return;
        Node* cur = head;
        int i = 0;
        while(cur != nullptr && i < k){
            cur = cur->next;
            i++;
        }
        if(cur == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = cur->next;
        cur->next = newNode;
        if(cur == tail){
            tail = newNode;
        }
    }

    // Вставка узла по индексу
    void insertOn(int k, int value){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            pushFront(value);
            return;
        }
        Node* cur = head;
        int i = 0;
        while(cur != nullptr && i < k - 1){
            cur = cur->next;
            i++;
        }
        if(cur == nullptr || cur->next == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = cur->next;
        cur->next = newNode;
        if(cur == tail){
            tail = newNode;
        }
    }

    // Вставка узла перед другим узлом (по индексу)
    void insertBefore(int k, int value){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            pushFront(value);
            return;
        }
        Node* prev = head;
        int i = 0;
        while(i < k - 1 && prev != nullptr){
            prev = prev->next;
            i++;
        }
        if(prev == nullptr || prev->next == nullptr) return;
        Node* newNode = new Node(value);
        newNode->next = prev->next;
        prev->next = newNode;
    }

    // --- НОВЫЕ МЕТОДЫ ПО ВВЕДЁННОМУ ЗНАЧЕНИЮ УЗЛА ---

    // Вставка ПОСЛЕ узла с заданным значением
    void insertAfterValue(int targetValue, int value){
        if(head == nullptr){
            cout << "Список пуст!" << '\n';
            return;
        }
        Node* cur = head;
        while(cur != nullptr && cur->value != targetValue){
            cur = cur->next;
        }
        if(cur == nullptr){
            cout << "Узел с таким значением не найден!" << '\n';
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = cur->next;
        cur->next = newNode;
        if(cur == tail){
            tail = newNode;
        }
    }

    // Вставка на место (индекс) узла с заданным значением
    void insertOnValue(int targetValue, int value){
        if(head == nullptr){
            cout << "Список пуст!" << '\n';
            return;
        }
        if(head->value == targetValue){
            pushFront(value);
            return;
        }
        Node* prev = head;
        while(prev->next != nullptr && prev->next->value != targetValue){
            prev = prev->next;
        }
        if(prev->next == nullptr){
            cout << "Узел с таким значением не найден!" << '\n';
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = prev->next;
        prev->next = newNode;
    }

    // Вставка ПЕРЕД узлом с заданным значением
    void insertBeforeValue(int targetValue, int value){
        if(head == nullptr){
            cout << "Список пуст!" << '\n';
            return;
        }
        if(head->value == targetValue){
            pushFront(value);
            return;
        }
        Node* prev = head;
        while(prev->next != nullptr && prev->next->value != targetValue){
            prev = prev->next;
        }
        if(prev->next == nullptr){
            cout << "Узел с таким значением не найден!" << '\n';
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = prev->next;
        prev->next = newNode;
    }

    // Удалить первый узел
    void popFront(){
        if(head == nullptr) return;
        Node* temp = head;
        head = temp->next;
        if(head == nullptr){
            tail = nullptr;
        }
        delete temp;
    }

    // Удалить последний узел
    void popBack(){
        if(head == nullptr) return;
        if(head->next == nullptr){
            delete head;
            head = nullptr;
            tail = nullptr;
            return;
        }
        Node* temp = head;
        while(temp->next->next != nullptr){
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
        tail = temp;
    }

    // Удалить узел по индексу
    void erase(int k){
        if(k < 0 || head == nullptr) return;
        if(k == 0){
            popFront();
            return;
        }

        Node* prev = head;
        int i = 0;
        while(prev != nullptr && i < k - 1){
            prev = prev->next;
            i++;
        }

        if(prev == nullptr || prev->next == nullptr) return;

        Node* toDelete = prev->next;
        prev->next = toDelete->next;

        if(toDelete == tail){
            tail = prev;
        }
        delete toDelete;
    }

    // Распечатать список
    void print(){
        if(head == nullptr){
            cout << "Односвязный список пуст" << '\n' << '\n';
            return;
        }
        Node* newNode = head;
        while(newNode){
            cout << newNode->value << " ";
            newNode = newNode->next;
        }
        cout << '\n' << '\n';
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
        Node* sorted = nullptr;
        Node* cur = head;
        while(cur != nullptr){
            Node* nextNode = cur->next;
            if(sorted == nullptr || sorted->value >= cur->value){
                cur->next = sorted;
                sorted = cur;
            } else{
                Node* temp = sorted;
                while(temp->next != nullptr && temp->next->value < cur->value){
                    temp = temp->next;
                }
                cur->next = temp->next;
                temp->next = cur;
            }
            cur = nextNode;
        }
        head = sorted;
        tail = head;
        while(tail->next != nullptr) tail = tail->next;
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
