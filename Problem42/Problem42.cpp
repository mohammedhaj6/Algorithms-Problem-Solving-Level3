#include <iostream>
#include <string>
#include <vector>


using namespace std;

string readStringFromUser() {

    string text;

    cout << "Please Enter Your String ?\n\n";
    getline(cin, text);

    return text;
}

vector<string> split(string text, char delim) {

    string word = "";
    vector<string> vWord;

    for (int i = 0; i < text.length(); i++) {

        if (text[i] != delim) {
            word += text[i];
        }
        else {

            if (word != "") {
                vWord.push_back(word);
                word = "";
            }
        }
    }

    if (word != "") {
        vWord.push_back(word);
    }

    return vWord;
}

string replaceWordsInString(string text, string word, string newWord) {

    vector<string> vWord;
    string newText = "";

    vWord = split(text, ' ');

    for (int i = 0; i < vWord.size(); i++) {

        if (vWord[i] == word) {
            vWord[i] = newWord;
        }

        newText += vWord[i];

        if (i != vWord.size() - 1) {
            newText += " ";
        }
    }

    return newText;
}

string replaceWordsInStringUsingBuiltInFunction(string text,string word,string newWord) {

    int pos = text.find(word);

    while(pos!=string::npos){
      text =  text.replace(pos, word.length(), newWord);
      pos = text.find(word);
    }
    return text;
}


int main()
{
    string text = "Welcome to Jordan , Jordan is a nice country";
   // cout << "First Text : " <<endl << text<<endl;
   // cout << "New Text : " << endl;
   //cout << replaceWordsInString(text, "Jordan","USA")<<endl;

    cout << "\nOrigial String\n" << text;
    cout << "\n\nString After Replace:";
    cout << "\n" << replaceWordsInStringUsingBuiltInFunction(text, "Jordan", "USA")<<endl;
     


}
