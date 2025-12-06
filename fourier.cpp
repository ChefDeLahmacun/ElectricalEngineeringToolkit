#include <iostream>
#include <cmath>
#include <string>
#include <iomanip>
#include <sstream>
#include <conio.h>
#include <chrono>
#include <thread>


using namespace std;

class FourierSeries {
    private: 
        double sineCoefficients[6];
        double cosCoefficients[6];
        double dcOffset;

        int x;
        int baseFreq;
        int graphSize;

    public:
        FourierSeries();
        double computeWaveform();
        void displayWave();
        void setupCoefficients();
        void changeFrequency(int newFreq);
        void showCoefficients();
};

FourierSeries::FourierSeries() {
    x = 0;
    baseFreq = 1;
    graphSize = 100;
    dcOffset = 0.0;
    
    for(int i = 0; i < 6; i++) {
        sineCoefficients[i] = 0.0;
        cosCoefficients[i] = 0.0;
    }
}

double FourierSeries::computeWaveform() {
    double result = dcOffset;
    double angle = x * (M_PI / 180.0) * baseFreq;

    for(int i = 0; i < 6; i++) {
        int n = i+1;
        result += sineCoefficients[i] * sin(angle*n);
    }

    for(int i = 0; i < 6; i++) {
        int n = i+1;
        result += cosCoefficients[i] * cos(angle*n);
    }

    return result;
}

void FourierSeries::displayWave() {
    cout << endl << "Showing the Waveform" << endl;
    cout << "Press 'X' to stop the waveform" << endl;

    x = 0;
    bool isRunning = true;

    double maxPossible = fabs(dcOffset);
    for(int i = 0; i < 6; i++) {
        maxPossible += fabs(sineCoefficients[i]) + fabs(cosCoefficients[i]);
    }
    maxPossible *= 1.25;
    double minPossible = -maxPossible;
    
    double range = maxPossible-minPossible;
    if(range < 0.000001) {
        range = 1.0;
    }

    while(isRunning) {
        double y = computeWaveform();

        double scaledVal = (y + maxPossible) / range;
        int spaces = (int)(scaledVal * graphSize);
        if(spaces < 0) {
            spaces = 0;
        }
        if(spaces > graphSize) {
            spaces = graphSize;
        }

        cout << "x = " << setw(6) << x;
        cout << "y = " << fixed << setprecision(3) << setw(6) << y;

        if(x % 10 == 0) {
            cout << "---";
        }
        else {
            cout << "   ";
        }

        cout << string(spaces, ' ') << "*" <<endl;

        x++;

        if(_kbhit()) {
            char key = _getch();
            if(key == 'x') {
                isRunning = false;
                cout << endl << "Waveform stopped." << endl;
            }
        }

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

void FourierSeries::setupCoefficients() {
    cout << endl << "Setting Up Fourier Coefficients" << endl;

    cout << "Enter DC Offset: ";
    cin >> dcOffset;
    cin.ignore();

    cout << "Enter 6 sine coefficients with space seperating them: ";
    string input;
    getline(cin, input);

    istringstream sinStream(input);
    for(int i = 0; i < 6; i++) {
        if(!(sinStream >> sineCoefficients[i])) {
            sineCoefficients[i] = 0.0;
        }
    }

    cout << "Enter 6 cosine coefficients with space seperating them: ";
    getline(cin, input);
    
    istringstream cosStream(input);
    for(int i = 0; i < 6; i++) {
        if(!(cosStream >> cosCoefficients[i])) {
            cosCoefficients[i] = 0.0;
        }
    }

    cout << "Enter base frequency, default is 1: ";
    string freqInput;
    getline(cin, freqInput);
    if(stoi(freqInput) > 0) {
        baseFreq = stoi(freqInput);
    }
}

void FourierSeries::changeFrequency(int newFreq) {
    baseFreq = newFreq;
    cout << "Base frequency now set to " << baseFreq << endl;
}

void FourierSeries::showCoefficients(){
    cout << endl << "Current Coefficients:" << endl;
    cout << "DC Offset: " << dcOffset << endl;
    cout << "Base Frequency: " << baseFreq << endl;
    cout << "Sine Coeffcients: ";
    for(int i = 0; i<6; i++) {
        cout << sineCoefficients[i] << " ";
    }
    cout << endl;
    cout << "Cos Coeffcients: ";
    for(int i = 0; i<6; i++) {
        cout << cosCoefficients[i] << " ";
    }
    cout << endl;
}

void startFourierSeries() {
    FourierSeries series;
    int choice = 0;

    while(choice != 9) {
        cout << endl << "Fourier Series Simulator" << endl;
        cout << "1. Start the simulation" << endl;
        cout << "2. Set the coefficients" << endl;
        cout << "3. Set frequency" << endl;
        cout << "4. Show current coefficients" << endl;
        cout << "9. go back to ther previous menu" << endl;
        cout << "Please enter your choice:";

        if(!(cin >>choice)) {
            cin.clear();
            cin.ignore(10000, '\n'); //got these from AI
            cout << "Incorrect format! Please enter a correct input" << endl;
            continue;
        }
        cin.ignore();

        if (choice == 1) {
            series.displayWave();
        }

        else if(choice==2) {
            series.setupCoefficients();
        }

        else if(choice == 3) {
            int newFreq;
            cout << "Enter new frequency, should be an int > 0: ";
            cin >> newFreq;
            series.changeFrequency(newFreq);
        }

        else if(choice == 4) {
            series.showCoefficients();
        }
        
        else if (choice == 9)
        {
            cout << "Returning to the main menu..." << endl;
        }
        
        else {
            cout << "Incorrect selection, please choose an option that's present." << endl;
        }
        
    }
}
