#include <iostream>
#include <fstream>
#include <unordered_map>
#include <set>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
using namespace std;

class SocialNetwork {
private:
    unordered_map<string,string> users;
    unordered_map<string,set<string>> adj;
    string currentUser;

public:

    // ================= LOAD USERS =================
    void loadUsers(string filename){
        ifstream file(filename);
        string u,p;
        while(file >> u >> p){
            users[u] = p;
            adj[u]; // สร้าง node ถ้ายังไม่มี
        }
        file.close();
    }

    // ================= LOAD FRIENDS =================
    void loadFriends(string filename){
        ifstream file(filename);
        string u,v;
        while(file >> u >> v){
            adj[u].insert(v);
            adj[v].insert(u);
        }
        file.close();
    }

    // ================= SAVE FRIENDS =================
    void saveFriends(string filename){
        ofstream file(filename);
        for(auto user : adj){
            for(auto f : user.second){
                file << user.first << " " << f << endl;
            }
        }
        file.close();
    }

    // ================= REGISTER =================
    void registerUser(){
        string username, password;

        cout << "Enter new username: ";
        cin >> username;

        if(users.find(username) != users.end()){
            cout << "Username already exists.\n";
            return;
        }

        cout << "Enter password (min 6 chars): ";
        cin >> password;

        if(password.length() < 6){
            cout << "Password must be at least 6 characters.\n";
            return;
        }

        users[username] = password;
        adj[username] = set<string>();

        ofstream file("users.txt", ios::app);
        file << username << " " << password << endl;
        file.close();

        cout << "Registration successful!\n";
    }

    // ================= LOGIN =================
    bool login(){
        string u,p;
        cout << "Username: ";
        cin >> u;
        cout << "Password: ";
        cin >> p;

        if(users.find(u)!=users.end() && users[u]==p){
            currentUser = u;
            cout << "Login successful!\n";
            return true;
        }

        cout << "Login failed.\n";
        return false;
    }

    // ================= SHOW FRIENDS =================
    void showFriends(){
        cout << "Friends of " << currentUser << ":\n";
        for(auto f : adj[currentUser]){
            cout << "- " << f << endl;
        }
    }

    // ================= ADD FRIEND =================
    void addFriend(){
        string name;
        cout << "Enter friend name: ";
        cin >> name;

        if(users.find(name)==users.end()){
            cout << "User not found.\n";
            return;
        }

        adj[currentUser].insert(name);
        adj[name].insert(currentUser);

        cout << "Friend added.\n";
    }

    // ================= REMOVE FRIEND =================
    void removeFriend(){
        string name;
        cout << "Enter friend to remove: ";
        cin >> name;

        if(adj[currentUser].find(name)==adj[currentUser].end()){
            cout << "Not your friend.\n";
            return;
        }

        adj[currentUser].erase(name);
        adj[name].erase(currentUser);

        cout << "Friend removed.\n";
    }

    // ================= SEARCH USER =================
    void searchUser(){
        string name;
        cout << "Enter username to search: ";
        cin >> name;

        if(users.find(name)==users.end()){
            cout << "User not found.\n";
        } else {
            cout << "User exists.\n";
        }
    }

    // ================= MUTUAL FRIEND SUGGESTION =================
    void suggestMutual(){
        map<string,int> mutualCount;

        for(auto f1 : adj[currentUser]){
            for(auto f2 : adj[f1]){
                if(f2==currentUser) continue;
                if(adj[currentUser].find(f2)!=adj[currentUser].end())
                    continue;
                mutualCount[f2]++;
            }
        }

        if(mutualCount.empty()){
            cout << "No suggestions available.\n";
            return;
        }

        vector<pair<string,int>> result;
        for(auto m : mutualCount)
            result.push_back(m);

        sort(result.begin(), result.end(),
             [](pair<string,int>a, pair<string,int>b){
                 return a.second > b.second;
             });

        cout << "Mutual Friend Suggestions:\n";
        for(auto r : result){
            cout << r.first << " (Mutual: " << r.second << ")\n";
        }
    }

    // ================= BFS LEVEL 2 SUGGESTION =================
    void suggestLevel2(){

        queue<pair<string,int>> q;
        set<string> visited;

        q.push({currentUser,0});
        visited.insert(currentUser);

        cout << "Level 2 Friend Suggestions:\n";

        while(!q.empty()){
            auto node = q.front();
            q.pop();

            string user = node.first;
            int level = node.second;

            if(level == 2){
                if(adj[currentUser].find(user)==adj[currentUser].end())
                    cout << "- " << user << endl;
            }

            if(level >= 2) continue;

            for(auto neighbor : adj[user]){
                if(visited.find(neighbor)==visited.end()){
                    visited.insert(neighbor);
                    q.push({neighbor, level+1});
                }
            }
        }
    }

    // ================= MENU =================
    void menu(){
        int choice;

        while(true){
            cout << "\n===== MENU =====\n";
            cout << "1. Show Friends\n";
            cout << "2. Add Friend\n";
            cout << "3. Remove Friend\n";
            cout << "4. Search User\n";
            cout << "5. Suggest (Mutual)\n";
            cout << "6. Suggest (Level 2 BFS)\n";
            cout << "7. Logout\n";
            cout << "Choice: ";
            cin >> choice;

            if(choice==1) showFriends();
            else if(choice==2) addFriend();
            else if(choice==3) removeFriend();
            else if(choice==4) searchUser();
            else if(choice==5) suggestMutual();
            else if(choice==6) suggestLevel2();
            else if(choice==7){
                saveFriends("friends.txt");
                cout << "Logged out.\n";
                break;
            }
            else cout << "Invalid choice.\n";
        }
    }
};

// ================= MAIN =================
int main(){

    SocialNetwork sn;

    sn.loadUsers("users.txt");
    sn.loadFriends("friends.txt");

    int choice;

    while(true){

        cout << "\n=== SOCIAL NETWORK SYSTEM ===\n";
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if(choice==1){
            if(sn.login())
                sn.menu();
        }
        else if(choice==2){
            sn.registerUser();
        }
        else if(choice==3){
            cout << "Goodbye.\n";
            break;
        }
        else{
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
