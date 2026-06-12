#include <iostream>
#include <string>
#include "Admin.h"
using namespace std;

class Appointment {
private:
    int appointmentNumber;
    Doctor* doctorName;
    string patientName;
    int slotHour;

public:
    Appointment(int number, Doctor* doc, const string& patient, int slot)
        : appointmentNumber(number), doctorName(doc), patientName(patient), slotHour(slot) {}

    void display() const {
        cout << "=============================\n";
        cout << "Appointment #" << appointmentNumber << endl;
        cout << "Doctor: " << doctorName->getName() << endl;
        cout << "Patient: " << patientName << endl;
        cout << "Time: " << formatSlot(slotHour) << endl;
        cout << "=============================\n";
    }

    string formatSlot(int hour) const {
        if (hour == 0) return "12 AM";
        else if (hour < 12) return to_string(hour) + " AM";
        else if (hour == 12) return "12 PM";
        else return to_string(hour - 12) + " PM";
    }
};