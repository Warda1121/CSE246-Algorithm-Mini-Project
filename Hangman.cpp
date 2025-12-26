//CSE246(2)
//Group-06
//2021-2-60-164, 2021-2-60-027
//Topic: HANGMAN GAME

#include <bits/stdc++.h>

using namespace std;

//To Generate hash function
unsigned int hash(char letter){
return letter % 26;
}

bool isLetterPresent(char letter,unordered_map<char, bool>&hashTable){
return hashTable.find(letter)!=hashTable.end();
}

//Fibonacci Recursive
 int fibRecursive(int n){
    if(n==0){
        return 0;
    }
    else if(n==1)
        {
            return 1;
        }else{
        return fibRecursive(n-1)+fibRecursive(n-2);
    }}
int calculateScore_R(int attempts,int currAttempts=1) {

          if(currAttempts>attempts){
            return 0;
          }

          int score=fibRecursive(currAttempts);
          if(currAttempts<attempts){
            cout<<score<<"+";
          }else{
          cout<<score;
          }
          return score + calculateScore_R(attempts,currAttempts+1);
                }


//Fibonacci Iterative
int fibIterative(int n) {
    int fib[n + 2];
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i <= n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
    return fib[n];
}
int calculateScore_I(int attempts, int currAttempts = 1) {

    if (currAttempts > attempts) {
        return 0;
    }

    int score = fibIterative(currAttempts);
    if (currAttempts < attempts) {
        cout << score << "+";
    } else {
        cout << score;
    }
    return score + calculateScore_I(attempts, currAttempts + 1);
}



struct Node
{
    string word;
    Node *left, *right;

    Node(const string alph){
        word=alph;
        left=NULL;
        right=NULL;
    }
};

Node *insert_at_BST(Node *root, const string alph){
    if(root==NULL){
        return new Node(alph);
    }
    if(alph<root->word){
        root->left = insert_at_BST(root->left,alph);
    }
    else{
        root->right = insert_at_BST(root->right,alph);
    }

    return root;
}
void display_inOrder(Node *root){
    if(root==NULL){
        return;
    }
    display_inOrder(root->left);

    cout<<root->word<<endl;

    display_inOrder(root->right);

}

string playMiniGame(const string& s1,const string& s2,int i,int j){
    if(i==0||j==0){
        return "";
    }
if(s1[i-1]==s2[j-1]){
    return playMiniGame(s1,s2,i-1,j-1)+s1[i-1];
    }else{
    string lcs1=playMiniGame(s1,s2,i-1,j);
    string lcs2=playMiniGame(s1,s2,i,j-1);
    return(lcs1.length()>lcs2.length())?lcs1:lcs2;
    }
}

void hanged_man(int attempts);
int main() {

    cout<<"Welcome to the Hangman Game"<<endl;
    vector<string> fruit{
        "apple","grape","banana","mango","litchi","orange"
    };

    vector<string> animal{
        "rabbit","camel","horse","giraffe","deer","kangaroo"
    };

    vector<string> country{
       "belgium","argentina","afghanistan","australia","bulgaria","cameroon"
    };

    Node *root=NULL;

    for(const string &word : fruit){
            root = insert_at_BST(root,word);
    }

    for(const string &word : animal){
            root = insert_at_BST(root,word);
    }
    for(const string &word : country){
            root = insert_at_BST(root,word);

    }


int choice;

    do {
        cout<<"\nMenu:"<<endl;
        cout<<"1. Guess the word(Recursively)."<<endl;
        cout<<"2. Guess the word(Iteratively)."<<endl;
        cout<<"3. Show all the stored words."<<endl;
        cout<<"4. Quit."<<endl;
        cout<<"\nEnter your choice: ";

        cin>>choice;

        if(choice == 1){
        int attempts =7;
        bool hasWon= false;

        int wordType;
            cout<<"Select difficulty level (1: Fruit,  2: Animal,  3: Country): ";
            cin>>wordType;

            vector<string> wordList;
            int numWords;

            if (wordType == 1){
            wordList = fruit;
                numWords = fruit.size();
            }
            else if(wordType == 2){
            wordList = animal;
                numWords = animal.size();
            }
            else if (wordType == 3){
                wordList = country;
                numWords = country.size();
            }
            else{
                cout<<"Invalid difficulty level"<<endl;
            }

            string wordToGuess = wordList[rand() % numWords];


            int wordLength = wordToGuess.length();
            string guessedWord = "";
            for(int i=0;i<wordLength;i++) guessedWord += "_";


            int score = 0;

            cout<<"\nLet's begin!"<<endl;
            bool playedMiniGame = false;
            while(attempts > 0){
            cout<<"\nWord: "<<guessedWord<<endl;
                cout<<"Attempts left: "<<attempts<<endl;

                //initialize hash table
                unordered_map<char,bool> hashTable;
                //add the letter in the word to the table

                for(char letter: wordToGuess){
                    hashTable[letter]=true;
                }
                char guess;
                cout<<"Enter a letter in lowercase: ";
                cin>>guess;

                if(isLetterPresent(guess, hashTable)){
                for(int i=0;i<wordLength;i++) {
                    if (wordToGuess[i] == guess) {
                        guessedWord[i] = guess;
                    }
                }
                }
                else{
                cout<<"\nIncorrect guess!"<<endl;
                attempts--;
                //hanged_man(attempts);
                }
                if(guessedWord == wordToGuess){
                cout<<"\nCongratulations! You guessed the word correctly: "<<wordToGuess<<endl;
                score += calculateScore_R(attempts);
                cout<<"\nFinal Score: "<<score<<endl;

                /*if(!hasWon){
                    attempts++;*/

                hasWon=true;
                 break;
                //}
                }
                /*if (attempts == 0) {
                    cout<<"\nSorry, you're out of attempts. The word was: "<<wordToGuess<<endl;
                    cout<<"Final Score: "<<score<<endl;
break;
                }*/
                if (hasWon) {
    guessedWord = "";
    for (int i = 0; i < wordLength; i++)
        guessedWord += "_";
    attempts = 1;

    cout << "Attempts left: " << attempts << endl;

    char guess;
    cout << "Enter a letter in lowercase: ";
    cin >> guess;

    if (isLetterPresent(guess, hashTable)) {
        for (int i = 0; i < wordLength; i++) {
            if (wordToGuess[i] == guess) {
                guessedWord[i] = guess;
            }
        }
        if (guessedWord == wordToGuess) {
            cout << "\nCongratulations! You guessed the word correctly: " << wordToGuess << endl;
            score += calculateScore_R(attempts);
            cout << "\nFinal Score: " << score << endl;
            break;
        } else {
            cout << "\nIncorrect guess!" << endl;
            attempts--;
        }
    } else {
        cout << "\nIncorrect guess!" << endl;
        attempts--;

        // Check if attempts reached 0 and offer a mini game
        if (attempts == 0 && !hasWon && !playedMiniGame) {
            cout << "Would you like to play a mini game to earn an extra attempt? (y/n)" << endl;
            char miniGamechoice;
            cin >> miniGamechoice;

            if (miniGamechoice == 'y' || miniGamechoice == 'Y') {
                string s1 = "AGGTAB";
                string s2 = "GXTXAYB";

                string lcs = playMiniGame(s1, s2, s1.length(), s2.length());
                cout << "Welcome to the Mini Game: Match the String and Find the Longest Common Subsequence" << endl;
                cout << "String 1: " << s1 << endl;
                cout << "String 2: " << s2 << endl;

                cout << "Guess the Longest Common sequence to earn an attempt: ";
                string userGuess;
                cin >> userGuess;

                if (userGuess == lcs) {
                    cout << "Congrats!!! You earned an attempt." << endl;
                    attempts++; // Increment attempts if the mini game is won
                    playedMiniGame=true;
                    hasWon = true;
                } else {
                    cout << "Unfortunately! You are wrong. The correct LCS: " << lcs << endl;
                }
            }
            if (attempts == 0) {
    cout << "\nSorry, you're out of attempts. The word was: " << wordToGuess << endl;
    cout << "Final Score: " << score << endl;
    break;
}
        }
    }
}}}

        else if(choice == 2){
        int wordType;
            cout<<"Select difficulty level (1: Fruit,  2: Animal,  3: Country): ";
            cin>>wordType;

            vector<string> wordList;
            int numWords;

            if (wordType == 1){
            wordList = fruit;
                numWords = fruit.size();
            }
            else if(wordType == 2){
            wordList = animal;
                numWords = animal.size();
            }
            else if (wordType == 3){
                wordList = country;
                numWords = country.size();
            }
            else{
                cout<<"Invalid difficulty level"<<endl;
            }

            string wordToGuess = wordList[rand() % numWords];


            int wordLength = wordToGuess.length();
            string guessedWord = "";
            for(int i=0;i<wordLength;i++) guessedWord += "_";


            int attempts = 7;
            int score = 0;

            cout<<"\nLet's begin!"<<endl;

            while(attempts > 0){

            cout<<"\nWord: "<<guessedWord<<endl;
                cout<<"Attempts left: "<<attempts<<endl;

                unordered_map<char,bool> hashTable;
                //add the letter in the word to the table

                for(char letter: wordToGuess){
                    hashTable[letter]=true;
                }

                char guess;
                cout<<"Enter a letter in lowercase: ";
                cin>>guess;

                if(isLetterPresent(guess, hashTable)){
                for(int i=0;i<wordLength;i++) {
                    if (wordToGuess[i] == guess) {
                        guessedWord[i] = guess;
                    }
                }
                }
                else{
                cout<<"\nIncorrect guess!"<<endl;
                attempts--;
                //hanged_man(attempts);
                }
                if(guessedWord == wordToGuess){
                cout<<"\nCongratulations! You guessed the word correctly: "<<wordToGuess<<endl;
                score += calculateScore_I(attempts);
                cout<<"\nFinal Score: "<<score<<endl;
                    break;
                }
                if (attempts == 0) {
                    cout<<"\nSorry, you're out of attempts. The word was: "<<wordToGuess<<endl;
                    cout<<"Final Score: "<<score<<endl;
break;
                }
            }
        }
        else if(choice == 3){
        display_inOrder(root);
        }

        else if(choice == 4){
        cout<<"Thanks for playing!!!"<<endl;
            break;
        }
        else{
cout<<"Invalid choice, please try again."<<endl;
            break;
        }





}while (choice != 4);

    return 0;
}



/*void hanged_man(int attempts) {
   if (attempts == 7) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 6) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 5) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |            O          "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 4) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |            O          "<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 3) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |            O          "<<endl;
      cout<<"     |           -|          "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 2) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |            O          "<<endl;
      cout<<"     |           -|-         "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 1) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |            O          "<<endl;
      cout<<"     |           -|-         "<<endl;
      cout<<"     |           /           "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   } else if (attempts == 0) {
      cout<<"-----------------------------"<<endl;
      cout<<"     |            |          "<<endl;
      cout<<"     |            O          "<<endl;
      cout<<"     |           -|-         "<<endl;
      cout<<"     |           / \\        "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"     |                       "<<endl;
      cout<<"-----------------------------"<<endl;
   }
}*/
