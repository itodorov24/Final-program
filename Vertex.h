#ifndef VERTEX_H
#define VERTEX_H
#include <string>
using namespace std;

class Vertex {
public:
    Vertex(string title);
    string getTitle() const;
private:
    string m_title;
};
#endif