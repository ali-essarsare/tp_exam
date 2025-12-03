#ifndef KNNSTRING_H
#define KNNSTRING_H

#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

class KNNString {
private:
    int k;

public:
    KNNString() : k(1) {}
    KNNString(int k) : k(k) {}

    int getK() const { return k; }


    int levenshtein(const string& s1, const string& s2) const {
        int n = s1.size(), m = s2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1));

        for (int i = 0; i <= n; i++) dp[i][0] = i;
        for (int j = 0; j <= m; j++) dp[0][j] = j;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
                dp[i][j] = min({
                    dp[i - 1][j] + 1,
                    dp[i][j - 1] + 1,
                    dp[i - 1][j - 1] + cost
                });
            }
        }
        return dp[n][m];
    }

    double SimilarityMeasure(const vector<string>& a,
                             const vector<string>& b) const
    {
        double dist = 0;
        for (int i = 0; i < (int)a.size() && i < (int)b.size(); i++)
            dist += levenshtein(a[i], b[i]);
        return dist;
    }

    vector<int> findNearestNeighbours(const vector<vector<string>>& trainData,
                                      const vector<string>& target) const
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
