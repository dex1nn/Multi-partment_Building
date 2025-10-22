#include <iostream>

using namespace std;

class Person {
    char* name;
    int age;

public:
    Person(const char* n = "Unknown", int a = 0) {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n)+1, n);
        age = a;
    }

    Person(const Person& other) {
        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name)+1, other.name);
        age = other.age;
    }

    Person& operator=(const Person& other) {
        if (this != &other) {
            delete[] name;
            name = new char[strlen(other.name) + 1];
            strcpy_s(name, strlen(other.name)+1, other.name);
            age = other.age;
        }
        return *this;
    }

    ~Person() {
        delete[] name;
    }

    void print() const {
        cout << "Name: " << name << ", Age: " << age << endl;
    }
};

class Apartment {
    Person* residents;
    int residentCount;

public:
    Apartment(const Person* initialResidents = nullptr, int count = 0) {
        residentCount = count;
        if (count > 0 && initialResidents != nullptr) {
            residents = new Person[count];
            for (int i = 0; i < count; ++i) {
                residents[i] = initialResidents[i];
            }
        }
        else {
            residents = nullptr;
        }
    }

    Apartment(const Apartment& other) {
        residentCount = other.residentCount;
        if (residentCount > 0) {
            residents = new Person[residentCount];
            for (int i = 0; i < residentCount; ++i) {
                residents[i] = other.residents[i];
            }
        }
        else {
            residents = nullptr;
        }
    }

    Apartment& operator=(const Apartment& other) {
        if (this != &other) {
            delete[] residents;
            residentCount = other.residentCount;
            if (residentCount > 0) {
                residents = new Person[residentCount];
                for (int i = 0; i < residentCount; ++i) {
                    residents[i] = other.residents[i];
                }
            }
            else {
                residents = nullptr;
            }
        }
        return *this;
    }

    ~Apartment() {
        delete[] residents;
    }

    void print() const {
        cout << "Count inhabitants: " << residentCount << endl;
        for (int i = 0; i < residentCount; ++i) {
            cout << "Inhabitant: ";
            residents[i].print();
        }
    }
};

class House {
    Apartment* flats;
    int flatCount;

public:
    House(const Apartment* initialFlats = nullptr, int count = 0) {
        flatCount = count;
        if (count > 0 && initialFlats != nullptr) {
            flats = new Apartment[count];
            for (int i = 0; i < count; ++i) {
                flats[i] = initialFlats[i];
            }
        }
        else {
            flats = nullptr;
        }
    }

    House(const House& other) {
        flatCount = other.flatCount;
        if (flatCount > 0) {
            flats = new Apartment[flatCount];
            for (int i = 0; i < flatCount; ++i) {
                flats[i] = other.flats[i];
            }
        }
        else {
            flats = nullptr;
        }
    }

    House& operator=(const House& other) {
        if (this != &other) {
            delete[] flats;
            flatCount = other.flatCount;
            if (flatCount > 0) {
                flats = new Apartment[flatCount];
                for (int i = 0; i < flatCount; ++i) {
                    flats[i] = other.flats[i];
                }
            }
            else {
                flats = nullptr;
            }
        }
        return *this;
    }

    ~House() {
        delete[] flats;
    }

    void print() const {
        cout << "====== House ======" << endl;
        for (int i = 0; i < flatCount; ++i) {
            cout << "Apartment: " << endl;
            flats[i].print();
        }
    }
};

int main() {
    Person p1("Ivan", 30);
    Person p2("Maria", 28);
    Person p3("Oleg", 45);
    Person p4("Anna", 42);

    Person residents1[] = { p1, p2 };
    Person residents2[] = { p3, p4 };
    Person residents3[] = { p1, p2, p3 };

    Apartment f1(residents1, 2);
    Apartment f2(residents2, 2);
    Apartment f3(residents3, 3);

    Apartment flats_array[] = { f1, f2, f3 };
    House h1(flats_array, 3);

    h1.print();
}