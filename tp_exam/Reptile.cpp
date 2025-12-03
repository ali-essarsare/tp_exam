#include "Reptile.h"
#include <iostream>

using namespace std;

Reptile::Reptile()
    : Animal(), scalePattern("Unknown")
{
}

Reptile::Reptile(const string &name, const string &color, const string &diet,
                 const string &habitat, const string &sounds, bool isPet,
                 int age, double weight, double height,
                 const string &scalePattern)
    : Animal(name, color, diet, habitat, sounds, isPet, age, weight, height),
      scalePattern(scalePattern)
{
}

Reptile::Reptile(const Reptile &other)
    : Animal(other), scalePattern(other.scalePattern)
{
}

string Reptile::getScalePattern() const {
    return scalePattern;
}

void Reptile::setScalePattern(const string &scalePattern) {
    this->scalePattern = scalePattern;
}

void Reptile::printInfo() {
    cout << "Animal of type Reptile" << endl;
    cout << "Name          : " << getName() << endl;
    cout << "Color         : " << getColor() << endl;
    cout << "Scale Pattern : " << scalePattern << endl;
    cout << "Diet          : " << getDiet() << endl;
    cout << "Habitat       : " << getHabitat() << endl;
    cout << "Age           : " << getAge() << "'s old" << endl;
    cout << (getIsPet() ? "This Animal is a pet " : "This Animal is not a pet") << endl;
    cout << "Weight        : " << getWeight() << " kg" << endl;
    cout << "Height        : " << getHeight() << " cm" << endl;
}
