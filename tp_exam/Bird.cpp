#include "Bird.h"
#include <iostream>

using namespace std;

Bird::Bird() 
    : Animal(), wingspan(0.0) 
{
}

Bird::Bird(const string &name, const string &color, const string &diet,
           const string &habitat, const string &sounds, bool isPet,
           int age, double weight, double height,
           double wingspan)
    : Animal(name, color, diet, habitat, sounds, isPet, age, weight, height),
      wingspan(wingspan)
{
}

Bird::Bird(const Bird &other)
    : Animal(other), wingspan(other.wingspan)
{
}

double Bird::getWingspan() const {
    return wingspan;
}

void Bird::setWingspan(double wingspan) {
    this->wingspan = wingspan;
}

void Bird::printInfo() {
    cout << "Animal of type Bird" << endl;
    cout << "Name       : " << getName() << endl;
    cout << "Color      : " << getColor() << endl;
    cout << "Diet       : " << getDiet() << endl;
    cout << "Habitat    : " << getHabitat() << endl;
    cout << "Wingspan   : " << wingspan << endl;
    cout << "Age        : " << getAge() << "'s old" << endl;
    cout << (getIsPet() ? "This Animal is a pet " : "This Animal is not a pet") << endl;
    cout << "Weight     : " << getWeight() << " kg" << endl;
    cout << "Height     : " << getHeight() << " cm" << endl;
}
