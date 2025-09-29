#include "graph.h"
#include <algorithm>

void Graph::topsort(int v, std::vector<int>& topsortedIndices){
    visited[v] = 1;
    for (int u: m_adjacentGraph[v]){
        if (!visited[u]){
            topsort(u, topsortedIndices);
        }
    }
    topsortedIndices.push_back(v);
}

std::vector<int> Graph::topsort(){
    visited.assign(m_elementsCount, 0);
    std::vector<int> topsortedIndices;
    for (int i = 0; i < m_elementsCount; ++i){
        if (!visited[i]){
            topsort(i, topsortedIndices);
        }
    }
    std::reverse(topsortedIndices.begin(), topsortedIndices.end());
    return topsortedIndices;
}

void Graph::calcValue(){
    std::vector<int> topsortedIndices = topsort();
    for (int i = 0; i < m_elementsCount; ++i){
        int curInd = topsortedIndices[i];
        m_vertices[curInd]->calcValue();
        for (int j = 0; j < m_edges.size(); ++j){
            if (m_edges[j].inpVertexId == curInd){
                int to = m_edges[j].outVertexId;
                int toPort = m_edges[j].outPortId;
                int fromPort = m_edges[j].inpPortId;
                m_vertices[to]->setInput(toPort, m_vertices[curInd]->getOutput(fromPort));
            }
        }
    }
}