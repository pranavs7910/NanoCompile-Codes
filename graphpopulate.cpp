#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Operator;

struct Tensor{
    string Tname;
    vector<int> shape;
    string dtype;
    Operator* producer=nullptr;
    vector<Operator*> consumers;
};

struct Operator{
    string Oname;
    string type;
    vector<Tensor*> inputs;
    vector<Tensor*> outputs;
};

struct Graph {
    vector<Tensor*> tensors;
    vector<Operator*> ops;
};

void edges(Operator* op,vector<Tensor*> inps,vector<Tensor*> oups)
{
    op->inputs=inps;
    op->outputs=oups;
    for (int i=0;i<inps.size();i++) {
        inps[i]->consumers.push_back(op);
    }
    for (int j=0;j<oups.size();j++) {
        oups[j]->producer = op;
    }
}

void displaygraph(Graph* gra){

for (int i=0;i<gra->tensors.size();i++){
cout<< "\nTensors\n";
Tensor* t = gra->tensors[i];
        cout<<" Nmae: " << t->name;
        cout << " Producer: " << (t->producer?t->producer->name:"external");
        cout << " Consumers: ";
        if (t->consumers.empty()) cout << "None";
        else {
            for (int j=0;j<t->consumers.size();j++)
                cout <<t->consumers[j]->name<<" ";
        }
        cout << "\n";
        }
cout << "\nOperators\n";
for (int i=0;i<gra->ops.size();i++) {
Operator* op = gra->ops[i];
        cout << " Name: " << op->name;
        cout << "  Inputs: ";
        for (int j=0;j<op->inputs.size();j++)
            cout <<op->inputs[j]->name<< " ";
        cout << "  Outputs: ";
        for (int k=0;k<op->outputs.size();k++)
            cout <<op->outputs[k]->name<< " ";
        cout << "\n";
    }
}
