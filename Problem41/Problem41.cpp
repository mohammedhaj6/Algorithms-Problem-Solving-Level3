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

string reversWordsInString(string text) {

    vector<string> vWord = split(text, ' ');

    string rText = "";

    for (int i = vWord.size() - 1; i >= 0; i--) {

        rText += vWord[i];

        if (i != 0) {
            rText += " ";
        }
    }

    return rText;
}

int main()
{
    string text = readStringFromUser();
    cout << "\n\n String after reversing words:\n\n";
    cout << reversWordsInString(text) << endl;
}