
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

const char* FILENAME = "D://HumanDatabase.txt";

struct Human
{
    char name[50];
    char surname[50];
    int age;

        void Fill()
    {
        cout << "Name: ";
        cin >> name;
        cout << "SurName: ";
        cin >> surname;
        cout << "Age: ";
        cin >> age;
    }

    void Show()
    {
        cout << "Name " << name <<" ";
        cout << "SurName " << surname <<" ";
        cout << "Age " <<age <<endl;
    }

    void save()
    {
        ofstream output(FILENAME, ios_base::app);
        output << name;
        output << ":";
        output << surname;
        output << ":";
        output << age;
        output << "|";
        output.close();
    }

    void fill_file(char nameF[], char surnameF[], int ageF)
    {
        strcpy_s(name, nameF);
        strcpy_s(surname, surnameF);
        age = ageF;
    }

    
};



int menu()
{
    int choice;
    cout << "1 - Add\n";
    cout << "2 - Show\n";
    cout << "3 - Exit\n";
    cin >> choice;
    return choice;
}

enum MENU
{
    ADD = 1, SHOW, EXIT
};

void AddHuman(Human*& humans, int& size)
{
    Human* temp = new Human[size + 1];
    for (int i = 0; i < size; i++)
    {
        temp[i] = humans[i];
    }

    temp[size].Fill();
    delete[]humans;
    humans = temp;
    size++;
    humans[size - 1].save();
}

void ShowAll(Human* humans, int size)
{
    for (int i = 0; i < size; i++)
    {
        humans[i].Show();
    }
}


void read_file(Human*& humans, int& size)
{
    ifstream file_in(FILENAME, ios_base::in);
    char buff_name[250], buff_surname[250], buff_age[250];
    while (!file_in.eof())
    {
        file_in.getline(buff_name, 250, ':');
        file_in.getline(buff_surname, 250, ':');
        file_in.getline(buff_age, 250, '|');

        int age = atoi(buff_age);

        Human read_human;
        read_human.fill_file(buff_name, buff_surname, age);

        Human* temp = new Human[size + 1];
        for (int i = 0; i < size; i++)
        {
            temp[i] = humans[i];
        }

        temp[size]=read_human;
        delete[]humans;
        humans = temp;
        size++;
    }
}




int main()
{
    Human h;
    h.Fill();
    h.Show();

    int size = 0;
    Human* humans = new Human[size];
    read_file(humans, size);
    bool isExit = false;
    int choice;

    while (!isExit)
    {
        choice = menu();
        switch (choice)
        {
            case MENU::ADD: AddHuman(humans, size);
            break;

            case MENU::SHOW: ShowAll(humans, size);
            break;

            case MENU::EXIT: isExit = true;
            break;
        
            default:
            break;
        };
    }

    delete[] humans;
}

