#include <iostream>
#include <new>
#include <climits>
#include <fstream>
#include <sstream>
#include <string>
#include "Stack.h"
#include "Queue.h"

using namespace std;

template <typename T>
Graph<T>::Graph() {
    // Constructor
	vertices = nullptr;
	vertexCount = 0;
}

template <typename T>
Graph<T>::~Graph() {
    // Destructor
    deleteGraph();
}

template <typename T>
Graph<T>::Edge::Edge(unsigned int toVertex) : target(toVertex) {}

template <typename T>
bool Graph<T>::createGraph(unsigned int vertexCount) {
    deleteGraph();

    vertices = new(nothrow) Vertex[vertexCount];
    if (!vertices) {
        return false;
    }

    // Assigning each vertex an id and initializing data
    for (unsigned int i = 0; i < vertexCount; i++) {
        vertices[i].id = i;
        vertices[i].visited = false;
        vertices[i].previous = UINT_MAX;
    }

    this->vertexCount = vertexCount;

    return true;
}

template <typename T>
bool Graph<T>::insertEdge(unsigned int fromVertex, unsigned int toVertex) {
    if (edgeExists(fromVertex, toVertex)) {
        return false;
    }
        
    Edge newEdge(toVertex);
    if (!vertices[fromVertex].edges.insertAtEnd(newEdge)) {
        return false;
    }

    if (!edgeExists(toVertex, fromVertex)) {
        Edge reverseEdge(fromVertex);
        if (!vertices[toVertex].edges.insertAtEnd(reverseEdge)) {
            return false;
        }
    }

    return true;
}

template <typename T>
unsigned int Graph<T>::getVertexCount() {
    return vertexCount;
}

template <typename T>
void Graph<T>::deleteGraph() {
    // Validating if graph exists
    if (!vertices) {
        return;
    }

    // Deleting lists of edges
    for (unsigned int i = 0; i < vertexCount; i++) {
        vertices[i].edges.deleteList();
    }

    // Liberating array
    delete [] vertices;
    vertices = nullptr;
    vertexCount = 0;
}

template <typename T>
void Graph<T>::printGraph() {
    cout << "Graph" << endl;
    
    for (unsigned int i = 0; i < vertexCount; i++) {
        cout << "[" << vertices[i].id << "]" << " -> ";

        for (auto itEdges = vertices[i].edges.begin(); itEdges != vertices[i].edges.end(); itEdges++) {
            cout << itEdges->target << " ";
        }

        cout << endl;
    }
}

template <typename T>
bool Graph<T>::dfsIterative(unsigned int vertex) {
    // Validating starting vertex
    if (vertex > vertexCount - 1 || !vertexCount) {
        return false;
    }

    //Resetting visited attributes
    clearVisited();

    //Creating stack
    Stack<unsigned int> stack;
    stack.push(vertex);

    cout << "DFS (" << vertex << "): ";

    while (!stack.isEmpty()) {
        unsigned int currentVertex = *stack.getTop();
        stack.pop();

        if (!vertices[currentVertex].visited) {
            vertices[currentVertex].visited = true;
            std::cout << currentVertex << " ";

            typename LinkedList<Edge>::Iterator it = vertices[currentVertex].edges.begin();
            while (it != vertices[currentVertex].edges.end()) {
                if (!vertices[it->target].visited) {
                    stack.push(it->target);
                }
                ++it;
            }
        }
    }

    cout << "\n";

    return true;
}

template <typename T>
bool Graph<T>::bfs(unsigned int vertex) {
    // Validating starting vertex
    if (vertex > vertexCount - 1 || !vertexCount) {
        return false;
    }

    clearVisited();

    //Creating queue
    Queue<unsigned int> queue;

    cout << "BFS (" << vertex << "): ";

    //Start search
    if (!queue.enqueue(vertex)) {
        return false;
    }
    
    vertices[vertex].visited = true;

    while (!queue.isEmpty()) {
        unsigned int frontVertex = *queue.getFront();

        cout << frontVertex << " ";
        queue.dequeue();

        for (auto &edge : vertices[frontVertex].edges) {
            if (!vertices[edge.target].visited) {
                if (!queue.enqueue(edge.target)) {
                    return false;
                }

                vertices[edge.target].visited = true;
            }
        }
    }

    cout << "\n";
    return true;
}

template <typename T>
bool Graph<T>::bfsPath(unsigned int fromVertex, unsigned int toVertex) {
    lastPath.deleteList();

    // Validating starting vertex
    if (fromVertex > vertexCount - 1 || toVertex > vertexCount - 1 || !vertexCount || fromVertex == toVertex) {
        return false;
    }

    clearVisited();
    clearPrevious();

    //Creating queue
    Queue<unsigned int> queue;

    //Creating stack for Path
    Stack<unsigned int> pathStack;

    //Start search
    if (!queue.enqueue(fromVertex)) {
        return false;
    }
    
    vertices[fromVertex].visited = true;

    while (!queue.isEmpty()) {
        unsigned int frontVertex = *queue.getFront();

        if (frontVertex == toVertex) {
            cout << "Path found from [" << fromVertex << "] to [" << toVertex << "]: ";

            pathStack.push(toVertex);
            while (vertices[toVertex].previous != fromVertex) {
                pathStack.push(vertices[toVertex].previous);
                toVertex = vertices[toVertex].previous;
            }
            pathStack.push(fromVertex);

            while (!pathStack.isEmpty()) {
                cout << *pathStack.getTop() << " ";

                unsigned int pathElement = *pathStack.getTop();
                lastPath.insertAtEnd(pathElement);
                pathStack.pop();
            }

            cout << "\n";
            return true;
        }

        queue.dequeue();

        for (auto &edge : vertices[frontVertex].edges) {
            if (!vertices[edge.target].visited) {
                if (!queue.enqueue(edge.target)) {
                    return false;
                }
    
                vertices[edge.target].visited = true;
                vertices[edge.target].previous = frontVertex;
            }
        }
    }

    cout << "No path found from [" << fromVertex << "] to [" << toVertex << "]\n";
    return false;
}

template <typename T>
bool Graph<T>::loadFromFile(std::string filename) {
    std::ifstream file(filename);
    std::string line;

    //File is open?
    if (!file.is_open()) {
        return false;
    }

    deleteGraph();

    unsigned int currentVertex = 0;

    //Validating header
    std::getline(file, line);
    if (line != "Grafo") {
        file.close();
        return false;
    }

    //Creating a graph with n vertices
    std::getline(file, line);
    std::stringstream ss(line);
    unsigned int graphSize = 0;
    if (!(ss >> graphSize)) {
        return false;
    }
    
    if (!createGraph(graphSize)) {
        return false;
    }

    //Reading vertices from txt
    while (std::getline(file, line)) {

        std::stringstream ss(line);
        unsigned int currentNumber;

        while (ss >> currentNumber) {
            insertEdge(currentVertex, currentNumber);
        }

        currentVertex++;
    }

    return true;
}

template<typename T>
LinkedList<unsigned int>* Graph<T>::getLastPath() {
    return &lastPath; 
}


template <typename T>
void Graph<T>::clearVisited() {
    for (unsigned int i = 0; i < vertexCount; ++i) {
        vertices[i].visited = false;
    }
}

template <typename T>
void Graph<T>::clearPrevious() {
    for (unsigned int i = 0; i < vertexCount; ++i) {
        vertices[i].previous = UINT_MAX;
    }
}

template <typename T>
bool Graph<T>::edgeExists(unsigned int fromVertex, unsigned int toVertex) {
    if (fromVertex > vertexCount - 1) {
        return false;
    }
    
    if (toVertex > vertexCount - 1) {
        return false;
    }
    
    for (auto it = vertices[fromVertex].edges.begin(); it != vertices[fromVertex].edges.end(); it++) {
        if (it->target == toVertex) {
            return true; 
        }
    }

    return false;
}

template <typename T>
T* Graph<T>::getVertexData(unsigned int vertex) {
    if (vertex >= vertexCount) {
        return nullptr;
    }
    return &vertices[vertex].data;
}

template <typename T>
bool Graph<T>::setVertexData(unsigned int vertex, T& data) {
    if (vertex >= vertexCount) {
        return false;
    }
    vertices[vertex].data = data;
    return true;
}
