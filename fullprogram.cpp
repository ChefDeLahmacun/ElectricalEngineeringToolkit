#include <iostream>

using namespace std;

// Declare so that this file knows these functions exist in other files
void startCircuitAnalyser();
void startFourierSeries();
void startLogicSimulator();

int main() {
    int choice = 0;
    cout << endl <<  "Welcome to the EEE tool hub (a bit primitive but still)" << endl;
    while(choice != 9) {
        cout << endl << "Select which tool you would like to use:" << endl;
        cout << "1. Circuit Analyser" << endl;
        cout << "2. Fourier Series (and waveform) Visualiser" << endl;
        cout << "3. Logic Gate Simulator" << endl;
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
            startCircuitAnalyser();
        }
        else if(choice == 2) {
            startFourierSeries();
        }
        else if(choice == 3) {
            startLogicSimulator();
        }
        else if(choice == 9) {
            cout << endl << "Sad to see you go. Next time?" << endl;
        }
        else {
            cout << "We don't have that many options unfortunately. Select an actual option please" << endl;
        }
    }

    return 0;
}