#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

vector<string> candidates = {"Alice", "Bob", "Charlie"};

bool hasVoted(string voterId) {
    ifstream fin("voters.txt");
    string id;
    while (fin >> id) {
        if (id == voterId) return true;
    }
    fin.close();
    return false;
}

void saveVoter(string voterId) {
    ofstream fout("voters.txt", ios::app);
    fout << voterId << endl;
    fout.close();
}

void saveVote(int choice) {
    ofstream fout("votes.txt", ios::app);
    fout << choice << endl;
    fout.close();
}

void castVote() {
    string voterId;
    cout << "\nEnter Voter ID: ";
    cin >> voterId;

    if (hasVoted(voterId)) {
        cout << " You have already voted!\n";
        return;
    }

    cout << "\n--- Candidate List ---\n";
    for (int i = 0; i < candidates.size(); i++) {
        cout << i + 1 << ". " << candidates[i] << endl;
    }

    int choice;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice < 1 || choice > candidates.size()) {
        cout << "Invalid choice!\n";
        return;
    }

    saveVote(choice);
    saveVoter(voterId);

    cout << " Vote Cast Successfully!\n";
}

void viewResults() {
    vector<int> count(candidates.size(), 0);
    ifstream fin("votes.txt");
    int ch;

    while (fin >> ch) {
        if (ch >= 1 && ch <= candidates.size())
            count[ch - 1]++;
    }
    fin.close();

    cout << "\n--- Voting Results ---\n";
    for (int i = 0; i < candidates.size(); i++) {
        cout << candidates[i] << " : " << count[i] << " votes\n";
    }
}

int main() {
    int choice;
    do {
        cout << "\n====== Online Voting System ======\n";
        cout << "1. Cast Vote\n";
        cout << "2. View Results (Admin)\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: castVote(); break;
        case 2: viewResults(); break;
        case 3: cout << "Exiting Program...\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 3);

    return 0;
}
