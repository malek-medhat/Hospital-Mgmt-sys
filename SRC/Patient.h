#include <iostream>
#include <string>
#include <sstream>
#include "Doctor.h"
using namespace std;

class Patient{
private:
    string patientID;
    string name;
    int age;
    string condition;
    string bloodType;
    string chronicConditions;

public:
    Patient() {
        patientID = "UNKNOWN";
        name = "UNKNOWN";
        age = 0;
        condition = "UNSPECIFIED";
        bloodType = "UNSPECIFIED";
        chronicConditions = "UNSPECIFIED";
    }

    Patient(string pid, string n, int a, string cond, string bt, string chc) {
        patientID = pid;
        name = n;
        age = a;
        condition = cond;
        bloodType = bt;
        chronicConditions = chc;
    }


    void replaceLineInFile(const string& filename, int lineToReplace, const string& newLineContent) {
    ifstream inFile(filename);
    ofstream tempFile("temp.txt");

    if (!inFile || !tempFile) {
        cerr << "error opening files\n";
        return;
    }

    string line;
    int currentLine = 0;

    while (getline(inFile, line)) {
        if (currentLine == lineToReplace) {
            tempFile << newLineContent << endl;
        } else {
            tempFile << line << endl;
        }
        currentLine++;
    }

    inFile.close();
    tempFile.close();


    remove(filename.c_str());
    rename("temp.txt", filename.c_str());
}

int getPatientLineIndex(const string& filename, const string& patientName) {
    ifstream file(filename);
    if (!file) {
        cerr << "Patient file not found\n";
        return -1; // file Doesnt exist
    }

    string line;
    int lineIndex = 0;

    while (getline(file, line)) {
        // this Checks if this line contains the patient namee
        if (line.find(patientName) != string::npos) {
            file.close();
            return lineIndex;
        }
        lineIndex++;
    }

    file.close();
    return -1;
}


    void displayPatDetails(){
        // try to load details from file first
        ifstream file("patients.txt");
        bool found = false;

        if (file) {
            string line;
            while (getline(file, line)) {
                if (line.find(name) != string::npos) {
                    // divides the line: ID name age condition etc...
                    stringstream ss(line);
                    string fileID, fileName, fileAge, fileCond, fileBT, fileCC;

                    ss >> fileID >> fileName >> fileAge >> fileCond >> fileBT >> fileCC;

                    // Update member variables with file data
                    patientID = fileID;
                    name = fileName;
                    age = stoi(fileAge); // stoi (string to int)
                    condition = fileCond;
                    bloodType = fileBT;
                    chronicConditions = fileCC;

                    found = true;
                    break;
                }
            }
            file.close();
        }

        if (!found) {
            cout << "Patient details not found in file. Showing current values:\n";
        }

        cout<<"___________________________________________________"<<endl;
        cout << "Name: "<<name<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Age: "<<age<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Condition: "<<condition<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Blood Type: " <<bloodType<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Chronic Conditions: "<<chronicConditions<<endl;
        cout<<"___________________________________________________"<<endl;
    }



    void updatePatDetails(){
    cout<<"Enter name. ";
    string newname;
    cin>>newname;
    cout<<endl;
    cout<<"Enter age. ";
    int newage;
    cin>>newage;
    cout<<endl;
    cout<<"Enter condition. ";
    string newcond;
    cin>>newcond;
    cout<<endl;
    cout<<"Enter blood type. ";
    string newbt;
    cin>>newbt;
    cout<<endl;
    cout<<"Enter chronic conditions. ";
    string newcc;
    cin>>newcc;
    cout<<endl;

    // Store old name for file search
    string oldname = name;

    name = newname;
    age = newage;
    condition = newcond;
    bloodType = newbt;
    chronicConditions = newcc;
    cout<<"Info updated! \n";

    string patientfile = "patients.txt";
    string agestr = to_string(age);
    string update = patientID + " " + name + " " + agestr + " " + condition + " " + bloodType + " " + chronicConditions;

    int lineIndex = getPatientLineIndex(patientfile, oldname);
    if (lineIndex != -1) {
        replaceLineInFile(patientfile, lineIndex, update);
        cout << "File updated successfully!\n";
    } else {
        // if there is no patient adds a new line
        ofstream file(patientfile, ios::app); //(append on the file)
        if (file) {
            file << update << "\n";
            file.close();
            cout << "New patient record created in file!\n";
        } else {
            cout << "Error creating patient file.\n";
        }
    }
    }

    string getPatientID() { return patientID; }
    void setPatID(string p){patientID = p;}

    string getPatName() { return name; }
    void setPatName(string n) { name = n; }

    int getPatAge() { return age; }
    void setPatAge(int a) { age = a; }

    string getCondition() { return condition; }
    void setCondition(string con) { condition = con; }

    string getBloodType() { return bloodType; }
    void setBloodType(string bt) { bloodType = bt; }

    string getChronicConditions() { return chronicConditions; }
    void setChronicConditions(string chc) { chronicConditions = chc; }

    void displaySlotTime(int slotindex) {
        if (slotindex == 0) {
            cout << "12 AM";
        } else if (slotindex < 12) {
            cout << slotindex << " AM";
        } else if (slotindex == 12) {
            cout << "12 PM";
        } else {
            cout << slotindex - 12 << " PM";
        }
    }

    int inputslots(const int* slotsarr) {
        while (true){
        cout << "These are the slots currently available: " << endl;
        int availableslotnum = 0;
        int slotcount = 0;
        for (int i = 0; i < 24; i++) {
            if (slotsarr[i] == 1) {
                slotcount++;
                cout << availableslotnum << " - ";
                displaySlotTime(i);
                cout << " slot.\n";
                availableslotnum++;
            }
        }
        if (slotcount==0){
            cout<<"No slots available for this doctor right now. \n";
            exit;
        }

        int answer;
        cout << "Select slot: \n";
        cin >> answer;
        //check if the chosen slot is valid
        availableslotnum = 0;
        for (int i = 0; i < 24; i++) {
            if (slotsarr[i] == 1) {
                if (availableslotnum == answer) {
                    cout <<"ARRAY SLOT" << i << " BOOKED!\n";
                    return i;
                }
                availableslotnum++;
            }
        }

        cout << "Invalid selection. Try again! \n";
        }
    }


    void cancelappointment(int patientID) {
        ifstream inFile("appointments.txt");
        ofstream tempFile("temp_appointments.txt");

        if (!inFile) {
            cout << "No appointments file found.\n";
            return;
        }

        int filePatientID, slot;
        string doctorName;
        bool found = false;
        int appointmentCount = 0;

        cout << "Your appointments:\n";

        //reads the file contents by order
        while (inFile >> filePatientID >> doctorName >> slot) {
            if (filePatientID == patientID) {
                cout << appointmentCount << ". Dr. " << doctorName << " at ";
                displaySlotTime(slot);
                cout << "\n";
                appointmentCount++;
                found = true;
            }
        }

        if (!found) {
            cout << "You have no appointments to cancel.\n";
            inFile.close();
            tempFile.close();
            remove("temp_appointments.txt");

        }

        int choice;
        cout << "Which appointment to cancel? ";
        cin >> choice;

        // returrn to the beggining of the file
        inFile.clear();
        inFile.seekg(0);

        int currentAppointment = 0;
        bool cancelled = false;

        // copy all slots except the chosen one
        while (inFile >> filePatientID >> doctorName >> slot) {
            if (filePatientID == patientID) {
                if (currentAppointment == choice) {
                    // free the slot
                    string slotFile = "slots_" + doctorName + ".txt";
                    Doctor tempDoc;
                    tempDoc.loadSlotsFromFile(slotFile);
                    tempDoc.addSlot(slot);
                    tempDoc.saveSlotsToFile(slotFile);

                    cout << "Appointment cancelled successfully!\n";
                    cancelled = true;
                } else {
                    tempFile << filePatientID << " " << doctorName << " " << slot << "\n";
                }
                currentAppointment++;
            } else {
                tempFile << filePatientID << " " << doctorName << " " << slot << "\n";
            }
        }

        inFile.close();
        tempFile.close();

        if (cancelled) {
            remove("appointments.txt");
            rename("temp_appointments.txt", "appointments.txt");
        } else {
            cout << "Invalid choice.\n";
            remove("temp_appointments.txt");
        }
    }
};
