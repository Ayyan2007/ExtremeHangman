#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>
#include <fstream>
using namespace std;
using namespace chrono;

// ASCII drawings (Extreme Mode)
void draw(int wrong) {
    switch(wrong) {
        case 0: cout << "\n\n\n\n\n"; break;
        case 1: cout << "\n\n\n\n   |____\n"; break;
        case 2: cout << "\n   |\n   |\n   |\n   |____\n"; break;
        case 3: cout << "   _____\n   |   |\n   |   O\n   |\n   |____\n"; break;
        case 4: cout << "   _____\n   |   |\n   |   O\n   |  /|\\\n   |  / \\\n   |____\n"; break;
    }
}

bool isUsed(char g, vector<char> used) {
    return find(used.begin(), used.end(), g) != used.end();
}

void saveHighScore(int timeTaken) {
    ofstream file("highscore.txt", ios::app);
    file << "Completed in " << timeTaken << " seconds\n";
    file.close();
}

int main() {
    vector<string> extremeWords = {
        "xenophobia", "juxtaposition", "quizzical", "zigzagging",
        "hypersensitive", "psychoanalysis", "microbiology",
        "fluorescent", "infrastructure", "extravaganza",
        "approximate", "unbelievable", "electromagnet",
        "miscommunication", "jackhammer", "questionnaire",
        "overwhelming", "cryptography", "differentiation",
        "kaleidoscope", "transatlantic", "whimsicality",
        "hyperventilate", "paradoxical", "institutional",
        "philosophical", "archeological", "revolutionary",
        "unpredictable", "configuration", "metamorphosis"
    };

    srand(time(0));
    string secret = extremeWords[rand() % extremeWords.size()];
    string guessed(secret.length(), '_');

    vector<char> used;
    int wrong = 0;
    const int maxWrong = 6;

    cout << "========== EXTREME MODE HANGMAN ==========\n";
    cout << "Word Length: " << secret.length() << " letters\n";
    cout << "You have ONLY " << maxWrong << " mistakes.\n";
    cout << "⏳ Also: You must guess the word in 120 seconds!\n\n";
    cout << "Game Starts NOW!\n\n";

    auto start = high_resolution_clock::now(); // TIMER START

    while (wrong < maxWrong && guessed != secret) {
        draw(wrong);
        cout << "\nWord: " << guessed << endl;
        cout << "Wrong: " << wrong << "/" << maxWrong << endl;

        cout << "Used letters: ";
        for (char c : used) cout << c << " ";
        cout << "\nEnter a letter: ";

        char g;
        cin >> g;
        g = tolower(g);

        // TIMER CHECK
        auto now = high_resolution_clock::now();
        int sec = duration_cast<seconds>(now - start).count();
        if (sec > 120) {
            cout << "\n⏳ Time's UP! You took more than 120 seconds.\n";
            cout << "💀 EXTREME MODE FAILED.\n";
            return 0;
        }

        if (isUsed(g, used)) {
            cout << "⚠ You already used that letter!\n\n";
            continue;
        }

        used.push_back(g);

        bool found = false;
        for (int i = 0; i < secret.length(); i++) {
            if (secret[i] == g) {
                guessed[i] = g;
                found = true;
            }
        }

        if (!found) {
            cout << "❌ WRONG!\n\n";
            wrong++;
        } else {
            cout << "✔ Correct!\n\n";
        }
    }

    auto end = high_resolution_clock::now();
    int timeTaken = duration_cast<seconds>(end - start).count();

    if (guessed == secret) {
        draw(wrong);
        cout << "\n🎉 YOU BEAT EXTREME MODE!\n";
        cout << "The word was: " << secret << endl;
        cout << "⏳ Time taken: " << timeTaken << " seconds\n";

        saveHighScore(timeTaken);
        cout << "(Saved in highscore.txt)\n";
    } 
    else {
        draw(4);
        cout << "\n💀 EXTREME MODE FAILED\n";
        cout << "The word was: " << secret << endl;
    }

    return 0;
}