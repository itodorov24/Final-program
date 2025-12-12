// main.cpp
#include <iostream>
#include "WeightedGraph.h"
#include "Vertex.h"

using namespace std;

int main()
{
    // 1. Create the Graph
    WeightedGraph graph(5);

    Vertex A("A");
    Vertex B("B");
    Vertex C("C");
    Vertex D("D");
    Vertex E("E");

    // Adding vertices (Order: 0=A, 1=B, 2=C, 3=D, 4=E)
    // Note: The internal order depends on when we add them. 
    // I'll add them alphabetically for clarity.
    graph.addVertex(&A); // 0
    graph.addVertex(&B); // 1
    graph.addVertex(&C); // 2
    graph.addVertex(&D); // 3
    graph.addVertex(&E); // 4

    // 2. Add Edges based on the image
    // E -> A (7)
    graph.addEdge(4, 0, 7);
    // A -> C (12)
    graph.addEdge(0, 2, 12);
    // A -> D (60)
    graph.addEdge(0, 3, 60);
    // C -> B (20)
    graph.addEdge(2, 1, 20);
    // C -> D (32)
    graph.addEdge(2, 3, 32);
    // B -> A (10)
    graph.addEdge(1, 0, 10);

    // 3. Perform DFS from E
    cout << "-----------------------------------" << endl;
    cout << "DFS Traversal starting from Node E:" << endl;
    graph.DFS(&E);

    // 4. Perform BFS from E
    cout << "\n-----------------------------------" << endl;
    cout << "BFS Traversal starting from Node E:" << endl;
    graph.BFS(&E);

    // 5. Test the findPath function
    cout << "\n-----------------------------------" << endl;
    cout << "Testing findPath function:" << endl;
    
    // Case 1: Path exists (E -> B)
    // Expected: E -> A -> C -> B (Cost: 7+12+20 = 39)
    graph.findPath(&E, &B);
    cout << endl;

    // Case 2: Path exists (A -> D) via shortest hops vs DFS order
    // DFS will likely find A->C->D (12+32=44) or A->D (60) depending on neighbor order
    graph.findPath(&A, &D); 
    cout << endl;

    // Case 3: No path exists (D is a sink, so D -> A should fail)
    graph.findPath(&D, &A);

    return 0;
}