/*
 * File: cheapest_flights_within_k_stops.cpp
 * Description: Finds the cheapest flight route using at most k stops with a
 *              queue-based search over routes and their stop counts.
 *
 * Time Complexity: O(P * E) - P is the number of queued route improvements.
 * Space Complexity: O(V + P) - distance array and queued route states.
 *
 */

#include <climits>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> graph(n);
        for (const vector<int>& flight : flights) {
            graph[flight[0]].push_back({flight[1], flight[2]});
        }

        vector<int> dist(n, INT_MAX);
        dist[src] = 0;

        queue<pair<int, pair<int, int>>> q;
        q.push({src, {0, -1}});

        while (!q.empty()) {
            auto state = q.front();
            q.pop();

            int city = state.first;
            int cost = state.second.first;
            int stops = state.second.second;

            for (const pair<int, int>& flight : graph[city]) {
                int nextCity = flight.first;
                int price = flight.second;

                if (stops + 1 <= k && dist[nextCity] > cost + price) {
                    dist[nextCity] = cost + price;
                    q.push({nextCity, {dist[nextCity], stops + 1}});
                }
            }
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};

int main() {
    Solution solution;

    vector<vector<int>> flights1 = {
        {0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}
    };
    cout << "Example 1: "
         << solution.findCheapestPrice(4, flights1, 0, 3, 1) << '\n';

    vector<vector<int>> flights2 = {
        {0, 1, 100}, {1, 2, 100}, {0, 2, 500}
    };
    cout << "Example 2: "
         << solution.findCheapestPrice(3, flights2, 0, 2, 1) << '\n';
    cout << "Example 3: "
         << solution.findCheapestPrice(3, flights2, 0, 2, 0) << '\n';

    vector<vector<int>> flights4 = {{0, 1, 100}};
    cout << "No route: "
         << solution.findCheapestPrice(3, flights4, 0, 2, 1) << '\n';

    return 0;
}
