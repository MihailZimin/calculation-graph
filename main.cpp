#include "graph.h"

#include <iostream>

int main(){
    OrdinaryVertex ov1, ov2, ov3, ov4;
    ov1.setInput(0, 2);
    ov2.setInput(0, 3);
    ov3.setInput(0, 4);
    ov4.setInput(0, 5);
    PlusOperator p1;
    MinusOperator min1;
    MultiplyOperator mult1;
    Edge e1{0, 0, 4, 0};
    Edge e2{1, 0, 4, 1};
    Edge e3{2, 0, 5, 0};
    Edge e4{3, 0, 5, 1};
    Edge e5{4, 0, 6, 0};
    Edge e6{5, 0, 6, 1};
    std::vector<Vertex*> vertices{&ov1, &ov2, &ov3, &ov4, &p1, &mult1, &min1};
    std::vector<Edge> edges{e1, e2, e3, e4, e5, e6};
    Graph g;
    g.setData(vertices, edges);
    // g.calcValue();
    // std::cout << g.numOutputs() << '\n';
    // std::cout << g.getOutput(0) << '\n';

    OrdinaryVertex ov5, ov6, ov7;
    ov5.setInput(0, 6);
    ov6.setInput(0, 7);
    ov7.setInput(0, 8);
    MultiplyOperator mult2;
    MinusOperator min2;
    Edge e7{0, 0, 3, 0};
    Edge e8{1, 0, 3, 1};
    Edge e9{2, 0, 4, 1};
    Edge e10{3, 0, 4, 0};
    std::vector<Vertex*> vertices1{&ov5, &ov6, &ov7, &mult2, &min2};
    std::vector<Edge> edges1{e7, e8, e9, e10};
    Graph g2;
    g2.setData(vertices1, edges1);
    // g2.calcValue();
    // std::cout << g.numOutputs() << '\n';
    // std::cout << g2.getOutput(0) << '\n';

    PlusOperator p2;
    Edge e11{0, 0, 2, 0};
    Edge e12{1, 0, 2, 1};
    std::vector<Vertex*> vertices2{&g, &g2, &p2};
    std::vector<Edge> edges2{e11, e12};
    
    Graph g3;
    g3.setData(vertices2, edges2);
    g3.calcValue();
    std::cout << g3.getOutput(0) << '\n';
}