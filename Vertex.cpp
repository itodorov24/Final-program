//
// Created by ivchi on 12/11/2025.
//
#include "Vertex.h"

Vertex::Vertex(string title)
{
    m_title = title;
}

string Vertex::getTitle() const
{
    return m_title;
}