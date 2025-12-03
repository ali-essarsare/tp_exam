#include "Zoo.h"
#include <iostream>
#include "Mammal.h"
#include "Bird.h"
#include "Reptile.h"

using namespace std;

int Zoo::MAX_CAPACITY = 100;

Zoo::Zoo() : name("Unknown") {}
Zoo::Zoo(const string &name) : name(name) {}
Zoo::Zoo(const Zoo &other) : name(other.name), animals(other.animals) {}
Zoo::~Zoo() {}

string Zoo::getName() const { return name; }
void Zoo::setName(const string &name) { this->name = name; }

int Zoo::getMaxCapacity() { return MAX_CAPACITY; }
void Zoo::setMaxCapacity(int capacity) { MAX_CAPACITY = capacity; }

const vector<Animal*>& Zoo::getAnimals() const {
    return animals;
}

void Zoo::addAnimal(Animal *animal) {
    if ((int)animals.size() < MAX_CAPACITY)
        animals.push_back(animal);
    else
        cout << "Zoo capacity reached, cannot add more animals." << endl;
}

void Zoo::listAnimals() const {
    for (Animal* a : animals)
        a->printInfo();
}

int Zoo::searchAnimalByName(const string& name) const {
    for (size_t i = 0; i < animals.size(); ++i)
        if (animals[i]->getName() == name)
            return (int)i;
    return -1;
}

void Zoo::removeAnimalByName(const string& name) {
    int index = searchAnimalByName(name);
    if (index != -1)
        animals.erase(animals.begin() + index);
    else
        cout << "Animal not found: " << name << endl;
}

double Zoo::averageAgeForType(const string& type) const {
    double sum = 0;
    int count = 0;

    for (Animal* a : animals) {
        bool match =
            (type == "Mammal"  && dynamic_cast<Mammal*>(a)) ||
            (type == "Bird"    && dynamic_cast<Bird*>(a)) ||
            (type == "Reptile" && dynamic_cast<Reptile*>(a));

        if (match) {
            sum += a->getAge();
            count++;
        }
    }

    return count > 0 ? sum / count : 0.0;
}


string Zoo::predictTypeWithKNN(const Animal* target, int k, const string& type) {
    if (animals.empty()) return "Unknown";
    if (k <= 0) k = 1;
    if (k > animals.size()) k = animals.size();
    if (type != "numerical" && type != "categorical") return "Invalid type";

    vector<int> neighbours;

    if (type == "numerical") {
        KNNDoubles knn(k);
        neighbours = knn.findNearestNeighbours(animals, target);
    } 
    else { // categorical
        KNNString knn(k);

        vector<vector<string>> trainData;
        for (Animal* a : animals)
            trainData.push_back({a->getColor(), a->getDiet(), a->getHabitat(), a->getSounds()});

        vector<string> targetVec = {
            target->getColor(), target->getDiet(),
            target->getHabitat(), target->getSounds()
        };

        neighbours = knn.findNearestNeighbours(trainData, targetVec);
    }

    int mammalCount = 0, birdCount = 0, reptileCount = 0;

    for (int idx : neighbours) {
        Animal* a = animals[idx];
        if (dynamic_cast<Mammal*>(a)) mammalCount++;
        else if (dynamic_cast<Bird*>(a)) birdCount++;
        else if (dynamic_cast<Reptile*>(a)) reptileCount++;
    }

    if (mammalCount >= birdCount && mammalCount >= reptileCount) return "Mammal";
    if (birdCount >= mammalCount && birdCount >= reptileCount) return "Bird";
    return "Reptile";
}
