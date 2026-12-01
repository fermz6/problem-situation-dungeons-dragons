/*
Description: Graph<T> implementation, using BFS that is connected to the logic of queue and stack
Authors:
    Fernanda Magaña Zapata A01663341
    Vanessa Jacqueline Troncoso Ortega A01663244
Date: November 2026
*/

#include "Graph.h"
#include <fstream>
#include <sstream>

// edge constructor
template <typename T>
Graph<T>::Edge::Edge(unsigned int value) {
    target = value;
    weight = 1;
}

// graph constructor
template <typename T>
Graph<T>::Graph(){
    size = 0;
    vertices = nullptr;
    visited = nullptr;
    previous = nullptr;
}

// graph destructor
template <typename T>
Graph<T>::~Graph(){
    erase();
}

// creatig the graph with vertices, edges and previous arrays
template <typename T>
bool Graph<T>::createGraph(unsigned int nSize){
    if(nSize == 0)
        return false;
    
    erase(); // Avoid collisions if called twice

    // If vertices could not be created return error
    vertices = new(std::nothrow) Vertex[nSize];
    if(!vertices)
        return false;
    
    visited = new(std::nothrow) bool[nSize];
    if(!visited){
        erase(); // Since vertices were already created
        return false;
    }

    previous = new(std::nothrow) unsigned int[nSize];
    if(!previous){
        erase(); // Vertices and visited already created
        return false;
    }

    size = nSize;
    resetArrays();
    return true;
}

// inserts an edge that connects two vertices
template <typename T>
bool Graph<T>::insertEdge(unsigned int from, unsigned int to){
    if(from >= size || to >= size)
        return false;
    
    Edge edge(to);
    if(vertices[from].edges.find(edge)) // Compares the target
        return false;
        
    return vertices[from].edges.insert(edge);
}

// removes a single edge between two vertices
template <typename T>
bool Graph<T>::removeEdge(unsigned int from, unsigned int to){
    if(from >= size || to >= size)
        return false;
    
    Edge edge(to);
    return vertices[from].edges.remove(edge);
}

// deletes the elements in the memory
template <typename T>
void Graph<T>::erase(){
    delete [] vertices;
    delete [] visited;
    delete [] previous;
    vertices = nullptr;
    visited = nullptr;
    previous = nullptr;
    size = 0;
}

// sets all the arrays to initial state
template <typename T>
void Graph<T>::resetArrays(){
    if(!visited || !previous)
        return;
    
    for(unsigned int i = 0; i < size; i++){
        visited[i] = false;
        previous[i] = NONE; // No previous
    }
}

// returns the size of the graph
template <typename T>
unsigned int Graph<T>::getSize(){
    return size;
}

// loads filename and returns whether the map was loaded successfully
template <typename T>
bool Graph<T>::loadFile(const std::string &filename) {
    std::ifstream file;
    file.open(filename);

    std::string line = "";

    if (!file.is_open()) {
        std::cout << "Could not open " << filename << '\n';
        return false;
    }
    
    if (!std::getline(file, line) || line != "Graph") {
        std::cout << "Missing or Invalid header on line 1\n";
        return false;
    }
    
    if (!std::getline(file, line)) {
        std::cout << "No number of vertices on line 2\n";
        return false;
    }
    
    // read the vertex count from the second line
    int nSize = 0;
    std::stringstream readValue(line);

    if (!(readValue >> nSize) || nSize <= 0) {
        std::cout << "Invalid vertex count on line 2\n";
        return false;
    }

    // allocate the vertices and the arrays used by the Graph<T>
    if (!createGraph(nSize)) {
        std::cout << "Could not create the Graph<T>\n";
        erase();
        return false;
    }

    // each line contains the destinations of one vertex
    for (unsigned int from = 0; from < size; from++) {
        if (!std::getline(file, line)) {
            // add three because vertex zero starts on file line three
            std::cout << "missing line " << from + 3 << '\n';
            return false;
        }

        // read destinations from this line without entering the next one
        std::stringstream readValue(line);
        std::string value = "";

        while (readValue >> value) {
            bool valid = true;
        
            // check that every character is a digit
            for (std::string::size_type i = 0; i < value.size(); i++) {
                if (value[i] < '0' || value[i] > '9') {
                    valid = false;
                }
            }
        
            if (!valid) {
                std::cout << "Invalid destination on line " << from + 3 << '\n';
                return false;
            }
        
            int to = 0;
            std::stringstream readNumber(value);
        
            if (!(readNumber >> to) || !insertEdge(from, to)) {
                std::cout << "Invalid value or failed insertion on line "
                          << from + 3 << '\n';
                return false;
            }
        }
    }

    file.close();
    return true;
}

// Help visit all elements in a Graph<T>, not necessary a route
template <typename T>
bool Graph<T>::BFS(unsigned int start){
    if(start>=size)
        return false;
    
    resetArrays();
    Queue<unsigned int> queue;
    if(!queue.enqueue(start))
        return false;
    visited[start] = true;

    std::cout << "BFS from " << start << ":";
    while(!queue.isEmpty()){
        unsigned int vertex = *queue.getFront();
        if(!queue.dequeue())
            return false;
        std::cout << " " << vertex;

        for(const Edge &edge : vertices[vertex].edges){
            if(!visited[edge.target]){
                visited[edge.target] = true;
                if(!queue.enqueue(edge.target))
                    return false;
            }
        }
    }
    std::cout << "\n";
    return true;
}

// Uses queue to keep a previous for every vertex and stop once end has been marked
template <typename T>
bool Graph<T>::BFSPath(unsigned int start, unsigned int end, DoublyLinkedList<unsigned int> &path){
    if(start >= size || end >= size)
        return false;
    
    resetArrays();
    Queue<unsigned int> queue;
    if(!queue.enqueue(start))
        return false;
    visited[start] = true;

    while(!queue.isEmpty() && !visited[end]){
        unsigned int vertex = *queue.getFront();
        if(!queue.dequeue())
            return false;

        for(const Edge &edge : vertices[vertex].edges){
            if(!visited[edge.target]) {
                visited[edge.target] = true;
                previous[edge.target] = vertex;
                if(!queue.enqueue(edge.target))
                    return false;
            }
        }
    }
    return buildPath(start, end, path);
}

// Rebuilds the route from end back to start with the stack
template <typename T>
bool Graph<T>::buildPath(unsigned int start, unsigned int end, DoublyLinkedList<unsigned int> &path) const {
    path.clear();
    if(end != start && previous[end] == NONE) // indicates that end was not reached
        return false;
    
    Stack<unsigned int> stack;
    for(unsigned int vertex = end; vertex != NONE; vertex = previous[vertex])
        if(!stack.push(vertex))
            return false;
    
    while(!stack.isEmpty()){
        if(!path.insert(*stack.getTop())) {
            return false;
        }
        if (!stack.pop())
            return false;
    }
    return true;
}

// sets data to an existing vertex
template <typename T> 
bool Graph<T>::setData(unsigned int position, const T &data){
    if(position >= size)
        return false;
    
    vertices[position].data = data;
    return true;
}

// return the data inside
template <typename T>
T* Graph<T>::getData(unsigned int position){
    if(position >= size)
        return nullptr;
    return &vertices[position].data;
}
