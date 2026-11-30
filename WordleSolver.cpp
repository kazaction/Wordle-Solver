#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

void parseWord(string, string, vector<char>&, vector<int>&);

int main(){
    //variables
    string inputWord, filterWord, yellowLocal, greenLocal;
    int i, j, k, check;
    vector<char> invalidChar, yellowLetters, greenLetters;
    vector<int> yellowPos, greenPos;

    //runs 6 times for 6 attempts
    for(j=0 ; j<6 ; j++){
        cout<<"Please input word "<<j+1<<":"<<endl;
        cin>>inputWord;

        cout<<"Please input green letters (in a row no spaces, if none input 1) :"<<endl;
        cin>>greenLocal;
        if(greenLocal!="1"){
            parseWord(inputWord, greenLocal, greenLetters, greenPos);
        }


        cout<<"Please input yellow letters (in a row no spaces, if none input 1) :"<<endl;
        cin>>yellowLocal;
        if(yellowLocal!="1")
            parseWord(inputWord, yellowLocal, yellowLetters, yellowPos);

        //rest of letters go black
        for(i=0 ; i<5 ; i++){
            check=0;
            for(k=0 ; k<greenLocal.size() ; k++){
                if(inputWord[i]==greenLocal[k])
                    check++;
            }

            for(k=0 ; k<yellowLocal.size() ; k++){
                if(inputWord[i]==yellowLocal[k])
                    check++;
            }

            if(check!=0)
                continue;

            //if it got here then its a grey word
            invalidChar.push_back(inputWord[i]);
        }

        //open file
        ifstream wordleFile ("valid-wordle-words.txt");
        if(!wordleFile){
            cout<<"Error file not open"<<endl;
            return 1;
        }

        //filter words from file
        while(wordleFile>>filterWord){
            //reset check
            check=0;

            //filter all words that dont got freen letter at correct place
            for(i=0 ; i<greenLetters.size() ; i++){
                if(greenLetters.at(i)!=filterWord[greenPos.at(i)])
                    check++;
            }

            //filter all words that dont have yellow letters
            for(i=0 ; i<yellowLetters.size() ; i++){
                if(filterWord.find(yellowLetters.at(i))==string::npos)
                    check++;
            }

            //filter all words that have yellow letter in same position
            for(i=0 ; i<yellowLetters.size() ; i++){
                if(yellowLetters.at(i)==filterWord[yellowPos.at(i)])
                    check++;
            }

            //filter all words that have invalid letters in it
            for(i=0 ; i<invalidChar.size() ; i++){
                if(filterWord.find(invalidChar.at(i))!=string::npos)
                    check++;
            }

            if(check!=0)
                continue;

            //if it got to here it means the word is fair game
            cout<<filterWord<<endl;
        }
        wordleFile.close();
    }

    return 0;
}

void parseWord(string inputWord, string local, vector<char> &targetVector, vector<int> &targetPos){
    int i, j;

    for(i=0 ; i<local.size() ; i++){
        for(j=0 ; j<5 ; j++){
            if(local[i]==inputWord[j]){
                targetPos.push_back(j);
                targetVector.push_back(local[i]);
            }
        }
    }
}
