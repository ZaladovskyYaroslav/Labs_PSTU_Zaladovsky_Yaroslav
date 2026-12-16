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
};


// Добавить узел в очередь
void push(Queue& queue, int value){
    Node* newNode = new Node(value);
    if(queue.head == nullptr){
        queue.head = newNode;
        queue.tail = newNode;
        queue.size++;
    } else{
        queue.tail->next = newNode;
        queue.tail = newNode;
        queue.size++;
    }
}

// Удалить узел из очереди
void pop(Queue& queue){
    if(queue.head == nullptr) return;
    if(queue.head->next == nullptr){
        delete queue.head;
        queue.head = nullptr;
        queue.tail = nullptr;
        queue.size = 0;
        return;
    }
    Node* temp = queue.head;
    queue.head = queue.head->next;
    delete temp;
    queue.size--;
}

int top(Queue& queue){
    return queue.head->value;
}

// Вставка после узла
void insertAfter(Queue& queue, int k, int value){
    if(queue.head == nullptr) return;
    else if(k < 0 || k >= queue.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    } else{
        Queue buf;
        for(int i = 0; i <= k; i++){
            push(buf, top(queue));
            pop(queue);
        }
        push(buf, value);
        int v = queue.size;
        for(int i = 0; i < v; i++){
            push(buf, top(queue));
            pop(queue);
        }
        while(buf.head != nullptr){
            push(queue, top(buf));
            pop(buf);
        }
    }
}

// Вставка перед узлом
void insertBefore(Queue& queue, int k, int value){
    if(queue.head == nullptr) return;
    else if(k < 0 || k >= queue.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    } else if (k == 0){
        Queue buf;
        push(buf, value);
        int v = queue.size;
        for(int i = 0; i < v; i++){
            push(buf, top(queue));
            pop(queue);
        }
        while(buf.head != nullptr){
            push(queue, top(buf));
            pop(buf);
        }
        } else{
            Queue buf;
            for(int i = 0; i < k; i++){
                push(buf, top(queue));
                pop(queue);
            }
            push(buf, value);
            int v = queue.size;
            for(int i = 0; i < v; i++){
                push(buf, top(queue));
                pop(queue);
            }
            while(buf.head != nullptr){
                push(queue, top(buf));
                pop(buf);
            }

    }
}

// Удалить узел по индексу
void erase(Queue& queue, int k, int count_e){
    if(queue.head == nullptr) return;
    if(k < 0 || k >= queue.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    }
    if(count_e < 0 || count_e > queue.size || count_e + k > queue.size){
        cout << "Некорректное количество узлов!" << '\n';
        return;
    }
    if(k == 0){
        for(int i = 0; i < count_e; i++){
            pop(queue);
        } 
    } else{
        Queue buf;
        for(int i = 0; i < k; i++){
            push(buf, top(queue));
            pop(queue);
        }
        for(int i = 0; i < count_e; i++){
            pop(queue);
        }
        int s = queue.size;
        for(int i = 0; i < s; i++){
            push(buf, top(queue));
            pop(queue);
        }
        int b = buf.size;
        for(int i = 0; i < b; i++){
            push(queue, top(buf));
            pop(buf);
        }
    }
}

// Метод сортировки
void sort(Queue& queue) {
    if(queue.head == nullptr || queue.head->next == nullptr) return;
    Node* sorted = nullptr;
    Node* current = queue.head;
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
    queue.head = sorted;
    Node* temp = queue.head;
    while(temp->next != nullptr){
        temp = temp->next;
    }
    queue.tail = temp;
}

// Печать очереди
void print(Queue& queue){
    if(queue.head == nullptr){
        cout << "Очередь пуста" << '\n' << '\n';
        return;
    }
    Node* temp = queue.head;
    while(temp != nullptr){
        cout << temp->value << " ";
        temp = temp->next;
    }
    cout << '\n' << '\n';
}

// Удаление очереди
void clear(Queue& queue){
    while(queue.head != nullptr) pop(queue);
}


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
        push(queue, temp);
    }

    cout << "Исходная очередь: ";
    print(queue);

    int toAdd;
    cout << "Введите значение узла, который будет добавлен в очередь: ";
    cin >> toAdd;
    push(queue, toAdd);
    print(queue);

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    insertAfter(queue, afterIndex, afterValue);
    print(queue);

    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    insertBefore(queue, beforeIndex, beforeValue);
    print(queue);

    int s_e;
    int count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    erase(queue, s_e, count_e);

    print(queue);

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
        insertAfter(queue, s_p, temp);
        s_p++;
    }

    print(queue);

    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из очереди: ";
    cin >> deleteCount;
    for(int i = 0; i < deleteCount; i++){
        pop(queue);
    }
    
    print(queue);
    
    cout << "Очередь, отсортированная с помощью метода вставки: ";
    sort(queue);
    print(queue);

    clear(queue);
    
    return 0;
}