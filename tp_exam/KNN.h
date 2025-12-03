#ifndef KNN_H
#define KNN_H

#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

template <typename T>
class KNN {
protected:
    int k;

public:
    KNN() : k(1) {}
    KNN(int k) : k(k) {}

    int getK() const { return k; }

    virtual double SimilarityMeasure(const T& a, const T& b) const = 0;

    vector<int> findNearestNeighbours(const vector<T>& trainData, const T& target) const {
        vector<pair<double, int>> distances;

        for (int i = 0; i < (int)trainData.size(); i++) {
            double d = SimilarityMeasure(trainData[i], target);
            distances.push_back({d, i});
        }

        sort(distances.begin(), distances.end(),
             [](const pair<double, int>& a, const pair<double, int>& b) {
                 return a.first < b.first;
             });

        vector<int> neighbours;
        for (int i = 0; i < k && i < (int)distances.size(); i++)
            neighbours.push_back(distances[i].second);

        return neighbours;
    }
};

#endif
