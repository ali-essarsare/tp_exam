#include <iostream>
#include <memory>
#include <vector>

#include "Bird.h"
#include "Mammal.h"
#include "Reptile.h"
#include "Zoo.h"

using namespace std;

int main() {
    Zoo zoo("Galactic Wildlife Sanctuary");

    vector<unique_ptr<Animal>> ownedAnimals;
    ownedAnimals.push_back(make_unique<Mammal>(
        "Leo", "Golden", "Carnivore", "Savannah", "Roar", false, 8, 190.0, 120.0, "Golden Brown"));
    ownedAnimals.push_back(make_unique<Mammal>(
        "Molly", "Gray", "Herbivore", "Forest", "Growl", true, 4, 35.0, 60.0, "Silver"));
    ownedAnimals.push_back(make_unique<Bird>(
        "Sky", "Blue", "Omnivore", "Mountains", "Chirp", false, 3, 1.4, 25.0, 1.1));
    ownedAnimals.push_back(make_unique<Reptile>(
        "Sly", "Green", "Carnivore", "Swamp", "Hiss", false, 6, 12.0, 40.0, "Diamond"));
    ownedAnimals.push_back(make_unique<Bird>(
        "Piper", "White", "Herbivore", "Coast", "Squawk", true, 2, 0.9, 20.0, 0.8));

    for (const auto& animal : ownedAnimals) {
        zoo.addAnimal(animal.get());
    }

    cout << "- Listing animals " << endl;
    zoo.listAnimals();

    cout << "\n- Searching for Molly " << endl;
    int idx = zoo.searchAnimalByName("Molly");
    if (idx != -1) {
        cout << "Found Molly at index :" << idx << endl;
    } else {
        cout << "Molly not found" << endl;
    }

    cout << "\n- Removing Sky and listing again " << endl;
    zoo.removeAnimalByName("Sky");
    zoo.listAnimals();

    cout << "\n- Average ages " << endl;
    cout << "Mammals : " << zoo.averageAgeForType("Mammal") << endl;
    cout << "Birds   : " << zoo.averageAgeForType("Bird") << endl;
    cout << "Reptiles: " << zoo.averageAgeForType("Reptile") << endl;

    Mammal probe("Mystery Beast", "Golden", "Carnivore", "Savannah", "Roar", false,
                 5, 180.0, 110.0, "Golden Brown");

    cout << "\n- KNN predictions for probe " << endl;
    cout << "Numerical guess  : "
              << zoo.predictTypeWithKNN(&probe, 3, "numerical") << endl;
    cout << "Categorical guess: "
              << zoo.predictTypeWithKNN(&probe, 3, "categorical") << endl;

    cout << "\n- Probe makes a sound " << endl;
    probe.make_sound();

    return 0;
}


