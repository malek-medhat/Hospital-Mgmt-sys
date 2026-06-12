#include <iostream>
#include <fstream>
#include <cstring>
#include "Appointment.h"
#include "user.h"
using namespace std;

int main()
{
    //user login
    user u1;
    string username, password;
    int ID; 
    string role;

    cout << "========= Login =========\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    cout << "ID: ";
    cin >> ID;

    role = u1.login(username, password, ID);

    if (role == "") {
        cout << "Access denied!\n";
        return 0;
    }

    cout << "Logged in as: " << role << "\n\n";

    //role//////////////////////
    Doctor d1;
    Patient p1;
    Admin a1;
    bool stop = true;
    int index ,choice,count;
    int appointmentNumber = 1;
    d1.loadSlotsFromFile("slots.txt");

    if(role == "doctor")
{
    Doctor allDocs[100];
    int count = a1.getDoctorsFromFile(allDocs);

    if (count == 0) {
        cout << "No doctors found.\n";
    }

    int thisDr;
    cout << "Which doctor are you (choose by index): ";
    cin >> thisDr;

    if (thisDr < 0 || thisDr >= count) {
        cout << "Invalid index.\n";

    }

    Doctor currentDoctor = allDocs[thisDr];
    string slotFile = "slots_" + currentDoctor.getName() + ".txt";
    currentDoctor.loadSlotsFromFile(slotFile);

    bool stop = true;
    int choice, index;

    cout <<"=============== Menu ===============\n";
    cout << "1 to add\n";
    cout << "2 to remove\n";
    cout << "3 display available slots\n";
    cout << "4 to display info\n";
    cout << "5 to exit\n";
    cout<<"====================================\n";

    do
    {
        cout << "your choice: ";
        cin >> choice;
        if (choice == 1)
        {
            cout<<"slot number: ";
            cin >> index;
            if(index <0 || index >23){
                cout << "enter a valid hour"<<endl;
                continue;
            }
            currentDoctor.addSlot(index);
            currentDoctor.saveSlotsToFile(slotFile);
        }
        else if(choice == 2)
        {
            cout<<"slot number: ";
            cin >> index;
            if(index <0 || index >23){
                cout << "enter a valid hour"<<endl;
                continue;
            }
            currentDoctor.removeSlot(index);
            currentDoctor.saveSlotsToFile(slotFile);
        }
        else if( choice == 3)
        {
            currentDoctor.displayAvailableSlots();
        }
        else if(choice == 4)
        {
            currentDoctor.Display();
        }
        else if(choice == 5)
        {
            stop = false;
            break;
        }
        else {
            cout << "input a valid number";
        }
    } while (stop);
}

    else if(role == "patient")
    {
        Doctor doctorList[100];

         cout <<"=============== Menu ===============\n";
        cout << "1 to display details\n";
        cout << "2 to update details\n";
        cout << "3 make appointment\n";
        cout << "4 to cancel appointment\n";
        cout << "5 to exit\n";
        cout<<"====================================\n";

                do
        {
        cout << "your choice: ";
        cin >> choice;
        if (choice == 1)
        {
            p1.displayPatDetails();
        }
        else if(choice == 2)
        {
            p1.updatePatDetails();
        }
        else if( choice == 3)
        {

        Admin admin;
        int totalDoctors = admin.loadDoctorsFromFile(doctorList);

        if (totalDoctors == 0) {
            cout << "No doctors available.\n";
        }
        else {
            cout << "\nAvailable Doctors:\n";
            for (int i = 0; i < totalDoctors; ++i) {
                cout << i << ". " << doctorList[i].getName()
                    << " - " << doctorList[i].getSpec() << "\n";
            }

            int docIndex;
            cout << "Choose your doctor by index: ";
            cin >> docIndex;

            if (docIndex >= 0 && docIndex < totalDoctors) {
                Doctor& selectedDoctor = doctorList[docIndex];
                string filename = "slots_" + selectedDoctor.getName() + ".txt";
                selectedDoctor.loadSlotsFromFile(filename); // load first, don't write yet
                selectedDoctor.saveSlotsToFile(filename);


                while (cin.get() != '\n'); // removes \n

                string pname;
                Admin a1;
                cout << "Enter your name: ";
                getline(cin, pname);
                p1.setPatName(pname);

                a1.viewdoctors();

                int chosenSlot = p1.inputslots(selectedDoctor.getSlots());


                if (chosenSlot >= 0 && chosenSlot < 24 && selectedDoctor.getSlots()[chosenSlot] == 1) {
                    Appointment appt(appointmentNumber, &selectedDoctor, p1.getPatName(), chosenSlot);
                    appt.display();

                    selectedDoctor.removeSlot(chosenSlot);
                    selectedDoctor.saveSlotsToFile(filename);

                    // save appointment to file with patient ID
                    ofstream appointmentFile("appointments.txt", ios::app);
                    appointmentFile << ID << " " << selectedDoctor.getName() << " " << chosenSlot << "\n";
                    appointmentFile.close();

                    appointmentNumber++;
                }
                else {
                    cout << "Invalid or unavailable slot.\n";
                }

        }}
        }else if(choice == 4)
        {
            p1.cancelappointment(ID);
        }
        else if(choice == 5)
        {
            stop = false;
            break;
        }
        else {cout << "input a valid number";}


        } while (stop);

    }


    else if (role == "admin") {
        Admin admin;
        int choice;
        bool stop = false;

        while (!(stop)) {
            admin.showmenu();
            cout << "Your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    admin.adddoctor();
                    break;
                case 2:
                    admin.removedoc();
                    break;
                case 3:
                    admin.addpatient();
                    break;
                case 4:
                    admin.removepatient();
                    break;
                case 5:
                    admin.viewdoctors();
                    break;
                case 6:
                    admin.viewpatients();
                    break;
                case 7:
                    stop = true;
                    break;
                default:
                    cout << "Invalid option, please try again.\n";
                    break;
        }
    }
}


    return 0;
} 