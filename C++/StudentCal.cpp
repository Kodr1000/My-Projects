#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

class Student{
private:
    std::string name;
    int id;
    double gpa;
public:
    Student(std::string n, int _id, double _gpa) : name(n), id(_id), gpa(_gpa) {std::cout << "Student created!\n";}

    std::string getName() const{ return name; }
    int getId() const { return id; }
    double getGpa() const { return gpa; }
};

void loadData(std::vector<Student>& students){
    //Čtení ze souboru
    std::ifstream MyFile("StudentsData.txt");

    if (MyFile.is_open()){
        std::string line;
        
        //Čtení ze souboru řádek po řádku až do konce
        while (std::getline(MyFile, line)){
            std::stringstream ss(line);
            std::string name, tempID, tempGPA;

            //Načíst stringy postupně až po '|'
            std::getline(ss, tempID, '|');
            std::getline(ss, name, '|');
            std::getline(ss, tempGPA, '|');

            //Stringy zpět na int a double
            if (!tempID.empty() && !name.empty() && !tempGPA.empty()){
                students.push_back(Student(name, std::stoi(tempID), std::stod(tempGPA)));
            }
        }
        MyFile.close();
        std::cout << "Data načtena ze souboru!\n";
    }
}

int main() {
    int n;
    std::cout << "Kolid studentů chceš zadat? ";
    std::cin >> n;
    std::cin.ignore();

    std::vector<Student> students;

    for (int i = 0; i < n; i++){
        std::string name;
        int id;
        double gpa;
        std::cout << "Jméno studenta: ";
        std::getline(std::cin, name);

        std::cout << "ID studenta: ";
        std::cin >> id;

        std::cout << "Průměr znamék studenta: ";
        std::cin >> gpa;
        std::cin.ignore();

        Student student(name, id, gpa);
        students.push_back(student);
    }
    //std::ios::app -> "append" přidá to do souboru namísto mazání starých dat
    std::ofstream MyFile("StudentsData.txt", std::ios::app);

    //Kontrola jestli je soubor správně otevřený
    if (MyFile.is_open()){
        for (int i = 0; i < n; i++){
            MyFile << students[i].getId() << "|" << students[i].getName() << "|" << students[i].getGpa() << std::endl;
        }

        MyFile.close();
        std::cout << "Data byla uložena do souboru!" << std::endl;
    }
    else{
        //Error output
        std::cerr << "Nemohl se otevřít soubor pro psání dat." << std::endl;
    }
    



    return 0;
}