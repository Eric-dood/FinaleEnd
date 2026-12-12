//COMSC-210 | Lab 42 | Eric-Giulio Hedes
#include <iostream>
#include <iomanip>
#include <stack>
#include <deque>
#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

//Global constant for size
const int SIZE = 20;

//Struct
class Photo
{
    //Private values
    private:
        string fileName, fileType;
        int date[3], id;
    //Public values
    public:
        //Getters
        int getDay() { return date[0]; }
        int getMonth() { return date[1]; }
        int getYear() { return date[2]; }
        int getID() { return id; }
        string getName() { return fileName; }
        string getType() { return fileType; }

        //Setters
        void setDay(int d) { date[0] = d; }
        void setMonth(int m) { date[1] = m; }
        void setYear(int y) { date[2] = y; }
        void setDate(int d, int m, int y) { date[0] = d; date[1] = m; date[2] = y; }
        void setName(string n) { fileName = n; }
        void setType(string t) { fileType = t; }
        void setID(int i) { id = i; }

        //Constructors
        Photo() { setName("IMG_0000"); setType(".png"); setDate(rand() % 30 + 1, rand() % 12 + 1, 2005 + (rand() % 22)); }
        Photo(string n) { setName(n); setType(".png"); setDate(rand() % 30 + 1, rand() % 12 + 1, 2005 + (rand() % 22)); }
        Photo(string n, string t) { setName(n); setType(t); setDate(rand() % 30 + 1, rand() % 12 + 1, 2005 + (rand() % 22)); }
        Photo(string n, string t, int d) { setName(n); setType(t); setDate(d, rand() % 12 + 1, 2005 + (rand() % 22)); }
        Photo(string n, string t, int d, int m) { setName(n); setType(t); setDate(d, m, 2005 + (rand() % 22)); }
        Photo(string n, string t, int d, int m, int y) { setName(n); setType(t); setDate(d, m, y); }

        //Printing mechanic
        void print()
        {
            cout << "Photo Information:" << endl;
            cout << "-----------------------" << endl;
            cout << "Name: " << getName() << getType() << endl;
            cout << "Date: " << getMonth() << "-" << getDay() << "-" << getYear() << endl;
            cout << "ID: " << getID() << endl;
        }
};

//Start of main()
int main()
{
    //Random seed generator
    srand(time(0));

    //Open the filetypes file
    ifstream ftypes("filetypes.txt");

    //Set up the vectors
    vector<string> fileTypes;
    vector<Photo> cameraRoll, prevPhoto, nextPhoto;

    //Set up prev & next images
    stack<int> prev;
    deque<int> next;

    //Set up the hash table as well
    unordered_map<int, Photo> idList;

    //Add up the filetypes
    string s;
    //Check if the filetypes.txt file exists
    if (ftypes.good())
    {
        while(getline(ftypes, s)) {
            fileTypes.push_back(s);
        }
    }
    //Otherwise add temporary variables
    else {
        fileTypes = { ".png", ".jpg", ".bmp" };
    }

    //Create the list & fill them up with the constructor
    for (int i = 0; i < SIZE; i++)
    {
        string imageName = "IMG_" + to_string(rand() % 9999);
        int fileLimit = rand() % fileTypes.size();

        Photo image = Photo(imageName, fileTypes[fileLimit]);

        //Fill up the IDs and hash table variables
        int hashID = rand() % 1000 + 1;
        image.setID(hashID);
        idList[hashID] = image;

        //Fill up the vector list
        cameraRoll.push_back(image);

        //Also fill up the next photo list
        if (i > 0) next.push_back(i);
    }

    //Set up the variables
    int choice = 0, choice2 = 0;
    int image_index = 0;

    //Print a welcoming messgae
    cout << "Welcome to your very own Camera Roll." << endl;

    //Set up the menu
    while (choice != 6)
    {
        //Print out the choices
        for (int i = 0; i < 30; i++) cout << "-";
        cout << endl << "Current Photo Index: " << image_index << endl;
        for (int i = 0; i < 30; i++) cout << "-";
        cout << endl << "[1] Analyze Photo\n[2] Next Photo\n[3] Previous Photo" << endl;
        cout << "[4] Print IDs\n[5] Find photo by ID\n[6] Exit" << endl;
        //Prompt the user to enter a choice
        cout << "Choice --> ";
        cin >> choice;
        cin.ignore(1000, 10);

        //Validation loop
        while (choice < 1 || choice > 6)
        {
            cout << "ERROR: Please enter a value between 1 and 6." << endl;
            //Prompt the user to try again
            cout << "Choice --> ";
            cin >> choice;
            cin.ignore(1000, 10);
        }

        //Use a switch statement to check the options
        switch (choice)
        {
            case 1: //Analyze Photo
            {
                //Print the information of the current index
                cameraRoll[image_index].print();
                break;
            }
            case 2: //Next Photo
            {
                if (!next.empty())
                {
                    //Save the current index to the previous history (that'll be useful for function 3)
                    prev.push(image_index);
                    //Set the index to be the front queue
                    image_index = next.front();
                    //Pop the previous index in the next queue
                    next.pop_front();
                    //Print a message
                    cout << "Moved to the next photo - Index: " << image_index << endl;
                }
                else //Otherwise if there are no more next images left, print a message about it.
                    cout << "You've reached the end - Index: " << image_index << endl;
                
                break;
            }
            case 3: //Previous Photo
            {
                if (!prev.empty())
                {
                    //Save the current index to the previous history (that'll be useful for function 3)
                    next.push_front(image_index);
                    //Set the image index to the previous index
                    image_index = prev.top();
                    //Pop it as well
                    prev.pop();
                    //Print a message that we have moved to the previous index.
                    cout << "Moved to a previous photo - Index: " << image_index << endl;
                }
                else //Otherwise if there are no more previous images left, print a message about it.
                    cout << "You've reached the start - Index: " << image_index << endl;
                
                break;
            }
            case 4: //Search IDs
            {
                //Print a confirmation message
                cout << "Photo IDs:" << endl;
                for (int i = 0; i < 25; i++) cout << "-";
                cout << endl;

                //Then use a ranged loop to traverse through the entire hash table list
                for (auto &p : idList)
                    cout << p.second.getName() << " - ID: " << p.first << endl;
                break;
            }
            case 5: //Find Photo by ID
            {
                //Ask the user to search up the value
                cout << "Which photo ID would you like to search up?\nChoice --> ";
                cin >> choice2;
                cin.ignore(1000, 10);

                //Use .find() to find the hash table value
                auto it = idList.find(choice2);

                //Go through the whole hash table to find the value
                if (it != idList.end())
                    cout << "Photo " << it->second.getName() << " found at ID " << it->first << "." << endl;
                else //Otherwise print a message that it has not been found.
                    cout << "No photo of this ID has been found." << endl;
                break;
            }
        }
    }

    //Print an exiting message
    cout << "You have exited the Camera Roll." << endl;
}