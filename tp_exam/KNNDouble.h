#ifndef KNNDOUBLES_H
#define KNNDOUBLES_H

#include <vector>
#include <algorithm>
#include <cmath>
#include "Animal.h"

using namespace std;

class KNNDoubles {
private:
    int k;

public:
    KNNDoubles() : k(1) {}
    KNNDoubles(int k) : k(k) {}

    int getK() const { return k; }

    double SimilarityMeasure(const Animal* a, const Animal* b) const {
        double dw = a->getWeight() - b->getWeight();
        double dh = a->getHeight() - b->getHeight();
        return sqrt(dw * dw + dh * dh);
    }

    vector<int> findNearestNeighbours(const vector<Animal*>& trainData,
                                      const Animal* target) const
    {
        vector<pair<double, int>> distances;

        for (int i = 0; i < (int)trainData.size(); i++) {
            double d = SimilarityMeasure(trainData[i], target);
            distances.push_back({d, i});
        }

        sort(distances.begin(), distances.end(),
             [](const pair<double,int>& a, const pair<double,int>& b) {
                 return a.first < b.first;
             });

        vector<int> neighbours;
        for (int i = 0; i < k && i < (int)distances.size(); i++)
            neighbours.push_back(distances[i].second);

        return neighbours;
    }
};

#endif
