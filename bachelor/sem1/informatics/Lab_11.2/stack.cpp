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
};


// Добавить узел в стек
void push(Stack& stack, int value){
    Node* newNode = new Node(value);
    newNode->next = stack.head;
    stack.head = newNode;
    stack.size++;
}

// Удалить вершину
void pop(Stack& stack){
    if(stack.head == nullptr) return;
    Node* temp = stack.head;
    stack.head = stack.head->next;
    delete temp;
    stack.size--;
}

// Удаление стека
void clear(Stack& stack){
    while(stack.head != nullptr) pop(stack);
}

// Вернуть вершину стека
int top(Stack& stack){
    return stack.head->value;
}

// Вставка узла после другого узла
void insertAfter(Stack& stack, int k, int value){
    if(k < 0 || k >= stack.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    } else{
        Stack buf;
        for(int i = 0; i <= k; i++){
            push(buf, top(stack));
            pop(stack);
        }
        push(stack, value);
        while(buf.head != nullptr){
            push(stack, top(buf));
            pop(buf);
        }
    }
}

// Вставка узла перед другим узлом
void insertBefore(Stack& stack, int k, int value){
    if(k < 0 || k >= stack.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    } else{
        Stack buf;
        for(int i = 0; i < k; i++){
            push(buf, top(stack));
            pop(stack);
        }
        push(stack, value);
        while(buf.head != nullptr){
            push(stack, top(buf));
            pop(buf);
        }
    }
}

// Удалить узел по индексу
void erase(Stack& stack, int k, int count_e){
    if(k < 0 || k >= stack.size){
        cout << "Некорректный индекс узла!" << '\n';
        return;
    } else if(count_e < 0 || count_e > stack.size || k + count_e > stack.size){
        cout << "Некорректное количество узлов!" << '\n';
        return;
    } else{
        Stack buf;
        for(int i = 0; i < k; i++){
            push(buf, top(stack));
            pop(stack);
        }
        for(int i = 0; i < count_e; i++){
            pop(stack);
        }
        while(buf.head != nullptr){
            push(stack, top(buf));
            pop(buf);
        }
    }
}

// Метод сортировки
void sort(Stack& stack) {
    if(stack.head == nullptr || stack.head->next == nullptr) return;
    Node* sorted = nullptr;
    Node* current = stack.head;
    while(current != nullptr){
        Node* nextNode = current->next;
        if(sorted == nullptr || current->value <= sorted->value){
            current->next = sorted;
            sorted = current;
        } 
        else{
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->value < current->value) temp = temp->next;
            current->next = temp->next;
            temp->next = current;
        }
        current = nextNode;
    }
    stack.head = sorted;
}

// Печать стека
void print(Stack& stack){
    if(stack.head == nullptr){
        cout << "Стек пуст" << '\n' << '\n';
        return;
    }
    Node* temp = stack.head;
    while(temp != nullptr){
        cout << temp->value << " ";
        temp = temp->next;
    }
    cout << '\n' << '\n';
}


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
        push(stack, temp);
    }

    cout << "Исходный стек: ";
    print(stack);

    int start;
    cout << "Введите значение узла, который будет добавлен в стек: ";
    cin >> start;
    push(stack, start);
    print(stack);

    int afterIndex, afterValue;
    cout << "Введите индекс узла, после которого будет добавлен ещё один узел: ";
    cin >> afterIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterValue;
    insertAfter(stack, afterIndex, afterValue);
    print(stack);

    int beforeIndex, beforeValue;
    cout << "Введите индекс узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeIndex;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeValue;
    insertBefore(stack, beforeIndex, beforeValue);
    print(stack);

    int s_e;
    int count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    erase(stack, s_e, count_e);

    print(stack);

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
        insertAfter(stack, s_p, temp);
        s_p++;
    }

    print(stack);
    
    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из стека: ";
    cin >> deleteCount;
    for(int i = 0; i < deleteCount; i++){
        pop(stack);
    }
    
    print(stack);
    
    cout << "Стек, отсортированный с помощью метода вставки: ";
    sort(stack);
    print(stack);

    clear(stack);
    
    return 0;
}