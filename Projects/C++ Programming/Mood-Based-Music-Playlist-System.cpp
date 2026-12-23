#include <iostream>
#include <string>
#include <queue>
#include <stack>
using namespace std;

class Song {
	public:
    int id;
    string name;
    string artist;
    string mood;
};
    Song songArray[50];
    int songCount = 0;
// doubly link list for next and prev
class Node {
	public:
    Song song;
    Node* next;
    Node* prev;
};
    Node* head = NULL;
    Node* tail = NULL;
    Node* current = NULL;
// queue and stack |queue for play songs and stack for recent songs
    queue<Song> playQueue;
    stack<Song> recentSongs;
// binary tree for manage mood
class TreeNode {
	public:
    Song song;
    TreeNode* left;
    TreeNode* right;
};
       TreeNode* root = NULL;
      TreeNode* insertBST(TreeNode* root, Song s) {
    if (!root) {
        TreeNode* n = new TreeNode{s, NULL, NULL};
        return n;
    }
    if (s.id < root->song.id)
        root->left = insertBST(root->left, s);
    else
        root->right = insertBST(root->right, s);
    return root;
}

      TreeNode* searchBST(TreeNode* root, int id) {
    if (!root || root->song.id == id)
        return root;
    if (id < root->song.id)
        return searchBST(root->left, id);
    return searchBST(root->right, id);
}

void addSong(int id, string name, string artist, string mood) {
    Song s = {id, name, artist, mood};
    songArray[songCount++] = s;

    Node* n = new Node{s, NULL, tail};
    if (!head)
        head = n;
    else
        tail->next = n;
    tail = n;

    root = insertBST(root, s);
}
void loadSongs() {
    addSong(1, "Happy Vibes", "Artist A", "Happy");
    addSong(2, "Sad Memories", "Artist B", "Sad");
    addSong(3, "Relax Beats", "Artist C", "Relax");
    addSong(4, "Angry Mode", "Artist D", "Angry");
    addSong(5, "Chill Night", "Artist E", "Relax");
    addSong(6,"vibes","Artist B","Happy");
    addSong(7,"die with smile","Artist A","Sad");
    addSong(8,"anger","Artist F","Angry");
}


void playSong(Node* node) {
    if (!node) return;
    cout << "\n?? Playing: " << node->song.name << " by " << node->song.artist << " [" << node->song.mood << "]\n";
    playQueue.push(node->song);
    recentSongs.push(node->song);
}
// DISPLAY BY MOOD 
void suggestByMood(string mood) {
    Node* temp = head;
    current = NULL;
    bool found = false;

    cout << "\nSongs for mood: " << mood << endl;

    while (temp) {
        if (temp->song.mood == mood) {
            cout << temp->song.id << " - " << temp->song.name << endl;

            // ?? FIRST matching song ko current set karo
            if (!found) {
                current = temp;
                playSong(current);   // auto play first song
                found = true;
            }
        }
        temp = temp->next;
    }
    if (!found)
        cout << "No songs found for this mood.\n";
}
// NEXT / PREVIOUS  
void nextSong() {
    if (!current) {
        cout << "No song selected!\n";
        return;
    }

    Node* temp = current->next;
    while (temp) {
        if (temp->song.mood == current->song.mood) {
            current = temp;
            playSong(current);
            return;
        }
        temp = temp->next;
    }

    cout << "No next song in this mood!\n";
}
void prevSong() {
    if (!current) {
        cout << "No song selected!\n";
        return;
    }

    Node* temp = current->prev;
    while (temp) {
        if (temp->song.mood == current->song.mood) {
            current = temp;
            playSong(current);
            return;
        }
        temp = temp->prev;
    }

    cout << "No previous song in this mood!\n";
}
void searchByID() {
    int id;
    cout << "Enter ID: ";
    cin >> id;
    TreeNode* result = searchBST(root, id);
    if (result)
        cout << "Found: " << result->song.name << " by " << result->song.artist << endl;
    else
        cout << "Song not found!\n";
}
void searchByName() {
    string name;
    cout << "Enter name: ";
    cin.ignore();
    getline(cin, name);
    bool found = false;
    for (int i = 0; i < songCount; i++) {
        if (songArray[i].name == name) {
            cout << "Found ID: " << songArray[i].id << " by " << songArray[i].artist << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Song not found!\n";
}
// DISPLAY PLAYLIST 
void displayPlaylist() {
    Node* temp = head;
    cout << "\n===== Playlist =====\n";
    while (temp) {
        cout << temp->song.id << " - " << temp->song.name << " [" << temp->song.mood << "]\n";
        temp = temp->next;
    }
}
//ADD NEW SONG 
void addNewSong() {
    Song s;
    cout << "ID: ";
    cin >> s.id;
    cin.ignore();
    cout << "Name: ";
    getline(cin, s.name);
    cout << "Artist: ";
    getline(cin, s.artist);
    cout << "Mood: ";
    getline(cin, s.mood);
    addSong(s.id, s.name, s.artist, s.mood);
    cout << "Song added successfully!\n";
}
int main() {
	system("title MOOD BASED MUSIC SYSTEM: ");
	system("color 0E");
    loadSongs();
    int choice;
    string mood;

    do {
        cout << "\n===== Mood Based Music System =====\n";
        cout << "1. Enter Mood\n";
        cout << "2. Next Song\n";
        cout << "3. Previous Song\n";
        cout << "4. Search by ID\n";
        cout << "5. Search by Name\n";
        cout << "6. Add New Song\n";
        cout << "7. Display Playlist\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Mood: (Happy,Relax,Sad,Angry)";
            cin >> mood;
            suggestByMood(mood);
            break;
        case 2:
            nextSong();
            break;
        case 3:
            prevSong();
            break;
        case 4:
            searchByID();
            break;
        case 5:
            searchByName();
            break;
        case 6:
            addNewSong();
            break;
        case 7:
            displayPlaylist();
            break;
        case 0:
            cout << "Goodbye ??\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}