
#ifndef GRAPH_H
#define GRAPH_H

#include <string>

class Graph {
private:
    struct Edge {
        int vertex;
        int weight;
        Edge* next;
        Edge* twin;

        Edge(int destination, int cost);
    };

    struct Vertex {
        std::string transactionID;
        Edge* outgoing;
        Edge* incoming;
        int outDegree;
        int inDegree;

        Vertex();
    };

    Vertex* vertices;
    int capacity;
    int count;
    int edgeCount;

    int findVertex(const std::string& id) const;
    void increaseCapacity();
    void clearEdges();

public:
    Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
    ~Graph();

    bool addVertex(const std::string& id);
    bool addEdge(const std::string& source,
                 const std::string& destination,
                 int weight);

    bool removeEdge(const std::string& source,
                    const std::string& destination);

    bool search(const std::string& id) const;
    int getVertexIndex(const std::string& id) const;

    bool getVertexID(int index, std::string& id) const;
    bool getOutgoingEdge(int source, int position,
                         int& destination, int& weight) const;
    bool getIncomingEdge(int destination, int position,
                         int& source, int& weight) const;

    int vertexCount() const;
    int getEdgeCount() const;
    int getOutDegree(int vertex) const;
    int getInDegree(int vertex) const;

    bool isEmpty() const;

    void displayConnections() const;
    void BFS(const std::string& startID) const;
    void DFS(const std::string& startID) const;
    void forwardTracing(const std::string& startID) const;
    void backwardTracing(const std::string& targetID) const;

    void clear();
};

#endif
