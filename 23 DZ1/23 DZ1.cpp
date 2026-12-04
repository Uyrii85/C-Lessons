

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const char* FILENAME = "D://Shopping_list.txt";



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


void read(Product*& Shop, int& size)
{
    ifstream file_in(FILENAME, ios_base::in);
    char buffer_name[50], buffer_price[50];
    while (!file_in.eof())
    {
        file_in.getline(buffer_name, 50,'-');
        file_in.getline(buffer_price, 50,'\n');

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

void Show_file(Product* Shop, int size)
{

    for (int i = 0; i <size; i++)
    {
        cout << "\nProduct " << i + 1 << endl;
        Shop[i].show();
    }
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

    delete[]Shop;

    Shop = nullptr;
    size = 0;

    read(Shop, size);
    cout << "\nProducts from file:\n";
    Show_file(Shop, size);

    delete[]Shop;
}
