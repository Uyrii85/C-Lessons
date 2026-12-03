

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const char* FILENAME = "D://Shopping_list.txt";
const char* FILENAME2 = "D://numbers.txt";

//Task 1
struct Product
{
    char name[50];
    int price;

    void enter()
    {
        cout << "Enter product: ";
        cin >> name;
        cout << "Enter price: ";
        cin >> price;
    }

    void show()
    {
        cout << "\nProduct: "<<name<<endl;
        cout << "Price: "<<price<<endl;
    }

    void save()
    {
    ofstream output(FILENAME, ios_base::app);
    output << name;
    output << "-";
    output << price;
    output << "\n";
    output.close();
    }

    void convert(char nameS[], int priceS)
    {
        strcpy_s(name, nameS);
        price = priceS;
    }


};


void Show_file(Product* Shop, int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "\nProduct " << i + 1 << endl;
        Shop[i].show();
    }
}



void read(Product*& Shop, int& size)
{
    ifstream file_in(FILENAME, ios_base::in);
    char buffer_name[50], buffer_price[50];
    while (!file_in.eof())
    {
        file_in.getline(buffer_name, 50, '-');
        file_in.getline(buffer_price, 50, '\n');

        int price = atoi(buffer_price);

        Product read;
        read.convert(buffer_name, price);

        Product* temp = new Product[size + 1];
        for (int i = 0; i < size; i++)
        {
            temp[i] = Shop[i];
        }

        temp[size] = read;
        delete[]Shop;
        Shop = temp;
        size++;
    }
}

//Task 2
struct Numbers
{
    int number;

    void enter()
    {
        cout << "Enter number: ";
        cin >> number;
    }

    void show()
    {
        cout << "\nNumber: " << number << endl;
    }

    void save()
    {
        ofstream output(FILENAME2, ios_base::app);
        output << number;
        output << "\n";
        output.close();
    }


int main()
{
    cout << "Task 1\n";
    int size = 4;
    Product* Shop = new Product[size];

    for (int i = 0; i < size; i++)
    {
        cout << "Enter product # " << i + 1 << endl;
        Shop[i].enter();
    }

    cout << "\nYour products:\n";
    Show_file(Shop, size);

    for (int i = 0; i < size; i++)
    {
        Shop[i].save();
    }
    read(Shop, size);
    cout << "\nProducts from file:\n";
    Show_file(Shop, size);

    delete[]Shop;



    cout << "\nTask 2\n";
    int size2 = 3;
    Numbers* number = new Numbers[size2];

    for (int i = 0; i < size2; i++)
    {
        cout << "Enter number " << i + 1 << endl;
        number[i].enter();
    }

    cout << "\nYour products:\n";
    Show_file(Shop, size);

    for (int i = 0; i < size; i++)
    {
        Shop[i].save();
    }
    read(Shop, size);
    cout << "\nProducts from file:\n";
    Show_file(Shop, size);

    delete[]Shop;


}
