#include <iostream>
#include <clocale>
using namespace std;

// Структура узла
struct Node{
    int value;
    Node* next;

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
    } else{
        queue.tail->next = newNode;
        queue.tail = newNode;
    }
    queue.size++;
}

// Удалить узел из очереди
void pop(Queue& queue){
    if(queue.head == nullptr) return;
    Node* temp = queue.head;
    queue.head = queue.head->next;
    if(queue.head == nullptr){
        queue.tail = nullptr;
    }
    delete temp;
    queue.size--;
}

// Вернуть голову очереди
int top(Queue& queue){
    return queue.head->value;
}

// Вставка после узла (по индексу)
void insertAfter(Queue& queue, int k, int value){
    if(queue.head == nullptr) return;
    if(k < 0 || k >= queue.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    }
    Queue buf;
    for(int i = 0; i <= k; i++){
        push(buf, top(queue));
        pop(queue);
    }
    push(buf, value);
    while(queue.head != nullptr){
        push(buf, top(queue));
        pop(queue);
    }
    while(buf.head != nullptr){
        push(queue, top(buf));
        pop(buf);
    }
}

// Вставка на место узла с заданным значением (сдвигает целевой узел вправо)
void insertOnValue(Queue& queue, int targetValue, int value){
    if(queue.head == nullptr){
        cout << "Очередь пуста!" << '\n';
        return;
    }
    Queue buf;
    bool found = false;
    while(queue.head != nullptr){
        if(!found && top(queue) == targetValue){
            push(buf, value);
            found = true;
        }
        push(buf, top(queue));
        pop(queue);
    }
    if(!found){
        cout << "Узел с таким значением не найден!" << '\n';
    }
    while(buf.head != nullptr){
        push(queue, top(buf));
        pop(buf);
    }
}

// Вставка после узла с заданным значением
void insertAfterValue(Queue& queue, int targetValue, int value){
    if(queue.head == nullptr){
        cout << "Очередь пуста!" << '\n';
        return;
    }
    Queue buf;
    bool found = false;
    while(queue.head != nullptr){
        int currentVal = top(queue);
        push(buf, currentVal);
        pop(queue);
        if(!found && currentVal == targetValue){
            push(buf, value);
            found = true;
        }
    }
    if(!found){
        cout << "Узел с таким значением не найден!" << '\n';
    }
    while(buf.head != nullptr){
        push(queue, top(buf));
        pop(buf);
    }
}

// Вставка до узла с заданным значением
void insertBeforeValue(Queue& queue, int targetValue, int value){
    insertOnValue(queue, targetValue, value); // Логика идентична вставке перед узлом
}

// Удалить узел по индексу
void erase(Queue& queue, int k, int count_e){
    if(queue.head == nullptr) return;
    if(k < 0 || k >= queue.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    }
    if(count_e < 0 || k + count_e > queue.size){
        cout << "Некорректное количество узлов!" << '\n';
        return;
    }
    Queue buf;
    for(int i = 0; i < k; i++){
        push(buf, top(queue));
        pop(queue);
    }
    for(int i = 0; i < count_e; i++){
        pop(queue);
    }
    while(queue.head != nullptr){
        push(buf, top(queue));
        pop(queue);
    }
    while(buf.head != nullptr){
        push(queue, top(buf));
        pop(buf);
    }
}

// Вспомогательная печать в одну строку
void printInline(Queue& queue){
    if(queue.head == nullptr){
        cout << "пуста";
        return;
    }
    Node* temp = queue.head;
    while(temp != nullptr){
        cout << temp->value << " ";
        temp = temp->next;
    }
}

// Пошаговая сортировка очереди методом вставки
void sort(Queue& queue) {
    if(queue.head == nullptr || queue.head->next == nullptr){
        cout << "В очереди меньше 2 элементов, сортировка не требуется.\n";
        return;
    }

    Queue sortedQueue;
    int step = 1;

    while(queue.head != nullptr){
        int current = top(queue);
        pop(queue);

        cout << "Шаг " << step << ": извлекли элемент " << current << "\n";

        int sortedSize = sortedQueue.size;
        bool inserted = false;

        for(int i = 0; i < sortedSize; i++){
            int val = top(sortedQueue);
            pop(sortedQueue);

            if(!inserted && current < val){
                push(sortedQueue, current);
                inserted = true;
            }
            push(sortedQueue, val);
        }

        if(!inserted){
            push(sortedQueue, current);
        }

        cout << "   -> Отсортированный буфер: ";
        printInline(sortedQueue);
        cout << "\n   -> Остаток исходной очереди: ";
        printInline(queue);
        cout << "\n\n";

        step++;
    }

    while(sortedQueue.head != nullptr){
        push(queue, top(sortedQueue));
        pop(sortedQueue);
    }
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

    int onTarget, onValue;
    cout << "Введите значение узла, на место которого будет вставлен новый узел: ";
    cin >> onTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> onValue;
    insertOnValue(queue, onTarget, onValue);
    print(queue);

    int afterTarget, afterValue;
    cout << "Введите значение узла, после которого будет добавлен ещё один узел: ";
    cin >> afterTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    insertAfterValue(queue, afterTarget, afterValue);
    print(queue);

    int beforeTarget, beforeValue;
    cout << "Введите значение узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    insertBeforeValue(queue, beforeTarget, beforeValue);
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
    
    sort(queue);
    cout << "Итоговая отсортированная очередь: ";
    print(queue);

    clear(queue);
    return 0;
}
