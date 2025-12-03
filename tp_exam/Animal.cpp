
#include "Animal.h"
#include<iostream>


using namespace std;



Animal::Animal(){}

Animal::Animal(const string& name, const string& color, const string& diet,
           const string& habitat, const string& sounds, bool isPet,
           int age, double weight, double height)
        : name(name), color(color), diet(diet), habitat(habitat), sounds(sounds),
          isPet(isPet), age(age), weight(weight), height(height) {}


Animal::Animal(const Animal& other)
        : name(other.name), color(other.color), diet(other.diet),
          habitat(other.habitat), sounds(other.sounds), isPet(other.isPet),
          age(other.age), weight(other.weight), height(other.height) {}

#include "Animal.h"


string Animal::getName() const { return name; }
string Animal::getColor() const { return color; }
string Animal::getDiet() const { return diet; }
string Animal::getHabitat() const { return habitat; }
string Animal::getSounds() const { return sounds; }
bool Animal::getIsPet() const { return isPet; }
int Animal::getAge() const { return age; }
double Animal::getWeight() const { return weight; }
double Animal::getHeight() const { return height; }


void Animal::setName(const string& name) { this->name = name; }
void Animal::setColor(const string& color) { this->color = color; }
void Animal::setDiet(const string& diet) { this->diet = diet; }
void Animal::setHabitat(const string& habitat) { this->habitat = habitat; }
void Animal::setSounds(const string& sounds) { this->sounds = sounds; }
void Animal::setIsPet(bool isPet) { this->isPet = isPet; }
void Animal::setAge(int age) { this->age = age; }
void Animal::setWeight(double weight) { this->weight = weight; }
void Animal::setHeight(double height) { this->height = height; }


void Animal::make_sound() {
    cout << name << " makes the sound: " << sounds << endl;
}

void Animal::printInfo() {
    cout << "Animal of unknown type" << endl;
    cout << "Name  : " << name << endl;
    cout << "Color : " << color << endl;
    cout << "Diet  : " << diet << endl;
    cout << "Habitat  : " << habitat << endl;
    cout << (isPet ? "This Animal is a pet " : "This Animal is not a pet") << endl;
    cout << "Age  : " << age << "'s old" << endl;
    cout << "Weight  : " << weight << " kg" << endl;
    cout << "Height  : " << height << " cm" << endl;
}
