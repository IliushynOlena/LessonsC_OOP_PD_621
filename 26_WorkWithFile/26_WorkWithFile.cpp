#include <iostream>
#include <fstream>
#include <string>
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
    friend ofstream& operator <<(ofstream& out, const Animal& animal);
    friend ifstream& operator >> (ifstream& in, Animal& animal);
};

ofstream& operator <<(ofstream& out, const Animal& animal)
{
    out << animal.name << " " << animal.place << " " << animal.weight;
    return out;
}
ifstream& operator >> (ifstream& in, Animal& animal)
{
    in >> animal.name >> animal.place >> animal.weight;
    return in;
}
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
      /*  if (animals != nullptr)
            delete[]animals;*/
    }
    void Save() {
        ofstream out("Animals.txt");
        out << name << endl;
        out << countAnimal << endl;
        for (int i = 0; i < countAnimal; i++)
        {
            out << animals[i] << endl;
        }
        out.close();
        cout << "Saved!" << endl;
    }
    void Load()
    {
        ifstream in("Animals.txt");
        getline(in, name); //in >> name;  in.getline(name,255);
        in >> countAnimal;

        if (animals != nullptr)delete[]animals;

        animals = new Animal[countAnimal];
        for (int i = 0; i < countAnimal; i++)
        {
            in >> animals[i];
        }
        in.close();
    }
    void BinarySave()
    {
        ofstream out("Zoo.bin", ios_base::binary);
        out.write((char*)&name, sizeof(name));
        out.write((char*)&countAnimal, sizeof(countAnimal));
        for (int i = 0; i < countAnimal; i++)
        {
           out.write((char*)&animals[i], sizeof(animals[i]));
        }
        out.close();
        cout << "Saved!!!!" << endl;

    }
    void BinaryLoad()
    {
        ifstream in("Zoo.bin", ios_base::binary);
        in.read((char*)&name, sizeof(name));
        in.read((char*)&countAnimal, sizeof(countAnimal));
        animals = new Animal[countAnimal];
        for (int i = 0; i < countAnimal; i++)
        {
            in.read((char*)&animals[i], sizeof(animals[i]));
        }
        in.close();
    }
};
int main()
{
    //Animal cat("Tom", "Flat", 5);
    //cat.Show();
    //Zoo zoo("RivneZoo");
    //zoo.AddAnimal(cat);
    //zoo.AddAnimal(Animal("Elephant","Africa",5000));
    //zoo.AddAnimal(Animal("Monkey","Africa",15));
    //zoo.AddAnimal(Animal("Wolf","Africa",18));
    //zoo.ShowAnimals();
    ////zoo.Save();
    //zoo.BinarySave();

    ////test.txt
    ////image.png
    ////write   read  app
    //ifstream file_in("files.txt", ios_base::in);
    //ofstream file_out("files.txt", ios_base::out);
    Zoo zoo("Read");
    //zoo.Load();
    zoo.BinaryLoad();
    zoo.ShowAnimals();



}

