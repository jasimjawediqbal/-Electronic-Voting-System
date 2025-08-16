#include <stdlib.h>


#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

class User {
private:
    string name;
    string cnic;
    int yearOfBirth;

public:
    // Parameterized constructor
    User(const string& userName, const string& userCnic, int birthYear) : name(userName), cnic(userCnic), yearOfBirth(birthYear) {}

    void saveUserData() {
        ofstream file("users.txt", ios::app);
        if (file.is_open()) {
            file << name << "," << cnic << "," << yearOfBirth << endl;
            file.close();
            cout << "Account created successfully!" << endl;
        } else {
            cout << "Error: Unable to create account." << endl;
        }
    }

    static bool findUserByCnic(const string& cnic, string& storedYearOfBirth) {
        ifstream file("users.txt");
        string line;
        while (getline(file, line)) {
            size_t pos = line.find(",");
            string name = line.substr(0, pos);
            string storedCnic = line.substr(pos + 1);
            pos = storedCnic.find(",");
            storedYearOfBirth = storedCnic.substr(pos + 1);
            storedCnic = storedCnic.substr(0, pos);
            if (storedCnic == cnic) {
                return true;
            }
        }
        return false;
    }

    int getYearOfBirth() const {
        return yearOfBirth;
    }
};

void createUser() {
    string name, cnic;
    int yearOfBirth;
    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter your CNIC: ";
    getline(cin, cnic);
    cout << "Enter your year of birth: ";
    while (!(cin >> yearOfBirth)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid year of birth." << endl;
    }
    User user(name, cnic, yearOfBirth);
    user.saveUserData();
}

void castVote() {
    string cnic;
    cout << "Enter your CNIC: ";
    cin.ignore();
    getline(cin, cnic);

    string storedYearOfBirth;
    if (User::findUserByCnic(cnic, storedYearOfBirth)) {
        string YOB = storedYearOfBirth; // Store year of birth in YOB for later use
       int n= atoi(YOB.c_str());
if((n-2024)<=18){
	cout<<"You are not eligible to vote"<<endl;
	}else{
	

        string candidate;
        cout << "Enter the name of the candidate you want to vote for: ";
        getline(cin, candidate);
        ifstream votesFile("votes.txt");
        string voteLine;
        bool alreadyVotedForCandidate = false;
        bool alreadyCastVote = false;
        while (getline(votesFile, voteLine)) {
            size_t votePos = voteLine.find(",");
            string voteCnic = voteLine.substr(0, votePos);
            string votedCandidate = voteLine.substr(votePos + 1);
            if (voteCnic == cnic && votedCandidate == candidate) {
                alreadyVotedForCandidate = true;
            } else if (voteCnic == cnic) {
                alreadyCastVote = true;
            }
        }
        votesFile.close();
        if (alreadyVotedForCandidate) {
            cout << "You have already voted for this candidate." << endl;
        } else if (alreadyCastVote) {
            cout << "You have already cast your vote." << endl;
        } else {
            ofstream file("votes.txt", ios::app);
            if (file.is_open()) {
                file << cnic << "," << candidate << endl;
                file.close();
                cout << "Vote cast successfully!" << endl;

            } else {
                cout << "Error: Unable to cast vote." << endl;
            }
        }
    }}
	else {
        cout << "You are not registered. Please create an account first." << endl;
    }
}

int main() {
    while (true) {
        cout << "1. Create Account" << endl;
        cout << "2. Cast Vote" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";

        int choice;
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid choice." << endl;
        }

        switch (choice) {
            case 1:
                createUser();
                break;
            case 2:
                castVote();
                break;
            case 3:
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    end:
    return 0;
}

