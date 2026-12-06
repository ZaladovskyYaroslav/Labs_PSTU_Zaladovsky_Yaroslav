#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <windows.h>
using namespace std;

// Создание файла F1 (запись файла)
void createFile(const string &filename){
    ofstream out(filename);
    if(!out.is_open()){
        cerr << "Ошибка создания файла " << filename << '\n';
        return;
    }

    int n;
    cout << "Сколько строк будет записано в файл " << filename << "? ";
    cin >> n;
    cin.ignore();

    cout << "Введите " << n << " строк(и): " << '\n';
    for(int i = 0; i < n; i++){
        string line;
        getline(cin, line);
        out << line << '\n';
    }

    cout << '\n';
}


// Печать файла (чтение файла)
void printFile(const string &filename){
    ifstream in(filename);
    if(!in.is_open()){
        cerr << "Ошибка открытия файла " << filename << '\n';
        return;
    }

    cout << "Содержимое файла " << filename << ":\n";
    string line;
    while(getline(in, line)){
        cout << line << '\n';
    }

    cout << '\n';
}


// Копирование из F1 в F2 строк, содержащих только одно слово
void copySingleWordLines(const string &srcFile, const string &dstFile){
    ofstream out(dstFile);
    ifstream in(srcFile);

    if(!in.is_open() || !out.is_open()){
        cerr << "Ошибка открытия файла при копировании" << '\n';
        return;
    }

    string line;
    while(getline(in, line)){
        istringstream iss(line);
        string firstWord, secondWord;

        // Если есть первое слово, но нет второго, копируем строку в F2
        if((iss >> firstWord) && !(iss >> secondWord)){
            out << firstWord << '\n';
        }
    }
}


// Функция подсчёта согласных букв в слове
int lettersCount(const string &word){
    const string letters = 
    "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ"
    "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ";

    int count = 0;
    for(char ch : word){
        if(letters.find(ch) != string::npos) count++;
    }

    return count;
}


// Определение номера слова, в котором больше всего согласных букв
void findMaxLettersWord(const string &filename){
    ifstream in(filename);
    if(!in.is_open()){
        cerr << "Ошибка открытия файла " << filename << '\n';
        return;
    }

    string word, targetWord;
    int currentWordNum = 0;
    int maxLetters = -1;
    int targetWordNum = 0;

    // Чтение файла F2 по словам
    while(in >> word){
        currentWordNum++;
        int letters = lettersCount(word);
        if(letters > maxLetters){
            maxLetters = letters;
            targetWordNum = currentWordNum;
            targetWord = word;
        }
    }

    if(targetWordNum > 0) cout << "Номер слова с наибольшим числом согласных в " << filename << ": " << targetWordNum << " (слово: \"" << targetWord << "\", согласных: " << maxLetters << ")\n";
    else cout << "\nФайл " << filename << " пуст, подходящих слов не найдено.\n";
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const string file1 = "F1.txt";
    const string file2 = "F2.txt";

    createFile(file1);
    printFile(file1);
    copySingleWordLines(file1, file2);
    printFile(file2);
    findMaxLettersWord(file2);

    return 0;
}