/*
 * To do list:
 * instead of going through all the words every time have them in word bank to make it more efficient
 * Implement suggested word
 * I have a fucked up bug with double letters i need to fix asap
 */

#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

void parseWord(string, string, vector<char>&, vector<int>&);

int main(){
    //variables
    string inputWord, filterWord, yellowLocal, greenLocal, colorOrder;
    int i, j, k, z, y, w, check, wordPoints, wordPointsMax, wordIndex;
    vector<char> invalidChar, yellowLetters, greenLetters;
    vector<int> yellowPos, greenPos;
    vector<string> wordBank, wordBankPerm;


    //open file
    ifstream wordleFile ("valid-wordle-words.txt");
    if(!wordleFile){
        cout<<"Error file not open"<<endl;
        return 1;
    }

    //put all words in the word bank
    while(wordleFile>>filterWord){
        wordBank.push_back(filterWord);
        wordBankPerm.push_back(filterWord);
    }

    //close file
    wordleFile.close();

    //runs 6 times for 6 attempts
    for(j=0 ; j<6 ; j++){
        //make a local variable that resets on each loop
        //optimality at its finest
        int letterCount[26]={0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

        cout<<"Please input word "<<j+1<<":";
        cin>>inputWord;

        cout<<"Please input the colors of the letters (g/y/b) (e.g.: ybggy): ";
        cin>>colorOrder;

        for(i=0 ; i<5 ; i++){
            //switch me 3 cases cause we CLOWNING in this mf
            //better take yo sensitive ass to python if else yandere dev ahh
            switch(colorOrder[i]){
                case 'g':
                    greenLetters.push_back(inputWord[i]);
                    greenPos.push_back(i);
                    break;

                case 'y':
                    yellowLetters.push_back(inputWord[i]);
                    yellowPos.push_back(i);
                    break;

                case 'b':
                    invalidChar.push_back(inputWord[i]);
                    break;

                default:
                    cout<<"MF HOW MOTHERFUCKING HARD IS IT TO TYPE"<<endl;
            }
        }

        /*
        //old implementation. kinda fuckass because it doesnt really know in the case of input what position you give.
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
        */


        //filter words from bank
        cout<<endl<<"All posible words:"<<endl;
        for(z=wordBank.size()-1 ; z>-1 ; z--){
            //reset check
            check=0;

            //filter all words that dont got freen letter at correct place
            for(i=0 ; i<greenLetters.size() ; i++){
                if(greenLetters.at(i)!=wordBank.at(z)[greenPos.at(i)])
                    check++;
            }

            //filter all words that dont have yellow letters
            for(i=0 ; i<yellowLetters.size() ; i++){
                if(wordBank.at(z).find(yellowLetters.at(i))==string::npos)
                    check++;
            }

            //filter all words that have yellow letter in same position
            for(i=0 ; i<yellowLetters.size() ; i++){
                if(yellowLetters.at(i)==wordBank.at(z)[yellowPos.at(i)])
                    check++;
            }

            //filter all words that have invalid letters in it
            for(i=0 ; i<invalidChar.size() ; i++){
                if(wordBank.at(z).find(invalidChar.at(i))!=string::npos)
                    check++;
            }

            //if word is filtered then remove it from the word bank. Holdon tho wont this fuck up my itteration process
            // patenta kadabra enna dokimaso na men ta kamo poutous kai na thkiavaso pou to telos stin arki (ime siouros ena gamiso ta edge cases alla fuck it we ball
            if(check!=0){
                wordBank.erase(wordBank.begin()+z);

                continue;
            }

            //decode the word zto its letters so
            for(y=0 ; y<5 ; y++){
                //prepare gia to pio satanismeno switch
                switch(wordBank.at(z)[y]){
                    case 'a':
                        letterCount[0]++;
                        break;

                    case 'b':
                        letterCount[1]++;
                        break;

                    case 'c':
                        letterCount[2]++;
                        break;

                    case 'd':
                        letterCount[3]++;
                        break;

                    case 'e':
                        letterCount[4]++;
                        break;

                    case 'f':
                        letterCount[5]++;
                        break;

                    case 'g':
                        letterCount[6]++;
                        break;

                    case 'h':
                        letterCount[7]++;
                        break;

                    case 'i':
                        letterCount[8]++;
                        break;

                    case 'j':
                        letterCount[9]++;
                        break;

                    case 'k':
                        letterCount[10]++;
                        break;

                    case 'l':
                        letterCount[11]++;
                        break;

                    case 'm':
                        letterCount[12]++;
                        break;

                    case 'n':
                        letterCount[13]++;
                        break;

                    case 'o':
                        letterCount[14]++;
                        break;

                    case 'p':
                        letterCount[15]++;
                        break;

                    case 'q':
                        letterCount[16]++;
                        break;

                    case 'r':
                        letterCount[17]++;
                        break;

                    case 's':
                        letterCount[18]++;
                        break;

                    case 't':
                        letterCount[19]++;
                        break;

                    case 'u':
                        letterCount[20]++;
                        break;

                    case 'v':
                        letterCount[21]++;
                        break;

                    case 'w':
                        letterCount[22]++;
                        break;

                    case 'x':
                        letterCount[23]++;
                        break;

                    case 'y':
                        letterCount[24]++;
                        break;

                    case 'z':
                        letterCount[25]++;
                        break;

                    default:
                        cout<<"Bitch ts dont work"<<endl;
                        break;
                }
            }

            //if it got to here it means the word is fair game
            cout<<wordBank.at(z)<<endl;
        }//end filter word

        if(wordBank.size() == 1){
            cout<<endl<<"Only possible word: "<<wordBank.at(0)<<endl;
            return 0;
        }
        //suggest best words
        /*
         * Ok so how tf do i wanna make this???
         * Optimally if there are many possible words i should try to get through most of them using common letters.
        */

        //sort based on how popular a letter is

        cout<<endl<<"Best possible word: ";
        wordPointsMax=0;
        wordIndex = -1;
        for(z=0 ; z<wordBankPerm.size() ; z++){
            wordPoints=0;

            for(y=0 ; y<5 ; y++){
                check=0;
                //skip if dupicate letter (so 0 point for same letters)
                for(w=y+1 ; w<5 ; w++){
                    if(wordBankPerm.at(z)[y]==wordBankPerm.at(z)[w])
                        check++;
                }

                for(w=0 ; w<greenLetters.size() ; w++){
                    if(wordBankPerm.at(z)[y]==greenLetters.at(w))
                        check++;
                }

                if(check!=0)
                    continue;

                switch(wordBankPerm.at(z)[y]){
                    case 'a':
                        wordPoints+=letterCount[0];
                        break;

                    case 'b':
                        wordPoints+=letterCount[1];
                        break;

                    case 'c':
                        wordPoints+=letterCount[2];
                        break;

                    case 'd':
                        wordPoints+=letterCount[3];
                        break;

                    case 'e':
                        wordPoints+=letterCount[4];
                        break;

                    case 'f':
                        wordPoints+=letterCount[5];
                        break;

                    case 'g':
                        wordPoints+=letterCount[6];
                        break;

                    case 'h':
                        wordPoints+=letterCount[7];
                        break;

                    case 'i':
                        wordPoints+=letterCount[8];
                        break;

                    case 'j':
                        wordPoints+=letterCount[9];
                        break;

                    case 'k':
                        wordPoints+=letterCount[10];
                        break;

                    case 'l':
                        wordPoints+=letterCount[11];
                        break;

                    case 'm':
                        wordPoints+=letterCount[12];
                        break;

                    case 'n':
                        wordPoints+=letterCount[13];
                        break;

                    case 'o':
                        wordPoints+=letterCount[14];
                        break;

                    case 'p':
                        wordPoints+=letterCount[15];
                        break;

                    case 'q':
                        wordPoints+=letterCount[16];
                        break;

                    case 'r':
                        wordPoints+=letterCount[17];
                        break;

                    case 's':
                        wordPoints+=letterCount[18];
                        break;

                    case 't':
                        wordPoints+=letterCount[19];
                        break;

                    case 'u':
                        wordPoints+=letterCount[20];
                        break;

                    case 'v':
                        wordPoints+=letterCount[21];
                        break;

                    case 'w':
                        wordPoints+=letterCount[22];
                        break;

                    case 'x':
                        wordPoints+=letterCount[23];
                        break;

                    case 'y':
                        wordPoints+=letterCount[24];
                        break;

                    case 'z':
                        wordPoints+=letterCount[25];
                        break;

                    default:
                        cout<<"Bitch ts dont work (alla gia points)"<<endl;
                        break;
                }//end switch

                if(wordPoints>wordPointsMax){
                    wordPointsMax=wordPoints;
                    wordIndex=z;
                }

            }//end for
        }//end for

        if(wordIndex == -1)
            cout<<"No optimal word found please pick manually from teminal"<<endl<<endl;
        else
            cout<<wordBankPerm.at(wordIndex)<<endl<<endl;

    }//end main wordle loop

    return 0;
}//end main

/*
//obsolete function
//fuckass pass by reference function. Ti me potizoun gia na skeftoume oti en o kaliteros tropos toutos. Leontios ahh code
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
*/
