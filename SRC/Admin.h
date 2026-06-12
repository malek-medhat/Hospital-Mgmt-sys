#include <iostream>
#include <fstream>
#include "Patient.h"
using namespace std;
class Admin {
Doctor doctors[100];
int doctorcount = 0;
Patient patients[100];
int patcount=0;
public:
    void showmenu() {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Doctor\n";
        cout << "2. Remove Doctor\n";
        cout << "3. Add Patients\n";
        cout << "4. Remove Patients\n";
        cout << "5. View Doctors\n";
        cout << "6. View Patients\n";
        cout << "7. Exit\n";
    }
   void adddoctor() {
    Doctor doc;
    string name, phone, spec;
    int age, yoe;
    cin.ignore();
    cout << "enter doctor's name: ";
    getline(cin, name);
    cout << "enter doctor's age: ";
    cin >> age;
    cin.ignore();
    cout << "enter doctor's specialization: ";
    getline(cin, spec);
    cout << "enter years of experience: ";
    cin >> yoe;
    cin.ignore();
    cout << "enter phone number: ";
    getline(cin, phone);
    doc.setName(name);
    doc.setAge(age);
    doc.setSpec(spec);
    doc.setYOE(yoe);
    doc.setPhone(phone);
    doctors[doctorcount++] = doc;
    ofstream file("doctors.txt", ios::app);
    if (!file) {
        cerr << "Unable to open doctors.txt\n";
        return;
    }
    file << doc.getName() << " "
         << doc.getAge() << " "
         << doc.getSpec() << " "
         << doc.getYOE() << " "
         << doc.getPhone() << "\n";
    file.close();
    cout << "doctor added successfully.\n";
}
 void viewdoctors() {
    ifstream file("doctors.txt"); 
    if (!file) {
        cerr << "Unable to open doctors.txt\n";
        return;
    }
    doctorcount = 0;
    string name, spec, phone;
    int age, yoe;
    while (file >> name >> age >> spec >> yoe >> phone) {
        if (doctorcount >= 100) break;
        cout<<"Doctor: "<<name<<" "<<"specialization: "<<spec<<endl;
        doctorcount++;
    }
    if (doctorcount==0) {
        cout << "no doctors found.\n";
    }
    file.close();
}
int getDoctorsFromFile(Doctor doctors[]) {
    ifstream file("doctors.txt");
    if (!file) {
        cerr << "Unable to open doctors.txt\n";
        return 0;
    }

    string name, spec, phone;
    int age, yoe;
    int count = 0;

    while (file >> name >> age >> spec >> yoe >> phone && count < 100) {
        doctors[count].setName(name);
        doctors[count].setAge(age);
        doctors[count].setSpec(spec);
        doctors[count].setYOE(yoe);
        doctors[count].setPhone(phone);
        cout << count << ". Doctor: " << name << ", specialization: " << spec << "\n";
        count++;
    }

    file.close();
    return count;
}

int loadDoctorsFromFile(Doctor doctors[]) {
    ifstream file("doctors.txt");
    if (!file) {
        cerr << "Unable to open doctors.txt\n";
        return 0;
    }

    string name, spec, phone;
    int age, yoe;
    int count = 0;

    while (file >> name >> age >> spec >> yoe >> phone && count < 100) {
        doctors[count].setName(name);
        doctors[count].setAge(age);
        doctors[count].setSpec(spec);
        doctors[count].setYOE(yoe);
        doctors[count].setPhone(phone);
        count++;
    }

    file.close();
    return count; // return number of doctors loaded
}

 void removedoc() {
    const int MAX_DOCTORS = 100;
    Doctor doctors[MAX_DOCTORS];
    int count = 0;

    ifstream file("doctors.txt");
    if (!file) {
        cerr << "Unable to open doctors.txt\n";
        return;
    }
    string name, spec, phone;
    int age, yoe;
    while (file >> name >> age >> spec >> yoe >> phone) {
        if (count >= MAX_DOCTORS) break;
        doctors[count].setName(name);
        doctors[count].setAge(age);
        doctors[count].setSpec(spec);
        doctors[count].setYOE(yoe);
        doctors[count].setPhone(phone);
        count++;
    }
    file.close();
    if (count == 0) {
        cout << "No doctors found.\n";
        return;
    }
    for (int i = 0; i<count; ++i) {
        cout << i << ". Name: " << doctors[i].getName()
             << ", Specialization: " << doctors[i].getSpec() << "\n";
    }
    int target;
    cout << "enter index of doctor to remove: ";
    cin >> target;
    if (target < 0 || target >= count) {
        cout << "Invalid index.\n";
        return;
    }
    ofstream outFile("doctors.txt");
    for (int i = 0; i < count; ++i) {
        if (i != target) {
            outFile << doctors[i].getName() << " "
                    << doctors[i].getAge() << " "
                    << doctors[i].getSpec() << " "
                    << doctors[i].getYOE() << " "
                    << doctors[i].getPhone() << "\n";
        }
    }
    outFile.close();
    cout << "Doctor removed successfully.\n";
}
  void addpatient() {
    Patient pat;
    string id, name, bldtyp ,cond, chron;
    int age;
    cin.ignore();
    cout << "enter patient's ID: ";
    getline(cin, id);
    cout << "enter patient's name: ";
    getline(cin,name);
    cout << "enter patient's age: ";
    cin>>age;
    cin.ignore();
    cout << "enter condition: ";
    getline(cin,cond);
    cout << "enter bloodtype: ";
    getline(cin, bldtyp);
    cout<<"enter chronic disease if any: ";
    getline(cin,chron);
    pat.setPatID(id);
    pat.setPatName(name);
    pat.setPatAge(age);
    pat.setCondition(cond);
    pat.setBloodType(bldtyp);
    pat.setChronicConditions(chron);
    patients[patcount++] = pat;
    ofstream file("patients.txt", ios::app);
    if (!file) {
        cerr << "unable to open patients.txt\n";
        return;
    }
    file << pat.getPatientID() << " "
         << pat.getPatName() << " "
         << pat.getPatAge() << " "
         << pat.getCondition() << " "
         << pat.getBloodType() << " "
         <<pat.getChronicConditions() <<"\n";
    file.close();
    cout << "patient added successfully.\n";
}
void removepatient() {
    const int MAX_PATIENTS = 100;
    Patient patients[MAX_PATIENTS];
    int count = 0;
    ifstream file("patients.txt");
    if (!file) {
        cerr << "unable to open patients.txt\n";
        return;
    }
    string id, name, bldtyp ,cond, chron;
    int age;
    while (file >> id >> name >> age >> cond >> bldtyp >> chron) {
        if (count >= MAX_PATIENTS) break;
        patients[count].setPatID(id);
        patients[count].setPatName(name);
        patients[count].setPatAge(age);
        patients[count].setCondition(cond);
        patients[count].setBloodType(bldtyp);
        patients[count].setChronicConditions(chron);
        count++;
    }
    file.close();
    if (count == 0) {
        cout << "no patients found.\n";
        return;
    }
    for (int i = 0; i<count; ++i) {
        cout << i << ". name: " << patients[i].getPatName()
             << ", condition: " << patients[i].getCondition() << "\n";
    }
    int target;
    cout << "enter index of patient to remove: ";
    cin >> target;
    if (target < 0 || target >= count) {
        cout << "invalid index.\n";
        return;
    }
    ofstream outFile("patients.txt");
    for (int i = 0; i < count; ++i) {
        if (i != target) {
            outFile << patients[i].getPatientID() << " "
                    << patients[i].getPatName() << " "
                    << patients[i].getPatAge() << " "
                    << patients[i].getCondition() << " "
                    << patients[i].getBloodType() << " "
                    << patients[i].getChronicConditions() <<"\n";
    }
    }
    outFile.close();
    cout << "patient removed successfully.\n";
}
void viewpatients() {
    ifstream file("patients.txt");
    if (!file) {
        cerr << "unable to open patients.txt\n";
        return;
    }
    patcount = 0;
    string id, name, bldtyp ,cond, chron;
    int age;
    while (file >> id >> name >> age >> cond >> bldtyp >> chron) {
        if (patcount >= 100) break;
        cout<<"patient: "<<name<<" "<<"condition:  "<<cond<<endl;
        patcount++;
    }
    if (patcount==0) {
        cout << "no patients found.\n";
    }
    file.close();
}
};
