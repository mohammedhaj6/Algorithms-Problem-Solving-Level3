#include <iostream>
#include <string>
#include <vector>
#include <cctype>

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
string lowerStrings(string text) {

    for (int i = 0; i < text.length();i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

string replaceWithMatchCase(string text, string word, string newWord)
{
    vector<string> vWords = split(text, ' ');
    string newText = "";

    for (int i = 0; i < vWords.size(); i++)
    {
        if (vWords[i] == word)
        {
            vWords[i] = newWord;
        }

        newText += vWords[i];

        if (i != vWords.size() - 1)
        {
            newText += " ";
        }
    }

    return newText;
}
string replaceWithNotMatchCase(string text, string word, string newWord)
{
    vector<string> vWords = split(text, ' ');
    string newText = "";

    for (int i = 0; i < vWords.size(); i++)
    {
        if (lowerStrings(vWords[i]) == lowerStrings(word))
        {
            vWords[i] = newWord;
        }

        newText += vWords[i];

        if (i != vWords.size() - 1)
        {
            newText += " ";
        }
    }

    return newText;
}
int main()
{
    string text = "Welcome to Jordan , Jordan is a nice country";

    cout << "\nOrigial String\n" << text;
    cout << "\n\nString After Replace With Match Case:";
    cout << "\n" << replaceWithMatchCase(text, "jordan", "USA") << endl;
    cout << "\n\nString After Replace With Not Match Case:";
    cout << "\n" << replaceWithNotMatchCase(text, "jordan", "USA") << endl;

}

