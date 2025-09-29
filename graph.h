#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <stdexcept>
#include <map>
#include <set>
#include <iostream>

class Vertex{
public:
    //virtual ~Vertex();
    virtual int numInputs() const = 0;
    virtual void setInput(int inpIdx, double inpVal) = 0;
    virtual int numOutputs() const = 0;
    virtual double getOutput(int outIdx) = 0;
    virtual void calcValue() = 0;
};

struct Edge
{
    int inpVertexId;
    int inpPortId;
    int outVertexId;
    int outPortId;
};


class Graph : public Vertex
{
    std::vector<Vertex*> m_vertices;
    std::vector<Edge> m_edges;
    std::vector<std::vector<int>> m_adjacentGraph;
    std::vector<std::vector<int>> m_adjacentGraphReversed;
    std::vector<int> visited;
    std::vector<int> m_inputVertices;
    std::vector<int> m_outputVertices;
    int m_elementsCount = 0;

    void topsort(int v, std::vector<int>& topsortArr);

    void myPrint(std::vector<int>& arr){
        for (int i: arr){
            std::cout << i << ' ';
        }
        std::cout << '\n';
    }

public:
    int numInputs() const override {
        int cntOfInputs = 0;
        for (int i = 0; i < m_inputVertices.size(); ++i)
            cntOfInputs += m_vertices[m_inputVertices[i]]->numInputs();
        return cntOfInputs;
    }

    void setInput(int inpIdx, double inpVal) override{
        if(inpIdx < 0 || inpIdx >= numInputs())
            throw std::out_of_range("Bad inp_idx in ::set_input");
        int cntOfInputs = 0;
        for (int i = 0; i < m_inputVertices.size(); ++i){
            cntOfInputs += m_vertices[m_inputVertices[i]]->numInputs();
            if (cntOfInputs == inpIdx){
                m_vertices[m_inputVertices[i]]->setInput(0, inpVal);
                return;
            }
            if (cntOfInputs > inpIdx){
                cntOfInputs -= m_vertices[m_inputVertices[i]]->numInputs();
                m_vertices[m_inputVertices[i]]->setInput(inpIdx - cntOfInputs, inpVal);
                return;
            }
        }
    }

    int numOutputs() const override{
        int cntOfOutputs = 0;
        for (int i = 0; i < m_outputVertices.size(); ++i)
            cntOfOutputs += m_vertices[m_outputVertices[i]]->numOutputs();
        return cntOfOutputs;
    }

    double getOutput(int outIdx) override{
        if(outIdx < 0 || outIdx >= numOutputs())
            throw std::out_of_range("Bad out_idx in ::set_input");
        int cntOfOutputs = 0;
        for (int i = 0; i < m_elementsCount; ++i){
            cntOfOutputs += m_vertices[m_outputVertices[i]]->numInputs();
            if (cntOfOutputs == outIdx){
                return m_vertices[m_outputVertices[i]]->getOutput(0);
            }
            if (cntOfOutputs > outIdx){
                cntOfOutputs -= m_vertices[m_outputVertices[i]]->numInputs();
                return m_vertices[m_outputVertices[i]]->getOutput(outIdx - cntOfOutputs);
            }
        }
        return 0;
    }

    std::vector<int> topsort();

    void calcValue() override;
    void setData(const std::vector<Vertex*>& vertices, const std::vector<Edge>& edges){
        m_vertices = vertices;
        m_edges = edges;
        m_elementsCount = vertices.size();
        m_adjacentGraph.resize(m_elementsCount);
        m_adjacentGraphReversed.resize(m_elementsCount);
        for (int i = 0; i < m_edges.size(); ++i){
            m_adjacentGraph[m_edges[i].inpVertexId].push_back(m_edges[i].outVertexId);
            m_adjacentGraphReversed[m_edges[i].outVertexId].push_back(m_edges[i].inpVertexId);
        }
        for (int i = 0; i < m_elementsCount; ++i){
            if (m_adjacentGraph[i].empty()) m_outputVertices.push_back(i);
            if (m_adjacentGraphReversed[i].empty()) m_inputVertices.push_back(i);
        }
    }
};

class PlusOperator : public Vertex
{
    double m_inputVals[2] = {0};
    double m_outVal = 0;
public:
    int numInputs() const override{ return 2; }
    void setInput(int inpIdx, double inpVal) override{
        if(inpIdx < 0 || inpIdx >= 2)
            throw std::out_of_range("Bad inp_idx in ::set_input");
        m_inputVals[inpIdx] = inpVal;
    }
    void calcValue() override {
        m_outVal = m_inputVals[0] + m_inputVals[1];
    }
    int numOutputs() const override{ return 1; }
    double getOutput(int out_idx) override {
        return m_outVal;
    }
};

class MinusOperator : public Vertex
{
    double m_inputVals[2] = {0};
    double m_outVal = 0;
public:
    int numInputs() const override{ return 2; }
    void setInput(int inpIdx, double inpVal) override{
        if(inpIdx < 0 || inpIdx >= 2)
            throw std::out_of_range("Bad inp_idx in ::set_input");
        m_inputVals[inpIdx] = inpVal;
    }
    void calcValue() override {
        m_outVal = m_inputVals[0] - m_inputVals[1];
    }
    int numOutputs() const override{ return 1; }
    double getOutput(int out_idx) override {
        return m_outVal;
    }
};

class MultiplyOperator : public Vertex
{
    double m_inputVals[2] = {0};
    double m_outVal = 0;
public:
    int numInputs() const override{ return 2; }
    void setInput(int inpIdx, double inpVal) override{
        if(inpIdx < 0 || inpIdx >= 2)
            throw std::out_of_range("Bad inp_idx in ::set_input");
        m_inputVals[inpIdx] = inpVal;
    }
    void calcValue() override {
        m_outVal = m_inputVals[0] * m_inputVals[1];
    }
    int numOutputs() const override{ return 1; }
    double getOutput(int out_idx) override {
        return m_outVal;
    }
};

class DivisionOperator : public Vertex
{
    double m_inputVals[2] = {0};
    double m_outVal = 0;
public:
    int numInputs() const override{ return 2; }
    void setInput(int inpIdx, double inpVal) override{
        if(inpIdx < 0 || inpIdx >= 2)
            throw std::out_of_range("Bad inp_idx in ::set_input");
        m_inputVals[inpIdx] = inpVal;
    }
    void calcValue() override {
        m_outVal = m_inputVals[0] / m_inputVals[1];
    }
    int numOutputs() const override{ return 1; }
    double getOutput(int out_idx) override {
        return m_outVal;
    }
};

class OrdinaryVertex: public Vertex{
    double inpVals[1] = {0};
    double outVal = 0;
public:
    int numInputs() const override{ return 1; }
    void setInput(int inpIdx, double inpVal) override{
        if(inpIdx < 0 || inpIdx >= 1)
            throw std::out_of_range("Bad inp_idx in ::set_input");
        inpVals[0] = inpVal;
    }
    int numOutputs() const override { return 1; }
    double getOutput(int outIdx) override { return outVal; }
    void calcValue() override { outVal = inpVals[0]; }
};


#endif