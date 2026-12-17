#include <iostream>
#include <clocale>
using namespace std;

// Структура узла
struct Node {
    int value;
    Node* next;

    // Конструктор узла
    Node(int v) {
        value = v;
        next = nullptr;
    }
};

// Структура стека
struct Stack {
    Node* head = nullptr;
    int size = 0;
};

// Добавить узел в стек
void push(Stack& stack, int value) {
    Node* newNode = new Node(value);
    newNode->next = stack.head;
    stack.head = newNode;
    stack.size++;
}

// Удалить вершину
void pop(Stack& stack) {
    if (stack.head == nullptr) return;
    Node* temp = stack.head;
    stack.head = stack.head->next;
    delete temp;
    stack.size--;
}

// Удаление стека
void clear(Stack& stack) {
    while (stack.head != nullptr) pop(stack);
}

// Вернуть вершину стека
int top(Stack& stack) {
    return stack.head->value;
}

// Вставка узла по индексу
void insertOn(Stack& stack, int k, int value) {
    if (k < 0 || k >= stack.size) {
        cout << "Некорректный индекс узла!" << '\n';
        return;
    }
    Stack buf;
    for (int i = 0; i < k; i++) {
        push(buf, top(stack));
        pop(stack);
    }
    push(stack, value);
    while (buf.head != nullptr) {
        push(stack, top(buf));
        pop(buf);
    }
}

// Вставка узла после другого узла
void insertAfter(Stack& stack, int k, int value) {
    if (k < 0 || k >= stack.size) {
        cout << "Некорректный индекс узла!" << '\n';
        return;
    }
    Stack buf;
    for (int i = 0; i <= k; i++) {
        push(buf, top(stack));
        pop(stack);
    }
    push(stack, value);
    while (buf.head != nullptr) {
        push(stack, top(buf));
        pop(buf);
    }
}

// Вставка узла перед другим узлом
void insertBefore(Stack& stack, int k, int value) {
    insertOn(stack, k, value);
}

// Вставка на место узла с заданным значением
void insertOnValue(Stack& stack, int targetValue, int value) {
    if (stack.head == nullptr) {
        cout << "Стек пуст!" << '\n';
        return;
    }
    Stack buf;
    bool found = false;
    while (stack.head != nullptr) {
        if (top(stack) == targetValue) {
            found = true;
            break;
        }
        push(buf, top(stack));
        pop(stack);
    }
    if (!found) {
        cout << "Узел с таким значением не найден!" << '\n';
    } else {
        push(stack, value);
    }
    while (buf.head != nullptr) {
        push(stack, top(buf));
        pop(buf);
    }
}

// Вставка после узла с заданным значением
void insertAfterValue(Stack& stack, int targetValue, int value) {
    if (stack.head == nullptr) {
        cout << "Стек пуст!" << '\n';
        return;
    }
    Stack buf;
    bool found = false;
    while (stack.head != nullptr) {
        if (top(stack) == targetValue) {
            push(buf, top(stack));
            pop(stack);
            found = true;
            break;
        }
        push(buf, top(stack));
        pop(stack);
    }
    if (!found) {
        cout << "Узел с таким значением не найден!" << '\n';
    } else {
        push(stack, value);
    }
    while (buf.head != nullptr) {
        push(stack, top(buf));
        pop(buf);
    }
}

// Вставка до узла с заданным значением
void insertBeforeValue(Stack& stack, int targetValue, int value) {
    insertOnValue(stack, targetValue, value);
}

// Удалить узел по индексу
void erase(Stack& stack, int k, int count_e) {
    if (k < 0 || k >= stack.size) {
        cout << "Некорректный индекс узла!" << '\n';
        return;
    }
    if (count_e < 0 || count_e > stack.size || k + count_e > stack.size) {
        cout << "Некорректное количество узлов!" << '\n';
        return;
    }
    Stack buf;
    for (int i = 0; i < k; i++) {
        push(buf, top(stack));
        pop(stack);
    }
    for (int i = 0; i < count_e; i++) {
        pop(stack);
    }
    while (buf.head != nullptr) {
        push(stack, top(buf));
        pop(buf);
    }
}

// Вспомогательная функция печати в одну строку для наглядности шагов
void printInline(Stack& stack) {
    if (stack.head == nullptr) {
        cout << "пуст";
        return;
    }
    Node* temp = stack.head;
    while (temp != nullptr) {
        cout << temp->value << " ";
        temp = temp->next;
    }
}

// Пошаговая сортировка стека методом вставки (по возрастанию от вершины)
void sort(Stack& stack) {
    if (stack.head == nullptr) {
        cout << "Стек пуст, сортировать нечего.\n";
        return;
    }

    Stack sortedStack;
    int step = 1;

    while (stack.head != nullptr) {
        int current = top(stack);
        pop(stack);

        cout << "Шаг " << step << ": извлекли элемент " << current << "\n";

        int movedCount = 0;
        while (sortedStack.head != nullptr && top(sortedStack) > current) {
            push(stack, top(sortedStack));
            pop(sortedStack);
            movedCount++;
        }

        if (movedCount > 0) {
            cout << "   -> Переложили " << movedCount << " эл. обратно в исходный стек\n";
        }

        push(sortedStack, current);

        cout << "   -> Отсортированный буфер (вершина слева): ";
        printInline(sortedStack);
        cout << "\n   -> Остаток исходного стека: ";
        printInline(stack);
        cout << "\n\n";

        step++;
    }

    // Возвращаем из sortedStack в основной стек (получаем порядок по возрастанию)
    while (sortedStack.head != nullptr) {
        push(stack, top(sortedStack));
        pop(sortedStack);
    }
}

// Печать стека
void print(Stack& stack) {
    if (stack.head == nullptr) {
        cout << "Стек пуст" << '\n' << '\n';
        return;
    }
    Node* temp = stack.head;
    while (temp != nullptr) {
        cout << temp->value << " ";
        temp = temp->next;
    }
    cout << '\n' << '\n';
}

int main() {
    setlocale(LC_ALL, ".UTF8");

    Stack stack;
    int n;
    cout << "Введите количество узлов стека: ";
    cin >> n;
    cout << "Введите узлы стека: ";
    for (int i = 0; i < n; i++) {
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

    // Вставка по значению узла
    int onTarget, onVal;
    cout << "Введите значение узла, на место которого будет вставлен новый узел: ";
    cin >> onTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> onVal;
    insertOnValue(stack, onTarget, onVal);
    print(stack);

    int afterTarget, afterVal;
    cout << "Введите значение узла, после которого будет добавлен ещё один узел: ";
    cin >> afterTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> afterVal;
    insertAfterValue(stack, afterTarget, afterVal);
    print(stack);

    int beforeTarget, beforeVal;
    cout << "Введите значение узла, перед которым будет добавлен ещё один узел: ";
    cin >> beforeTarget;
    cout << "Введите значение узла, который будет добавлен: ";
    cin >> beforeVal;
    insertBeforeValue(stack, beforeTarget, beforeVal);
    print(stack);

    // Удаление по индексу
    int s_e, count_e;
    cout << "Введите индекс узла, начиная с которого будут удалены несколько узлов: ";
    cin >> s_e;
    cout << "Введите количество узлов, которые будут удалены: ";
    cin >> count_e;
    erase(stack, s_e, count_e);
    print(stack);

    // Множественная вставка после индекса
    int s_p, count_p;
    cout << "Введите индекс узла, после которого будут добавлены ещё несколько узлов: ";
    cin >> s_p;
    cout << "Введите количество узлов, которые будут добавлены: ";
    cin >> count_p;
    for (int i = 0; i < count_p; i++) {
        int temp;
        cout << "Введите значение узла, который будет добавлен: ";
        cin >> temp;
        insertAfter(stack, s_p, temp);
        s_p++;
    }
    print(stack);

    // Удаление с вершины
    int deleteCount;
    cout << "Введите количество узлов, которые будут удалены из стека: ";
    cin >> deleteCount;
    for (int i = 0; i < deleteCount; i++) {
        pop(stack);
    }
    print(stack);

    // Пошаговая сортировка
    sort(stack);
    cout << "Итоговый отсортированный стек: ";
    print(stack);

    clear(stack);
    return 0;
}