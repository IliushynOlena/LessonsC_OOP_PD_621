#include <iostream>
#include <fstream>
using namespace std;

class Animal
{
    string name;
    string place;
    float weight;
public:
    Animal() :name("no name"), place("no place"), weight(0) {}
    Animal(string n, string p, float w) :name(n), place(p)
    {
        weight = (w > 0) ? w : 0;
    }
    void Show()const
    {
        cout << "Name : " << name << endl;
        cout << "Place : " << place << endl;
        cout << "Weight : " << weight << endl;
    }
};
class Zoo
{
    string name;
    Animal* animals;
    int countAnimal;
public:
    Zoo(string name):name(name),animals(nullptr),countAnimal(0){}
    void AddAnimal(Animal a)
    {
        Animal* temp = new Animal[countAnimal + 1];
        for (int i = 0; i < countAnimal; i++)
        {
            temp[i] = animals[i];
        }
        temp[countAnimal] = a;
        if (animals != nullptr)
            delete[]animals;
        animals = temp;
        countAnimal++;
    }
    void ShowAnimals()const
    {
        cout << "--------Name Zoo : " << name <<"-----------" << endl;
        cout << "Count animal : " << countAnimal << endl;
        for (int i = 0; i < countAnimal; i++)
        {
            animals[i].Show();
            cout << endl;
        }
    }
    ~Zoo()
    {
        if (animals != nullptr)
            delete[]animals;
    }

    void Save() {

    }
};
int main()
{
    Animal cat("Tom", "Flat", 5);
    cat.Show();
    Zoo zoo("Rivne Zoo");
    zoo.AddAnimal(cat);
    zoo.AddAnimal(Animal("Elephant","Africa",5000));
    zoo.AddAnimal(Animal("Monkey","Africa",15));
    zoo.AddAnimal(Animal("Wolf","Africa",18));
    zoo.ShowAnimals();

    //test.txt
    //image.png
    //write   read  app
    ifstream file_in("files.txt", ios_base::in);
    ofstream file_out("files.txt", ios_base::out);



}

