#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <algorithm>

using namespace std;

// Function to display the current state of the word being guessed
void displayWord(const string& word, const vector<bool>& guessed) {
    for (size_t i = 0; i < word.size(); i++) {
        if (guessed[i]) {
            cout << word[i] << " ";
        } else {
            cout << "_ ";
        }
    }
    cout << endl;
}

// Function to check if all letters have been guessed correctly
bool isWordGuessed(const vector<bool>& guessed) {
    for (bool letterGuessed : guessed) {
        if (!letterGuessed) return false;
    }
    return true;
}

// Function to display hangman ASCII art based on remaining guesses
void displayHangman(int guessesLeft) {
    switch (guessesLeft) {
        case 6:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "      |\n"
                 << "      |\n"
                 << "      |\n"
                 << "      |\n"
                 << "=========\n";
            break;
        case 5:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "  O   |\n"
                 << "      |\n"
                 << "      |\n"
                 << "      |\n"
                 << "=========\n";
            break;
        case 4:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "  O   |\n"
                 << "  |   |\n"
                 << "      |\n"
                 << "      |\n"
                 << "=========\n";
            break;
        case 3:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "  O   |\n"
                 << " /|   |\n"
                 << "      |\n"
                 << "      |\n"
                 << "=========\n";
            break;
        case 2:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "  O   |\n"
                 << " /|\\  |\n"
                 << "      |\n"
                 << "      |\n"
                 << "=========\n";
            break;
        case 1:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "  O   |\n"
                 << " /|\\  |\n"
                 << " /    |\n"
                 << "      |\n"
                 << "=========\n";
            break;
        case 0:
            cout << "  +---+\n"
                 << "  |   |\n"
                 << "  O   |\n"
                 << " /|\\  |\n"
                 << " / \\  |\n"
                 << "      |\n"
                 << "=========\n";
            break;
    }
}

// Main function for the Hangman game
void playHangman() {
    // List of words to choose from
    vector<string> wordList = {"teacher", "programming", "development", "cplusplus", "hangman", "computer"};
    
    // Randomly select a word from the list
    string word = wordList[rand() % wordList.size()];
    
    vector<bool> guessed(word.size(), false); // Keeps track of correctly guessed letters
    vector<char> incorrectGuesses; // Stores incorrect guesses
    vector<char> allGuesses; // Stores all guesses (correct + incorrect)
    int guessesLeft = 6; // Number of incorrect guesses allowed
    
    cout << "Welcome to Hangman!" << endl;
    
    // Game loop
    while (guessesLeft > 0) {
        cout << "\nWord: ";
        displayWord(word, guessed);
        cout << "Incorrect Guesses: ";
        for (char c : incorrectGuesses) {
            cout << c << " ";
        }
        cout << "\nGuesses Left: " << guessesLeft << endl;

        // Show hangman drawing
        displayHangman(guessesLeft);

        // Get player's guess
        char guess;
        cout << "Guess a letter: ";
        cin >> guess;
        
        // Convert to lowercase for consistency
        guess = tolower(guess);
        
        // Check if letter has already been guessed
        if (find(allGuesses.begin(), allGuesses.end(), guess) != allGuesses.end()) {
            cout << "You already guessed that letter!" << endl;
            continue;
        }
        
        // Record the guess
        allGuesses.push_back(guess);
        
        // Check if guess is correct
        bool correctGuess = false;
        for (size_t i = 0; i < word.size(); i++) {
            if (word[i] == guess) {
                guessed[i] = true;
                correctGuess = true;
            }
        }
        
        // If incorrect guess, decrement guesses left and record the incorrect letter
        if (!correctGuess) {
            guessesLeft--;
            incorrectGuesses.push_back(guess);
        }
        
        // Check win condition
        if (isWordGuessed(guessed)) {
            cout << "\nCongratulations! You guessed the word \"" << word << "\" correctly!" << endl;
            return;
        }
    }
    
    // If player runs out of guesses, they lose
    displayHangman(0);
    cout << "\nYou've run out of guesses! The correct word was \"" << word << "\". Better luck next time!" << endl;
}

int main() {
    srand(static_cast<unsigned int>(time(0))); // Seed for randomness
    char playAgain;
    do {
        playHangman();
        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;
    } while (tolower(playAgain) == 'y');
    
    cout << "Thank you for playing Hangman!" << endl;
    return 0;
}
