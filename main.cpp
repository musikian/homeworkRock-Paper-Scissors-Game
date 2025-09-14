#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> // For rand()
#include <ctime>   // For time()

using namespace std;

// Player class definition
class Player {
private:
    int id;
    string name;
    string choice;
    int score;

public:
    Player(int id, string name) : id(id), name(name), score(0) {}

    void makeChoice(const string& c) {
        choice = c;
    }

    string getChoice() const {
        return choice;
    }

    string getName() const {
        return name;
    }

    void displayInfo() const {
        cout << name << " chose " << choice << endl;
    }

    void incrementScore() {
        score++;
    }

    int getScore() const {
        return score;
    }
};

// Game class definition
class Game {
private:
    vector<Player> players;

    string decideWinner(const string& c1, const string& c2) {
        if (c1 == c2) return "Draw";

        if ((c1 == "rock" && c2 == "scissors") ||
            (c1 == "scissors" && c2 == "paper") ||
            (c1 == "paper" && c2 == "rock")) {
            return players[0].getName();
        } else {
            return players[1].getName();
        }
    }

public:
    void addPlayer(const Player& p) {
        if (players.size() < 2) {
            players.push_back(p);
        }
    }

    void setPlayerChoice(int index, const string& choice) {
        players[index].makeChoice(choice);
    }

    void playRound() {
        if (players.size() != 2) {
            cout << "Not enough players.\n";
            return;
        }

        players[0].displayInfo();
        players[1].displayInfo();

        string winner = decideWinner(players[0].getChoice(), players[1].getChoice());

        if (winner == "Draw") {
            cout << "It's a Draw!" << endl;
        } else {
            cout << winner << " wins this round!" << endl;
            if (winner == players[0].getName()) {
                players[0].incrementScore();
            } else {
                players[1].incrementScore();
            }
        }

        cout << "Score: " << players[0].getName() << " [" << players[0].getScore()
             << "] - " << players[1].getName() << " [" << players[1].getScore() << "]\n\n";
    }

    bool hasWinner() const {
        return players[0].getScore() == 3 || players[1].getScore() == 3;
    }

    void showFinalResult() const {
        if (players[0].getScore() == 3) {
            cout << players[0].getName() << " wins the game!" << endl;
        } else if (players[1].getScore() == 3) {
            cout << players[1].getName() << " wins the game!" << endl;
        }
    }
};

// Main function
int main() {
    srand(time(0)); // Seed for random number generation

    string name1, name2;
    cout << "Enter Player 1 name: ";
    getline(cin, name1);

    cout << "Enter Player 2 name (or type 'computer' to play against AI): ";
    getline(cin, name2);

    Player p1(1, name1);
    Player p2(2, name2 == "computer" ? "Computer" : name2);

    Game game;
    game.addPlayer(p1);
    game.addPlayer(p2);

    string choice1, choice2;
    string options[] = {"rock", "paper", "scissors"};

    while (!game.hasWinner()) {
        cout << name1 << ", enter your choice (rock/paper/scissors): ";
        cin >> choice1;

        // If playing vs computer
        if (name2 == "computer") {
            choice2 = options[rand() % 3];
            cout << "Computer chose: " << choice2 << endl;
        } else {
            cout << name2 << ", enter your choice (rock/paper/scissors): ";
            cin >> choice2;
        }

        // Set choices for both players
        game.setPlayerChoice(0, choice1);
        game.setPlayerChoice(1, choice2);

        // Play the round
        game.playRound();
    }

    // Show final result
    game.showFinalResult();

    return 0;
}
