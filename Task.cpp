#include <iostream>
#include <cstring>
#include <windows.h>
using namespace std;

void initArray(int** A, int rows, int cols)
{
    for (size_t i = 0; i < rows; i++)
    {
        A[i] = new int[cols];
    }
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            A[i][j] = rand() % 100;
        }
    }
}

void printArray(int** A, int rows, int cols)
{
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            cout << A[i][j] << " ";
        }
        cout << endl;
    }
}

void deleteArray(int** A, int rows)
{
    for (size_t i = 0; i < rows; i++)
    {
        delete[] A[i];
    }
    delete[] A;
}

void AddColInPos(int**& A, int rows, int &cols, int pos_add)
{
    if (pos_add < 0)
    {
        pos_add = 0;
    }
    if (pos_add > cols)
    {
        pos_add = cols;
    }
    int newCols = cols + 1;
    int** newA = new int* [rows];
    for (size_t i = 0; i < rows; i++)
    {
        newA[i] = new int[newCols];
    }
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < pos_add; j++)
        {
            newA[i][j] = A[i][j];
        }
        newA[i][pos_add] = rand() % 100;
        for (size_t j = pos_add; j < cols; j++)
        {
            newA[i][j + 1] = A[i][j];
        }
    }
    for (size_t i = 0; i < rows; i++)
    {
        delete[] A[i];
    }
    delete[] A;
    A = newA;
    cols++;
}

void DeleteColInPos(int**& A, int rows, int &cols, int pos_remove)
{
    if (pos_remove < 0)
    {
        pos_remove = 0;
    }
    if (pos_remove >= cols)
    {
        pos_remove = cols - 1;
    }
    int newCols = cols - 1;
    int** newA = new int* [rows];
    for (size_t i = 0; i < rows; i++)
    {
        newA[i] = new int[newCols];
    }
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < pos_remove; j++)
        {
            newA[i][j] = A[i][j];
        }
        for (size_t j = pos_remove + 1; j < cols; j++)
        {
            newA[i][j - 1] = A[i][j];
        }
    }
    for (size_t i = 0; i < rows; i++)
    {
        delete[] A[i];
    }
    delete[] A;
    A = newA;
    cols--;
}

void ShiftRows(int** A, int rows, int cols, int amount, int direction)
{
    amount %= rows;
    if (amount == 0)
    {
        return;
    }
    for (size_t k = 0; k < amount; k++)
    {
        if (direction == 1) 
        {
            int* last = A[rows - 1];
            for (size_t i = rows - 1; i > 0; i--)
            {
                A[i] = A[i - 1];
            }
            A[0] = last;
        }
        else 
        {
            int* first = A[0];
            for (size_t i = 0; i < rows - 1; i++)
            {
                A[i] = A[i + 1];
            }
            A[rows - 1] = first;
        }
    }
}

void ShiftCols(int** A, int rows, int cols, int amount, int direction)
{
    amount %= cols;
    if (amount == 0)
    {
        return;
    }
    for (size_t k = 0; k < amount; k++)
    {
        if (direction == 1) 
        {
            for (size_t i = 0; i < rows; i++)
            {
                int last = A[i][cols - 1];
                for (int j = cols - 1; j > 0; j--)
                {
                    A[i][j] = A[i][j - 1];
                }
                A[i][0] = last;
            }
        }
        else 
        {
            for (size_t i = 0; i < rows; i++)
            {
                int first = A[i][0];
                for (size_t j = 0; j < cols - 1; j++)
                {
                    A[i][j] = A[i][j + 1];
                }
                A[i][cols - 1] = first;
            }
        }
    }
}

void TranspositionMatrix(int**& A, int& rows, int& cols)
{
    int** newA = new int* [cols];
    for (size_t i = 0; i < cols; i++)
    {
        newA[i] = new int[rows];
    }
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            newA[j][i] = A[i][j];
        }
    }
    for (size_t i = 0; i < rows; i++)
    {
        delete[] A[i];
    }
    delete[] A;
    A = newA;
    int temp;
    temp = rows;
    rows = cols;
    cols = temp;
}

void printContact(char** names, char** phones, int index)
{
    cout << "Ім'я : " << names[index] << endl;
    cout << "Телефон : " << phones[index] << endl;
}

bool SearchByName(char** names, int size, const char* key)
{
    for (size_t i = 0; i < size; i++)
    {
        if (strcmp(names[i], key) == 0)
        {
            return i;
        }
    }
    return -1;
}

int SearchByPhone(char** phones, int size, const char* key)
{
    for (size_t i = 0; i < size; i++)
    {
        if (strcmp(phones[i], key) == 0)
        {
            return i;
        }
    }
    return -1;
}


int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, ".UTF-8");
    int rows, cols;
    cout << "Enter number of rows : ";
    cin >> rows;
    cout << "Enter number of cols : ";
    cin >> cols;
    int** A = new int* [rows];
    initArray(A, rows, cols);
    cout << "Початковий масив : \n";
    printArray(A, rows, cols);
    int pos_add;
    cout << "Введіть позицію для вставлення стовпця : \n";
    cin >> pos_add;
    AddColInPos(A, rows, cols, pos_add);
    cout << "Масив після додавання стовпця в зазначену позицію : \n";
    printArray(A, rows, cols);
    deleteArray(A, rows);
    cout << "-----------------\n";
    A = new int* [rows];
    initArray(A, rows, cols);
    cout << "Початковий масив : \n";
    printArray(A, rows, cols);
    int pos_remove;
    cout << "Введіть позицію для видалення стовпця : \n";
    cin >> pos_remove;
    DeleteColInPos(A, rows, cols, pos_remove);
    cout << "Масив після видалення стовпця в зазначеній позиції : \n";
    printArray(A, rows, cols);
    deleteArray(A, rows);
    cout << "-----------------\n";
    int amount, direction;
    A = new int* [rows];
    initArray(A, rows, cols);
    cout << "Початковий масив : \n";
    printArray(A, rows, cols);
    cout << "Введіть к-сть зсувів : ";
    cin >> amount;
    cout << "Виберіть напрямок зсуву(0 - вліво вгору, 1 - вправо вниз) : ";
    cin >> direction;
    ShiftRows(A, rows, cols, amount, direction);
    ShiftCols(A, rows, cols, amount, direction);
    cout << "Масив після зсуву : \n";
    printArray(A, rows, cols);
    deleteArray(A, rows);
    cout << "-----------------\n";
    A = new int* [rows];
    initArray(A, rows, cols);
    cout << "Початковий масив : \n";
    printArray(A, rows, cols);
    TranspositionMatrix(A, rows, cols);
    cout << "Масив після транспонування : \n";
    printArray(A, rows, cols);
    deleteArray(A, rows);
    cout << "-----------------\n";
    int size;
    cout << "Введiть кiлькiсть контактiв: ";
    cin >> size;
    cin.ignore();
    char** data = new char* [2];
    data[0] = new char[size * 50]; 
    data[1] = new char[size * 20]; 
    char** names = new char* [size];
    char** phones = new char* [size];
    for (size_t i = 0; i < size; i++)
    {
        names[i] = data[0] + i * 50;
        phones[i] = data[1] + i * 20;
    }
    for (size_t i = 0; i < size; i++)
    {
        cout << "Iм'я " << i + 1 << ": ";
        cin.getline(names[i], 50);

        cout << "Телефон " << i + 1 << ": ";
        cin.getline(phones[i], 20);
    }
    int choice;
    do
    {
        cout << "Меню\n";
        cout << "1 - Пошук за iм'ям\n";
        cout << "2 - Пошук за телефоном\n";
        cout << "3 - Змiнити контакт\n";
        cout << "0 - Вийти\n";
        cout << "Ваш вибiр : ";
        cin >> choice;
        cin.ignore();
        if (choice == 1)
        {
            char key[50];
            cout << "Введiть iм'я для пошуку: ";
            cin.ignore();        
            cin.getline(key, 50);
            int index = SearchByName(names, size, key);
            if (index != -1)
            {
                printContact(names, phones, index);
            }
            else
            {
                cout << "Не знайдено\n";
            }
        }
        else if (choice == 2)
        {
            char key[20];
            cout << "Введiть телефон для пошуку: ";
            cin.getline(key, 20);
            int index = SearchByPhone(phones, size, key);
            if (index != -1)
            {
                printContact(names, phones, index);
            }
            else
            {
                cout << "Не знайдено\n";
            }
        }
        else if (choice == 3)
        {
            int index;
            cout << "Введiть номер запису (1.." << size << "): ";
            cin >> index;
            cin.ignore();
            index--;
            if (index >= 0 && index < size)
            {
                cout << "Нове iм'я: ";
                cin.getline(names[index], 50);
                cout << "Новий телефон: ";
                cin.getline(phones[index], 20);
            }
            else
                cout << "Невiрний iндекс!\n";
        }

    } while (choice != 0);

    delete[] data[0];
    delete[] data[1];
    delete[] data;
    cout << "-----------------\n";
}
