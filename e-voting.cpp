#include <bits/stdc++.h>
using namespace std;

class Voter {
public:
    int voterId;
    string password;
    string name;
    bool hasVoted;
    bool approved;

    Voter() : voterId(0), hasVoted(false), approved(false) {}
    Voter(int id, string pass, string n)
        : voterId(id), password(pass), name(n), hasVoted(false), approved(false) {}
};

class Candidate {
public:
    int candidateId;
    string name;
    int voteCount;

    Candidate() : candidateId(0), voteCount(0) {}
    Candidate(int id, string n) : candidateId(id), name(n), voteCount(0) {}
};

class VotingSystem {
public:
    map<int, Voter> voters;
    map<int, Candidate> candidates;
    int currentUser;

    string adminUser = "admin";
    string adminPass = "admin123";
    string exitPassword = "exit123";

    VotingSystem() : currentUser(-1) {
        voters[1] = Voter(1, "pass1", "John Doe");
        voters[2] = Voter(2, "pass2", "Jane Smith");
        voters[1].approved = true;
        voters[2].approved = true;

        candidates[1] = Candidate(1, "Alice Johnson");
        candidates[2] = Candidate(2, "Bob Williams");
        candidates[3] = Candidate(3, "Alex Carey");
    }

    int getValidatedNumber() {
        int x;
        while (true) {
            cin >> x;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter a number: ";
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return x;
            }
        }
    }

    bool registerApplication() {
        int id;
        string pass, name;

        cout << "\n=== APPLICATION FOR VOTER REGISTRATION ===\n";
        cout << "Enter Voter ID: ";
        id = getValidatedNumber();

        if (voters.find(id) != voters.end()) {
            cout << "Voter ID already exists.\n";
            return false;
        }

        cout << "Enter Password: ";
        cin >> pass;
        cin.ignore();
        cout << "Enter Full Name: ";
        getline(cin, name);

        voters[id] = Voter(id, pass, name);
        voters[id].approved = false;

        cout << "Application submitted.\n";
        return true;
    }

    bool loginVoter() {
        int id;
        string pass;

        cout << "\n=== VOTER LOGIN ===\n";
        cout << "Enter Voter ID: ";
        id = getValidatedNumber();

        cout << "Enter Password: ";
        cin >> pass;

        if (voters.find(id) == voters.end()) {
            cout << "Voter does not exist.\n";
            return false;
        }

        if (!voters[id].approved) {
            cout << "Application pending approval.\n";
            return false;
        }

        if (voters[id].password == pass) {
            currentUser = id;
            cout << "Login successful. Welcome " << voters[id].name << "\n";
            return true;
        }

        cout << "Incorrect password.\n";
        return false;
    }

    void addCandidate() {
        int id;
        string name;

        cout << "\n=== ADD CANDIDATE ===\n";
        cout << "Enter Candidate ID: ";
        id = getValidatedNumber();

        if (candidates.find(id) != candidates.end()) {
            cout << "Candidate ID exists.\n";
            return;
        }

        cout << "Enter Candidate Name: ";
        getline(cin, name);

        candidates[id] = Candidate(id, name);
        cout << "Candidate added.\n";
    }

    void displayCandidates() {
        cout << "\n=== CANDIDATE LIST ===\n";
        for (auto &p : candidates)
            cout << p.second.candidateId << ". " << p.second.name << "\n";
    }

    bool castVote() {
        if (currentUser == -1) {
            cout << "Login first.\n";
            return false;
        }

        if (voters[currentUser].hasVoted) {
            cout << "You have already voted.\n";
            return false;
        }

        displayCandidates();

        cout << "Enter Candidate ID: ";
        int id = getValidatedNumber();

        if (candidates.find(id) == candidates.end()) {
            cout << "Invalid ID.\n";
            return false;
        }

        candidates[id].voteCount++;
        voters[currentUser].hasVoted = true;

        cout << "Vote cast.\n";
        logout();
        return true;
    }

    void displayResults() {
        cout << "\n=== FINAL RESULTS ===\n";

        int maxVotes = 0;
        for (auto &p : candidates)
            maxVotes = max(maxVotes, p.second.voteCount);

        cout << "Candidate\tVotes\n";
        cout << "--------------------------\n";
        for (auto &p : candidates)
            cout << p.second.name << "\t" << p.second.voteCount << "\n";

        if (maxVotes == 0) {
            cout << "\nNo votes cast.\n";
            return;
        }

        vector<string> winners;
        for (auto &p : candidates)
            if (p.second.voteCount == maxVotes)
                winners.push_back(p.second.name);

        if (winners.size() == 1)
            cout << "\nWinner: " << winners[0] << " with " << maxVotes << " votes.\n";
        else {
            cout << "\nElection is tied between:\n";
            for (string w : winners)
                cout << "- " << w << "\n";
            cout << "Each has " << maxVotes << " votes.\n";
        }
    }

    void approveApplications() {
        cout << "\n=== PENDING APPLICATIONS ===\n";

        bool found = false;
        for (auto &p : voters)
            if (!p.second.approved) {
                found = true;
                cout << p.first << " - " << p.second.name << "\n";
            }

        if (!found) {
            cout << "No pending applications.\n";
            return;
        }

        cout << "Enter ID to approve: ";
        int id = getValidatedNumber();

        if (voters.find(id) != voters.end() && !voters[id].approved) {
            voters[id].approved = true;
            cout << "Approved.\n";
        } else
            cout << "Invalid.\n";
    }

    void viewAllVoters() {
        cout << "\n=== ALL VOTERS ===\n";
        for (auto &p : voters)
            cout << p.first << " | " << p.second.name
                 << " | Approved: " << (p.second.approved ? "Yes" : "No")
                 << " | Voted: " << (p.second.hasVoted ? "Yes" : "No") << "\n";
    }

    void resetElection() {
        char c;
        cout << "Reset all votes? (y/n): ";
        cin >> c;

        if (c == 'y' || c == 'Y') {
            for (auto &p : voters) p.second.hasVoted = false;
            for (auto &p : candidates) p.second.voteCount = 0;
            cout << "Election reset.\n";
        }
    }

    void adminPanel() {
        string u, p;

        cout << "\n=== ADMIN LOGIN ===\n";
        cout << "Enter Username: ";
        cin >> u;
        cout << "Enter Password: ";
        cin >> p;

        if (u != adminUser || p != adminPass) {
            cout << "Invalid.\n";
            return;
        }

        int ch;
        do {
            cout << "\n=== ADMIN PANEL ===\n";
            cout << "1. Approve Applications\n";
            cout << "2. Add Candidate\n";
            cout << "3. View All Voters\n";
            cout << "4. Reset Election\n";
            cout << "5. Exit\n";
            cout << "Choice: ";
            ch = getValidatedNumber();

            switch (ch) {
                case 1: approveApplications(); break;
                case 2: addCandidate(); break;
                case 3: viewAllVoters(); break;
                case 4: resetElection(); break;
            }

        } while (ch != 5);
    }

    bool exitSystem() {
        string p;
        cout << "Enter Exit Password: ";
        cin >> p;

        if (p == exitPassword) {
            displayResults();
            return true;
        }

        cout << "Incorrect password.\n";
        return false;
    }

    void logout() {
        currentUser = -1;
        cout << "Logged out.\n";
    }
};

int main() {
    VotingSystem system;
    bool running = true;
    int choice;

    cout << "\n==============================\n";
    cout << "     WELCOME TO E-VOTING\n";
    cout << "==============================\n";

    while (running) {
        cout << "\n=== MAIN MENU ===\n";

        int option = 1;
        map<int, string> actions;

        if (system.currentUser == -1) {
            actions[option++] = "Apply for Registration";
            actions[option++] = "Login";
            actions[option++] = "View Candidates";
            actions[option++] = "Admin Panel";
            actions[option++] = "Exit";
        } else {
            actions[option++] = "Cast Vote";
            actions[option++] = "View Candidates";
            actions[option++] = "Logout";
            actions[option++] = "Exit";
        }

        for (auto &a : actions) cout << a.first << ". " << a.second << "\n";

        cout << "Enter choice: ";
        choice = system.getValidatedNumber();

        if (system.currentUser == -1) {
            if (choice == 1) system.registerApplication();
            else if (choice == 2) system.loginVoter();
            else if (choice == 3) system.displayCandidates();
            else if (choice == 4) system.adminPanel();
            else if (choice == 5) {
                if (system.exitSystem()) running = false;
            } else cout << "Invalid.\n";
        }

        else {
            if (choice == 1) system.castVote();
            else if (choice == 2) system.displayCandidates();
            else if (choice == 3) system.logout();
            else if (choice == 4) {
                if (system.exitSystem()) running = false;
            } else cout << "Invalid.\n";
        }
    }

    return 0;
}
