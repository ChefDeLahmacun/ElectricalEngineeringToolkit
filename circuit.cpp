#include <iostream>
#include <fstream>
#include <vector>
#include <string>
//#include <cmath>

using namespace std;

//Vector Class
class Vector {
    private:
        vector<double> elements;

    public: 
        Vector();
        Vector(int length);
        void printVector();
        int getVectorSize();
        double getVectorValue(int index);
        void setVectorValue(int index, double value);
};

Vector::Vector() { }

Vector::Vector(int length) {
    elements.resize(length);
    for(int i = 0; i < length; i++) {
        elements[i] = 0.0;
    }
}

void Vector::printVector() {
    for(int i = 0; i < elements.size(); i++) {
        cout << "element [" << i << "] = " << elements[i] << endl;
    }
}

int Vector::getVectorSize() {
    return elements.size();
}

double Vector::getVectorValue(int index) {
    return elements[index];
}

void Vector::setVectorValue(int index, double value) {
    elements[index] = value;
}


//Matrix Class
class Matrix{
    private: 
        vector<vector<double>> data;

    public:
        Matrix();
        Matrix(int rows, int cols);
        void printMatrix();
        int getMatrixRows();
        int getMatrixCols();
        double getMatrixValue(int row, int col);
        void setMatrixValue(int row, int col, double value);
};

Matrix::Matrix() { }

Matrix::Matrix(int rows, int cols) {
    data.resize(rows);
    for(int i = 0; i < rows; i++) {
        data[i].resize(cols);
        for(int j = 0; j < cols; j++) {
            data[i][j] = 0.0;
        }
    }
}

void Matrix::printMatrix() {
    for(int i = 0; i < data.size(); i++) {
        cout << "row " << i << ": "; 
        for(int j = 0; j < data[i].size(); j++) {
            cout << "[" << data[i][j] << "] "; 
        }
        cout << endl;
    }
}

int Matrix::getMatrixRows() {
    return data.size();
}

int Matrix::getMatrixCols() {
    if(data.size() == 0) {
        return 0;
    }
    return data[0].size();
}

double Matrix::getMatrixValue(int row, int col) {
    return data[row][col];
}

void Matrix::setMatrixValue(int row, int col, double value) {
    data[row][col] = value;
}


//Circuit Components
enum ComponentType {
    RESISTOR,
    VOLTAGE,
    CURRENT
};

class Component {
    private:
        string name;
        int node1;
        int node2;
        double value;
        ComponentType type;
    
    public:
        Component();
        Component(string n, int n1, int n2, double val);
        string getComponentName();
        int getNode1();
        int getNode2();
        double getComponentValue();
        ComponentType getType();
};

Component::Component() {
    cout << "Component data can't be empty, please give values" << endl;
}

Component::Component(string n, int n1, int n2, double val) {
    name = n;
    node1 = n1;
    node2 = n2;
    value = val;

    if(name[0] == 'R') {
        type = RESISTOR;
    }

    else if (name[0] == 'V') {
        type = VOLTAGE;
    }

    else if (name[0] == 'I') {
        type = CURRENT;
    }

    else {
        cout << "Unknown component. Please try something else" << endl;
        return;
    }
}

string Component::getComponentName() {
    return name;
}

int Component::getNode1() {
    return node1;
}

int Component::getNode2() {
    return node2;
}

double Component::getComponentValue() {
    return value;
}

ComponentType Component::getType() {
    return type;
}

//Circuit Class
class Circuit {
    private:
        vector<Component> components;
        int numNodes;

        int countResistors();
        int countVoltageSources();
        int countCurrentSources();
        Vector solveLinearSystem(Matrix A, Vector b);

    public:
        Circuit();
        void readCircuitFromFile(string filename);
        void analyze();
};

Circuit::Circuit() {
    numNodes = 0;
}

void Circuit::readCircuitFromFile(string filename) {
    fstream inputStream;
    inputStream.open(filename);
    if(!inputStream.is_open()) {
        cout << "Couldn't open file " << filename << endl;
        return;
    }

    string cname;
    int cn1;
    int cn2;
    double cvalue;

    while (inputStream >> cname >> cn1 >> cn2 >> cvalue) {
        Component comp(cname, cn1, cn2, cvalue);
        components.push_back(comp);

        if(cn1 > numNodes) {
            numNodes = cn1;
        }
        if(cn2 > numNodes) {
            numNodes = cn2;
        }
    }
    numNodes++;
    inputStream.close();
}

int Circuit::countResistors() {
    int count = 0;
    for(int i = 0; i < components.size(); i++) {
        if(components[i].getType() == RESISTOR) {
            count++;
        }
    }
    return count;
}

int Circuit::countVoltageSources() {
    int count = 0;
    for(int i = 0; i < components.size(); i++) {
        if(components[i].getType() == VOLTAGE) {
            count++;
        }
    }
    return count; 
}

int Circuit::countCurrentSources() {
    int count = 0;
    for(int i = 0; i < components.size(); i++) {
        if(components[i].getType() == CURRENT) {
            count++;
        }
    }
    return count; 
}

Vector Circuit::solveLinearSystem(Matrix A, Vector b) {
    Vector x(b.getVectorSize());
    int rows = A.getMatrixRows();
    int cols = A.getMatrixCols();

    for(int i = 0; i < rows - 1; i++) {
        for(int j = i + 1; j < rows; j++) {
            double mult = -A.getMatrixValue(j, i) / A.getMatrixValue(i, i);
            for(int k = i; k < cols; k++) {
                double newVal = A.getMatrixValue(j, k) + mult * A.getMatrixValue(i, k);
                A.setMatrixValue(j, k, newVal);
            }
            double newB = b.getVectorValue(j) + mult * b.getVectorValue(i);
            b.setVectorValue(j, newB);
        }
    }

    for (int i = rows - 1; i >= 0; i--) {
        double sum = 0.0;
        for(int j = i + 1; j < cols; j++) {
            sum += A.getMatrixValue(i, j) * x.getVectorValue(j);
        }
        double solution = (b.getVectorValue(i) - sum) / A.getMatrixValue(i, i);
        x.setVectorValue(i, solution);
    }

    return x;
}

void Circuit::analyze() {
    int numVoltage = countVoltageSources();
    int systemSize = numNodes + numVoltage;

    Matrix A(systemSize, systemSize);
    Vector Z(systemSize);

    int voltageIndex = 0;

    for(int i = 0; i < components.size(); i++) {
        Component comp = components[i];
        int n1 = comp.getNode1();
        int n2 = comp.getNode2();
        double value = comp.getComponentValue();

        if(comp.getType() == RESISTOR) {
            double g = 1.0 / value;
            A.setMatrixValue(n1, n2, A.getMatrixValue(n1, n2) - g);
            A.setMatrixValue(n2, n1, A.getMatrixValue(n2, n1) - g);
            A.setMatrixValue(n1, n1, A.getMatrixValue(n1, n1) + g);
            A.setMatrixValue(n2, n2, A.getMatrixValue(n2, n2) + g);
        }

        else if (comp.getType() == VOLTAGE) {
            int vIndex = numNodes + voltageIndex;
            A.setMatrixValue(n1, vIndex, 1.0);
            A.setMatrixValue(vIndex, n1, 1.0);
            A.setMatrixValue(n2, vIndex, -1.0);
            A.setMatrixValue(vIndex, n2, -1.0);
            Z.setVectorValue(vIndex, -value);
            voltageIndex++;
        }

        else if (comp.getType() == CURRENT) {
            Z.setVectorValue(n1, Z.getVectorValue(n1) - value);
            Z.setVectorValue(n2, Z.getVectorValue(n2) + value);
        }
    }

    A.setMatrixValue(0, 0, 1.0);
    Z.setVectorValue(0, 0.0);
    for(int i = 1; i < systemSize; i++) {
        A.setMatrixValue(0, i, 0.0);
        A.setMatrixValue(i, 0, 0.0);
    }

    Vector solution = solveLinearSystem(A, Z);
    
    cout << "----------------------------" << endl;
    cout << " Voltage sources: " << countVoltageSources() << endl;
    cout << " Current sources: " << countCurrentSources() << endl;
    cout << "       Resistors: " << countResistors() << endl;
    cout << "           Nodes: " << numNodes << endl;
    cout << "----------------------------" << endl;
    
    for (int i = 0; i < numNodes; i++) {
        cout << " Node " << i << " = " << solution.getVectorValue(i) << " V" << endl;
    }
    cout << "----------------------------" << endl;
    
    if (numVoltage > 0) {
        voltageIndex = 0;
        for (int i = 0; i < components.size(); i++) {
            if (components[i].getType() == VOLTAGE) {
                cout << " I(" << components[i].getComponentName() << ") = " 
                     << solution.getVectorValue(numNodes + voltageIndex) << " A" << endl;
                voltageIndex++;
            }
        }
        cout << "----------------------------" << endl;
    }
}

void startCircuitAnalyser() {
    Circuit circuit;
    int choice = 0;
    bool circuitLoaded = false;
    
    while(choice != 9) {
        cout << endl << "Circuit Analyzer" << endl;
        cout << "1. Load circuit file" << endl;
        cout << "2. Analyze circuit" << endl;
        cout << "9. Return to Main Menu" << endl;
        cout << "Please enter your choice: ";
        
        if(!(cin >>choice)) {
            cin.clear();
            cin.ignore(10000, '\n'); //got these from AI
            cout << "Incorrect format! Please enter a correct input" << endl;
            continue;
        }
        cin.ignore();
        
        if(choice == 1) {
            string filename;
            cout << "Enter circuit filename (for example: example1.cir): ";
            cin >> filename;
            circuit.readCircuitFromFile(filename);
            circuitLoaded = true;
            cout << "Circuit loaded successfully!" << endl;
        }
        else if(choice == 2) {
            if(!circuitLoaded) {
                cout << "Please load a circuit file first!" << endl;
            }
            else {
                circuit.analyze();
            }
        }
        else if(choice == 9) {
            cout << "Returning to main menu..." << endl;
        }
        else {
            cout << "Incorrect selection, please choose an option that's present." << endl;
        }
    }
}

