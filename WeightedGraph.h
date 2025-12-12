// WeightedGraph.h
#ifndef WEIGHTEDGRAPH_H
#define WEIGHTEDGRAPH_H

#include "Vertex.h"
#include <vector>
#include <string>

using namespace std;

class WeightedGraph
{
public:
    WeightedGraph(int size);
    void addVertex (Vertex*);
    void addEdge(int, int, int);
    void DFS(Vertex*);
    void BFS(Vertex*);
    // New function to find path between two nodes
    void findPath(Vertex* source, Vertex* destination);

protected:
    int indexIs(Vertex*);
    void clearMarks();
    void doDFS (Vertex*);
    void doBFS (Vertex*);
    // Helper for finding path
    bool doFindPath(int currentIdx, int targetIdx, vector<int>& path, int& cost);

private:
    static const int NULL_EDGE = 0;
    int m_numVertices;
    int m_maxVertices;
    vector <vector <int>> m_edges;
    vector <Vertex*> m_vertices;
    vector <bool> m_marks;

    // Variable to accumulate cost during traversals
    int m_traversalCost;
};

#endif // WEIGHTEDGRAPH_H