#include <iostream>
#include <iomanip>

using namespace std;


void Input(int** a, const int rowCount, const int colCount);
void Print(int** a, const int rowCount, const int colCount);
void ShiftRight(int** a, const int rowCount, const int colCount, int x);
void ShiftDown(int** a, const int rowCount, const int colCount, int x);
int FindRowWithMaxZeros(int** a, const int rowCount, const int colCount);

int main()
{
    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    
    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Input(a, rowCount, colCount);
    cout << "Original matrix:" << endl;
    Print(a, rowCount, colCount);

    
    int mode, x;
    cout << "Choose mode (1 - Shift Right, 2 - Shift Down): "; cin >> mode;
    cout << "Enter shift value x: "; cin >> x;

    if (mode == 1)
        ShiftRight(a, rowCount, colCount, x);
    else if (mode == 2)
        ShiftDown(a, rowCount, colCount, x);

    cout << "Matrix after shift:" << endl;
    Print(a, rowCount, colCount);

    
    int rowIndex = FindRowWithMaxZeros(a, rowCount, colCount);
    if (rowIndex != -1)
        cout << "First row with max zero elements: " << rowIndex << endl;
    else
        cout << "No zero elements found." << endl;

    
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void Input(int** a, const int rowCount, const int colCount) 
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}

void Print(int** a, const int rowCount, const int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

void ShiftRight(int** a, const int rowCount, const int colCount, int x)
{
    x %= colCount; // Якщо x > colCount, беремо залишок
    if (x == 0) return;

    for (int i = 0; i < rowCount; i++)
    {
        for (int step = 0; step < x; step++)
        {
            int last = a[i][colCount - 1];
            for (int j = colCount - 1; j > 0; j--)
                a[i][j] = a[i][j - 1];
            a[i][0] = last;
        }
    }
}

void ShiftDown(int** a, const int rowCount, const int colCount, int x)
{
	x %= rowCount; // Якщо x > rowCount, беремо залишок 
    if (x == 0) return;

    for (int step = 0; step < x; step++)
    {
        int* lastRow = new int[colCount];
        
        for (int j = 0; j < colCount; j++)
            lastRow[j] = a[rowCount - 1][j];

        
        for (int i = rowCount - 1; i > 0; i--)
        {
            for (int j = 0; j < colCount; j++)
                a[i][j] = a[i - 1][j];
        }

       
        for (int j = 0; j < colCount; j++)
            a[0][j] = lastRow[j];

        delete[] lastRow;
    }
}

int FindRowWithMaxZeros(int** a, const int rowCount, const int colCount)
{
    int maxZeros = -1;
    int targetRow = -1;

    for (int i = 0; i < rowCount; i++)
    {
        int currentZeros = 0;
        for (int j = 0; j < colCount; j++)
        {
            if (a[i][j] == 0)
                currentZeros++;
        }

        
        if (currentZeros > maxZeros && currentZeros > 0)
        {
            maxZeros = currentZeros;
            targetRow = i;
        }
    }
    return targetRow;
}