
#include "Graph.h"
#include <iostream>

Graph::Edge::Edge(int dest, int edgeWeight) {
    destination = dest;
    weight = edgeWeight;
    next = nullptr;
}

Graph::Vertex::Vertex() {
    outgoing = nullptr;
    incoming = nullptr;
    outDegree = 0;
    inDegree = 0;
}

Graph::Graph() {
    vertexCapacity = 100;
    vertexCount = 0;
    edgeCount = 0;
    vertices = new Vertex[vertexCapacity];
}

Graph::~Graph() {
    clear();
    delete[] vertices;
}

void Graph::increaseCapacity() {
    int newCapacity = vertexCapacity * 2;
    Vertex* newVertices = new Vertex[newCapacity];

    for (int i = 0; i < vertexCount; i++) {
        newVertices[i].id = vertices[i].id;
        newVertices[i].outgoing = vertices[i].outgoing;
        newVertices[i].incoming = vertices[i].incoming;
        newVertices[i].outDegree = vertices[i].outDegree;
        newVertices[i].inDegree = vertices[i].inDegree;
    }

    delete[] vertices;

    vertices = newVertices;
    vertexCapacity = newCapacity;
}

void Graph::clearEdges(Edge*& head) {
    while (head != nullptr) {
        Edge* temp = head;
        head = head->next;
        delete temp;
    }
}

bool Graph::addVertex(const std::string& id) {
    if (id.empty() || search(id)) {
        return false;
    }

    if (vertexCount == vertexCapacity) {
        increaseCapacity();
    }

    vertices[vertexCount].id = id;
    vertices[vertexCount].outgoing = nullptr;
    vertices[vertexCount].incoming = nullptr;
    vertices[vertexCount].outDegree = 0;
    vertices[vertexCount].inDegree = 0;

    vertexCount++;
    return true;
}

int Graph::vertexIndex(const std::string& id) const {
    for (int i = 0; i < vertexCount; i++) {
        if (vertices[i].id == id) {
            return i;
        }
    }

    return -1;
}

bool Graph::search(const std::string& id) const {
    return vertexIndex(id) != -1;
}

bool Graph::addEdge(
    const std::string& source,
    const std::string& destination,
    int weight) {

    int sourceIndex = vertexIndex(source);
    int destinationIndex = vertexIndex(destination);

    if (sourceIndex == -1 || destinationIndex == -1 ||
        weight < 0) {
        return false;
    }

    Edge* current = vertices[sourceIndex].outgoing;

    while (current != nullptr) {
        if (current->destination == destinationIndex) {
            return false;
        }

        current = current->next;
    }

    Edge* forwardEdge = new Edge(destinationIndex, weight);
    Edge* reverseEdge = new Edge(sourceIndex, weight);

    forwardEdge->next = vertices[sourceIndex].outgoing;
    vertices[sourceIndex].outgoing = forwardEdge;

    reverseEdge->next = vertices[destinationIndex].incoming;
    vertices[destinationIndex].incoming = reverseEdge;

    vertices[sourceIndex].outDegree++;
    vertices[destinationIndex].inDegree++;

    edgeCount++;
    return true;
}

bool Graph::removeEdge(
    const std::string& source,
    const std::string& destination) {

    int sourceIndex = vertexIndex(source);
    int destinationIndex = vertexIndex(destination);

    if (sourceIndex == -1 || destinationIndex == -1) {
        return false;
    }

    Edge* current = vertices[sourceIndex].outgoing;
    Edge* previous = nullptr;
    int weight = 0;
    bool found = false;

    while (current != nullptr) {
        if (current->destination == destinationIndex) {
            weight = current->weight;
            found = true;
            break;
        }

        previous = current;
        current = current->next;
    }

    if (!found) {
        return false;
    }

    if (previous == nullptr) {
        vertices[sourceIndex].outgoing = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;

    Edge* reverseCurrent = vertices[destinationIndex].incoming;
    Edge* reversePrevious = nullptr;

    while (reverseCurrent != nullptr) {
        if (reverseCurrent->destination == sourceIndex &&
            reverseCurrent->weight == weight) {
            break;
        }

        reversePrevious = reverseCurrent;
        reverseCurrent = reverseCurrent->next;
    }

    if (reverseCurrent != nullptr) {
        if (reversePrevious == nullptr) {
            vertices[destinationIndex].incoming =
                reverseCurrent->next;
        } else {
            reversePrevious->next = reverseCurrent->next;
        }

        delete reverseCurrent;
    }

    vertices[sourceIndex].outDegree--;
    vertices[destinationIndex].inDegree--;
    edgeCount--;

    return true;
}

bool Graph::getVertexID(
    int index, std::string& id) const {

    if (index < 0 || index >= vertexCount) {
        return false;
    }

    id = vertices[index].id;
    return true;
}

int Graph::getOutDegree(int index) const {
    if (index < 0 || index >= vertexCount) {
        return -1;
    }

    return vertices[index].outDegree;
}

int Graph::getInDegree(int index) const {
    if (index < 0 || index >= vertexCount) {
        return -1;
    }

    return vertices[index].inDegree;
}

bool Graph::getOutgoingNeighbor(
    int index, int position,
    int& neighbor, int& weight) const {

    if (index < 0 || index >= vertexCount || position < 0) {
        return false;
    }

    Edge* current = vertices[index].outgoing;

    for (int i = 0; current != nullptr; i++) {
        if (i == position) {
            neighbor = current->destination;
            weight = current->weight;
            return true;
        }

        current = current->next;
    }

    return false;
}

bool Graph::getIncomingNeighbor(
    int index, int position,
    int& neighbor, int& weight) const {

    if (index < 0 || index >= vertexCount || position < 0) {
        return false;
    }

    Edge* current = vertices[index].incoming;

    for (int i = 0; current != nullptr; i++) {
        if (i == position) {
            neighbor = current->destination;
            weight = current->weight;
            return true;
        }

        current = current->next;
    }

    return false;
}

int Graph::vertexCountValue() const {
    return vertexCount;
}

int Graph::getEdgeCount() const {
    return edgeCount;
}

bool Graph::isEmpty() const {
    return vertexCount == 0;
}

void Graph::display() const {
    for (int i = 0; i < vertexCount; i++) {
        std::cout << vertices[i].id << " -> ";

        Edge* current = vertices[i].outgoing;

        while (current != nullptr) {
            std::cout << vertices[current->destination].id
                      << "(" << current->weight << ") -> ";

            current = current->next;
        }

        std::cout << "NULL\n";
    }
}

void Graph::clear() {
    for (int i = 0; i < vertexCount; i++) {
        clearEdges(vertices[i].outgoing);
        clearEdges(vertices[i].incoming);
    }

    vertexCount = 0;
    edgeCount = 0;
}
