#ifndef PERSON_H
#define PERSON_H

#include <iostream>
using namespace std;

class Person {

protected:
    string name;
    string bloodGroup;
    string location;

public:
    Person(string n, string bg, string loc) {

        name = n;
        bloodGroup = bg;
        location = loc;

    }

    void displayPerson() {

        cout << "Name: " << name << endl;
        cout << "Blood Group: " << bloodGroup << endl;
        cout << "Location: " << location << endl;

    }

    string getBloodGroup() {

        return bloodGroup;

    }

};

#endif