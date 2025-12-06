#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class LogicGate {
    private: 
        vector<vector<bool>> andInputs;
        vector<vector<bool>> orInputs;
        vector<bool> currentInputs;
        vector<bool> andOutputs;
        vector<bool> finalOutputs;

        int inputNum;
        int andGateNum;
        int outputNum;

    public:
        LogicGate();
        bool loadFromFile(string filename);
        void setInputs(vector<bool> inputs);
        void simulate();
        void printConnections();
        void printCurrentState();
        vector<bool> getOutputs();
};

LogicGate::LogicGate() {
    inputNum = 0;
    andGateNum = 0;
    outputNum = 0;
}

bool LogicGate::loadFromFile(string filename) {
    fstream inputStream;
    inputStream.open(filename);

    if (!inputStream.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    string line;
    getline(inputStream, line);
    istringstream headerStream(line);
    headerStream >> inputNum >> andGateNum >> outputNum;

    andInputs.resize(andGateNum, vector<bool>(inputNum *2, false));
    orInputs.resize(outputNum, vector<bool>(andGateNum, false));
    currentInputs.resize(inputNum, false);
    andOutputs.resize(andGateNum, false);
    finalOutputs.resize(outputNum, false);

    for(int i = 0; i < andGateNum; i++) {
        getline(inputStream, line);
        istringstream andStream(line);
        for(int j = 0; j < inputNum * 2; j++) {
            int value;
            andStream >> value;
            andInputs[i][j] = (value == 1); // rather than doing an if check, just done this
        }
    }

    for(int i = 0; i < outputNum; i++) {
        getline(inputStream, line);
        istringstream orStream(line);
        for(int j = 0; j < andGateNum; j++) {
            int value;
            orStream >> value;
            orInputs[i][j] = (value == 1);
        }
    }

    inputStream.close();
    cout << "Loaded from file. Number of Inputs: " << inputNum << ", AND Gates: " << andGateNum << ", Outputs: " << outputNum << endl;
    return true; 
}

void LogicGate::setInputs(vector<bool> inputs) {
    if(inputs.size() != inputNum) {
        cout << endl << "Error: Wrong number of inputs. Expected " << inputNum << endl;
        return;
    }
    currentInputs = inputs;
    simulate();

}

void LogicGate::simulate() {
    for(int i = 0; i < andGateNum; i++) {
        andOutputs[i] = true; 
        
        bool hasAnyConnections = false;
        for(int j = 0; j < inputNum * 2; j++) {
            if(andInputs[i][j]) {
                hasAnyConnections = true;
                break;
            }
        }
        
        if(!hasAnyConnections) {
            andOutputs[i] = false;
            continue;
        }

        for(int j = 0; j < inputNum; j++) {
            if(andInputs[i][j*2]) { 
                andOutputs[i] = andOutputs[i] && !currentInputs[j];
            }

            if(andInputs[i][j*2+1]) {
                andOutputs[i] = andOutputs[i] && currentInputs[j];
            }
        }
    }

    for(int i = 0; i < outputNum; i++) {
        bool orResult = false;
        for(int j = 0; j < andGateNum; j++) {
            if(orInputs[i][j]) {
                orResult = orResult || andOutputs[j];
            }
        }
        finalOutputs[i] = orResult;
    }
}

void LogicGate::printConnections() {
    cout << endl << "Connections:" << endl;

    cout << "Inputs";
    for(int i = 0; i < inputNum; i++) {
        char inputChar = 'A' + i;
        cout << inputChar << "' " << inputChar << " ";
    }
    cout << endl;

    cout << "AND Gates:" << endl;
    for(int i = 0; i < andGateNum; i++) {
        cout << "AND--" << i << ": ";
        for(int j = 0; j< inputNum * 2; j++) {
            cout << andInputs[i][j] << " ";
        }
        cout << endl;
    }

    cout << "OR Gates:" << endl;
    for(int i = 0; i < outputNum; i++) {
        cout << "OR--" << i << ": ";
        for(int j = 0; j < andGateNum; j++) {
            cout << orInputs[i][j] << " ";

        }
        cout << endl;
    }
}

void LogicGate::printCurrentState() {
    cout << "Current State:" << endl;

    cout << "Inputs: ";
    for(int i = 0; i < inputNum; i++) {
        cout << currentInputs[i] << " ";
    }
    cout << endl;


    cout << "AND Outputs: ";
    for(int i = 0; i < andGateNum; i++) {
        cout << andOutputs[i] << " ";
    }
    cout << endl;

    cout << "Final Outputs: ";
    for(int i = 0; i < outputNum; i++) {
        cout << finalOutputs[i] << " ";
    }
    cout << endl;
}

vector<bool> LogicGate::getOutputs() {
    return finalOutputs;
}

void startLogicSimulator() {
    LogicGate gateArray;
    int choice = 0;

    while(choice != 9) {
        cout << endl << "Logic Gate Array Simulator" << endl;
        cout << "1. Load from file" << endl;
        cout << "2. Set inputs" << endl;
        cout << "3. Show connections" << endl;
        cout << "4. Show current state" << endl;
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
            cout << "Enter the name of the filename with the extension ";
            cin >> filename;
            if(gateArray.loadFromFile(filename)) {
                cout << "Loading successful, you can continue." << endl;
            }
        }

        else if(choice == 2) {
            if(gateArray.getOutputs().empty()) {
                cout << "Load from a file first." << endl;
            }
            else {
                cout << "How many input variables do you have? ";
                int varNum;

                
                if(!(cin >> varNum)) {
                    cin.clear();
                    cin.ignore(10000, '\n'); //got these from AI
                    cout << "Incorrect format! Please enter a correct input" << endl;
                    continue;
                }   

                cout << "Enter the input values you want (1 or 0 with space) ";
                vector<bool> inputs;
                for(int i = 0; i < varNum; i++) {
                    int value;
                    if(!(cin >>value)) {
                        cin.clear();
                        cin.ignore(10000, '\n'); //got these from AI
                        cout << "Incorrect format! Please enter a correct input" << endl;
                        break;
                    }

                    if(value != 0 && value != 1) {
                        cout << "wrong input format, please enter 1 or 0" << endl;
                        cin.clear();
                        break;
                    }
                    inputs.push_back(value == 1);
                }

                gateArray.setInputs(inputs);
                gateArray.printCurrentState();
            }
        }

        else if(choice == 3) {
            gateArray.printConnections();
        }

        else if(choice == 4) {
            gateArray.printCurrentState();        
        }

        else if(choice == 9) { 
            cout << "Returning to the main menu..." << endl;   
        }
        else {
            cout << "Incorrect selection, please choose an option that's present." << endl;
        }
    }
}
