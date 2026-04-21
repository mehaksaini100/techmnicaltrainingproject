#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <fstream>

using namespace std;

// ================= PERSON =================

class Person {

protected:
    string name;
    string bloodGroup;
    string location;

public:

    Person(string n="", string bg="", string loc="") {

        name = n;
        bloodGroup = bg;
        location = loc;

    }

    void displayPerson() {

        cout << "Name: " << name << endl;
        cout << "Blood Group: " << bloodGroup << endl;
        cout << "Location: " << location << endl;

    }

    string getBloodGroup() {

        return bloodGroup;

    }

};

// ================= DONOR =================

class Donor : public Person {

private:
    int donorID;

public:

    Donor(int id=0, string n="", string bg="", string loc="")
        : Person(n,bg,loc) {

        donorID = id;

    }

    void displayDonor() {

        cout << "\nDonor ID: " << donorID << endl;
        displayPerson();

    }

};

// ================= NETWORK =================

class DonorNetwork {

private:

    unordered_map<string, vector<string>> graph;

public:

    void addConnection(string a, string b) {

        graph[a].push_back(b);
        graph[b].push_back(a);

    }

    void BFS(string start) {

        if(graph.find(start)==graph.end()) {

            cout<<"Invalid Location\n";
            return;

        }

        unordered_map<string,bool> visited;
        queue<string> q;

        visited[start]=true;
        q.push(start);

        cout<<"\nBFS Traversal:\n";

        while(!q.empty()) {

            string loc=q.front();
            q.pop();

            cout<<loc<<" ";

            for(string neighbor:graph[loc]) {

                if(!visited[neighbor]) {

                    visited[neighbor]=true;
                    q.push(neighbor);

                }

            }

        }

        cout<<endl;

    }

    void DFS(string start) {

        if(graph.find(start)==graph.end()) {

            cout<<"Invalid Location\n";
            return;

        }

        unordered_map<string,bool> visited;
        stack<string> s;

        s.push(start);

        cout<<"\nDFS Traversal:\n";

        while(!s.empty()) {

            string loc=s.top();
            s.pop();

            if(!visited[loc]) {

                visited[loc]=true;

                cout<<loc<<" ";

                for(string neighbor:graph[loc]) {

                    if(!visited[neighbor]) {

                        s.push(neighbor);

                    }

                }

            }

        }

        cout<<endl;

    }

};

// ================= LOAD FROM FILE =================

void loadDonors(
unordered_map<string, vector<Donor>> &db) {

    ifstream file("donors.txt");

    if(!file) return;

    int id;
    string name,bg,loc;

    while(file>>id>>name>>bg>>loc) {

        Donor d(id,name,bg,loc);
        db[bg].push_back(d);

    }

    file.close();

}

// ================= MAIN =================

int main() {

    unordered_map<string, vector<Donor>> donorDatabase;
    stack<string> requestHistory;

    DonorNetwork network;

    // Load old data
    loadDonors(donorDatabase);

    // City Network

    network.addConnection("CityA","CityB");
    network.addConnection("CityB","CityC");
    network.addConnection("CityC","CityD");

    int choice;

    do {

        cout<<"\n====================================\n";
        cout<<" LIFELINK BLOOD DONOR SYSTEM\n";
        cout<<"====================================\n";

        cout<<"1. Add Donor\n";
        cout<<"2. Search Donor\n";
        cout<<"3. Show All Donors\n";
        cout<<"4. BFS Traversal\n";
        cout<<"5. DFS Traversal\n";
        cout<<"6. Request History\n";
        cout<<"7. Exit\n";

        cout<<"\nEnter Choice: ";
        cin>>choice;

        // ADD DONOR

        if(choice==1) {

            int id;
            string name,bg,loc;

            cout<<"Enter ID: ";
            cin>>id;

            cout<<"Enter Name: ";
            cin>>name;

            cout<<"Enter Blood Group: ";
            cin>>bg;

            cout<<"Enter Location: ";
            cin>>loc;

            Donor d(id,name,bg,loc);

            donorDatabase[bg].push_back(d);

            ofstream file("donors.txt",ios::app);

            file<<id<<" "
                <<name<<" "
                <<bg<<" "
                <<loc<<endl;

            file.close();

            cout<<"Donor Added Successfully\n";

        }

        // SEARCH

        else if(choice==2) {

            string bg;

            cout<<"Enter Blood Group: ";
            cin>>bg;

            requestHistory.push(bg);

            if(donorDatabase.find(bg)
               != donorDatabase.end()) {

                vector<Donor> &list
                = donorDatabase[bg];

                cout<<"\nDonors Found:\n";

                for(size_t i=0;
                    i<list.size();
                    i++) {

                    list[i].displayDonor();

                }

            }

            else {

                cout<<"No donors found\n";

            }

        }

        // SHOW ALL

        else if(choice==3) {

            if(donorDatabase.empty()) {

                cout<<"No donors available\n";
                continue;

            }

            for(auto &pair:donorDatabase) {

                vector<Donor> &list
                = pair.second;

                for(size_t i=0;
                    i<list.size();
                    i++) {

                    list[i].displayDonor();

                }

            }

        }

        // BFS

        else if(choice==4) {

            string start;

            cout<<"Enter Start Location: ";
            cin>>start;

            network.BFS(start);

        }

        // DFS

        else if(choice==5) {

            string start;

            cout<<"Enter Start Location: ";
            cin>>start;

            network.DFS(start);

        }

        // HISTORY

        else if(choice==6) {

            stack<string> temp=requestHistory;

            cout<<"\nHistory:\n";

            while(!temp.empty()) {

                cout<<temp.top()<<endl;
                temp.pop();

            }

        }

    } while(choice!=7);

    return 0;

}