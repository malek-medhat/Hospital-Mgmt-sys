#include <iostream>
#include <fstream>
using namespace std;
struct userinfo
{
    string username;
    string password;
    int ID;
    string role;
};
class user
{

public:
    string login(const string& username, const string& password,const int& ID)
    {
        ifstream file("users.txt");
        string u,p,r;
        int id;
        if(!file){cerr<<"file does not exist !";}
    while (file >> u >> p >> id >> r) {
        if (u == username && p == password && id == ID) {
            cout << "Login successful!\n";
            return r;
        }
    }

    cout << "Invalid info!\n";
    return "";
}
    };