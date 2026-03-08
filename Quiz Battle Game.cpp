#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;

//Adding structure to hold Question data
struct Question {
    char text[200];
    char options[4][100];
    int correctAnswer; //the index of correct option is from 0 to 3
};
//Adding structure to hold Information of player
struct Player {
    char name[50];
    int score;
};
//Displaying the main menu options.Player can choose between 1 to 4
void displayMenu() {
    cout<<"\n==== QUIZ BATTLE ===="<<endl;
    cout<<"= 1. Single Player  ="<<endl;
    cout<<"= 2. Double Player  ="<<endl;
    cout<<"= 3. Hall of Fame   ="<<endl;
    cout<<"= 4. Exit           =\n====================="<<endl;
    cout<<endl;
    cout<<"Please enter your Choice(1-4): ";
}
//code to save player score to file named "leaderboard.txt
void saveScore(const char* name, int score) {
    ofstream file("leaderboard.txt", ios::app); //Appending
    if(file.is_open()) {
        file << name << " " << score << "\n";
        file.close();
    }
}
//Display of all scores from leaderboard
void displayLeaderboard() {
    ifstream file("leaderboard.txt");
    cout<<"\n=== HALL OF FAME ===\n";
    if(file.is_open()) {
        char name[50];
        int score;
        bool hasRecords = false;
        while(file >> name >> score) {
            cout<< name << " - " << score << "\n";
            hasRecords = true;
        }
        if(!hasRecords)
            cout<< "No records!\n";
        file.close();
    } else {
        cout<< "No leaderboard!\n";
    }
}
//Single Player Quiz Mode
void singlePlayerMode(Question questions[]) {
    Player player;
    player.score = 0;

    cout<<"\nEnter your name: ";
    cin.getline(player.name, 50);

    int used[10];   // Track used question indices to avoid duplicates
    //Asking 10 random questions to the Player
    for(int i = 0; i < 10; i++) {
        int idx;
        bool repeat;
        //Selection of a random Question
        do {
            repeat = false;
            idx = rand() % 30;
            for(int j = 0; j < i; j++) {
                if(used[j] == idx) {
                    repeat = true;
                    break;
                }
            }
        } while(repeat);

        used[i] = idx;
        //Display question and its four options
        cout<<"\nQuestion " << (i+1) << ": " << questions[idx].text << "\n";
        for(int j = 0; j < 4; j++) {
            cout<<(j+1) << ". " << questions[idx].options[j] << "\n";
        }

        int ans;
        cout<<"Your answer: ";
        cin >> ans;
        //Code to check answer and to update the score
        if(ans - 1 == questions[idx].correctAnswer) {
            cout<<"Correct!\n";
            player.score++;
        } else {
            cout<<"Incorrect!\n";
        }
    }
    //display of the final score and adding it to the leaderboard file
    cout<<"\n=== FINAL SCORE ===\n" << player.name << ": " << player.score << "/10\n";
    saveScore(player.name, player.score);
}
//Code for two Players competition mode
void doublePlayerMode(Question questions[]) {
    Player p1, p2;
    p1.score = 0;
    p2.score = 0;
    //collecting data from the players
    cout<<"\nPlayer 1 name: ";
    cin.getline(p1.name, 50);
    cout<<"Player 2 name: ";
    cin.getline(p2.name, 50);

    int used[20];   //Tracking 20 question used in Game (10 per player)
    //Ten rounds of questions
    for(int r = 0; r < 10; r++) {
        int idx1, idx2;
        bool repeat;
        //Selection of unique questions for player 1
        do {
            repeat = false;
            idx1 = rand() % 30;
            for(int j = 0; j < r * 2; j++) {
                if(used[j] == idx1) {
                    repeat = true;
                    break;
                }
            }
        } while(repeat);
        used[r * 2] = idx1;
        //Selection of unique questions for player 2
        do {
            repeat = false;
            idx2 = rand() % 30;
            for(int j = 0; j <= r * 2; j++) {
                if(used[j] == idx2) {
                    repeat = true;
                    break;
                }
            }
        } while(repeat);
        used[r * 2 + 1] = idx2;
        //Player 1's turn t answer the question
        cout<<"\n--- Round " << (r+1) << " ---\n";
        cout<< p1.name << "'s Q: " << questions[idx1].text << "\n";
        for(int j = 0; j < 4; j++)
            cout<< (j+1) << ". " << questions[idx1].options[j] << "\n";
        int ans1;
        cout<<"Answer: ";
        cin >> ans1;
        //Player 2's Turn to answer question
        cout<<"\n" << p2.name << "'s Q: " << questions[idx2].text << "\n";
        for(int j = 0; j < 4; j++)
            cout<<(j+1) << ". " << questions[idx2].options[j] << "\n";
        int ans2;
        cout<<"Answer: ";
        cin>>ans2;
        //Checking whether the answers are correct or not
        bool c1 = (ans1 - 1 == questions[idx1].correctAnswer);
        bool c2 = (ans2 - 1 == questions[idx2].correctAnswer);
        //Printing the result after each turn
        cout<<"\n"<< p1.name << ": " << (c1 ? "Correct!" : "Incorrect!") << "\n";
        cout<<p2.name << ": " << (c2 ? "Correct!" : "Incorrect!") << "\n";
        //Addition of scores in player's total score
        if(c1) p1.score++;
        if(c2) p2.score++;
    }
    //Displaying the final scores of both palyers
    cout<<"\n=== FINAL ===\n"<< p1.name << ": " << p1.score << "/10\n";
    cout<< p2.name << ": " << p2.score << "/10\n";
    //Determining the winner among both Players
    if(p1.score > p2.score) {
        cout<< p1.name << " WINS The Game!\nThank you for Playing.\n"; //If player 1 is the winner
        saveScore(p1.name, p1.score);
    } else if(p2.score > p1.score) {
        cout<< p2.name << " WINS The Game!\nThank you for playing.\n"; //If player 2 is the winner
        saveScore(p2.name, p2.score);
    } else{
        cout<<"Oh! its a TIE!\nGame Drawn\n";  //if the scores are tied
        saveScore(p1.name, p1.score);
        saveScore(p2.name, p2.score);
    }
}
// Initializing all 30 questions with their options and correct answers
void loadQuestions(Question questions[]) {
    strcpy(questions[0].text, "Who was the first Governor-General of Pakistan??");
    strcpy(questions[0].options[0], "Liaqat Ali Khan"); strcpy(questions[0].options[1], "Muhammad Ali Jinnah"); strcpy(questions[0].options[2], "Ayub Khan"); strcpy(questions[0].options[3], "Zia-ul-Haq");
    questions[0].correctAnswer = 1;

    strcpy(questions[1].text, "Who was the first Prime Minister Of Pakistan?");
    strcpy(questions[1].options[0], "Liaqat Ali Khan"); strcpy(questions[1].options[1], "Imran Khan"); strcpy(questions[1].options[2], "Shehbaz Sharif"); strcpy(questions[1].options[3], "Nawaz Sharif");
    questions[1].correctAnswer = 0;

    strcpy(questions[2].text, "Which City Was the First capital of Pakistan?");
    strcpy(questions[2].options[0], "Islamabad"); strcpy(questions[2].options[1], "Karachi"); strcpy(questions[2].options[2], "Lahore"); strcpy(questions[2].options[3], "Quetta");
    questions[2].correctAnswer = 1;

    strcpy(questions[3].text, "When was Pakistan Created?");
    strcpy(questions[3].options[0], "1946"); strcpy(questions[3].options[1], "1948"); strcpy(questions[3].options[2], "1945"); strcpy(questions[3].options[3], "1947");
    questions[3].correctAnswer = 3;

    strcpy(questions[4].text, "The Largest Ocean in the world?");
    strcpy(questions[4].options[0], "Atlantic"); strcpy(questions[4].options[1], "Indian"); strcpy(questions[4].options[2], "Arctic"); strcpy(questions[4].options[3], "Pacific");
    questions[4].correctAnswer = 3;

    strcpy(questions[5].text, "There are How many continents in the World?");
    strcpy(questions[5].options[0], "5"); strcpy(questions[5].options[1], "6"); strcpy(questions[5].options[2], "7"); strcpy(questions[5].options[3], "8");
    questions[5].correctAnswer = 2;

    strcpy(questions[6].text, "Boiling point of water in Celsius?");
    strcpy(questions[6].options[0], "90"); strcpy(questions[6].options[1], "100"); strcpy(questions[6].options[2], "110"); strcpy(questions[6].options[3], "120");
    questions[6].correctAnswer = 1;

    strcpy(questions[7].text, "Which Animal is The King of the Jungle?");
    strcpy(questions[7].options[0], "Tiger"); strcpy(questions[7].options[1], "Elephant"); strcpy(questions[7].options[2], "Leapord"); strcpy(questions[7].options[3], "Lion");
    questions[7].correctAnswer = 3;

    strcpy(questions[8].text, "National Poet of Pakistan?");
    strcpy(questions[8].options[0], "Faiz Ahmed Faiz"); strcpy(questions[8].options[1], "Jaun Elia"); strcpy(questions[8].options[2], "Allama Muhammad Iqbal"); strcpy(questions[8].options[3], "Mohsin Naqvi");
    questions[8].correctAnswer = 2;

    strcpy(questions[9].text, "There are how many days in a year?");
    strcpy(questions[9].options[0], "364"); strcpy(questions[9].options[1], "365"); strcpy(questions[9].options[2], "366"); strcpy(questions[9].options[3], "367");
    questions[9].correctAnswer = 1;

    strcpy(questions[10].text, "Capital of India?");
    strcpy(questions[10].options[0], "Seoul"); strcpy(questions[10].options[1], "Beijing"); strcpy(questions[10].options[2], "New Delhi"); strcpy(questions[10].options[3], "Bangkok");
    questions[10].correctAnswer = 2;

    strcpy(questions[11].text, "Current Capital of Pakistan?");
    strcpy(questions[11].options[0], "Karachi"); strcpy(questions[11].options[1], "Islamabad"); strcpy(questions[11].options[2], "New York"); strcpy(questions[11].options[3], "Tokyo");
    questions[11].correctAnswer = 1;

    strcpy(questions[12].text, "What is the Largest mammal?");
    strcpy(questions[12].options[0], "Elephant"); strcpy(questions[12].options[1], "Blue Whale"); strcpy(questions[12].options[2], "Giraffe"); strcpy(questions[12].options[3], "Polar Bear");
    questions[12].correctAnswer = 1;

    strcpy(questions[13].text, "Land of the Rising Sun?");
    strcpy(questions[13].options[0], "China"); strcpy(questions[13].options[1], "Japan"); strcpy(questions[13].options[2], "Thailand"); strcpy(questions[13].options[3], "India");
    questions[13].correctAnswer = 1;

    strcpy(questions[14].text, "What is the square root of 64?");
    strcpy(questions[14].options[0], "6"); strcpy(questions[14].options[1], "7"); strcpy(questions[14].options[2], "8"); strcpy(questions[14].options[3], "9");
    questions[14].correctAnswer = 2;

    strcpy(questions[15].text, "There are how many colors in a rainbow?");
    strcpy(questions[15].options[0], "5"); strcpy(questions[15].options[1], "6"); strcpy(questions[15].options[2], "7"); strcpy(questions[15].options[3], "8");
    questions[15].correctAnswer = 2;

    strcpy(questions[16].text, "THE hardest natural substance?");
    strcpy(questions[16].options[0], "Gold"); strcpy(questions[16].options[1], "Iron"); strcpy(questions[16].options[2], "Diamond"); strcpy(questions[16].options[3], "Silver");
    questions[16].correctAnswer = 2;

    strcpy(questions[17].text, "Chemical symbol 'O' is used for which substance?");
    strcpy(questions[17].options[0], "Oxygen"); strcpy(questions[17].options[1], "Gold"); strcpy(questions[17].options[2], "Silver"); strcpy(questions[17].options[3], "Iron");
    questions[17].correctAnswer = 0;

    strcpy(questions[18].text, "What is the largest river in Paakistan?");
    strcpy(questions[18].options[0], "Chenab"); strcpy(questions[18].options[1], "Ravi"); strcpy(questions[18].options[2], "Sutlej"); strcpy(questions[18].options[3], "Sindh");
    questions[18].correctAnswer = 3;

    strcpy(questions[19].text, "How many provinces are in Pakistan?");
    strcpy(questions[19].options[0], "2"); strcpy(questions[19].options[1], "3");
    strcpy(questions[19].options[2], "4"); strcpy(questions[19].options[3], "5");
    questions[19].correctAnswer = 2;

    strcpy(questions[20].text, "Freezing point of water is?");
    strcpy(questions[20].options[0], "-10"); strcpy(questions[20].options[1], "0"); strcpy(questions[20].options[2], "10"); strcpy(questions[20].options[3], "32");
    questions[20].correctAnswer = 1;

    strcpy(questions[21].text, "Which organ pumps blood?");
    strcpy(questions[21].options[0], "Brain"); strcpy(questions[21].options[1], "Lungs"); strcpy(questions[21].options[2], "Heart"); strcpy(questions[21].options[3], "Liver");
    questions[21].correctAnswer = 2;

    strcpy(questions[22].text, "What is 10 x 10?");
    strcpy(questions[22].options[0], "50"); strcpy(questions[22].options[1], "100"); strcpy(questions[22].options[2], "150"); strcpy(questions[22].options[3], "200");
    questions[22].correctAnswer = 1;

    strcpy(questions[23].text, "In which country is Eiffel Tower?");
    strcpy(questions[23].options[0], "Italy"); strcpy(questions[23].options[1], "Spain"); strcpy(questions[23].options[2], "France"); strcpy(questions[23].options[3], "Germany");
    questions[23].correctAnswer = 2;

    strcpy(questions[24].text, "Spider has how many legs?");
    strcpy(questions[24].options[0], "6"); strcpy(questions[24].options[1], "8"); strcpy(questions[24].options[2], "10"); strcpy(questions[24].options[3], "12");
    questions[24].correctAnswer = 1;

    strcpy(questions[25].text, "Largest planet of the Solar system?");
    strcpy(questions[25].options[0], "Earth"); strcpy(questions[25].options[1], "Mars"); strcpy(questions[25].options[2], "Jupiter"); strcpy(questions[25].options[3], "Saturn");
    questions[25].correctAnswer = 2;

    strcpy(questions[26].text, "The Season after winter is?");
    strcpy(questions[26].options[0], "Summer"); strcpy(questions[26].options[1], "Spring"); strcpy(questions[26].options[2], "Autumn"); strcpy(questions[26].options[3], "Fall");
    questions[26].correctAnswer = 1;

    strcpy(questions[27].text, "The Currency of United States?");
    strcpy(questions[27].options[0], "Euro"); strcpy(questions[27].options[1], "Pound"); strcpy(questions[27].options[2], "Dollar"); strcpy(questions[27].options[3], "Yen");
    questions[27].correctAnswer = 2;

    strcpy(questions[28].text, "Pick the Gas that plants absorb?");
    strcpy(questions[28].options[0], "Oxygen"); strcpy(questions[28].options[1], "Nitrogen"); strcpy(questions[28].options[2], "Carbon Dioxide"); strcpy(questions[28].options[3], "Hydrogen");
    questions[28].correctAnswer = 2;

    strcpy(questions[29].text, "Speed of light?");
    strcpy(questions[29].options[0], "300000 km/s"); strcpy(questions[29].options[1], "150000 km/s"); strcpy(questions[29].options[2], "450000 km/s"); strcpy(questions[29].options[3], "600000 km/s");
    questions[29].correctAnswer = 0;
}
//code to generate random questions
int main() {
    srand(time(0));    //Seed random number generator

    Question questions[30];
    loadQuestions(questions);

    int choice;
    do {
        displayMenu();
        cin>>choice;
        cin.ignore();   //to clear input buffer
        //using if else loop to sort choices
        if(choice == 1)
            singlePlayerMode(questions);
        else if(choice == 2)
            doublePlayerMode(questions);
        else if(choice == 3)
            displayLeaderboard();
        else if(choice == 4)
            cout<<"\nThank you for playing!\nEXITING NOW........\n";
        else
            cout<<"\nInvalid choice!\n";

    } while(choice != 4);
    //end of the code
    return 0;
}
