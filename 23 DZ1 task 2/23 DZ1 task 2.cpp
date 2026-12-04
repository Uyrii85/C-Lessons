

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;


const char* FILENAME2 = "D://numbers.txt";


struct Numbers
{
    int number;

    void enter()
    {
        cout << "Enter number: ";
        cin >> number;
    }

    void convert2(int numberS)
    {
        number = numberS;
    }

    void show2()
    {
        cout << "\nNumber : " << number << endl;
    }


    void save2()
    {
        ofstream output(FILENAME2, ios_base::app);
        output << number;
        output << "\n";
        output.close();
    }
};


void read2(Numbers*& numbers, int& size2)
{
    ifstream file_in(FILENAME2, ios_base::in);
    char buffer_number[50];
    while (!file_in.eof())
    {
        file_in.getline(buffer_number, 50, '\n');

        int number3 = atoi(buffer_number);

        Numbers read2;
        read2.convert2(number3);

        Numbers* temp2 = new Numbers[size2 + 1];
        
        
        for (int i = 0; i < size2; i++)
        {
            temp2[i] = numbers[i];
        }

        temp2[size2] = read2;
        delete[]numbers;
        numbers = temp2;
        size2++;
    }
}


void Show_file2(Numbers* numbers, int size2)
{
    int sum = 0;
    for (int i = 0; i < size2; i++)
    {
        cout << "\nNumber " << i + 1 << endl;
        numbers[i].show2();
        sum += numbers[i].number;
    }
    cout << "\nSum elements = " << sum << endl;
}


int main()
{

    cout << "\nTask 2\n";
    int size2 = 3;
    Numbers* numbers = new Numbers[size2];

    for (int i = 0; i < size2; i++)
    {
        cout << "Enter number " << i + 1 << endl;
        numbers[i].enter();
    }


    for (int i = 0; i < size2; i++)
    {
        numbers[i].save2();
    }

    delete[]numbers;

    numbers = nullptr;
    size2 = 0;

    read2(numbers, size2);

    cout << "\nNumbers from file:\n";
    Show_file2(numbers, size2);

    delete[]numbers;

}

