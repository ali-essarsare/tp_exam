#ifndef ZOO_H
#define ZOO_H

#include <string>
#include <vector>
#include "Animal.h"
#include "KNNDouble.h"
#include "KNNString.h"

class Zoo {
private:
    std::string name;
    static int MAX_CAPACITY;

    // The Zoo does NOT own the animals. Memory is managed externally.
    std::vector<Animal*> animals;

public:
    Zoo();
    Zoo(const std::string &name);
    Zoo(const Zoo &other);
    ~Zoo(); // must NOT delete animals

    std::string getName() const;
    void setName(const std::string &name);

    static int getMaxCapacity();
    static void setMaxCapacity(int capacity);

    const std::vector<Animal*>& getAnimals() const;  

    void listAnimals() const;
    void addAnimal(Animal* animal);
    int searchAnimalByName(const std::string& name) const;
    void removeAnimalByName(const std::string& name);
    double averageAgeForType(const std::string& type) const;
    std::string predictTypeWithKNN(const Animal* target, int k, const std::string& type);
};

#endif
