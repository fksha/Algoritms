#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <iomanip>
#include <fstream>
#include <cstdio>
#include <sstream>
#include<cmath>

using namespace std;


struct record {
    char user_name[30];
    unsigned short int summa;
    char date[10];
    char advokat_name[22];
};

struct List {
    record data;
    List* next;
    List* left;
    List* right;
    List* duplicate;
    int Balance;
};

struct line {
    List* head = nullptr;
    List* tail = nullptr;
};

void readFile(List** head) {
    FILE* file = nullptr;
    errno_t err = fopen_s(&file, "testBase3.dat", "rb");
    if (!file) {
        cout << "Error opening file!" << endl;
        return;
    }
    record temp;
    while (fread(&temp, sizeof(record), 1, file)) {
        List* newList = new List;
        newList->data = temp;
        newList->next = *head;
        *head = newList;
    }
    fclose(file);
}

void printData(List* head) {
    List* p = head;
    int i = 0;
    while (p != nullptr) {
        cout << " " << setw(5) << i + 1 << "|" << " "
            << p->data.user_name << "\t"
            << p->data.summa << "\t"
            << p->data.date << "\t"
            << p->data.advokat_name << endl;
        p = p->next;
        i++;
        if (i % 20 == 0) {
            char ch;
            cout << "\nIf you want to see more data, press 1\nIf you want to exit, press 0\n" << endl;
            ch = _getch();
            if (ch == '0') break;
        }
    }
}

void printDataAll(List* head) {
    List* p = head;
    int i = 0;
    while (p != nullptr) {
        cout << " " << setw(5) << i + 1 << "|" << " "
            << p->data.user_name << "\t"
            << p->data.summa << "\t"
            << p->data.date << "\t"
            << p->data.advokat_name << endl;
        p = p->next;
        i++;
        if (p == nullptr) {
            char ch;
            cout << "\nIf you want to exit, press 0\n" << endl;
            ch = _getch();
            if (ch == '0') break;
        }
    }
}

void freeList(List* head) {
    List* p = head;
    while (p != NULL) {
        List* temp = p;
        p = p->next;
        delete temp;
    }
}


bool compareDates(const char* date1, const char* date2) {
    int day1, month1, year1;
    int day2, month2, year2;

    stringstream ss1(date1);
    stringstream ss2(date2);

    char delimiter;

    ss1 >> day1 >> delimiter >> month1 >> delimiter >> year1;
    ss2 >> day2 >> delimiter >> month2 >> delimiter >> year2;

    if (year1 != year2) return year1 < year2;
    if (month1 != month2) return month1 < month2;
    return day1 < day2;
}

void from_Person_to_line(List*& person, line& queue) {
    if (queue.head == nullptr) {
        queue.head = person;
    }
    else {
        queue.tail->next = person;
    }
    queue.tail = person;
    person = person->next;
    queue.tail->next = nullptr;
}

int Split(List*& S, List*& A, List*& B)
{
    A = S;
    B = S->next;
    int n = 1;
    List* k = A;
    List* p = B;
    while (p != nullptr)
    {
        n++;
        k->next = p->next;
        k = p;
        p = p->next;
    }
    return n;
}

void Merge(List*& A, int& q, List*& B, int& r, line& C)
{
    while ((q != 0) && (r != 0))
    {
        if (A->data.summa < B->data.summa ||
            (A->data.summa == B->data.summa && compareDates(A->data.date, B->data.date)))
        {
            from_Person_to_line(A, C);
            q--;
        }
        else {
            from_Person_to_line(B, C);
            r--;
        }
    }
    while (q > 0) {
        from_Person_to_line(A, C);
        q--;
    }
    while (r > 0) {
        from_Person_to_line(B, C);
        r--;
    }
}

void merge_sort(List*& S) {
    int q = 0, r = 0;
    List* A, * B;
    line C[2];

    int length = Split(S, A, B);
    int p = 1;

    while (p < length) {
        for (int i = 0; i < 2; i++) {
            C[i].head = nullptr;
            C[i].tail = nullptr;
        }

        int i = 0, m = length;
        while (m > 0) {
            if (m >= p) q = p; else q = m;
            m -= q;

            if (m >= p) r = p; else r = m;
            m -= r;

            Merge(A, q, B, r, C[i]);
            i = 1 - i;
        }

        A = C[0].head;
        B = C[1].head;
        p *= 2;
    }

    S = C[0].head;
}

void createIndexArray(List* head, List**& indexArray, int& size)
{
    List* p = head;
    size = 0;
    while (p != nullptr)
    {
        size++;
        p = p->next;
    }

    indexArray = new List * [size];

    p = head;
    for (int i = 0; i < size; i++)
    {
        indexArray[i] = p;
        p = p->next;
    }
}

bool DBD(record D, List*& p, bool& VR, bool& HR) {
    if (p == NULL) {
        p = new List;
        p->data = D;
        p->left = NULL;
        p->right = NULL;
        p->duplicate = NULL; // Инициализация duplicate как NULL
        p->Balance = 0;
        VR = true;
        return true;
    }
    else if (strcmp(p->data.user_name, D.user_name) > 0) {
        if (DBD(D, p->left, VR, HR)) {
            if (VR) {
                if (p->Balance == 0) {
                    List* q = p->left;
                    p->left = q->right;
                    q->right = p;
                    p = q;
                    q->Balance = 1;
                    VR = false;
                    HR = true;

                }
                else {
                    p->Balance = 0;
                    VR = true;
                    HR = false;
                }
            }
            else {
                HR = false;
            }
        }
        else {
            return false;
        }
    }
    else if (strcmp(p->data.user_name, D.user_name) < 0) {
        if (DBD(D, p->right, VR, HR)) {
            if (VR) {
                p->Balance = 1;
                HR = true;
                VR = false;

            }
            else if (HR) {
                if (p->Balance == 1) {
                    List* q = p->right;
                    p->Balance = 0;
                    q->Balance = 0;
                    p->right = q->left;
                    q->left = p;
                    p = q;
                    VR = true;
                    HR = false;
                }
                else {
                    HR = false;
                }
            }
        }
        else {
            return false;
        }
    }
    else if (strcmp(p->data.user_name, D.user_name) == 0) {
        List* newDuplicate = new List;
        newDuplicate->data = D;
        newDuplicate->next = nullptr;
        newDuplicate->duplicate = p->duplicate;
        p->duplicate = newDuplicate;

        return true;
    }

    return true;
}

void binarySearch(List** indexArray, int size, int Key, List*& root)
{
    bool VR = true;
    bool HR = true;

    int L = 0;
    int R = size - 1;
    int foundCount = 0;

    while (L < R)
    {
        int m = (L + R) / 2;
        if (indexArray[m]->data.summa < Key)
            L = m + 1;
        else
            R = m;
    }

    if (indexArray[R]->data.summa == Key)
    {
        foundCount++;
        cout << foundCount << ". " << indexArray[R]->data.user_name << " " << indexArray[R]->data.summa << " " << indexArray[R]->data.date << " " << indexArray[R]->data.advokat_name << endl;
        DBD(indexArray[R]->data, root, HR, VR);
        int right = R + 1;
        while (right < size && indexArray[right]->data.summa == Key)
        {
            foundCount++;
            cout << foundCount << ". " << indexArray[right]->data.user_name << " " << indexArray[right]->data.summa << " " << indexArray[right]->data.date << " " << indexArray[right]->data.advokat_name << endl;
            DBD(indexArray[right]->data, root, HR, VR);
            right++;
        }
    }
    else {
        cout << "Element not found" << endl;
    }
    cout << "\nPress any key to return to the menu..." << endl;
    system("pause");
}

void printTree(List* p, int& i) {
    if (p != nullptr) {
        printTree(p->left, i);
        cout << " " << setw(5) << ++i << "|" << " "
            << p->data.user_name << "\t"
            << p->data.summa << "\t"
            << p->data.date << "\t"
            << p->data.advokat_name << endl;

        List* duplicateNode = p->duplicate;
        while (duplicateNode != nullptr) {
            cout << " " << setw(5) << ++i << "|" << " "
                << duplicateNode->data.user_name << "\t"
                << duplicateNode->data.summa << "\t"
                << duplicateNode->data.date << "\t"
                << duplicateNode->data.advokat_name << endl;
            duplicateNode = duplicateNode->duplicate;
        }
        printTree(p->right, i);
    }
}

void Search_DBD(List* root, const char* X, int len, int count) {
    if (root)
    {
        if (strncmp(root->data.user_name, X, len) > 0)
            Search_DBD(root->left, X, len, count);
        else if (strncmp(root->data.user_name, X, len) < 0)
            Search_DBD(root->right, X, len, count);
        else if (strncmp(root->data.user_name, X, len) == 0) {
            while (root)
            {
                cout << " " << setw(5) << ++count << "|" << " "
                << root->data.user_name << "\t"
                << root->data.summa << "\t"
                << root->data.date << "\t"
                << root->data.advokat_name << endl;
                root = root->duplicate;
            }
        }
    }
}

void Sort_probability(char* A, float* P, int L, int R)
{
    float x = P[(L + R) / 2];
    int i = L;
    int j = R;
    while (i <= j)
    {
        while (P[i] > x)
        {
            i++;
        }
        while (P[j] < x)
        {
            j--;
        }
        if (i <= j)
        {
            swap(A[i], A[j]);
            swap(P[i], P[j]);
            i++;
            j--;
        }
    }
    if (L < j)
        Sort_probability(A, P, L, j);
    if (i < R)
        Sort_probability(A, P, i, R);
}

int Med(float* P, int L, int R) {
    float SL = 0;


    for (int i = L; i < R; i++) {
        SL = SL + P[i];
    }
    float SR = P[R];
    int m = R;
    while (SL >= SR) {
        m = m - 1;
        SL = SL - P[m];
        SR = SR + P[m];
    }

    return m;
}

int Algoritm_A2(float* P, int L, int R)
{
    float Summa = 0;
    float sum = 0;
    int i = 0;
    if (L <= R)
    {

        for (i = L; i < R; i++)
        {
            Summa = Summa + P[i];
        }
        for (i = L; i < R; i++)
        {
            if ((sum < Summa / 2) && (sum + P[i] >= Summa / 2))
                break;
            else
                sum = sum + P[i];
        }
    }
    return i;
}


void Fano(float* P, int L, int R, int k, int* Length, int** C) {
    if (L < R) {
        k++;
        int m = Algoritm_A2(P, L, R);

        for (int i = L; i <= R; i++) {
            if (i <= m)
            {
                C[i][k] = 0;
                Length[i] = Length[i] + 1;
            }
            else {
                C[i][k] = 1;
                Length[i] = Length[i] + 1;
            }

        }

        Fano(P, L, m, k, Length, C);
        Fano(P, m + 1, R, k, Length, C);
    }
}


float CalculateEntropy(float* P, int n) {
    float result = 0;
    for (int i = 0; i < n; i++) {
        result += P[i] * log2(P[i]);
    }
    return -result;
}

float CalculateAVG_L(int* Length, float* P, int n) {
    float result = 0;
    for (int i = 0; i < n; i++) {
        result += Length[i] * P[i];
    }
    return result;
}

float checkKraft(int* Length, int n) {
    float kraftSum = 0;
    for (int i = 0; i < n; i++) {
        kraftSum += pow(2, -Length[i]);
    }
    return kraftSum;
}
bool Cheak(float a, float b)
{
    if (a < (b + 1))
        return true;
    return false;
}
void printFanoCode(char* symbols, float* P, int* Length, int** C, int n) {
    cout << "---------------------------------------------------------" << endl;
    cout << "| Number | Symbol | Probability | Length|   Code Word   |" << endl;
    cout << "---------------------------------------------------------" << endl;

    for (int i = 0; i < n; i++) {
        cout << "| " << setw(6) << i + 1 << " | "
            << setw(6) << symbols[i] << " | "
            << setw(10) << fixed << setprecision(7) << P[i] << setw(4)<<" | "
            << setw(5) << Length[i] << " | ";
        for (int j = 0; j < Length[i]; j++) {
            cout << C[i][j];
        }
        cout << setw(15 - Length[i]) << " |" << endl;
    }
    cout << "---------------------------------------------------------" << endl;
    float countP = 0.0;
    for (int i = 0; i < n; i++)
    {
        countP += P[i];
    }
    cout << "\nSumma probabilities = " << fixed << setprecision(4) << countP;
}

void printTable(float entropy, float avgLength, float kraftCheck) {
    float redundancy = avgLength - entropy;

    cout << endl;
    cout << "-----------------------------------------------------" << endl;
    cout << "|   Kraft   | Entropy | Average lenght | Redundancy |" << endl;
    cout << "-----------------------------------------------------" << endl;
    cout << "| " << setw(9) << fixed << setprecision(5) << kraftCheck << " | "
        << setw(2) << fixed << setprecision(5) << entropy << " | "
        << setw(10) << fixed << setprecision(5) << avgLength << setw(7) << " | "
        << setw(10) << fixed << setprecision(5) << redundancy << " |" << endl;
    cout << "-----------------------------------------------------" << endl;
    if (Cheak(avgLength, entropy))
        cout << avgLength << " < " << entropy << " + 1\n TRUE";
    else {
        cout << "Neravenctvo false";
    }

}

void CaseFano()
{
    unsigned int words[256] = { 0 };
    int totalNums = 0, uniqueSymbols = 0;
    char ch;

    ifstream file("testBase1.dat", ios::binary);

    if (!file.is_open()) {
        cout << "Error#1. File \"testBase1.dat\" not found!" << endl;
    }

    while (file.read(&ch, sizeof(ch))) {
        totalNums++;
        words[(unsigned char)ch]++;
    }
    file.close();

    for (int i = 0; i < 256; i++) {
        if (words[i] != 0) uniqueSymbols++;
    }

    cout << "Unique symbols: " << uniqueSymbols << endl;
    cout << "Total symbols: " << totalNums << endl;

    float* P = new float[uniqueSymbols];
    char* symbols = new char[uniqueSymbols];
    int* Length = new int[uniqueSymbols];
    int** C = new int* [uniqueSymbols];
    for (int i = 0; i < uniqueSymbols; i++) {
        C[i] = new int[256]();
    }
    int index = 0;
    for (int i = 0; i < 256; i++) {
        if (words[i] != 0) {
            symbols[index] = (char)i;
            P[index] = (float)words[i] / totalNums;
            Length[index] = 0;
            index++;
        }
    }
    Sort_probability(symbols, P, 0, uniqueSymbols - 1);
    float entropy = CalculateEntropy(P, uniqueSymbols);
    Fano(P, 0, uniqueSymbols - 1, -1, Length, C);
    float avgLength = CalculateAVG_L(Length, P, uniqueSymbols);
    float kraftCheck = checkKraft(Length, uniqueSymbols);

    printFanoCode(symbols, P, Length, C, uniqueSymbols);
    printTable(entropy, avgLength, kraftCheck);

}

int main() {
    List* records = nullptr;
    List** indexArray = nullptr;
    List* root = nullptr;
    char answer_user;
    bool Flag = true;
    int size = 0;
    int key;
    int len = 0;
    int i = 0;
    int Size = 256;
    char* surname = new char[size];


    readFile(&records);
    do
    {
        system("CLS");
        cout << "Selected menu" << endl << "0. Output all records\n1. Output 20 records\n2. Sorted the database of 20 records\n3. Sorted the database af all records\n4. Binary Search\n5.DBD tree\n6. Code Fano\n7. Exit menu\n" << endl;
        answer_user = _getch();
        switch (answer_user) {
        case '0':
            system("CLS");
            cout << "\t\t\tthe database\n" << endl;
            printDataAll(records);
            break;
        case '1':
            system("CLS");
            cout << "\t\t\tthe database\n" << endl;
            printData(records);
            break;

        case '2':
            system("CLS");
            cout << "\t\t\tSorted database\n" << endl;
            merge_sort(records);
            printData(records);
            break;

        case '3':
            system("CLS");
            cout << "\t\t\tSorted database\n" << endl;
            merge_sort(records);
            printDataAll(records);
            break;

        case '4':
            system("CLS");
            merge_sort(records);
            cout << "Enter the deposit amount to search: "; cin >> key;
            cout << "\n\t\t\t\t\tFound records\n\n";
            createIndexArray(records, indexArray, size);
            binarySearch(indexArray, size, key, root);
            break;

        case '5':
            cout << endl << "---------------------------OBXOD DBD LEFT RIGHT----------------------------" << endl;
            printTree(root, i);
            cout << "Enter useer name to search: ";
            cin.ignore(); 
            cin.getline(surname, Size);
            while (surname[len] != '\0')
                len++;
            Search_DBD(root, surname, len, 0);
            cout << "\nPress any key to return to the menu..." << endl;
            system("pause");
            root = nullptr;
            break;
        case '6':
            CaseFano();
            cout << "\nPress any key to return to the menu..." << endl;
            system("pause");
        case '7':
            system("CLS");
            cout << "completion of work";
            Flag = false;
            break;
        }
        
    } while (Flag);
    freeList(records);
    freeList(root);
    return 0;
}
