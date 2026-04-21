#ifndef NETWORK_H
#define NETWORK_H

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

class DonorNetwork {

private:

    unordered_map<string, vector<string>> graph;

public:

    void addConnection(string loc1, string loc2) {

        graph[loc1].push_back(loc2);
        graph[loc2].push_back(loc1);

    }

    void BFS(string start) {

        unordered_map<string, bool> visited;
        queue<string> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal:\n";

        while (!q.empty()) {

            string location = q.front();
            q.pop();

            cout << location << " ";

            for (string neighbor : graph[location]) {

                if (!visited[neighbor]) {

                    visited[neighbor] = true;
                    q.push(neighbor);

                }

            }

        }

        cout << endl;

    }

    void DFS(string start) {

        unordered_map<string, bool> visited;
        stack<string> s;

        s.push(start);

        cout << "\nDFS Traversal:\n";

        while (!s.empty()) {

            string location = s.top();
            s.pop();

            if (!visited[location]) {

                visited[location] = true;

                cout << location << " ";

                for (string neighbor : graph[location]) {

                    if (!visited[neighbor]) {

                        s.push(neighbor);

                    }

                }

            }

        }

        cout << endl;

    }

};

#endif