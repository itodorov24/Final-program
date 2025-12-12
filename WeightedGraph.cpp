// WeightedGraph.cpp
#include "WeightedGraph.h"
#include <iostream>
#include <queue>
using namespace std;

WeightedGraph::WeightedGraph(int size)
{
    m_numVertices = 0;
    m_maxVertices = size;
    m_vertices.resize(size);
    for (int i=0; i<size; i++) {
        m_vertices[i] = NULL;
    }
    m_marks.resize(size);
    int rows = size;
    int columns = size;
    m_edges.resize(rows, vector<int>(columns, 0));
    m_traversalCost = 0;
}

int WeightedGraph::indexIs(Vertex* aVertex)
{
    for (int i = 0; i < m_numVertices; i++) {
        if (m_vertices[i] == aVertex) {
            return i;
        }
    }
    return -1;
}

void WeightedGraph::addVertex(Vertex* aVertex)
{
    m_vertices[m_numVertices] = aVertex;
    for (int i=0; i<m_maxVertices; i++) {
        m_edges[m_numVertices][i] = NULL_EDGE;
        m_edges[i][m_numVertices] = NULL_EDGE;
    }
    m_numVertices++;
}

void WeightedGraph::addEdge(int fromVertex, int toVertex, int weight)
{
    int row = indexIs(m_vertices[fromVertex]);
    int col = indexIs(m_vertices[toVertex]);
    m_edges[row][col] = weight;
}

void WeightedGraph::clearMarks()
{
    for (int i=0; i<m_numVertices; i++) {
        m_marks[i] = false;
    }
}

// ---------------- Modified DFS ----------------
void WeightedGraph::DFS(Vertex* aVertex)
{
    clearMarks();
    m_traversalCost = 0; // Reset cost
    cout << "Path: ";
    doDFS(aVertex);
    cout << "\nTotal Traversal Cost: " << m_traversalCost << endl;
}

void WeightedGraph::doDFS(Vertex* aVertex)
{
    if (aVertex == NULL) return;

    cout << aVertex->getTitle() << " ";
    int ix = indexIs(aVertex);
    m_marks[ix] = true;

    for (int i=0; i<m_numVertices; i++) {
        int ix2 = indexIs(m_vertices[i]);
        if (m_edges[ix][ix2] != NULL_EDGE) {
            if (m_marks[i] == false) {
                // Add weight of the edge used to discover the node
                m_traversalCost += m_edges[ix][ix2];
                doDFS(m_vertices[i]);
            }
        }
    }
}

// ---------------- Modified BFS ----------------
void WeightedGraph::BFS(Vertex* aVertex)
{
    clearMarks();
    m_traversalCost = 0; // Reset cost
    cout << "Path: ";
    doBFS(aVertex);
    cout << "\nTotal Traversal Cost: " << m_traversalCost << endl;
}

void WeightedGraph::doBFS(Vertex* aVertex)
{
    queue <Vertex*> visitedQ;
    int ix = indexIs(aVertex);
    m_marks[ix] = true;
    visitedQ.push(aVertex);

    while (!visitedQ.empty()) {
       Vertex* node = visitedQ.front();
       visitedQ.pop();
       ix = indexIs(node);
       cout << node->getTitle() << " ";

       for (int i=0; i<m_numVertices; i++) {
          int ix2 = indexIs(m_vertices[i]);
          if (m_edges[ix][ix2] != NULL_EDGE) {
            if (m_marks[i] == false) {
                m_marks[i] = true;
                // Add weight of the edge used to discover the node
                m_traversalCost += m_edges[ix][ix2];
                visitedQ.push(m_vertices[i]);
            }
          }
       }
    }
}

// ---------------- New findPath Function ----------------
void WeightedGraph::findPath(Vertex* source, Vertex* destination)
{
    clearMarks();
    vector<int> pathIndices;
    int currentCost = 0;
    int srcIdx = indexIs(source);
    int destIdx = indexIs(destination);

    cout << "Looking for path from " << source->getTitle() << " to " << destination->getTitle() << "..." << endl;

    if (srcIdx == -1 || destIdx == -1) {
        cout << "Invalid start or end vertex." << endl;
        return;
    }

    pathIndices.push_back(srcIdx);
    m_marks[srcIdx] = true;

    if (doFindPath(srcIdx, destIdx, pathIndices, currentCost)) {
        cout << "Path found: ";
        for (int i = 0; i < pathIndices.size(); i++) {
            cout << m_vertices[pathIndices[i]]->getTitle();
            if (i < pathIndices.size() - 1) cout << " -> ";
        }
        cout << "\nTotal Length (Cost): " << currentCost << endl;
    } else {
        cout << "No path exists from " << source->getTitle() << " to " << destination->getTitle() << "." << endl;
    }
}

bool WeightedGraph::doFindPath(int currentIdx, int targetIdx, vector<int>& path, int& cost)
{
    // Base Case: We found the target
    if (currentIdx == targetIdx) {
        return true;
    }

    // Try all neighbors
    for (int i = 0; i < m_numVertices; i++) {
        int weight = m_edges[currentIdx][i];

        // If edge exists and node not visited (to avoid cycles)
        if (weight != NULL_EDGE && !m_marks[i]) {
            m_marks[i] = true;       // Mark visited
            path.push_back(i);       // Add to path
            cost += weight;          // Add weight

            if (doFindPath(i, targetIdx, path, cost)) {
                return true; // Path found in child recursion
            }

            // Backtracking (if path not found this way)
            cost -= weight;
            path.pop_back();
            // We usually don't unmark in simple pathfinding unless we want *all* paths,
            // but for "find a path", keeping it marked prevents infinite loops in cycles.
        }
    }
    return false;
}