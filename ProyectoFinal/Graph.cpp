#include "Graph.h"

#include <iostream>
#include <queue>
#include <stack>
#include <unordered_set>

using namespace std;

Graph::Graph() {

    totalConnections = 0;
}

void Graph::addConnection(
    int student1,
    int student2
) {

    if(student1 == student2) {

        cout
            << "\nError: un estudiante no puede conectarse consigo mismo.\n";

        return;
    }

    for(int id : adjacencyList[student1]) {

        if(id == student2) {

            cout
                << "\nError: la conexion ya existe.\n";

            return;
        }
    }

    adjacencyList[student1]
        .push_back(student2);

    adjacencyList[student2]
        .push_back(student1);

    totalConnections++;

    cout
        << "\nConexion agregada correctamente.\n";
}

bool Graph::areConnected(
    int student1,
    int student2
) {

    for(int id :
        adjacencyList[student1]) {

        if(id == student2) {

            return true;
        }
    }

    return false;
}

void Graph::showConnections(
    int studentId
) {

    cout << "\nConexiones de "
         << studentId
         << ":\n";

    for(int id :
        adjacencyList[studentId]) {

        cout << id << endl;
    }
}

void Graph::BFS(
    int startId
) {

    unordered_set<int> visited;

    queue<int> q;

    q.push(startId);

    visited.insert(startId);

    cout << "\nBFS:\n";

    while(!q.empty()) {

        int current =
            q.front();

        q.pop();

        cout
            << current
            << " ";

        for(int neighbor :
            adjacencyList[current]) {

            if(
                visited.find(neighbor)
                ==
                visited.end()
            ) {

                visited.insert(
                    neighbor
                );

                q.push(
                    neighbor
                );
            }
        }
    }

    cout << endl;
}

void Graph::DFS(
    int startId
) {

    unordered_set<int> visited;

    stack<int> s;

    s.push(startId);

    cout << "\nDFS:\n";

    while(!s.empty()) {

        int current =
            s.top();

        s.pop();

        if(
            visited.find(current)
            !=
            visited.end()
        ) {

            continue;
        }

        visited.insert(
            current
        );

        cout
            << current
            << " ";

        for(int neighbor :
            adjacencyList[current]) {

            s.push(
                neighbor
            );
        }
    }

    cout << endl;
}

 int Graph::getTotalConnections() {

    return totalConnections;
}