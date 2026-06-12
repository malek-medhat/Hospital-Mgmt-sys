#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Doctor{

private:
    string Name , Spec, Phone;
    int Age ,yearsofExp ;
    int slots[24];

public:

    Doctor():Name(" "), Age(0) , Spec(" "), yearsofExp(0) , Phone(" "){
        for(int i = 0; i <24;i++){slots[i] = 0;}
    }

    // setters
    void setName(string n){Name = n;}
    void setAge(int a){Age = a;}
    void setSpec(string s){Spec = s;}
    void setYOE(int y){yearsofExp = y;}
    void setPhone(string p){Phone = p;}

    //getters
    string getName()const{return Name;}
    int getAge()const{return Age;}
    string getSpec()const{return Spec;}
    int getYOE()const{return yearsofExp;}
    string getPhone()const{return Phone;}
    const int* getSlots(){return slots;}

    //slot functions

    void addSlot(int s){
        if(s >= 0 && s <24)
            slots[s] = 1;
        else cout <<"enter a valid slot!\n";
    }
    void removeSlot(int s){
        if(s >= 0 && s <24)
            slots[s] = 0;
        else cout <<"enter a valid slot!\n";
    }
    void displayAvailableSlots()
    {
         for(int i = 0; i <24;i++){
            if(slots[i] == 1){
                if(i==0){
                    cout << "Available: 12 AM\n";
                }
                else if(i < 12){
                    cout <<"Available: "<<i<<" AM\n";
                }
                else if(i == 12){
                    cout << "Available: 12 PM\n";
                }
                else cout <<"Available: "<< i-12<<" PM\n";
            }

         }

    }

    //display all doc information
    void Display(){
        cout<<"___________________________________________________"<<endl;
        cout << "Name: "<<Name<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Age: "<<Age<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Specialization: "<<Spec<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Years of experience: " <<yearsofExp<<endl;
        cout<<"___________________________________________________"<<endl;
        cout << "Phone number: "<<Phone<<endl;
        cout<<"___________________________________________________"<<endl;
        cout <<"Slots: ( ";
        for(int i = 0; i<24; i++){cout <<slots[i]<<" ";}cout <<")";
        cout <<endl;
    }
    // file functions (optional)
    void saveSlotsToFile(const string& filename) const {
    ofstream file(filename);
    if (!file) {
        cerr << "Error opening file for writing\n";
        return;
    }
    for (int i = 0; i < 24; ++i) {
        file << slots[i] << " ";
    }
    file << "\n";
    file.close();
}

    void loadSlotsFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "No saved slot file found. Starting fresh.\n";
        return;
    }
    for (int i = 0; i < 24; ++i) {
        file >> slots[i];
    }
    file.close();
}

    void displaySlotsFromFile(const string& filename) const {
    ifstream file(filename);
    if (!file) {
        cerr << "No saved slot file found.\n";
        return;
    }

     int temp[24];
    for (int i = 0; i < 24; ++i) {
        file >> temp[i];
    }

    cout << "--- Available Slots From File ---\n";
    for (int i = 0; i < 24; ++i) {
        if (temp[i] == 1) {
            if (i == 0)
                cout << "Available: 12 AM\n";
            else if (i < 12)
                cout << "Available: " << i << " AM\n";
            else if (i == 12)
                cout << "Available: 12 PM\n";
            else
                cout << "Available: " << i - 12 << " PM\n";
        }
    }
}
};