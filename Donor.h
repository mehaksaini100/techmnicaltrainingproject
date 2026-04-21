#ifndef DONOR_H
#define DONOR_H

#include "Person.h"

class Donor : public Person {

private:
    int donorID;

public:

    Donor(int id, string n, string bg, string loc)
        : Person(n, bg, loc) {

        donorID = id;

    }

    int getID() {

        return donorID;

    }

    void displayDonor() {

        cout << "\nDonor ID: " << donorID << endl;
        displayPerson();

    }

};

#endif