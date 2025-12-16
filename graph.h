#pragma once

#include <string>
#include <climits>
#include "LinkedList.h"

// Definition of the Graph class
template <typename T>
class Graph {
public:
    Graph();
    ~Graph();

    // Methods
    bool createGraph(unsigned int vertexCount);
    bool insertEdge(unsigned int fromVertex, unsigned int toVertex);
    unsigned int getVertexCount();
    void deleteGraph();
    void printGraph();
    
    // Vertex data
    T* getVertexData(unsigned int vertex);
    bool setVertexData(unsigned int vertex, T& data);

    // Algorithms
    bool dfsIterative(unsigned int vertex);
    bool bfs(unsigned int vertex);
    bool bfsPath(unsigned int fromVertex, unsigned int toVertex);

    // Retreving last path obtained
    LinkedList<unsigned int>* getLastPath();

    bool loadFromFile(std::string filename);
    bool saveToFile(std::string filename);

private:

    class Edge {
    public:
        // Constructor
        Edge(unsigned int toVertex);

        // The destination vertex of the edge
        unsigned int target;
    };

    class Vertex {
    public:
        unsigned int id;
        bool visited;
        unsigned int previous;
        T data;

        // A linked list to store edges
        LinkedList<Edge> edges;
    };

    unsigned int vertexCount;
    Vertex *vertices;

    //Last path saved
    LinkedList<unsigned int> lastPath;

    void clearVisited();
    void clearPrevious();
    bool edgeExists(unsigned int fromVertex, unsigned int toVertex);
};

#include "graph.tpp"